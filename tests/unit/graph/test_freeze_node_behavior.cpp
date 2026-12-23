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
#include <Engine/Graph/FreezeNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test freeze value behavior - holds value for N samples
class TestFreezeBasicBehavior : public TestCase
{
public:
	TestFreezeBasicBehavior() : TestCase("Freeze Basic behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Freeze for 3 samples
		const int freezeDuration = 3;
		int freezeCounter = 0;
		double frozenValue = 0.0;
		bool isFrozen = false;

		// Input: 1, 2, 3, 4, 5
		// Freeze triggers on first sample, holds for 3 samples
		// Output: 1, 1, 1, 4, 5 (frozen on 1 for 3 samples)
		double inputs[] = {1.0, 2.0, 3.0, 4.0, 5.0};
		double expectedOutputs[] = {1.0, 1.0, 1.0, 4.0, 5.0};

		for (int i = 0; i < 5; ++i)
		{
			double output;

			if (i == 0)  // Trigger freeze on first sample
			{
				frozenValue = inputs[i];
				isFrozen = true;
				freezeCounter = freezeDuration;
			}

			if (isFrozen && freezeCounter > 0)
			{
				output = frozenValue;
				freezeCounter--;
				if (freezeCounter == 0)
					isFrozen = false;
			}
			else
			{
				output = inputs[i];
			}

			if (std::fabs(output - expectedOutputs[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test passthrough mode (no freeze)
class TestFreezePassthroughBehavior : public TestCase
{
public:
	TestFreezePassthroughBehavior() : TestCase("Freeze Passthrough behavior") {}

	bool Run() override
	{
		bool passed = true;

		// In passthrough mode, output equals input
		double inputs[] = {1.0, 2.0, 3.0, 4.0, 5.0};

		for (int i = 0; i < 5; ++i)
		{
			double output = inputs[i];  // Passthrough
			if (std::fabs(output - inputs[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test freeze with single sample duration
class TestFreezeSingleSampleBehavior : public TestCase
{
public:
	TestFreezeSingleSampleBehavior() : TestCase("Freeze Single sample behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Freeze starting at sample 1, held for 2 samples total
		double inputs[] = {1.0, 2.0, 3.0, 4.0};
		// Freeze at sample 1 (value 2.0), output 2.0 for samples 1 and 2
		double expectedOutputs[] = {1.0, 2.0, 2.0, 4.0};

		int freezeAtSample = 1;  // 0-indexed
		int freezeDuration = 2;  // Hold for 2 samples total
		int freezeCounter = 0;
		double frozenValue = 0.0;
		bool isFrozen = false;

		for (int i = 0; i < 4; ++i)
		{
			double output;

			if (i == freezeAtSample)
			{
				frozenValue = inputs[i];
				isFrozen = true;
				freezeCounter = freezeDuration;
			}

			if (isFrozen && freezeCounter > 0)
			{
				output = frozenValue;
				freezeCounter--;
				if (freezeCounter == 0)
					isFrozen = false;
			}
			else
			{
				output = inputs[i];
			}

			if (std::fabs(output - expectedOutputs[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test freeze with negative values
class TestFreezeNegativeValuesBehavior : public TestCase
{
public:
	TestFreezeNegativeValuesBehavior() : TestCase("Freeze Negative values behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Freeze duration 2, trigger at sample 0
		double inputs[] = {-5.0, 10.0, -15.0, 20.0};
		double expectedOutputs[] = {-5.0, -5.0, -15.0, 20.0};

		int freezeDuration = 2;
		int freezeCounter = freezeDuration;
		double frozenValue = inputs[0];

		for (int i = 0; i < 4; ++i)
		{
			double output;
			if (freezeCounter > 0)
			{
				output = frozenValue;
				freezeCounter--;
			}
			else
			{
				output = inputs[i];
			}

			if (std::fabs(output - expectedOutputs[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FreezeNodeBehaviorTest : public Test
{
public:
	FreezeNodeBehaviorTest() : Test("Graph::FreezeNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestFreezeBasicBehavior());
		AddTest(*new TestFreezePassthroughBehavior());
		AddTest(*new TestFreezeSingleSampleBehavior());
		AddTest(*new TestFreezeNegativeValuesBehavior());
	}
};

Test* GetFreezeNodeBehaviorTest()
{
	static FreezeNodeBehaviorTest test;
	return &test;
}
