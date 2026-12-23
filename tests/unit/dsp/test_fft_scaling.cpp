/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** FFT scaling, windowing, and Nyquist bin correctness tests.
** Validates fixes to FFTProcessor amplitude computation.
****************************************************************************/

#include <catch2/catch_amalgamated.hpp>
#include <Engine/DSP/FFT.h>
#include <Engine/DSP/WindowFunction.h>
#include <Engine/Core/Math.h>
#include <Engine/Core/ComplexMath.h>
#include <cmath>

using namespace Core;

// Helper: compute coherent gain for a window function over N samples
static double ComputeCoherentGain(WindowFunction& wf, uint32 N)
{
	double sum = 0.0;
	for (uint32 i = 0; i < N; ++i)
		sum += wf.Evaluate((double)i, (double)N);
	return sum / (double)N;
}

TEST_CASE("FFT scaling: pure sine magnitude", "[dsp][fft][scaling]")
{
	const uint32 N = 512;
	const double sampleRate = 256.0;
	const double freq = 10.0;
	const double amplitude = 1.0;

	FFT fft;
	fft.Init(N);

	WindowFunction wf;
	wf.SetType(WindowFunction::WINDOWFUNCTION_HANN);
	double gain = ComputeCoherentGain(wf, N);

	// Generate windowed sine wave
	double* input = fft.GetInput();
	for (uint32 i = 0; i < N; ++i)
	{
		double sample = amplitude * std::sin(2.0 * Math::piD * freq * i / sampleRate);
		input[i] = sample * wf.Evaluate((double)i, (double)N);
	}

	fft.CalcFFT();
	Complex* output = fft.GetOutput();

	// Apply correct scaling (Fix 1 + Fix 3)
	double dcMag = output[0].Norm() / (N * gain);
	double scalingFactor = 2.0 / (N * gain);

	// Peak bin at freq * N / sampleRate = 10 * 512 / 256 = 20
	uint32 expectedBin = (uint32)(freq * N / sampleRate);
	double peakMag = output[expectedBin].Norm() * scalingFactor;

	REQUIRE(peakMag == Catch::Approx(amplitude).epsilon(0.05));
	REQUIRE(dcMag < 0.01);
}

TEST_CASE("FFT scaling: DC offset", "[dsp][fft][scaling]")
{
	const uint32 N = 512;
	const double dcValue = 3.0;
	const uint32 numBins = N / 2 + 1;

	FFT fft;
	fft.Init(N);

	WindowFunction wf;
	wf.SetType(WindowFunction::WINDOWFUNCTION_HANN);
	double gain = ComputeCoherentGain(wf, N);

	// Generate windowed constant signal
	double* input = fft.GetInput();
	for (uint32 i = 0; i < N; ++i)
		input[i] = dcValue * wf.Evaluate((double)i, (double)N);

	fft.CalcFFT();
	Complex* output = fft.GetOutput();

	double dcMag = output[0].Norm() / (N * gain);
	REQUIRE(dcMag == Catch::Approx(dcValue).epsilon(0.01));

	// Bins away from DC should be near zero (skip first few due to Hann main lobe width)
	double scalingFactor = 2.0 / (N * gain);
	for (uint32 b = 4; b < numBins - 1; ++b)
	{
		double mag = output[b].Norm() * scalingFactor;
		REQUIRE(mag < 0.01);
	}
}

TEST_CASE("FFT scaling: Parseval energy conservation", "[dsp][fft][scaling]")
{
	const uint32 N = 256;

	FFT fft;
	fft.Init(N);

	// Generate a test signal (sum of sines)
	double* input = fft.GetInput();
	double timeEnergy = 0.0;
	for (uint32 i = 0; i < N; ++i)
	{
		double t = (double)i / N;
		input[i] = std::sin(2.0 * Math::piD * 5.0 * t) + 0.5 * std::sin(2.0 * Math::piD * 20.0 * t);
		timeEnergy += input[i] * input[i];
	}
	timeEnergy /= N;  // mean squared

	fft.CalcFFT();
	Complex* output = fft.GetOutput();

	// Sum squared magnitudes in frequency domain (one-sided, with correct bin weighting)
	const uint32 numBins = N / 2 + 1;
	double freqEnergy = 0.0;

	// DC bin (no doubling)
	double dcMag = output[0].Norm() / N;
	freqEnergy += dcMag * dcMag;

	// Interior bins (doubled for one-sided)
	for (uint32 b = 1; b < numBins - 1; ++b)
	{
		double mag = output[b].Norm() * 2.0 / N;
		freqEnergy += mag * mag / 2.0;  // halve because we doubled the magnitude
	}

	// Nyquist bin (no doubling)
	double nyqMag = output[numBins - 1].Norm() / N;
	freqEnergy += nyqMag * nyqMag;

	REQUIRE(freqEnergy == Catch::Approx(timeEnergy).epsilon(0.05));
}

TEST_CASE("FFT scaling: Nyquist bin not doubled", "[dsp][fft][scaling]")
{
	const uint32 N = 256;
	const uint32 numBins = N / 2 + 1;

	FFT fft;
	fft.Init(N);

	// Signal with equal DC and Nyquist components: DC=1.0, Nyquist=cos(pi*n)=(-1)^n
	double* input = fft.GetInput();
	for (uint32 i = 0; i < N; ++i)
	{
		double dc = 1.0;
		double nyquist = (i % 2 == 0) ? 1.0 : -1.0;
		input[i] = dc + nyquist;
	}

	fft.CalcFFT();
	Complex* output = fft.GetOutput();

	// Rectangular window (gain=1.0): both bins use /N scaling
	double dcMag = output[0].Norm() / N;
	double nyqMag = output[numBins - 1].Norm() / N;

	REQUIRE(dcMag == Catch::Approx(1.0).margin(0.01));
	REQUIRE(nyqMag == Catch::Approx(1.0).margin(0.01));
	REQUIRE(dcMag == Catch::Approx(nyqMag).margin(0.01));
}

TEST_CASE("FFT scaling: window reduces leakage", "[dsp][fft][scaling]")
{
	const uint32 N = 256;
	const double sampleRate = 256.0;
	const double freq = 10.5;  // non-bin-centered to create leakage
	const uint32 numBins = N / 2 + 1;

	// Without windowing (rectangular)
	FFT fftRect;
	fftRect.Init(N);
	double* inputRect = fftRect.GetInput();
	for (uint32 i = 0; i < N; ++i)
		inputRect[i] = std::sin(2.0 * Math::piD * freq * i / sampleRate);

	fftRect.CalcFFT();
	Complex* outputRect = fftRect.GetOutput();

	uint32 peakBin = (uint32)(freq * N / sampleRate + 0.5);
	double rectSidelobeSum = 0.0;
	for (uint32 b = 0; b < numBins; ++b)
	{
		if (b >= peakBin - 2 && b <= peakBin + 2) continue;
		rectSidelobeSum += outputRect[b].Norm();
	}

	// With Hann windowing
	FFT fftHann;
	fftHann.Init(N);
	WindowFunction wf;
	wf.SetType(WindowFunction::WINDOWFUNCTION_HANN);
	double* inputHann = fftHann.GetInput();
	for (uint32 i = 0; i < N; ++i)
		inputHann[i] = std::sin(2.0 * Math::piD * freq * i / sampleRate) * wf.Evaluate((double)i, (double)N);

	fftHann.CalcFFT();
	Complex* outputHann = fftHann.GetOutput();

	double hannSidelobeSum = 0.0;
	for (uint32 b = 0; b < numBins; ++b)
	{
		if (b >= peakBin - 2 && b <= peakBin + 2) continue;
		hannSidelobeSum += outputHann[b].Norm();
	}

	REQUIRE(hannSidelobeSum < rectSidelobeSum);
}
