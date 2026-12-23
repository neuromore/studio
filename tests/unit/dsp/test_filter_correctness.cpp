/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Filter correctness tests: DC gain, attenuation, highpass rejection,
** and highpass cutoff regression test for Fix 5 (w1->w2).
****************************************************************************/

#include <catch2/catch_amalgamated.hpp>
#include <Engine/DSP/Filter.h>
#include <Engine/DSP/FilterGenerator.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

TEST_CASE("Filter: lowpass DC unity gain", "[dsp][filter][correctness]")
{
	Filter::FilterSettings settings;
	settings.mSampleRate = 256.0;
	settings.mFilterType = Filter::LOWPASS;
	settings.mFilterMethod = Filter::BUTTERWORTH;
	settings.mFilterOrder = 4;
	settings.mLowCutFrequency = 30.0;
	settings.mHighCutFrequency = 0.0;

	FilterGenerator generator;
	generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);
	Filter* filter = new Filter(&settings);

	// Feed constant 1.0 for enough samples to pass transient
	double lastOutput = 0.0;
	for (int i = 0; i < 500; i++)
		lastOutput = filter->Evaluate(1.0);

	delete filter;

	// After transient, DC passes through lowpass at unity
	REQUIRE(lastOutput == Catch::Approx(1.0).margin(0.05));
}

TEST_CASE("Filter: lowpass high-freq attenuation", "[dsp][filter][correctness]")
{
	const double sampleRate = 256.0;
	const double cutoff = 10.0;

	Filter::FilterSettings settings;
	settings.mSampleRate = sampleRate;
	settings.mFilterType = Filter::LOWPASS;
	settings.mFilterMethod = Filter::BUTTERWORTH;
	settings.mFilterOrder = 4;
	settings.mLowCutFrequency = cutoff;
	settings.mHighCutFrequency = 0.0;

	FilterGenerator generator;
	generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);
	Filter* filter = new Filter(&settings);

	// Sine at 2x cutoff (20 Hz)
	const double testFreq = cutoff * 2.0;
	double maxOutput = 0.0;
	for (int i = 0; i < 600; i++)
	{
		double input = std::sin(2.0 * Math::piD * testFreq * i / sampleRate);
		double output = filter->Evaluate(input);
		if (i >= 200 && std::fabs(output) > maxOutput)
			maxOutput = std::fabs(output);
	}

	delete filter;
	REQUIRE(maxOutput < 0.5);
}

TEST_CASE("Filter: highpass DC rejection", "[dsp][filter][correctness]")
{
	Filter::FilterSettings settings;
	settings.mSampleRate = 256.0;
	settings.mFilterType = Filter::HIGHPASS;
	settings.mFilterMethod = Filter::BUTTERWORTH;
	settings.mFilterOrder = 4;
	settings.mLowCutFrequency = 0.0;
	settings.mHighCutFrequency = 10.0;

	FilterGenerator generator;
	generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);
	Filter* filter = new Filter(&settings);

	double lastOutput = 0.0;
	for (int i = 0; i < 1000; i++)
		lastOutput = filter->Evaluate(1.0);

	delete filter;

	// DC is rejected by highpass
	REQUIRE(std::fabs(lastOutput) < 0.05);
}

TEST_CASE("Filter: highpass passband", "[dsp][filter][correctness]")
{
	const double sampleRate = 256.0;
	const double cutoff = 5.0;

	Filter::FilterSettings settings;
	settings.mSampleRate = sampleRate;
	settings.mFilterType = Filter::HIGHPASS;
	settings.mFilterMethod = Filter::BUTTERWORTH;
	settings.mFilterOrder = 4;
	settings.mLowCutFrequency = 0.0;
	settings.mHighCutFrequency = cutoff;

	FilterGenerator generator;
	generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);
	Filter* filter = new Filter(&settings);

	// Sine at 4x cutoff (20 Hz) - well in passband
	const double testFreq = cutoff * 4.0;
	double maxOutput = 0.0;
	for (int i = 0; i < 600; i++)
	{
		double input = std::sin(2.0 * Math::piD * testFreq * i / sampleRate);
		double output = filter->Evaluate(input);
		if (i >= 200 && std::fabs(output) > maxOutput)
			maxOutput = std::fabs(output);
	}

	delete filter;
	REQUIRE(maxOutput > 0.7);
}

TEST_CASE("Filter: highpass cutoff correctness (Fix 5 regression)", "[dsp][filter][correctness][regression]")
{
	const double sampleRate = 256.0;
	const double cutoff = 20.0;

	Filter::FilterSettings settings;
	settings.mSampleRate = sampleRate;
	settings.mFilterType = Filter::HIGHPASS;
	settings.mFilterMethod = Filter::BUTTERWORTH;
	settings.mFilterOrder = 2;
	settings.mLowCutFrequency = 0.0;
	settings.mHighCutFrequency = cutoff;

	FilterGenerator generator;
	generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

	SECTION("Gain at cutoff frequency is near -3dB")
	{
		Filter* filter = new Filter(&settings);
		double maxAtCutoff = 0.0;
		for (int i = 0; i < 1000; i++)
		{
			double input = std::sin(2.0 * Math::piD * cutoff * i / sampleRate);
			double output = filter->Evaluate(input);
			if (i >= 500 && std::fabs(output) > maxAtCutoff)
				maxAtCutoff = std::fabs(output);
		}
		delete filter;

		// Gain well above cutoff (passband reference)
		Filter* filterAbove = new Filter(&settings);
		double maxAbove = 0.0;
		const double aboveFreq = cutoff * 4.0;
		for (int i = 0; i < 1000; i++)
		{
			double input = std::sin(2.0 * Math::piD * aboveFreq * i / sampleRate);
			double output = filterAbove->Evaluate(input);
			if (i >= 500 && std::fabs(output) > maxAbove)
				maxAbove = std::fabs(output);
		}
		delete filterAbove;

		REQUIRE(maxAbove > 0.01);
		double ratio = maxAtCutoff / maxAbove;
		// -3dB = 0.707, accept range 0.4-1.0
		REQUIRE(ratio > 0.4);
		REQUIRE(ratio < 1.0);
	}

	SECTION("Below cutoff is attenuated vs above cutoff")
	{
		// Above cutoff
		Filter* filterAbove = new Filter(&settings);
		double maxAbove = 0.0;
		const double aboveFreq = cutoff * 4.0;
		for (int i = 0; i < 1000; i++)
		{
			double input = std::sin(2.0 * Math::piD * aboveFreq * i / sampleRate);
			double output = filterAbove->Evaluate(input);
			if (i >= 500 && std::fabs(output) > maxAbove)
				maxAbove = std::fabs(output);
		}
		delete filterAbove;

		// Below cutoff
		Filter* filterBelow = new Filter(&settings);
		double maxBelow = 0.0;
		const double belowFreq = cutoff / 4.0;
		for (int i = 0; i < 1000; i++)
		{
			double input = std::sin(2.0 * Math::piD * belowFreq * i / sampleRate);
			double output = filterBelow->Evaluate(input);
			if (i >= 500 && std::fabs(output) > maxBelow)
				maxBelow = std::fabs(output);
		}
		delete filterBelow;

		REQUIRE(maxAbove > 0.01);
		REQUIRE(maxBelow / maxAbove < 0.5);
	}
}
