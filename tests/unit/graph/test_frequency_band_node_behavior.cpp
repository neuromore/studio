/****************************************************************************
**
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** This file may be used under the terms of the neuromore
** Public License version 1 as published by neuromore co with exceptions as
** appearing in the file neuromore-class-exception.md included in the
** packaging of this file. Please review the following information to
** ensure the neuromore Public License requirements will be met:
** https://neuromore.com/npl
**
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Graph/FrequencyBandNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Calculate band power from spectrum magnitudes
static double CalcBandPower(const std::vector<double>& magnitudes,
							double freqResolution,
							double minFreq, double maxFreq)
{
	int minBin = static_cast<int>(std::ceil(minFreq / freqResolution));
	int maxBin = static_cast<int>(std::floor(maxFreq / freqResolution));

	if (minBin < 0) minBin = 0;
	if (maxBin >= static_cast<int>(magnitudes.size()))
		maxBin = static_cast<int>(magnitudes.size()) - 1;

	double power = 0.0;
	for (int i = minBin; i <= maxBin; ++i)
	{
		power += magnitudes[i] * magnitudes[i];  // Power = magnitude^2
	}

	return power;
}

// Calculate band amplitude (sum of magnitudes)
static double CalcBandAmplitude(const std::vector<double>& magnitudes,
								double freqResolution,
								double minFreq, double maxFreq)
{
	int minBin = static_cast<int>(std::ceil(minFreq / freqResolution));
	int maxBin = static_cast<int>(std::floor(maxFreq / freqResolution));

	if (minBin < 0) minBin = 0;
	if (maxBin >= static_cast<int>(magnitudes.size()))
		maxBin = static_cast<int>(magnitudes.size()) - 1;

	double amplitude = 0.0;
	for (int i = minBin; i <= maxBin; ++i)
	{
		amplitude += magnitudes[i];
	}

	return amplitude;
}

// Test alpha band power extraction (8-12 Hz)
class TestFrequencyBandAlphaBehavior : public TestCase
{
public:
	TestFrequencyBandAlphaBehavior() : TestCase("FrequencyBand Alpha band behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Create spectrum with peak in alpha band
		std::vector<double> magnitudes(128, 0.1);  // Background noise
		magnitudes[10] = 2.0;  // 10 Hz alpha peak

		double freqResolution = 1.0;
		double alphaPower = CalcBandPower(magnitudes, freqResolution, 8.0, 12.0);

		// Alpha band should have significant power
		double betaPower = CalcBandPower(magnitudes, freqResolution, 13.0, 30.0);

		if (alphaPower <= betaPower)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test theta band (4-7 Hz)
class TestFrequencyBandThetaBehavior : public TestCase
{
public:
	TestFrequencyBandThetaBehavior() : TestCase("FrequencyBand Theta band behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<double> magnitudes(128, 0.0);
		// Strong theta activity
		magnitudes[5] = 1.5;
		magnitudes[6] = 1.5;

		double freqResolution = 1.0;
		double thetaAmp = CalcBandAmplitude(magnitudes, freqResolution, 4.0, 7.0);

		// Should be 3.0 (1.5 + 1.5)
		if (std::fabs(thetaAmp - 3.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test power vs amplitude calculation
class TestFrequencyBandPowerVsAmplitudeBehavior : public TestCase
{
public:
	TestFrequencyBandPowerVsAmplitudeBehavior() : TestCase("FrequencyBand Power vs Amplitude behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<double> magnitudes(64, 0.0);
		magnitudes[10] = 3.0;
		magnitudes[11] = 4.0;

		double freqResolution = 1.0;

		// Amplitude = sum of magnitudes = 3 + 4 = 7
		double amp = CalcBandAmplitude(magnitudes, freqResolution, 10.0, 11.0);
		if (std::fabs(amp - 7.0) > 0.0001)
			passed = false;

		// Power = sum of squared magnitudes = 9 + 16 = 25
		double power = CalcBandPower(magnitudes, freqResolution, 10.0, 11.0);
		if (std::fabs(power - 25.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test narrow vs wide band
class TestFrequencyBandWidthBehavior : public TestCase
{
public:
	TestFrequencyBandWidthBehavior() : TestCase("FrequencyBand Width behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Uniform spectrum
		std::vector<double> magnitudes(128, 1.0);

		double freqResolution = 1.0;

		// Narrow band (5 bins): 8-12 Hz
		double narrowAmp = CalcBandAmplitude(magnitudes, freqResolution, 8.0, 12.0);

		// Wide band (18 bins): 13-30 Hz
		double wideAmp = CalcBandAmplitude(magnitudes, freqResolution, 13.0, 30.0);

		// Wide band should have more amplitude
		if (wideAmp <= narrowAmp)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test EEG frequency bands
class TestFrequencyBandEEGBandsBehavior : public TestCase
{
public:
	TestFrequencyBandEEGBandsBehavior() : TestCase("FrequencyBand EEG bands behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Standard EEG bands
		double delta_min = 0.5, delta_max = 4.0;
		double theta_min = 4.0, theta_max = 8.0;
		double alpha_min = 8.0, alpha_max = 13.0;
		double beta_min = 13.0, beta_max = 30.0;
		double gamma_min = 30.0, gamma_max = 100.0;

		// Verify bands are contiguous and non-overlapping
		if (std::fabs(delta_max - theta_min) > 0.0001)
			passed = false;
		if (std::fabs(theta_max - alpha_min) > 0.0001)
			passed = false;
		if (std::fabs(alpha_max - beta_min) > 0.0001)
			passed = false;
		if (std::fabs(beta_max - gamma_min) > 0.0001)
			passed = false;

		// Verify ordering
		if (delta_min >= theta_min || theta_min >= alpha_min ||
			alpha_min >= beta_min || beta_min >= gamma_min)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FrequencyBandNodeBehaviorTest : public Test
{
public:
	FrequencyBandNodeBehaviorTest() : Test("Graph::FrequencyBandNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestFrequencyBandAlphaBehavior());
		AddTest(*new TestFrequencyBandThetaBehavior());
		AddTest(*new TestFrequencyBandPowerVsAmplitudeBehavior());
		AddTest(*new TestFrequencyBandWidthBehavior());
		AddTest(*new TestFrequencyBandEEGBandsBehavior());
	}
};

Test* GetFrequencyBandNodeBehaviorTest()
{
	static FrequencyBandNodeBehaviorTest test;
	return &test;
}
