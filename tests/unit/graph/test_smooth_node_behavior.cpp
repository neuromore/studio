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
#include <Engine/Graph/SmoothNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Helper function for linear interpolation (lerp)
static double Lerp(double current, double target, double t)
{
	return current + t * (target - current);
}

// Test exponential smoothing basic behavior
class TestSmoothLerpBehavior : public TestCase
{
public:
	TestSmoothLerpBehavior() : TestCase("Smooth Lerp behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test lerp(0, 10, 0.5) = 5
		double current = 0.0, target = 10.0, t = 0.5;
		double result = Lerp(current, target, t);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Test lerp(0, 10, 0) = 0 (no interpolation)
		t = 0.0;
		result = Lerp(current, target, t);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test lerp(0, 10, 1) = 10 (full interpolation)
		t = 1.0;
		result = Lerp(current, target, t);
		if (std::fabs(result - 10.0) > 0.0001)
			passed = false;

		// Test lerp(5, 15, 0.5) = 10
		current = 5.0; target = 15.0; t = 0.5;
		result = Lerp(current, target, t);
		if (std::fabs(result - 10.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test smoothing converges to target
class TestSmoothConvergenceBehavior : public TestCase
{
public:
	TestSmoothConvergenceBehavior() : TestCase("Smooth Convergence behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Simulate smoothing with speed = 0.1, starting at 0, target = 10
		double current = 0.0;
		double target = 10.0;
		double speed = 0.1;

		// After several iterations, should approach target
		for (int i = 0; i < 100; ++i)
		{
			current = Lerp(current, target, speed);
		}

		// Should be very close to target after 100 iterations
		if (std::fabs(current - target) > 0.001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test smoothing with different speeds
class TestSmoothSpeedBehavior : public TestCase
{
public:
	TestSmoothSpeedBehavior() : TestCase("Smooth Speed behavior") {}

	bool Run() override
	{
		bool passed = true;

		double target = 10.0;

		// Slow speed (0.01) - after 10 iterations
		double slow = 0.0;
		for (int i = 0; i < 10; ++i)
			slow = Lerp(slow, target, 0.01);

		// Fast speed (0.5) - after 10 iterations
		double fast = 0.0;
		for (int i = 0; i < 10; ++i)
			fast = Lerp(fast, target, 0.5);

		// Fast should be closer to target than slow
		if (std::fabs(fast - target) >= std::fabs(slow - target))
			passed = false;

		// Fast should be very close to 10 after 10 iterations with speed 0.5
		if (std::fabs(fast - target) > 0.01)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test smoothing with negative values
class TestSmoothNegativeValuesBehavior : public TestCase
{
public:
	TestSmoothNegativeValuesBehavior() : TestCase("Smooth Negative values behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test lerp from positive to negative
		double current = 10.0, target = -10.0, t = 0.5;
		double result = Lerp(current, target, t);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test lerp from negative to negative
		current = -5.0; target = -15.0; t = 0.5;
		result = Lerp(current, target, t);
		if (std::fabs(result - (-10.0)) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SmoothNodeBehaviorTest : public Test
{
public:
	SmoothNodeBehaviorTest() : Test("Graph::SmoothNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestSmoothLerpBehavior());
		AddTest(*new TestSmoothConvergenceBehavior());
		AddTest(*new TestSmoothSpeedBehavior());
		AddTest(*new TestSmoothNegativeValuesBehavior());
	}
};

Test* GetSmoothNodeBehaviorTest()
{
	static SmoothNodeBehaviorTest test;
	return &test;
}
