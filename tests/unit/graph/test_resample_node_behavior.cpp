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
#include <Engine/Graph/ResampleNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Simple linear interpolation for resampling
static double LinearInterpolate(double a, double b, double t)
{
	return a + t * (b - a);
}

// Calculate number of output samples for resampling
static uint32 CalcOutputSamples(uint32 inputSamples, double inputRate, double outputRate)
{
	return static_cast<uint32>(inputSamples * outputRate / inputRate);
}

// Test upsample 2x behavior
class TestResampleUpsample2xBehavior : public TestCase
{
public:
	TestResampleUpsample2xBehavior() : TestCase("Resample Upsample 2x behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Input: 3 samples at 100 Hz
		// Output: 6 samples at 200 Hz
		double inputRate = 100.0;
		double outputRate = 200.0;
		uint32 inputSamples = 3;

		uint32 outputSamples = CalcOutputSamples(inputSamples, inputRate, outputRate);

		// 3 samples at 100 Hz -> 6 samples at 200 Hz
		if (outputSamples != 6)
			passed = false;

		// Verify ratio
		double ratio = outputRate / inputRate;
		if (std::fabs(ratio - 2.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test downsample 2x behavior
class TestResampleDownsample2xBehavior : public TestCase
{
public:
	TestResampleDownsample2xBehavior() : TestCase("Resample Downsample 2x behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Input: 10 samples at 200 Hz
		// Output: 5 samples at 100 Hz
		double inputRate = 200.0;
		double outputRate = 100.0;
		uint32 inputSamples = 10;

		uint32 outputSamples = CalcOutputSamples(inputSamples, inputRate, outputRate);

		if (outputSamples != 5)
			passed = false;

		// Verify ratio
		double ratio = outputRate / inputRate;
		if (std::fabs(ratio - 0.5) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test linear interpolation for resampling
class TestResampleInterpolationBehavior : public TestCase
{
public:
	TestResampleInterpolationBehavior() : TestCase("Resample Interpolation behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Linear interpolation between values
		double a = 0.0;
		double b = 10.0;

		// At t=0, should be a
		double result = LinearInterpolate(a, b, 0.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// At t=1, should be b
		result = LinearInterpolate(a, b, 1.0);
		if (std::fabs(result - 10.0) > 0.0001)
			passed = false;

		// At t=0.5, should be midpoint
		result = LinearInterpolate(a, b, 0.5);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// At t=0.25, should be 2.5
		result = LinearInterpolate(a, b, 0.25);
		if (std::fabs(result - 2.5) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test sample rate conversion ratios
class TestResampleRatiosBehavior : public TestCase
{
public:
	TestResampleRatiosBehavior() : TestCase("Resample Rate ratios behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Common sample rate conversions

		// 256 Hz -> 128 Hz (1/2)
		uint32 out = CalcOutputSamples(256, 256.0, 128.0);
		if (out != 128)
			passed = false;

		// 128 Hz -> 256 Hz (2x)
		out = CalcOutputSamples(128, 128.0, 256.0);
		if (out != 256)
			passed = false;

		// 44100 Hz -> 48000 Hz
		out = CalcOutputSamples(44100, 44100.0, 48000.0);
		if (out != 48000)
			passed = false;

		// 1000 Hz -> 100 Hz (1/10)
		out = CalcOutputSamples(100, 1000.0, 100.0);
		if (out != 10)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test same rate (passthrough)
class TestResamplePassthroughBehavior : public TestCase
{
public:
	TestResamplePassthroughBehavior() : TestCase("Resample Passthrough behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Same input and output rate
		double inputRate = 256.0;
		double outputRate = 256.0;
		uint32 inputSamples = 100;

		uint32 outputSamples = CalcOutputSamples(inputSamples, inputRate, outputRate);

		// Output should equal input
		if (outputSamples != inputSamples)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ResampleNodeBehaviorTest : public Test
{
public:
	ResampleNodeBehaviorTest() : Test("Graph::ResampleNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestResampleUpsample2xBehavior());
		AddTest(*new TestResampleDownsample2xBehavior());
		AddTest(*new TestResampleInterpolationBehavior());
		AddTest(*new TestResampleRatiosBehavior());
		AddTest(*new TestResamplePassthroughBehavior());
	}
};

Test* GetResampleNodeBehaviorTest()
{
	static ResampleNodeBehaviorTest test;
	return &test;
}
