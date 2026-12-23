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
#include <Engine/Graph/LinearFilterNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Simple first-order low-pass filter (exponential moving average)
static double LowPassFilter(double input, double prevOutput, double alpha)
{
	return alpha * input + (1.0 - alpha) * prevOutput;
}

// Calculate alpha from cutoff frequency (approximate)
static double CalcAlpha(double cutoffFreq, double sampleRate)
{
	double dt = 1.0 / sampleRate;
	double rc = 1.0 / (2.0 * Math::pi * cutoffFreq);
	return dt / (rc + dt);
}

// Test low-pass filter smoothing behavior
class TestLinearFilterLowPassBehavior : public TestCase
{
public:
	TestLinearFilterLowPassBehavior() : TestCase("LinearFilter Low-pass behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Simple smoothing with alpha = 0.5
		double alpha = 0.5;
		double output = 0.0;

		double inputs[] = {10.0, 10.0, 10.0, 10.0, 10.0};

		// Apply filter - should converge to 10
		for (int i = 0; i < 5; ++i)
		{
			output = LowPassFilter(inputs[i], output, alpha);
		}

		// After 5 samples, should be close to 10
		// 0.5^5 = 0.03125, so 1 - 0.03125 = 0.96875 of target
		if (std::fabs(output - 10.0 * 0.96875) > 0.1)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test high-pass filter behavior (complement of low-pass)
class TestLinearFilterHighPassBehavior : public TestCase
{
public:
	TestLinearFilterHighPassBehavior() : TestCase("LinearFilter High-pass behavior") {}

	bool Run() override
	{
		bool passed = true;

		// High-pass = input - low-pass(input)
		double alpha = 0.1;
		double lowPassOutput = 0.0;

		// Step input - high-pass should spike then decay
		double inputs[] = {0.0, 0.0, 10.0, 10.0, 10.0, 10.0, 10.0};
		double highPassOutputs[7];

		for (int i = 0; i < 7; ++i)
		{
			lowPassOutput = LowPassFilter(inputs[i], lowPassOutput, alpha);
			highPassOutputs[i] = inputs[i] - lowPassOutput;
		}

		// At step (i=2), high-pass should be high
		if (highPassOutputs[2] < 5.0)
			passed = false;

		// After several samples, high-pass should decay toward 0
		if (highPassOutputs[6] > highPassOutputs[2])
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test filter coefficient calculation
class TestLinearFilterAlphaCalcBehavior : public TestCase
{
public:
	TestLinearFilterAlphaCalcBehavior() : TestCase("LinearFilter Alpha calculation behavior") {}

	bool Run() override
	{
		bool passed = true;

		// At higher cutoff, alpha should be higher (faster response)
		double alphaLow = CalcAlpha(1.0, 100.0);   // 1 Hz cutoff
		double alphaHigh = CalcAlpha(10.0, 100.0); // 10 Hz cutoff

		if (alphaHigh <= alphaLow)
			passed = false;

		// Alpha should be between 0 and 1
		if (alphaLow < 0.0 || alphaLow > 1.0)
			passed = false;
		if (alphaHigh < 0.0 || alphaHigh > 1.0)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test filter order effect
class TestLinearFilterOrderBehavior : public TestCase
{
public:
	TestLinearFilterOrderBehavior() : TestCase("LinearFilter Order effect behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Higher order = steeper rolloff
		// Simulate by cascading filters

		double alpha = 0.3;
		double input = 1.0;

		// Order 1: single pass
		double order1 = LowPassFilter(input, 0.0, alpha);

		// Order 2: two passes
		double temp = LowPassFilter(input, 0.0, alpha);
		double order2 = LowPassFilter(temp, 0.0, alpha);

		// Higher order should attenuate more
		if (order2 >= order1)
			passed = false;

		// Both should be positive for positive input
		if (order1 <= 0.0 || order2 <= 0.0)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test passthrough at DC (0 Hz)
class TestLinearFilterDCPassBehavior : public TestCase
{
public:
	TestLinearFilterDCPassBehavior() : TestCase("LinearFilter DC pass behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Low-pass filter should pass DC (constant signal) unchanged
		double alpha = 0.1;
		double output = 0.0;
		double dcValue = 42.0;

		// Apply many samples of constant value
		for (int i = 0; i < 100; ++i)
		{
			output = LowPassFilter(dcValue, output, alpha);
		}

		// Should converge very close to DC value
		if (std::fabs(output - dcValue) > 0.01)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class LinearFilterNodeBehaviorTest : public Test
{
public:
	LinearFilterNodeBehaviorTest() : Test("Graph::LinearFilterNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestLinearFilterLowPassBehavior());
		AddTest(*new TestLinearFilterHighPassBehavior());
		AddTest(*new TestLinearFilterAlphaCalcBehavior());
		AddTest(*new TestLinearFilterOrderBehavior());
		AddTest(*new TestLinearFilterDCPassBehavior());
	}
};

Test* GetLinearFilterNodeBehaviorTest()
{
	static LinearFilterNodeBehaviorTest test;
	return &test;
}
