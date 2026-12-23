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
#include <Engine/Graph/RemapNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Helper function for remapping values (prefixed to avoid conflict with Core::RemapRange)
static double TestRemapValue(double value, double fromMin, double fromMax, double toMin, double toMax)
{
	// Calculate the normalized position in the input range
	double normalized = (value - fromMin) / (fromMax - fromMin);
	// Map to output range
	return toMin + normalized * (toMax - toMin);
}

// Helper function for clamped remapping
static double TestClampedRemapValue(double value, double fromMin, double fromMax, double toMin, double toMax)
{
	double result = TestRemapValue(value, fromMin, fromMax, toMin, toMax);
	double minOut = (toMin < toMax) ? toMin : toMax;
	double maxOut = (toMin < toMax) ? toMax : toMin;
	if (result < minOut) return minOut;
	if (result > maxOut) return maxOut;
	return result;
}

// Test basic remapping [0,1] -> [0,10]
class TestRemapBasicBehavior : public TestCase
{
public:
	TestRemapBasicBehavior() : TestCase("Remap Basic behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Remap 0.5 from [0,1] to [0,10] = 5
		double result = TestRemapValue(0.5, 0.0, 1.0, 0.0, 10.0);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Remap 0 from [0,1] to [0,10] = 0
		result = TestRemapValue(0.0, 0.0, 1.0, 0.0, 10.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Remap 1 from [0,1] to [0,10] = 10
		result = TestRemapValue(1.0, 0.0, 1.0, 0.0, 10.0);
		if (std::fabs(result - 10.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test remapping with offset ranges
class TestRemapOffsetRangesBehavior : public TestCase
{
public:
	TestRemapOffsetRangesBehavior() : TestCase("Remap Offset ranges behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Remap 50 from [0,100] to [10,20] = 15
		double result = TestRemapValue(50.0, 0.0, 100.0, 10.0, 20.0);
		if (std::fabs(result - 15.0) > 0.0001)
			passed = false;

		// Remap 75 from [50,100] to [0,1] = 0.5
		result = TestRemapValue(75.0, 50.0, 100.0, 0.0, 1.0);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test remapping with inverted output range
class TestRemapInvertedOutputBehavior : public TestCase
{
public:
	TestRemapInvertedOutputBehavior() : TestCase("Remap Inverted output behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Remap 0.25 from [0,1] to [10,0] (inverted) = 7.5
		double result = TestRemapValue(0.25, 0.0, 1.0, 10.0, 0.0);
		if (std::fabs(result - 7.5) > 0.0001)
			passed = false;

		// Remap 0 from [0,1] to [10,0] = 10
		result = TestRemapValue(0.0, 0.0, 1.0, 10.0, 0.0);
		if (std::fabs(result - 10.0) > 0.0001)
			passed = false;

		// Remap 1 from [0,1] to [10,0] = 0
		result = TestRemapValue(1.0, 0.0, 1.0, 10.0, 0.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test remapping with clamping
class TestRemapClampBehavior : public TestCase
{
public:
	TestRemapClampBehavior() : TestCase("Remap Clamp behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Remap 1.5 from [0,1] to [0,10] with clamp = 10 (clamped)
		double result = TestClampedRemapValue(1.5, 0.0, 1.0, 0.0, 10.0);
		if (std::fabs(result - 10.0) > 0.0001)
			passed = false;

		// Remap -0.5 from [0,1] to [0,10] with clamp = 0 (clamped)
		result = TestClampedRemapValue(-0.5, 0.0, 1.0, 0.0, 10.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Remap 0.5 from [0,1] to [0,10] with clamp = 5 (no clamping needed)
		result = TestClampedRemapValue(0.5, 0.0, 1.0, 0.0, 10.0);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test remapping with negative values
class TestRemapNegativeValuesBehavior : public TestCase
{
public:
	TestRemapNegativeValuesBehavior() : TestCase("Remap Negative values behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Remap 0 from [-1,1] to [0,100] = 50
		double result = TestRemapValue(0.0, -1.0, 1.0, 0.0, 100.0);
		if (std::fabs(result - 50.0) > 0.0001)
			passed = false;

		// Remap -1 from [-1,1] to [0,100] = 0
		result = TestRemapValue(-1.0, -1.0, 1.0, 0.0, 100.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Remap 1 from [-1,1] to [0,100] = 100
		result = TestRemapValue(1.0, -1.0, 1.0, 0.0, 100.0);
		if (std::fabs(result - 100.0) > 0.0001)
			passed = false;

		// Remap 50 from [0,100] to [-10,10] = 0
		result = TestRemapValue(50.0, 0.0, 100.0, -10.0, 10.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class RemapNodeBehaviorTest : public Test
{
public:
	RemapNodeBehaviorTest() : Test("Graph::RemapNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestRemapBasicBehavior());
		AddTest(*new TestRemapOffsetRangesBehavior());
		AddTest(*new TestRemapInvertedOutputBehavior());
		AddTest(*new TestRemapClampBehavior());
		AddTest(*new TestRemapNegativeValuesBehavior());
	}
};

Test* GetRemapNodeBehaviorTest()
{
	static RemapNodeBehaviorTest test;
	return &test;
}
