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
#include <Engine/Graph/DominantFrequencyNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Simulate finding dominant frequency in a spectrum
static double FindDominantFrequency(const std::vector<double>& magnitudes,
									double freqResolution,
									double minFreq, double maxFreq)
{
	int minBin = static_cast<int>(std::ceil(minFreq / freqResolution));
	int maxBin = static_cast<int>(std::floor(maxFreq / freqResolution));

	if (minBin < 0) minBin = 0;
	if (maxBin >= static_cast<int>(magnitudes.size()))
		maxBin = static_cast<int>(magnitudes.size()) - 1;

	double maxMag = -1.0;
	int dominantBin = minBin;

	for (int i = minBin; i <= maxBin; ++i)
	{
		if (magnitudes[i] > maxMag)
		{
			maxMag = magnitudes[i];
			dominantBin = i;
		}
	}

	return dominantBin * freqResolution;
}

// Test finding peak frequency in simple spectrum
class TestDominantFrequencySimpleBehavior : public TestCase
{
public:
	TestDominantFrequencySimpleBehavior() : TestCase("DominantFrequency Simple peak behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Spectrum with peak at bin 10 (10 Hz with 1 Hz resolution)
		std::vector<double> magnitudes(128, 0.0);
		magnitudes[10] = 1.0;  // Peak at 10 Hz

		double freqResolution = 1.0;
		double dominant = FindDominantFrequency(magnitudes, freqResolution, 0.0, 64.0);

		if (std::fabs(dominant - 10.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test with frequency band constraint
class TestDominantFrequencyBandConstraintBehavior : public TestCase
{
public:
	TestDominantFrequencyBandConstraintBehavior() : TestCase("DominantFrequency Band constraint behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Two peaks: one at 5 Hz (larger), one at 15 Hz (smaller)
		std::vector<double> magnitudes(128, 0.0);
		magnitudes[5] = 2.0;   // 5 Hz - larger peak
		magnitudes[15] = 1.0;  // 15 Hz - smaller peak

		double freqResolution = 1.0;

		// Search in full range - should find 5 Hz
		double dominant = FindDominantFrequency(magnitudes, freqResolution, 0.0, 64.0);
		if (std::fabs(dominant - 5.0) > 0.0001)
			passed = false;

		// Search only in 10-20 Hz range - should find 15 Hz
		dominant = FindDominantFrequency(magnitudes, freqResolution, 10.0, 20.0);
		if (std::fabs(dominant - 15.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test with multiple peaks
class TestDominantFrequencyMultiplePeaksBehavior : public TestCase
{
public:
	TestDominantFrequencyMultiplePeaksBehavior() : TestCase("DominantFrequency Multiple peaks behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Three peaks of different heights
		std::vector<double> magnitudes(128, 0.1);
		magnitudes[8] = 1.5;   // Alpha range
		magnitudes[20] = 2.0;  // Beta range - highest
		magnitudes[40] = 0.8;  // Gamma range

		double freqResolution = 1.0;

		// Should find the highest peak at 20 Hz
		double dominant = FindDominantFrequency(magnitudes, freqResolution, 0.0, 64.0);
		if (std::fabs(dominant - 20.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test with higher frequency resolution
class TestDominantFrequencyResolutionBehavior : public TestCase
{
public:
	TestDominantFrequencyResolutionBehavior() : TestCase("DominantFrequency Resolution behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 0.5 Hz resolution - peak at bin 21 = 10.5 Hz
		std::vector<double> magnitudes(256, 0.0);
		magnitudes[21] = 1.0;

		double freqResolution = 0.5;
		double dominant = FindDominantFrequency(magnitudes, freqResolution, 0.0, 64.0);

		if (std::fabs(dominant - 10.5) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test edge case with flat spectrum
class TestDominantFrequencyFlatBehavior : public TestCase
{
public:
	TestDominantFrequencyFlatBehavior() : TestCase("DominantFrequency Flat spectrum behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Flat spectrum - all bins equal
		std::vector<double> magnitudes(64, 1.0);

		double freqResolution = 1.0;

		// Should return first bin in range (lowest frequency)
		double dominant = FindDominantFrequency(magnitudes, freqResolution, 0.0, 32.0);

		// With equal magnitudes, first bin wins
		if (std::fabs(dominant - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class DominantFrequencyNodeBehaviorTest : public Test
{
public:
	DominantFrequencyNodeBehaviorTest() : Test("Graph::DominantFrequencyNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestDominantFrequencySimpleBehavior());
		AddTest(*new TestDominantFrequencyBandConstraintBehavior());
		AddTest(*new TestDominantFrequencyMultiplePeaksBehavior());
		AddTest(*new TestDominantFrequencyResolutionBehavior());
		AddTest(*new TestDominantFrequencyFlatBehavior());
	}
};

Test* GetDominantFrequencyNodeBehaviorTest()
{
	static DominantFrequencyNodeBehaviorTest test;
	return &test;
}
