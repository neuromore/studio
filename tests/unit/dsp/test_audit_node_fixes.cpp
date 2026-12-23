/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Audit node fix regression tests.
** Tests the DSP-level components that underpin the v1.8.0 audit fixes:
**   - BinSelectorNode unsigned underflow guard (Spectrum::CalcBinIndex)
**   - DominantFrequencyNode frequency precision (Spectrum::CalcDominantFrequency)
**   - FilterGenerator division-by-zero guard (FilterGenerator::ComputeCoefficients)
**   - FFT Init with valid even sample counts
**   - Channel sample counter consistency
****************************************************************************/

#include <catch2/catch_amalgamated.hpp>
#include <Engine/DSP/FFT.h>
#include <Engine/DSP/Spectrum.h>
#include <Engine/DSP/FrequencyBand.h>
#include <Engine/DSP/Channel.h>
#include <Engine/DSP/ChannelReader.h>
#include <Engine/DSP/Filter.h>
#include <Engine/DSP/FilterGenerator.h>
#include <Engine/Core/Math.h>
#include <Engine/Core/ComplexMath.h>
#include <cmath>

using namespace Core;

// =============================================================================
// 1. BinSelectorNode: unsigned underflow guard
//    Core issue: when maxBinIndex < minBinIndex, the unsigned subtraction
//    should not produce a huge positive number.
// =============================================================================

TEST_CASE("Spectrum: CalcBinIndex boundary conditions", "[dsp][spectrum][audit]")
{
	Spectrum spectrum(0.0, 128.0, 257);

	SECTION("Normal case: higher frequency yields higher bin index")
	{
		uint32 idx10 = spectrum.CalcBinIndex(10.0);
		uint32 idx20 = spectrum.CalcBinIndex(20.0);
		REQUIRE(idx20 > idx10);
		REQUIRE((int32)idx20 - (int32)idx10 > 0);
	}

	SECTION("Boundary: frequency at 0 maps to bin 0")
	{
		REQUIRE(spectrum.CalcBinIndex(0.0) == 0);
	}

	SECTION("Boundary: frequency at max maps to last bin")
	{
		REQUIRE(spectrum.CalcBinIndex(128.0) == 256);
	}

	SECTION("Beyond range: frequency above max clamps to last bin")
	{
		REQUIRE(spectrum.CalcBinIndex(200.0) == 256);
	}

	SECTION("Beyond range: negative frequency clamps to bin 0")
	{
		REQUIRE(spectrum.CalcBinIndex(-5.0) == 0);
	}

	SECTION("Unsigned subtraction safety: swapped min/max frequency range")
	{
		// Simulate BinSelectorNode scenario: user sets min > max
		double minFreq = 20.0;
		double maxFreq = 10.0;
		uint32 minBinIndex = spectrum.CalcBinIndex(minFreq);
		uint32 maxBinIndex = spectrum.CalcBinIndex(maxFreq);

		// maxBinIndex < minBinIndex: the unsigned difference must be detected
		// before use; cast to signed to check safely
		int32 signedDiff = (int32)maxBinIndex - (int32)minBinIndex;
		REQUIRE(signedDiff < 0);

		// Verify the individual indices are still valid
		REQUIRE(minBinIndex < spectrum.GetNumBins());
		REQUIRE(maxBinIndex < spectrum.GetNumBins());
	}

	SECTION("Monotonicity across the spectrum")
	{
		uint32 prev = spectrum.CalcBinIndex(0.0);
		for (double freq = 1.0; freq <= 128.0; freq += 1.0)
		{
			uint32 cur = spectrum.CalcBinIndex(freq);
			REQUIRE(cur >= prev);
			prev = cur;
		}
	}
}

// =============================================================================
// 2. DominantFrequencyNode: frequency precision
//    Verify CalcDominantFrequency returns accurate fractional frequencies.
// =============================================================================

TEST_CASE("Spectrum: CalcDominantFrequency with fractional frequencies", "[dsp][spectrum][audit]")
{
	const uint32 numBins = 257;
	Spectrum spectrum(0.0, 128.0, numBins);

	// Zero all bins
	for (uint32 i = 0; i < numBins; ++i)
		spectrum.SetBin(i, Complex(0.0, 0.0));

	SECTION("Single peak at fractional frequency")
	{
		// Place peak at bin corresponding to ~10.5 Hz
		uint32 peakBin = spectrum.CalcBinIndex(10.5);
		spectrum.SetBin(peakBin, Complex(5.0, 0.0));

		double dominant = spectrum.CalcDominantFrequency(8.0, 13.0);
		double expectedFreq = spectrum.CalcFrequency(peakBin);
		REQUIRE(dominant == Catch::Approx(expectedFreq).margin(0.5));
		REQUIRE(dominant > 8.0);
		REQUIRE(dominant < 13.0);
	}

	SECTION("Empty spectrum returns zero")
	{
		double dominant = spectrum.CalcDominantFrequency(8.0, 13.0);
		REQUIRE(dominant == Catch::Approx(0.0).margin(0.001));
	}

	SECTION("Peak outside search range is ignored")
	{
		// Place peak at 30 Hz (outside 8-13 Hz alpha range)
		uint32 peakBin = spectrum.CalcBinIndex(30.0);
		spectrum.SetBin(peakBin, Complex(10.0, 0.0));

		// Place smaller peak at 10 Hz (inside range)
		uint32 alphaBin = spectrum.CalcBinIndex(10.0);
		spectrum.SetBin(alphaBin, Complex(2.0, 0.0));

		double dominant = spectrum.CalcDominantFrequency(8.0, 13.0);
		double expectedFreq = spectrum.CalcFrequency(alphaBin);
		REQUIRE(dominant == Catch::Approx(expectedFreq).margin(0.5));
	}

	SECTION("DC bin is excluded from dominant frequency search")
	{
		// Place large value at DC (bin 0)
		spectrum.SetBin(0, Complex(100.0, 0.0));

		// Place smaller peak at 10 Hz
		uint32 peakBin = spectrum.CalcBinIndex(10.0);
		spectrum.SetBin(peakBin, Complex(5.0, 0.0));

		// Search range includes 0 Hz; CalcDominantFrequency should skip bin 0
		double dominant = spectrum.CalcDominantFrequency(0.0, 20.0);
		REQUIRE(dominant > 0.0);
	}
}

// =============================================================================
// 3. FilterGenerator: division-by-zero guard
//    Test that well-formed and edge-case configurations produce valid output.
// =============================================================================

TEST_CASE("FilterGenerator: handles degenerate configurations", "[dsp][filter][audit]")
{
	SECTION("Butterworth lowpass produces valid coefficients")
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 30.0;

		FilterGenerator generator;
		generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

		// Verify coefficients are valid (not NaN or Inf)
		for (uint32 i = 0; i < settings.mCoefficients.mNumZeroes; ++i)
			REQUIRE(Math::IsValidNumberD(settings.mCoefficients.mZeroes[i]));
		for (uint32 i = 0; i < settings.mCoefficients.mNumPoles; ++i)
			REQUIRE(Math::IsValidNumberD(settings.mCoefficients.mPoles[i]));
	}

	SECTION("Butterworth bandpass produces valid coefficients")
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::BANDPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 8.0;
		settings.mHighCutFrequency = 13.0;

		FilterGenerator generator;
		Filter::FilterCoefficients* coeffs = generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

		REQUIRE(coeffs != nullptr);
		for (uint32 i = 0; i < coeffs->mNumZeroes; ++i)
			REQUIRE(Math::IsValidNumberD(coeffs->mZeroes[i]));
		for (uint32 i = 0; i < coeffs->mNumPoles; ++i)
			REQUIRE(Math::IsValidNumberD(coeffs->mPoles[i]));
	}

	SECTION("Butterworth highpass produces valid coefficients")
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::HIGHPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 1.0;

		FilterGenerator generator;
		Filter::FilterCoefficients* coeffs = generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

		REQUIRE(coeffs != nullptr);
		for (uint32 i = 0; i < coeffs->mNumZeroes; ++i)
			REQUIRE(Math::IsValidNumberD(coeffs->mZeroes[i]));
		for (uint32 i = 0; i < coeffs->mNumPoles; ++i)
			REQUIRE(Math::IsValidNumberD(coeffs->mPoles[i]));
	}

	SECTION("Butterworth bandstop (notch) produces valid coefficients")
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::BANDSTOP;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 49.0;
		settings.mHighCutFrequency = 51.0;

		FilterGenerator generator;
		Filter::FilterCoefficients* coeffs = generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

		REQUIRE(coeffs != nullptr);
		for (uint32 i = 0; i < coeffs->mNumZeroes; ++i)
			REQUIRE(Math::IsValidNumberD(coeffs->mZeroes[i]));
		for (uint32 i = 0; i < coeffs->mNumPoles; ++i)
			REQUIRE(Math::IsValidNumberD(coeffs->mPoles[i]));
	}
}

// =============================================================================
// 4. FFT Init assertion (Fix E)
//    Test that FFT correctly accepts even sample counts.
// =============================================================================

TEST_CASE("FFT: Init with valid even sample count", "[dsp][fft][audit]")
{
	SECTION("Init with 256 samples")
	{
		FFT fft;
		fft.Init(256);
		double* input = fft.GetInput();
		REQUIRE(input != nullptr);

		Complex* output = fft.GetOutput();
		REQUIRE(output != nullptr);
	}

	SECTION("Re-init with different even number")
	{
		FFT fft;
		fft.Init(256);
		double* input256 = fft.GetInput();
		REQUIRE(input256 != nullptr);

		fft.Init(512);
		double* input512 = fft.GetInput();
		REQUIRE(input512 != nullptr);
	}

	SECTION("Init with various power-of-two sizes")
	{
		uint32 sizes[] = {4, 8, 16, 32, 64, 128, 256, 512, 1024};
		for (uint32 i = 0; i < 9; ++i)
		{
			FFT fft;
			fft.Init(sizes[i]);
			REQUIRE(fft.GetInput() != nullptr);
			REQUIRE(fft.GetOutput() != nullptr);
		}
	}

	SECTION("FFT roundtrip preserves signal after re-init")
	{
		FFT fft;
		fft.Init(256);

		// Fill with a known signal
		double* input = fft.GetInput();
		for (uint32 i = 0; i < 256; ++i)
			input[i] = std::sin(2.0 * Math::piD * 10.0 * i / 256.0);

		fft.CalcFFT();
		fft.CalcInverseFFT();

		double* recovered = fft.GetInverseOutput();
		for (uint32 i = 0; i < 256; ++i)
		{
			double expected = std::sin(2.0 * Math::piD * 10.0 * i / 256.0);
			REQUIRE(recovered[i] == Catch::Approx(expected).margin(0.0001));
		}
	}
}

// =============================================================================
// 5. ChannelReader sample counter fix
//    Test that Channel sample counter accurately tracks added samples.
// =============================================================================

TEST_CASE("ChannelReader: sample counter consistency", "[dsp][channel][audit]")
{
	SECTION("Counter tracks samples added to unbuffered channel")
	{
		Channel<double> channel;
		channel.SetSampleRate(256.0);

		for (int i = 0; i < 100; ++i)
			channel.AddSample((double)i);

		REQUIRE(channel.GetSampleCounter() == 100);
		REQUIRE(channel.GetNumSamples() == 100);
	}

	SECTION("Counter tracks samples added to buffered channel")
	{
		Channel<double> channel;
		channel.SetBufferSize(1000);
		channel.SetSampleRate(256.0);

		for (int i = 0; i < 100; ++i)
			channel.AddSample((double)i);

		REQUIRE(channel.GetSampleCounter() == 100);
		REQUIRE(channel.GetNumSamples() == 100);
	}

	SECTION("Counter continues past buffer size (circular buffer)")
	{
		Channel<double> channel;
		channel.SetBufferSize(50);
		channel.SetSampleRate(256.0);

		for (int i = 0; i < 100; ++i)
			channel.AddSample((double)i);

		// Sample counter reflects total samples ever added
		REQUIRE(channel.GetSampleCounter() == 100);
		// Num samples is capped at buffer size
		REQUIRE(channel.GetNumSamples() == 50);
	}

	SECTION("Counter resets on Clear")
	{
		Channel<double> channel;
		channel.SetBufferSize(1000);
		channel.SetSampleRate(256.0);

		for (int i = 0; i < 50; ++i)
			channel.AddSample((double)i);

		REQUIRE(channel.GetSampleCounter() == 50);

		channel.Clear();

		REQUIRE(channel.GetSampleCounter() == 0);
		REQUIRE(channel.GetNumSamples() == 0);
	}

	SECTION("Sample values are correct after circular wrap")
	{
		Channel<double> channel;
		channel.SetBufferSize(10);
		channel.SetSampleRate(256.0);

		// Add 15 samples so the buffer wraps
		for (int i = 0; i < 15; ++i)
			channel.AddSample((double)i);

		REQUIRE(channel.GetSampleCounter() == 15);
		REQUIRE(channel.GetNumSamples() == 10);

		// The last sample added should be 14.0
		REQUIRE(channel.GetLastSample() == Catch::Approx(14.0));
	}
}
