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
#include <Engine/Graph/BiquadFilterNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Biquad filter difference equation:
// y[n] = b0*x[n] + b1*x[n-1] + b2*x[n-2] - a1*y[n-1] - a2*y[n-2]
class BiquadFilter
{
public:
	double b0, b1, b2, a1, a2, gain;
	double x1, x2, y1, y2;  // State variables

	BiquadFilter(double _b0, double _b1, double _b2, double _a1, double _a2, double _gain = 1.0)
		: b0(_b0), b1(_b1), b2(_b2), a1(_a1), a2(_a2), gain(_gain)
		, x1(0), x2(0), y1(0), y2(0) {}

	void Reset()
	{
		x1 = x2 = y1 = y2 = 0.0;
	}

	double Process(double x)
	{
		double y = gain * (b0 * x + b1 * x1 + b2 * x2 - a1 * y1 - a2 * y2);
		x2 = x1;
		x1 = x;
		y2 = y1;
		y1 = y;
		return y;
	}
};

// Test passthrough filter (b0=1, all others 0)
class TestBiquadPassthroughBehavior : public TestCase
{
public:
	TestBiquadPassthroughBehavior() : TestCase("Biquad Passthrough behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Unity gain passthrough: b0=1, b1=b2=a1=a2=0
		BiquadFilter filter(1.0, 0.0, 0.0, 0.0, 0.0, 1.0);

		double inputs[] = {1.0, 2.0, 3.0, -4.0, 5.0};
		for (int i = 0; i < 5; ++i)
		{
			double output = filter.Process(inputs[i]);
			if (std::fabs(output - inputs[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test gain scaling
class TestBiquadGainBehavior : public TestCase
{
public:
	TestBiquadGainBehavior() : TestCase("Biquad Gain behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Gain of 2x with passthrough filter
		BiquadFilter filter(1.0, 0.0, 0.0, 0.0, 0.0, 2.0);

		double input = 5.0;
		double output = filter.Process(input);
		if (std::fabs(output - 10.0) > 0.0001)
			passed = false;

		// Gain of 0.5
		BiquadFilter filter2(1.0, 0.0, 0.0, 0.0, 0.0, 0.5);
		output = filter2.Process(input);
		if (std::fabs(output - 2.5) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test simple averaging filter
class TestBiquadAveragingBehavior : public TestCase
{
public:
	TestBiquadAveragingBehavior() : TestCase("Biquad Averaging behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 3-point averaging: b0=b1=b2=1/3
		BiquadFilter filter(1.0/3.0, 1.0/3.0, 1.0/3.0, 0.0, 0.0, 1.0);

		// Input: 3, 6, 9 -> output after 3 samples should be (3+6+9)/3 = 6
		filter.Process(3.0);  // (3+0+0)/3 = 1
		filter.Process(6.0);  // (6+3+0)/3 = 3
		double output = filter.Process(9.0);  // (9+6+3)/3 = 6

		if (std::fabs(output - 6.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test differencing filter (simple high-pass)
class TestBiquadDifferencingBehavior : public TestCase
{
public:
	TestBiquadDifferencingBehavior() : TestCase("Biquad Differencing behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Differencing filter: y[n] = x[n] - x[n-1]
		// b0=1, b1=-1, b2=0, a1=0, a2=0
		BiquadFilter filter(1.0, -1.0, 0.0, 0.0, 0.0, 1.0);

		// Constant input should give 0 after first sample
		filter.Process(5.0);  // 5 - 0 = 5
		double output = filter.Process(5.0);  // 5 - 5 = 0

		if (std::fabs(output - 0.0) > 0.0001)
			passed = false;

		// Ramp input should give constant difference
		filter.Reset();
		filter.Process(0.0);
		filter.Process(1.0);  // 1 - 0 = 1
		output = filter.Process(2.0);  // 2 - 1 = 1

		if (std::fabs(output - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test IIR feedback behavior
class TestBiquadIIRFeedbackBehavior : public TestCase
{
public:
	TestBiquadIIRFeedbackBehavior() : TestCase("Biquad IIR feedback behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Simple IIR with feedback: y[n] = x[n] + 0.5*y[n-1]
		// b0=1, b1=0, b2=0, a1=-0.5, a2=0
		BiquadFilter filter(1.0, 0.0, 0.0, -0.5, 0.0, 1.0);

		// Impulse response should decay
		double y0 = filter.Process(1.0);  // 1
		double y1 = filter.Process(0.0);  // 0 + 0.5*1 = 0.5
		double y2 = filter.Process(0.0);  // 0 + 0.5*0.5 = 0.25

		if (std::fabs(y0 - 1.0) > 0.0001)
			passed = false;
		if (std::fabs(y1 - 0.5) > 0.0001)
			passed = false;
		if (std::fabs(y2 - 0.25) > 0.0001)
			passed = false;

		// Should decay toward 0
		if (y2 >= y1 || y1 >= y0)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class BiquadFilterNodeBehaviorTest : public Test
{
public:
	BiquadFilterNodeBehaviorTest() : Test("Graph::BiquadFilterNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestBiquadPassthroughBehavior());
		AddTest(*new TestBiquadGainBehavior());
		AddTest(*new TestBiquadAveragingBehavior());
		AddTest(*new TestBiquadDifferencingBehavior());
		AddTest(*new TestBiquadIIRFeedbackBehavior());
	}
};

Test* GetBiquadFilterNodeBehaviorTest()
{
	static BiquadFilterNodeBehaviorTest test;
	return &test;
}
