/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Audit DSP fix regression tests: Filter buffer sizing (Fix B),
** EvaluateResponse Horner's method (Fix C), Histogram bin centers (Fix F),
** Spectrum CalcFrequency single-bin (Fix G), Epoch variance Bessel's
** correction (Fix J), WindowFunction N=1 guard (Fix L),
** FrequencyBand CalcPhase circular mean (Fix K), InvSqrtD precision (Fix A).
****************************************************************************/

#include <catch2/catch_amalgamated.hpp>
#include <Engine/DSP/Filter.h>
#include <Engine/DSP/Histogram.h>
#include <Engine/DSP/Spectrum.h>
#include <Engine/DSP/Epoch.h>
#include <Engine/DSP/Channel.h>
#include <Engine/DSP/WindowFunction.h>
#include <Engine/DSP/FrequencyBand.h>
#include <Engine/Core/ComplexMath.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// ---------------------------------------------------------------------------
// Fix B: Filter buffer sizing with asymmetric coefficient counts
// ---------------------------------------------------------------------------

TEST_CASE("Filter: asymmetric coefficient buffer sizes", "[dsp][filter][audit]")
{
	// Create settings with 3 zeroes and 5 poles
	Filter::FilterSettings settings;
	settings.mCoefficients.mNumZeroes = 3;
	settings.mCoefficients.mZeroes.Resize(3);
	settings.mCoefficients.mNumPoles = 5;
	settings.mCoefficients.mPoles.Resize(5);

	// Set trivial coefficients (passthrough-ish)
	for (uint32 i = 0; i < 3; ++i) settings.mCoefficients.mZeroes[i] = (i == 0) ? 1.0 : 0.0;
	for (uint32 i = 0; i < 5; ++i) settings.mCoefficients.mPoles[i] = (i == 4) ? 1.0 : 0.0;
	settings.mGain = 1.0;

	Filter* filter = new Filter(&settings);
	// Should not crash - buffer sizes are correct
	double result = filter->Evaluate(1.0);
	REQUIRE(Math::IsValidNumberD(result));
	delete filter;
}

TEST_CASE("Filter: symmetric coefficient buffer sizes", "[dsp][filter][audit]")
{
	// Create settings with equal coefficient counts (3, 3)
	Filter::FilterSettings settings;
	settings.mCoefficients.mNumZeroes = 3;
	settings.mCoefficients.mZeroes.Resize(3);
	settings.mCoefficients.mNumPoles = 3;
	settings.mCoefficients.mPoles.Resize(3);

	// Set trivial coefficients
	for (uint32 i = 0; i < 3; ++i) settings.mCoefficients.mZeroes[i] = (i == 0) ? 1.0 : 0.0;
	for (uint32 i = 0; i < 3; ++i) settings.mCoefficients.mPoles[i] = (i == 0) ? 1.0 : 0.0;
	settings.mGain = 1.0;

	Filter* filter = new Filter(&settings);
	double result = filter->Evaluate(1.0);
	REQUIRE(Math::IsValidNumberD(result));
	delete filter;
}

// ---------------------------------------------------------------------------
// Fix C: Filter EvaluateResponse Horner's method correctness
// ---------------------------------------------------------------------------

TEST_CASE("Filter: EvaluateResponse Horner correctness", "[dsp][filter][audit]")
{
	Filter::FilterCoefficients coeffs(3, 3);
	// Numerator: 1 + 2z + 3z^2
	coeffs.mZeroes[0] = 1.0;
	coeffs.mZeroes[1] = 2.0;
	coeffs.mZeroes[2] = 3.0;
	// Denominator: 1 + 0z + 0z^2 = 1
	coeffs.mPoles[0] = 1.0;
	coeffs.mPoles[1] = 0.0;
	coeffs.mPoles[2] = 0.0;

	Complex result = coeffs.EvaluateResponse(Complex(1.0, 0.0));
	// At z=1: (1 + 2 + 3) / (1 + 0 + 0) = 6
	REQUIRE(result.mReal == Catch::Approx(6.0).margin(0.001));

	// At z=2: (1 + 4 + 12) / (1) = 17
	Complex result2 = coeffs.EvaluateResponse(Complex(2.0, 0.0));
	REQUIRE(result2.mReal == Catch::Approx(17.0).margin(0.001));
}

// ---------------------------------------------------------------------------
// Fix F: Histogram bin center formula correctness
// ---------------------------------------------------------------------------

TEST_CASE("Histogram: bin center value correctness", "[dsp][histogram][audit]")
{
	Histogram hist(4, 0.0, 10.0);  // 4 bins: [0,2.5), [2.5,5), [5,7.5), [7.5,10]

	// Bin width = 10/4 = 2.5
	// Bin 0 center = 0 + 0.5 * 2.5 = 1.25
	REQUIRE(hist.GetBinCenterValue(0) == Catch::Approx(1.25));
	// Bin 1 center = 0 + 1.5 * 2.5 = 3.75
	REQUIRE(hist.GetBinCenterValue(1) == Catch::Approx(3.75));
	// Bin 2 center = 0 + 2.5 * 2.5 = 6.25
	REQUIRE(hist.GetBinCenterValue(2) == Catch::Approx(6.25));
	// Bin 3 center = 0 + 3.5 * 2.5 = 8.75
	REQUIRE(hist.GetBinCenterValue(3) == Catch::Approx(8.75));

	// Verify center is between min and max of each bin
	for (uint32 i = 0; i < 4; ++i)
	{
		double center = hist.GetBinCenterValue(i);
		REQUIRE(center > hist.GetBinMinValue(i));
		REQUIRE(center < hist.GetBinMaxValue(i));
	}
}

// ---------------------------------------------------------------------------
// Fix G: Spectrum CalcFrequency single-bin edge case
// ---------------------------------------------------------------------------

TEST_CASE("Spectrum: CalcFrequency single bin returns DC", "[dsp][spectrum][audit]")
{
	Spectrum spectrum(0.0, 128.0, 1);  // 1 bin
	REQUIRE(spectrum.CalcFrequency(0) == Catch::Approx(0.0));
}

TEST_CASE("Spectrum: CalcFrequency multi-bin correctness", "[dsp][spectrum][audit]")
{
	Spectrum spectrum(0.0, 128.0, 257);  // 257 bins, 0-128 Hz
	REQUIRE(spectrum.CalcFrequency(0) == Catch::Approx(0.0));
	REQUIRE(spectrum.CalcFrequency(256) == Catch::Approx(128.0));
	REQUIRE(spectrum.CalcFrequency(128) == Catch::Approx(64.0));
}

// ---------------------------------------------------------------------------
// Fix J: Epoch variance uses Bessel's correction (N-1 denominator)
// ---------------------------------------------------------------------------

TEST_CASE("Epoch: variance uses Bessel correction", "[dsp][epoch][audit]")
{
	Channel<double> channel;
	channel.SetBufferSize(100);
	channel.SetSampleRate(256.0);

	// Add known values: [2, 4, 4, 4, 5, 5, 7, 9]
	double values[] = {2, 4, 4, 4, 5, 5, 7, 9};
	for (int i = 0; i < 8; ++i)
		channel.AddSample(values[i]);

	Epoch epoch(&channel, 8);
	epoch.SetPosition(channel.GetMaxSampleIndex());

	// Mean = 40/8 = 5.0
	// Sum of squared diffs = 9+1+1+1+0+0+4+16 = 32
	// Sample variance = 32/7 = 4.571... (Bessel's correction)
	// Population variance = 32/8 = 4.0
	double var = epoch.Variance();
	REQUIRE(var == Catch::Approx(32.0 / 7.0).epsilon(0.01));
}

// ---------------------------------------------------------------------------
// Fix L: WindowFunction N=1 guard (no NaN from division by zero)
// ---------------------------------------------------------------------------

TEST_CASE("WindowFunction: N=1 does not produce NaN", "[dsp][window][audit]")
{
	WindowFunction wf;

	// Test all window types that divide by (N-1)
	WindowFunction::EWindowFunction types[] = {
		WindowFunction::WINDOWFUNCTION_HANN,
		WindowFunction::WINDOWFUNCTION_HAMMING,
		WindowFunction::WINDOWFUNCTION_BLACKMAN,
		WindowFunction::WINDOWFUNCTION_NUTTALL,
		WindowFunction::WINDOWFUNCTION_BLACKMANNUTTALL,
		WindowFunction::WINDOWFUNCTION_BLACKMANHARRIS,
		WindowFunction::WINDOWFUNCTION_FLATTOP,
		WindowFunction::WINDOWFUNCTION_COSINE,
		WindowFunction::WINDOWFUNCTION_GAUSSIAN,
		WindowFunction::WINDOWFUNCTION_BARTLETTHANN,
		WindowFunction::WINDOWFUNCTION_HANNPOISSON,
		WindowFunction::WINDOWFUNCTION_LANCZOS,
	};

	for (auto type : types)
	{
		wf.SetType(type);
		double val = wf.Evaluate(0.0, 1.0);
		REQUIRE(Math::IsValidNumberD(val));
		REQUIRE(val == Catch::Approx(1.0));
	}
}

// ---------------------------------------------------------------------------
// Fix K: FrequencyBand CalcPhase circular mean
// ---------------------------------------------------------------------------

TEST_CASE("FrequencyBand: CalcPhase uses circular mean", "[dsp][frequencyband][audit]")
{
	// Create spectrum with phase values near the +/- pi boundary
	const uint32 numBins = 5;
	Spectrum spectrum(0.0, 50.0, numBins);

	// Set bins with phases near +/- pi (using complex values)
	// Phase near +pi: Complex(-1, 0.01)  -> atan2(0.01, -1)  ~= pi
	// Phase near -pi: Complex(-1, -0.01) -> atan2(-0.01, -1) ~= -pi
	spectrum.SetBin(0, Complex(-1.0, 0.01));
	spectrum.SetBin(1, Complex(-1.0, -0.01));
	spectrum.SetBin(2, Complex(-1.0, 0.01));
	spectrum.SetBin(3, Complex(-1.0, -0.01));
	spectrum.SetBin(4, Complex(-1.0, 0.01));

	FrequencyBand band(0.0, 50.0, Color(), "Test", "");
	double phase = band.CalcPhase(&spectrum);

	// Circular mean of phases near +/- pi should be near +/- pi, not near 0
	REQUIRE(std::fabs(phase) > 2.5);  // should be near +/- pi (3.14...), not 0
}

// ---------------------------------------------------------------------------
// Fix A: Math::InvSqrtD double precision (not float literal)
// ---------------------------------------------------------------------------

TEST_CASE("Math: InvSqrtD double precision", "[core][math][audit]")
{
	// Test that InvSqrtD returns double precision, not float precision
	double x = 2.0;
	double result = Math::InvSqrtD(x);
	double expected = 1.0 / std::sqrt(2.0);

	// With float literal bug (1.0f), result would lose precision
	// Double precision should match to ~15 significant digits
	REQUIRE(result == Catch::Approx(expected).epsilon(1e-14));
}
