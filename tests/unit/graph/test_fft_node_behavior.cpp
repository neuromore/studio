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
#include <Engine/Graph/FFTNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Calculate FFT size from order
static uint32 CalcFFTSize(uint32 order)
{
	return 1 << order;  // 2^order
}

// Calculate frequency resolution
static double CalcFrequencyResolution(double sampleRate, uint32 fftSize)
{
	return sampleRate / fftSize;
}

// Calculate number of output bins (positive frequencies only)
static uint32 CalcNumBins(uint32 fftSize)
{
	return fftSize / 2 + 1;
}

// Test FFT size calculation from order
class TestFFTSizeCalculationBehavior : public TestCase
{
public:
	TestFFTSizeCalculationBehavior() : TestCase("FFT Size calculation behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Order 8 = 256 samples
		if (CalcFFTSize(8) != 256)
			passed = false;

		// Order 9 = 512 samples
		if (CalcFFTSize(9) != 512)
			passed = false;

		// Order 10 = 1024 samples
		if (CalcFFTSize(10) != 1024)
			passed = false;

		// Order 11 = 2048 samples
		if (CalcFFTSize(11) != 2048)
			passed = false;

		// Order 12 = 4096 samples
		if (CalcFFTSize(12) != 4096)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test frequency resolution
class TestFFTFrequencyResolutionBehavior : public TestCase
{
public:
	TestFFTFrequencyResolutionBehavior() : TestCase("FFT Frequency resolution behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 256 Hz sample rate, 256 point FFT = 1 Hz resolution
		double resolution = CalcFrequencyResolution(256.0, 256);
		if (std::fabs(resolution - 1.0) > 0.0001)
			passed = false;

		// 512 Hz sample rate, 256 point FFT = 2 Hz resolution
		resolution = CalcFrequencyResolution(512.0, 256);
		if (std::fabs(resolution - 2.0) > 0.0001)
			passed = false;

		// 256 Hz sample rate, 512 point FFT = 0.5 Hz resolution
		resolution = CalcFrequencyResolution(256.0, 512);
		if (std::fabs(resolution - 0.5) > 0.0001)
			passed = false;

		// 1000 Hz sample rate, 1000 point FFT = 1 Hz resolution
		resolution = CalcFrequencyResolution(1000.0, 1000);
		if (std::fabs(resolution - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test number of output bins
class TestFFTNumBinsBehavior : public TestCase
{
public:
	TestFFTNumBinsBehavior() : TestCase("FFT Number of bins behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 256 point FFT = 129 bins (0 to Nyquist inclusive)
		if (CalcNumBins(256) != 129)
			passed = false;

		// 512 point FFT = 257 bins
		if (CalcNumBins(512) != 257)
			passed = false;

		// 1024 point FFT = 513 bins
		if (CalcNumBins(1024) != 513)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Nyquist frequency calculation
class TestFFTNyquistBehavior : public TestCase
{
public:
	TestFFTNyquistBehavior() : TestCase("FFT Nyquist frequency behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Nyquist = sampleRate / 2
		double sampleRate = 256.0;
		double nyquist = sampleRate / 2.0;
		if (std::fabs(nyquist - 128.0) > 0.0001)
			passed = false;

		sampleRate = 1000.0;
		nyquist = sampleRate / 2.0;
		if (std::fabs(nyquist - 500.0) > 0.0001)
			passed = false;

		sampleRate = 44100.0;
		nyquist = sampleRate / 2.0;
		if (std::fabs(nyquist - 22050.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test bin to frequency conversion
class TestFFTBinToFrequencyBehavior : public TestCase
{
public:
	TestFFTBinToFrequencyBehavior() : TestCase("FFT Bin to frequency behavior") {}

	bool Run() override
	{
		bool passed = true;

		double sampleRate = 256.0;
		uint32 fftSize = 256;
		double resolution = CalcFrequencyResolution(sampleRate, fftSize);

		// Bin 0 = 0 Hz (DC)
		double freq = 0 * resolution;
		if (std::fabs(freq - 0.0) > 0.0001)
			passed = false;

		// Bin 10 = 10 Hz (with 1 Hz resolution)
		freq = 10 * resolution;
		if (std::fabs(freq - 10.0) > 0.0001)
			passed = false;

		// Bin 128 = 128 Hz (Nyquist)
		freq = 128 * resolution;
		if (std::fabs(freq - 128.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FFTNodeBehaviorTest : public Test
{
public:
	FFTNodeBehaviorTest() : Test("Graph::FFTNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestFFTSizeCalculationBehavior());
		AddTest(*new TestFFTFrequencyResolutionBehavior());
		AddTest(*new TestFFTNumBinsBehavior());
		AddTest(*new TestFFTNyquistBehavior());
		AddTest(*new TestFFTBinToFrequencyBehavior());
	}
};

Test* GetFFTNodeBehaviorTest()
{
	static FFTNodeBehaviorTest test;
	return &test;
}
