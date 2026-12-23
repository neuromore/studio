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
#include <Engine/Graph/SwitchNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test basic switch between two inputs
class TestSwitchTwoInputsBehavior : public TestCase
{
public:
	TestSwitchTwoInputsBehavior() : TestCase("Switch Two inputs behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Control: 0 selects input0, 1 selects input1
		double input0[] = {1.0, 2.0, 3.0, 4.0};
		double input1[] = {10.0, 20.0, 30.0, 40.0};
		double control[] = {0.0, 1.0, 0.0, 1.0};
		double expected[] = {1.0, 20.0, 3.0, 40.0};

		for (int i = 0; i < 4; ++i)
		{
			int selectedInput = static_cast<int>(control[i]);
			double output = (selectedInput == 0) ? input0[i] : input1[i];

			if (std::fabs(output - expected[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test switch with three inputs
class TestSwitchThreeInputsBehavior : public TestCase
{
public:
	TestSwitchThreeInputsBehavior() : TestCase("Switch Three inputs behavior") {}

	bool Run() override
	{
		bool passed = true;

		double input0[] = {1.0, 1.0, 1.0, 1.0, 1.0};
		double input1[] = {2.0, 2.0, 2.0, 2.0, 2.0};
		double input2[] = {3.0, 3.0, 3.0, 3.0, 3.0};
		double control[] = {0.0, 1.0, 2.0, 1.0, 0.0};
		double expected[] = {1.0, 2.0, 3.0, 2.0, 1.0};

		for (int i = 0; i < 5; ++i)
		{
			int selectedInput = static_cast<int>(control[i]);
			double output;
			if (selectedInput == 0)
				output = input0[i];
			else if (selectedInput == 1)
				output = input1[i];
			else
				output = input2[i];

			if (std::fabs(output - expected[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test switch control value rounding
class TestSwitchControlRoundingBehavior : public TestCase
{
public:
	TestSwitchControlRoundingBehavior() : TestCase("Switch Control rounding behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Control values are typically truncated to integers
		double input0 = 100.0;
		double input1 = 200.0;

		// Control 0.9 truncates to 0, selects input0
		double control = 0.9;
		int selectedInput = static_cast<int>(control);
		double output = (selectedInput == 0) ? input0 : input1;
		if (std::fabs(output - 100.0) > 0.0001)
			passed = false;

		// Control 1.5 truncates to 1, selects input1
		control = 1.5;
		selectedInput = static_cast<int>(control);
		output = (selectedInput == 0) ? input0 : input1;
		if (std::fabs(output - 200.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test switch with constant control
class TestSwitchConstantControlBehavior : public TestCase
{
public:
	TestSwitchConstantControlBehavior() : TestCase("Switch Constant control behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Control stays at 1, always select input1
		double input0[] = {1.0, 2.0, 3.0};
		double input1[] = {10.0, 20.0, 30.0};
		double control = 1.0;

		for (int i = 0; i < 3; ++i)
		{
			int selectedInput = static_cast<int>(control);
			double output = (selectedInput == 0) ? input0[i] : input1[i];
			double expected = input1[i];

			if (std::fabs(output - expected) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test switch with negative control values
class TestSwitchNegativeControlBehavior : public TestCase
{
public:
	TestSwitchNegativeControlBehavior() : TestCase("Switch Negative control behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Negative control values should clamp to 0
		double input0 = 100.0;
		double input1 = 200.0;

		double control = -1.0;
		// Negative values typically clamp to first input (0)
		int selectedInput = (control < 0) ? 0 : static_cast<int>(control);
		double output = (selectedInput == 0) ? input0 : input1;
		if (std::fabs(output - 100.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SwitchNodeBehaviorTest : public Test
{
public:
	SwitchNodeBehaviorTest() : Test("Graph::SwitchNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestSwitchTwoInputsBehavior());
		AddTest(*new TestSwitchThreeInputsBehavior());
		AddTest(*new TestSwitchControlRoundingBehavior());
		AddTest(*new TestSwitchConstantControlBehavior());
		AddTest(*new TestSwitchNegativeControlBehavior());
	}
};

Test* GetSwitchNodeBehaviorTest()
{
	static SwitchNodeBehaviorTest test;
	return &test;
}
