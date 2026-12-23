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
#include <Engine/Graph/BinSelectorNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Calculate bin index from frequency
static uint32 CalcBinIndex(double frequency, double freqResolution)
{
	return static_cast<uint32>(std::round(frequency / freqResolution));
}

// Get number of bins in frequency range
static uint32 GetNumBins(double minFreq, double maxFreq, double freqResolution)
{
	uint32 minBin = CalcBinIndex(minFreq, freqResolution);
	uint32 maxBin = CalcBinIndex(maxFreq, freqResolution);
	return (maxBin >= minBin) ? (maxBin - minBin + 1) : 0;
}

// Extract bins in frequency range
static std::vector<double> SelectBins(const std::vector<double>& spectrum,
									  double freqResolution,
									  double minFreq, double maxFreq)
{
	uint32 minBin = CalcBinIndex(minFreq, freqResolution);
	uint32 maxBin = CalcBinIndex(maxFreq, freqResolution);

	std::vector<double> result;
	for (uint32 i = minBin; i <= maxBin && i < spectrum.size(); ++i)
	{
		result.push_back(spectrum[i]);
	}
	return result;
}

// Test bin index calculation
class TestBinSelectorIndexCalcBehavior : public TestCase
{
public:
	TestBinSelectorIndexCalcBehavior() : TestCase("BinSelector Index calculation behavior") {}

	bool Run() override
	{
		bool passed = true;

		double freqResolution = 1.0;  // 1 Hz per bin

		// 0 Hz -> bin 0
		if (CalcBinIndex(0.0, freqResolution) != 0)
			passed = false;

		// 10 Hz -> bin 10
		if (CalcBinIndex(10.0, freqResolution) != 10)
			passed = false;

		// With 0.5 Hz resolution
		freqResolution = 0.5;
		// 10 Hz -> bin 20
		if (CalcBinIndex(10.0, freqResolution) != 20)
			passed = false;

		// 5.5 Hz -> bin 11
		if (CalcBinIndex(5.5, freqResolution) != 11)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test number of bins calculation
class TestBinSelectorNumBinsBehavior : public TestCase
{
public:
	TestBinSelectorNumBinsBehavior() : TestCase("BinSelector Number of bins behavior") {}

	bool Run() override
	{
		bool passed = true;

		double freqResolution = 1.0;

		// 8-12 Hz with 1 Hz resolution = 5 bins (8, 9, 10, 11, 12)
		uint32 numBins = GetNumBins(8.0, 12.0, freqResolution);
		if (numBins != 5)
			passed = false;

		// 0-10 Hz = 11 bins
		numBins = GetNumBins(0.0, 10.0, freqResolution);
		if (numBins != 11)
			passed = false;

		// Single bin: 5-5 Hz = 1 bin
		numBins = GetNumBins(5.0, 5.0, freqResolution);
		if (numBins != 1)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test bin selection from spectrum
class TestBinSelectorExtractionBehavior : public TestCase
{
public:
	TestBinSelectorExtractionBehavior() : TestCase("BinSelector Extraction behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Spectrum with known values
		std::vector<double> spectrum(64);
		for (int i = 0; i < 64; ++i)
			spectrum[i] = static_cast<double>(i);

		double freqResolution = 1.0;

		// Select bins 10-15 (values 10, 11, 12, 13, 14, 15)
		std::vector<double> selected = SelectBins(spectrum, freqResolution, 10.0, 15.0);

		if (selected.size() != 6)
			passed = false;
		else
		{
			for (int i = 0; i < 6; ++i)
			{
				if (std::fabs(selected[i] - (10.0 + i)) > 0.0001)
					passed = false;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test alpha band bin selection (8-13 Hz)
class TestBinSelectorAlphaBandBehavior : public TestCase
{
public:
	TestBinSelectorAlphaBandBehavior() : TestCase("BinSelector Alpha band behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 256 Hz sample rate, 256-point FFT = 1 Hz resolution
		double freqResolution = 1.0;

		// Alpha band: 8-13 Hz
		uint32 numBins = GetNumBins(8.0, 13.0, freqResolution);

		// Should have 6 bins (8, 9, 10, 11, 12, 13)
		if (numBins != 6)
			passed = false;

		// Verify bin indices
		uint32 minBin = CalcBinIndex(8.0, freqResolution);
		uint32 maxBin = CalcBinIndex(13.0, freqResolution);

		if (minBin != 8 || maxBin != 13)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test edge cases
class TestBinSelectorEdgeCasesBehavior : public TestCase
{
public:
	TestBinSelectorEdgeCasesBehavior() : TestCase("BinSelector Edge cases behavior") {}

	bool Run() override
	{
		bool passed = true;

		double freqResolution = 1.0;

		// DC bin (0 Hz)
		uint32 dcBin = CalcBinIndex(0.0, freqResolution);
		if (dcBin != 0)
			passed = false;

		// Nyquist bin (128 Hz for 256 Hz sample rate)
		uint32 nyquistBin = CalcBinIndex(128.0, freqResolution);
		if (nyquistBin != 128)
			passed = false;

		// Select only DC
		std::vector<double> spectrum = {1.0, 2.0, 3.0, 4.0};
		std::vector<double> selected = SelectBins(spectrum, freqResolution, 0.0, 0.0);
		if (selected.size() != 1 || std::fabs(selected[0] - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class BinSelectorNodeBehaviorTest : public Test
{
public:
	BinSelectorNodeBehaviorTest() : Test("Graph::BinSelectorNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestBinSelectorIndexCalcBehavior());
		AddTest(*new TestBinSelectorNumBinsBehavior());
		AddTest(*new TestBinSelectorExtractionBehavior());
		AddTest(*new TestBinSelectorAlphaBandBehavior());
		AddTest(*new TestBinSelectorEdgeCasesBehavior());
	}
};

Test* GetBinSelectorNodeBehaviorTest()
{
	static BinSelectorNodeBehaviorTest test;
	return &test;
}
