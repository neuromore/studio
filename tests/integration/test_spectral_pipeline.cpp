/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** End-to-end spectral pipeline tests: FFT -> FrequencyBand -> band accuracy.
** Validates the full DSP chain produces correct band power ordering.
****************************************************************************/

#include <catch2/catch_amalgamated.hpp>
#include <Engine/DSP/FFT.h>
#include <Engine/DSP/FrequencyBand.h>
#include <Engine/DSP/Spectrum.h>
#include <Engine/DSP/WindowFunction.h>
#include <Engine/Core/Math.h>
#include <Engine/Core/ComplexMath.h>
#include <cmath>

using namespace Core;

// Helper: run full pipeline - generate windowed FFT spectrum with correct scaling
static Spectrum RunFFTPipeline(const double* signal, uint32 N, double sampleRate,
                               WindowFunction& wf)
{
	FFT fft;
	fft.Init(N);

	double gain = 0.0;
	for (uint32 i = 0; i < N; ++i)
		gain += wf.Evaluate((double)i, (double)N);
	gain /= (double)N;
	if (gain < 1e-10) gain = 1.0;

	double* input = fft.GetInput();
	for (uint32 i = 0; i < N; ++i)
		input[i] = signal[i] * wf.Evaluate((double)i, (double)N);

	fft.CalcFFT();
	Complex* complexSpectrum = fft.GetOutput();

	const uint32 numBins = N / 2 + 1;
	Spectrum spectrum(0.0, sampleRate / 2.0, numBins);

	// DC bin
	spectrum.SetBin(0, Complex(complexSpectrum[0].Norm() / (N * gain), 0.0));

	// Interior bins
	double scalingFactor = 2.0 / (N * gain);
	for (uint32 b = 1; b < numBins - 1; ++b)
		spectrum.SetBin(b, Complex(complexSpectrum[b].Norm() * scalingFactor, 0.0));

	// Nyquist bin
	if (numBins > 1)
		spectrum.SetBin(numBins - 1, Complex(complexSpectrum[numBins - 1].Norm() / (N * gain), 0.0));

	return spectrum;
}

TEST_CASE("Spectral Pipeline: band accuracy with known sines", "[integration][spectral][pipeline]")
{
	const uint32 N = 512;
	const double sampleRate = 256.0;

	// Sum of sines: 2 Hz (amp=5), 10 Hz (amp=3), 20 Hz (amp=1)
	double signal[512];
	for (uint32 i = 0; i < N; ++i)
	{
		double t = (double)i / sampleRate;
		signal[i] = 5.0 * std::sin(2.0 * Math::piD * 2.0 * t) +
		            3.0 * std::sin(2.0 * Math::piD * 10.0 * t) +
		            1.0 * std::sin(2.0 * Math::piD * 20.0 * t);
	}

	WindowFunction wf;
	wf.SetType(WindowFunction::WINDOWFUNCTION_HANN);
	Spectrum spectrum = RunFFTPipeline(signal, N, sampleRate, wf);

	FrequencyBand delta(0.5, 3.9, Color(), "Delta", "");
	FrequencyBand alpha(8.0, 12.0, Color(), "Alpha", "");
	FrequencyBand beta(16.0, 30.0, Color(), "Beta", "");

	double deltaMag = delta.CalcMagnitude(&spectrum);
	double alphaMag = alpha.CalcMagnitude(&spectrum);
	double betaMag = beta.CalcMagnitude(&spectrum);

	// Ordering: Delta (amp=5) > Alpha (amp=3) > Beta (amp=1)
	REQUIRE(deltaMag > alphaMag);
	REQUIRE(alphaMag > betaMag);

	SECTION("Peak bin magnitudes approximate input amplitudes")
	{
		uint32 bin2Hz = (uint32)(2.0 * N / sampleRate);
		uint32 bin10Hz = (uint32)(10.0 * N / sampleRate);
		uint32 bin20Hz = (uint32)(20.0 * N / sampleRate);

		REQUIRE(spectrum.GetBin(bin2Hz) == Catch::Approx(5.0).margin(1.0));
		REQUIRE(spectrum.GetBin(bin10Hz) == Catch::Approx(3.0).margin(0.6));
		REQUIRE(spectrum.GetBin(bin20Hz) == Catch::Approx(1.0).margin(0.3));
	}
}

TEST_CASE("Spectral Pipeline: Delta > Beta for pink noise", "[integration][spectral][pipeline]")
{
	const uint32 N = 512;
	const double sampleRate = 256.0;

	// 1/f-like signal: sum of sines with 1/f amplitude
	double signal[512];
	for (uint32 i = 0; i < N; ++i)
		signal[i] = 0.0;

	for (double freq = 0.5; freq <= 100.0; freq += 0.5)
	{
		double amp = 10.0 / freq;
		for (uint32 i = 0; i < N; ++i)
		{
			double t = (double)i / sampleRate;
			signal[i] += amp * std::sin(2.0 * Math::piD * freq * t);
		}
	}

	WindowFunction wf;
	wf.SetType(WindowFunction::WINDOWFUNCTION_HANN);
	Spectrum spectrum = RunFFTPipeline(signal, N, sampleRate, wf);

	FrequencyBand delta(0.5, 3.9, Color(), "Delta", "");
	FrequencyBand beta(16.0, 30.0, Color(), "Beta", "");

	REQUIRE(delta.CalcPower(&spectrum) > beta.CalcPower(&spectrum));
	REQUIRE(delta.CalcMagnitude(&spectrum) > beta.CalcMagnitude(&spectrum));
}
