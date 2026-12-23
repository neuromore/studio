/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Tests frequency band extraction accuracy: in-band, out-of-band,
** averaging, and 1/f spectral ordering.
****************************************************************************/

#include <catch2/catch_amalgamated.hpp>
#include <Engine/DSP/FrequencyBand.h>
#include <Engine/DSP/Spectrum.h>
#include <Engine/Core/Math.h>
#include <Engine/Core/ComplexMath.h>
#include <cmath>

using namespace Core;

TEST_CASE("FrequencyBand: in-band extraction", "[dsp][frequencyband][accuracy]")
{
	// Spectrum: 0-128 Hz, 257 bins (0.5 Hz resolution, like N=512 at Fs=256)
	const uint32 numBins = 257;
	const double maxFreq = 128.0;
	Spectrum spectrum(0.0, maxFreq, numBins);

	for (uint32 i = 0; i < numBins; ++i)
		spectrum.SetBin(i, Complex(0.0, 0.0));

	// Place a non-zero value at bin 20 (= 10 Hz at 0.5 Hz resolution)
	const double targetMag = 5.0;
	spectrum.SetBin(20, Complex(targetMag, 0.0));

	// Alpha band: 8-12 Hz - should include bin 20
	FrequencyBand alpha(8.0, 12.0, Color(), "Alpha", "");
	double mag = alpha.CalcMagnitude(&spectrum);

	// Result should be non-zero (one bin with energy inside the band)
	REQUIRE(mag > 0.1);
}

TEST_CASE("FrequencyBand: out-of-band rejection", "[dsp][frequencyband][accuracy]")
{
	const uint32 numBins = 257;
	const double maxFreq = 128.0;
	Spectrum spectrum(0.0, maxFreq, numBins);

	for (uint32 i = 0; i < numBins; ++i)
		spectrum.SetBin(i, Complex(0.0, 0.0));

	// Place energy at bin 60 (= 30 Hz) - outside Alpha band
	spectrum.SetBin(60, Complex(10.0, 0.0));

	// Alpha band: 8-12 Hz
	FrequencyBand alpha(8.0, 12.0, Color(), "Alpha", "");
	double mag = alpha.CalcMagnitude(&spectrum);

	REQUIRE(mag < 0.001);
}

TEST_CASE("FrequencyBand: multi-bin averaging", "[dsp][frequencyband][accuracy]")
{
	// Simple spectrum: 0-50 Hz, 11 bins (5 Hz per bin)
	const uint32 numBins = 11;
	const double maxFreq = 50.0;
	Spectrum spectrum(0.0, maxFreq, numBins);

	for (uint32 i = 0; i < numBins; ++i)
		spectrum.SetBin(i, Complex(0.0, 0.0));

	// Set bins 2,3,4 (= 10, 15, 20 Hz) to known values
	spectrum.SetBin(2, Complex(2.0, 0.0));
	spectrum.SetBin(3, Complex(4.0, 0.0));
	spectrum.SetBin(4, Complex(6.0, 0.0));

	// Band covering 10-20 Hz
	FrequencyBand band(10.0, 20.0, Color(), "Test", "");
	double mag = band.CalcMagnitude(&spectrum);

	// Should be average of (2, 4, 6) = 4.0
	REQUIRE(mag == Catch::Approx(4.0).margin(0.5));
}

TEST_CASE("FrequencyBand: Delta > Beta for 1/f spectrum", "[dsp][frequencyband][accuracy]")
{
	// Simulate N=512, Fs=256 Hz -> 0.5 Hz resolution, 257 bins
	const uint32 numBins = 257;
	const double maxFreq = 128.0;
	const double freqRes = maxFreq / (numBins - 1);
	Spectrum spectrum(0.0, maxFreq, numBins);

	// Fill with 1/f amplitude falloff (typical of EEG)
	spectrum.SetBin(0, Complex(0.0, 0.0));
	for (uint32 i = 1; i < numBins; ++i)
	{
		double freq = i * freqRes;
		double mag = 10.0 / freq;
		spectrum.SetBin(i, Complex(mag, 0.0));
	}

	FrequencyBand delta(0.5, 3.9, Color(), "Delta", "");
	FrequencyBand beta(16.0, 30.0, Color(), "Beta", "");

	double deltaMag = delta.CalcMagnitude(&spectrum);
	double betaMag = beta.CalcMagnitude(&spectrum);
	REQUIRE(deltaMag > betaMag);

	double deltaPower = delta.CalcPower(&spectrum);
	double betaPower = beta.CalcPower(&spectrum);
	REQUIRE(deltaPower > betaPower);
}
