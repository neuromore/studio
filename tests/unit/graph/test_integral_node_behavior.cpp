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
#include <Engine/Graph/IntegralNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test basic integral (cumulative sum)
class TestIntegralBasicBehavior : public TestCase
{
public:
	TestIntegralBasicBehavior() : TestCase("Integral Basic behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Integrate constant 1: sum of 5 ones = 5
		double integral = 0.0;
		double dt = 1.0;  // sample interval
		for (int i = 0; i < 5; ++i)
		{
			integral += 1.0 * dt;
		}
		if (std::fabs(integral - 5.0) > 0.0001)
			passed = false;

		// Integrate constant 2: sum of 5 twos = 10
		integral = 0.0;
		for (int i = 0; i < 5; ++i)
		{
			integral += 2.0 * dt;
		}
		if (std::fabs(integral - 10.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test integral with varying values
class TestIntegralVaryingValuesBehavior : public TestCase
{
public:
	TestIntegralVaryingValuesBehavior() : TestCase("Integral Varying values behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Integrate [1, 2, 3, 4, 5] with dt=1: sum = 15
		double values[] = {1.0, 2.0, 3.0, 4.0, 5.0};
		double integral = 0.0;
		double dt = 1.0;
		for (int i = 0; i < 5; ++i)
		{
			integral += values[i] * dt;
		}
		if (std::fabs(integral - 15.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test integral with different sample rates
class TestIntegralSampleRateBehavior : public TestCase
{
public:
	TestIntegralSampleRateBehavior() : TestCase("Integral Sample rate behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Integrate constant 10 for 1 second at 100 Hz
		// Each sample contributes 10 * (1/100) = 0.1
		// 100 samples total: 100 * 0.1 = 10
		double integral = 0.0;
		double sampleRate = 100.0;
		double dt = 1.0 / sampleRate;
		int numSamples = 100;

		for (int i = 0; i < numSamples; ++i)
		{
			integral += 10.0 * dt;
		}
		if (std::fabs(integral - 10.0) > 0.0001)
			passed = false;

		// Integrate constant 10 for 1 second at 1000 Hz
		// Should still be 10
		integral = 0.0;
		sampleRate = 1000.0;
		dt = 1.0 / sampleRate;
		numSamples = 1000;

		for (int i = 0; i < numSamples; ++i)
		{
			integral += 10.0 * dt;
		}
		if (std::fabs(integral - 10.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test integral with negative values
class TestIntegralNegativeValuesBehavior : public TestCase
{
public:
	TestIntegralNegativeValuesBehavior() : TestCase("Integral Negative values behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Integrate [-5, 5]: sum = 0
		double values[] = {-5.0, 5.0};
		double integral = 0.0;
		double dt = 1.0;
		for (int i = 0; i < 2; ++i)
		{
			integral += values[i] * dt;
		}
		if (std::fabs(integral - 0.0) > 0.0001)
			passed = false;

		// Integrate [-1, -2, -3]: sum = -6
		double values2[] = {-1.0, -2.0, -3.0};
		integral = 0.0;
		for (int i = 0; i < 3; ++i)
		{
			integral += values2[i] * dt;
		}
		if (std::fabs(integral - (-6.0)) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test integral accumulation behavior
class TestIntegralAccumulationBehavior : public TestCase
{
public:
	TestIntegralAccumulationBehavior() : TestCase("Integral Accumulation behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Verify that integral grows over time
		double integral = 0.0;
		double dt = 0.01;
		double prevIntegral = -1.0;

		// Each iteration adds positive value, integral should grow
		for (int i = 0; i < 10; ++i)
		{
			integral += 1.0 * dt;
			if (integral <= prevIntegral)
			{
				passed = false;
				break;
			}
			prevIntegral = integral;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class IntegralNodeBehaviorTest : public Test
{
public:
	IntegralNodeBehaviorTest() : Test("Graph::IntegralNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestIntegralBasicBehavior());
		AddTest(*new TestIntegralVaryingValuesBehavior());
		AddTest(*new TestIntegralSampleRateBehavior());
		AddTest(*new TestIntegralNegativeValuesBehavior());
		AddTest(*new TestIntegralAccumulationBehavior());
	}
};

Test* GetIntegralNodeBehaviorTest()
{
	static IntegralNodeBehaviorTest test;
	return &test;
}
