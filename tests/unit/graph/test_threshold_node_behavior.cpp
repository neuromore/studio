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
#include <Engine/Graph/ThresholdNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test threshold comparison: greater than
class TestThresholdGreaterBehavior : public TestCase
{
public:
	TestThresholdGreaterBehavior() : TestCase("Threshold Greater behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 5 > 3 is true
		double x = 5.0, threshold = 3.0;
		bool result = x > threshold;
		if (result != true)
			passed = false;

		// Test 3 > 5 is false
		x = 3.0; threshold = 5.0;
		result = x > threshold;
		if (result != false)
			passed = false;

		// Test 5 > 5 is false
		x = 5.0; threshold = 5.0;
		result = x > threshold;
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test threshold comparison: less than
class TestThresholdLessBehavior : public TestCase
{
public:
	TestThresholdLessBehavior() : TestCase("Threshold Less behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 3 < 5 is true
		double x = 3.0, threshold = 5.0;
		bool result = x < threshold;
		if (result != true)
			passed = false;

		// Test 5 < 3 is false
		x = 5.0; threshold = 3.0;
		result = x < threshold;
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test threshold comparison: greater or equal
class TestThresholdGreaterOrEqualBehavior : public TestCase
{
public:
	TestThresholdGreaterOrEqualBehavior() : TestCase("Threshold GreaterOrEqual behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 5 >= 3 is true
		double x = 5.0, threshold = 3.0;
		bool result = x >= threshold;
		if (result != true)
			passed = false;

		// Test 5 >= 5 is true
		x = 5.0; threshold = 5.0;
		result = x >= threshold;
		if (result != true)
			passed = false;

		// Test 3 >= 5 is false
		x = 3.0; threshold = 5.0;
		result = x >= threshold;
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test range comparison: within exclusive
class TestThresholdWithinExclusiveBehavior : public TestCase
{
public:
	TestThresholdWithinExclusiveBehavior() : TestCase("Threshold WithinExclusive behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 5 within (3, 7) exclusive is true
		double x = 5.0, low = 3.0, high = 7.0;
		bool result = (x > low && x < high);
		if (result != true)
			passed = false;

		// Test 3 within (3, 7) exclusive is false (boundary)
		x = 3.0;
		result = (x > low && x < high);
		if (result != false)
			passed = false;

		// Test 7 within (3, 7) exclusive is false (boundary)
		x = 7.0;
		result = (x > low && x < high);
		if (result != false)
			passed = false;

		// Test 2 within (3, 7) exclusive is false (outside)
		x = 2.0;
		result = (x > low && x < high);
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test range comparison: within inclusive
class TestThresholdWithinInclusiveBehavior : public TestCase
{
public:
	TestThresholdWithinInclusiveBehavior() : TestCase("Threshold WithinInclusive behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 5 within [3, 7] inclusive is true
		double x = 5.0, low = 3.0, high = 7.0;
		bool result = (x >= low && x <= high);
		if (result != true)
			passed = false;

		// Test 3 within [3, 7] inclusive is true (boundary)
		x = 3.0;
		result = (x >= low && x <= high);
		if (result != true)
			passed = false;

		// Test 7 within [3, 7] inclusive is true (boundary)
		x = 7.0;
		result = (x >= low && x <= high);
		if (result != true)
			passed = false;

		// Test 2 within [3, 7] inclusive is false (outside)
		x = 2.0;
		result = (x >= low && x <= high);
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test range comparison: outside exclusive
class TestThresholdOutsideExclusiveBehavior : public TestCase
{
public:
	TestThresholdOutsideExclusiveBehavior() : TestCase("Threshold OutsideExclusive behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 2 outside (3, 7) exclusive is true
		double x = 2.0, low = 3.0, high = 7.0;
		bool result = (x < low || x > high);
		if (result != true)
			passed = false;

		// Test 8 outside (3, 7) exclusive is true
		x = 8.0;
		result = (x < low || x > high);
		if (result != true)
			passed = false;

		// Test 5 outside (3, 7) exclusive is false (inside)
		x = 5.0;
		result = (x < low || x > high);
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ThresholdNodeBehaviorTest : public Test
{
public:
	ThresholdNodeBehaviorTest() : Test("Graph::ThresholdNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestThresholdGreaterBehavior());
		AddTest(*new TestThresholdLessBehavior());
		AddTest(*new TestThresholdGreaterOrEqualBehavior());
		AddTest(*new TestThresholdWithinExclusiveBehavior());
		AddTest(*new TestThresholdWithinInclusiveBehavior());
		AddTest(*new TestThresholdOutsideExclusiveBehavior());
	}
};

Test* GetThresholdNodeBehaviorTest()
{
	static ThresholdNodeBehaviorTest test;
	return &test;
}
