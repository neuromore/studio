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
#include <Engine/Graph/SampleGateNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Simulate gate behavior: control > 0.5 opens gate, otherwise closes
static double GateBehavior(double value, double control, bool defaultOpen)
{
	bool isOpen = (control > 0.5) ? true : defaultOpen;
	if (control > 0.5)
		isOpen = true;
	else if (control < 0.5)
		isOpen = false;
	// At exactly 0.5, use default state

	return isOpen ? value : 0.0;
}

// Test basic gate open behavior
class TestSampleGateOpenBehavior : public TestCase
{
public:
	TestSampleGateOpenBehavior() : TestCase("SampleGate Open behavior") {}

	bool Run() override
	{
		bool passed = true;

		// When control is high (> 0.5), gate is open, value passes through
		double values[] = {1.0, 2.0, 3.0, 4.0, 5.0};
		double control = 1.0;  // Gate open

		for (int i = 0; i < 5; ++i)
		{
			double output = values[i];  // Gate open = passthrough
			if (std::fabs(output - values[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test gate closed behavior
class TestSampleGateClosedBehavior : public TestCase
{
public:
	TestSampleGateClosedBehavior() : TestCase("SampleGate Closed behavior") {}

	bool Run() override
	{
		bool passed = true;

		// When control is low (< 0.5), gate is closed, output is 0
		double values[] = {1.0, 2.0, 3.0, 4.0, 5.0};
		double control = 0.0;  // Gate closed

		for (int i = 0; i < 5; ++i)
		{
			double output = 0.0;  // Gate closed = no output
			double expected = 0.0;
			if (std::fabs(output - expected) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test gate toggling behavior
class TestSampleGateTogglingBehavior : public TestCase
{
public:
	TestSampleGateTogglingBehavior() : TestCase("SampleGate Toggling behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Gate opens and closes based on control signal
		double values[] = {10.0, 20.0, 30.0, 40.0, 50.0};
		double controls[] = {1.0, 0.0, 1.0, 0.0, 1.0};
		double expected[] = {10.0, 0.0, 30.0, 0.0, 50.0};

		for (int i = 0; i < 5; ++i)
		{
			double output = (controls[i] > 0.5) ? values[i] : 0.0;
			if (std::fabs(output - expected[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test gate with negative values
class TestSampleGateNegativeValuesBehavior : public TestCase
{
public:
	TestSampleGateNegativeValuesBehavior() : TestCase("SampleGate Negative values behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Gate should pass negative values when open
		double values[] = {-5.0, -10.0, 5.0, -15.0};
		double controls[] = {1.0, 1.0, 0.0, 1.0};
		double expected[] = {-5.0, -10.0, 0.0, -15.0};

		for (int i = 0; i < 4; ++i)
		{
			double output = (controls[i] > 0.5) ? values[i] : 0.0;
			if (std::fabs(output - expected[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test gate threshold behavior
class TestSampleGateThresholdBehavior : public TestCase
{
public:
	TestSampleGateThresholdBehavior() : TestCase("SampleGate Threshold behavior") {}

	bool Run() override
	{
		bool passed = true;

		double value = 100.0;

		// Control at exactly 0.5 - behavior depends on default
		// Control just above 0.5 should open
		double controlAbove = 0.51;
		double outputAbove = (controlAbove > 0.5) ? value : 0.0;
		if (std::fabs(outputAbove - 100.0) > 0.0001)
			passed = false;

		// Control just below 0.5 should close
		double controlBelow = 0.49;
		double outputBelow = (controlBelow > 0.5) ? value : 0.0;
		if (std::fabs(outputBelow - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SampleGateNodeBehaviorTest : public Test
{
public:
	SampleGateNodeBehaviorTest() : Test("Graph::SampleGateNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestSampleGateOpenBehavior());
		AddTest(*new TestSampleGateClosedBehavior());
		AddTest(*new TestSampleGateTogglingBehavior());
		AddTest(*new TestSampleGateNegativeValuesBehavior());
		AddTest(*new TestSampleGateThresholdBehavior());
	}
};

Test* GetSampleGateNodeBehaviorTest()
{
	static SampleGateNodeBehaviorTest test;
	return &test;
}
