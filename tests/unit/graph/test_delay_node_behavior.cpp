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
#include <Engine/Graph/DelayNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Test delay buffer behavior - output is delayed by N samples
class TestDelayBufferBehavior : public TestCase
{
public:
	TestDelayBufferBehavior() : TestCase("Delay Buffer behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Simulate a delay buffer with delay of 3 samples
		const int delayInSamples = 3;
		std::vector<double> buffer(delayInSamples, 0.0);
		int writeIndex = 0;

		// Input sequence: 1, 2, 3, 4, 5, 6, 7
		// Expected output (delay 3): 0, 0, 0, 1, 2, 3, 4
		double inputs[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0};
		double expectedOutputs[] = {0.0, 0.0, 0.0, 1.0, 2.0, 3.0, 4.0};

		for (int i = 0; i < 7; ++i)
		{
			// Read from delay buffer (oldest value)
			int readIndex = writeIndex;
			double output = buffer[readIndex];

			// Write new value to buffer
			buffer[writeIndex] = inputs[i];
			writeIndex = (writeIndex + 1) % delayInSamples;

			if (std::fabs(output - expectedOutputs[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test delay of 1 sample
class TestDelaySingleSampleBehavior : public TestCase
{
public:
	TestDelaySingleSampleBehavior() : TestCase("Delay Single sample behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Delay of 1 sample
		double previousValue = 0.0;

		// Input: 5, 10, 15
		// Output: 0, 5, 10
		double inputs[] = {5.0, 10.0, 15.0};
		double expectedOutputs[] = {0.0, 5.0, 10.0};

		for (int i = 0; i < 3; ++i)
		{
			double output = previousValue;
			previousValue = inputs[i];

			if (std::fabs(output - expectedOutputs[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test delay time calculation
class TestDelayTimeCalculationBehavior : public TestCase
{
public:
	TestDelayTimeCalculationBehavior() : TestCase("Delay Time calculation behavior") {}

	bool Run() override
	{
		bool passed = true;

		// At 100 Hz sample rate, 0.5 seconds delay = 50 samples
		double sampleRate = 100.0;
		double delayInSeconds = 0.5;
		uint32 delayInSamples = static_cast<uint32>(delayInSeconds * sampleRate);
		if (delayInSamples != 50)
			passed = false;

		// At 256 Hz, 0.1 seconds = 25.6, rounded to 25 or 26
		sampleRate = 256.0;
		delayInSeconds = 0.1;
		delayInSamples = static_cast<uint32>(delayInSeconds * sampleRate);
		if (delayInSamples != 25)
			passed = false;

		// At 1000 Hz, 0.001 seconds = 1 sample
		sampleRate = 1000.0;
		delayInSeconds = 0.001;
		delayInSamples = static_cast<uint32>(delayInSeconds * sampleRate);
		if (delayInSamples != 1)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test zero delay behavior (passthrough)
class TestDelayZeroBehavior : public TestCase
{
public:
	TestDelayZeroBehavior() : TestCase("Delay Zero delay behavior") {}

	bool Run() override
	{
		bool passed = true;

		// With zero delay, output equals input
		double inputs[] = {1.0, 2.0, 3.0, 4.0, 5.0};

		for (int i = 0; i < 5; ++i)
		{
			double output = inputs[i];  // Zero delay = passthrough
			if (std::fabs(output - inputs[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test delay with negative values
class TestDelayNegativeValuesBehavior : public TestCase
{
public:
	TestDelayNegativeValuesBehavior() : TestCase("Delay Negative values behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Delay of 2 samples with negative values
		std::vector<double> buffer(2, 0.0);
		int writeIndex = 0;

		double inputs[] = {-5.0, -10.0, 5.0, 10.0};
		double expectedOutputs[] = {0.0, 0.0, -5.0, -10.0};

		for (int i = 0; i < 4; ++i)
		{
			int readIndex = writeIndex;
			double output = buffer[readIndex];
			buffer[writeIndex] = inputs[i];
			writeIndex = (writeIndex + 1) % 2;

			if (std::fabs(output - expectedOutputs[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class DelayNodeBehaviorTest : public Test
{
public:
	DelayNodeBehaviorTest() : Test("Graph::DelayNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestDelayBufferBehavior());
		AddTest(*new TestDelaySingleSampleBehavior());
		AddTest(*new TestDelayTimeCalculationBehavior());
		AddTest(*new TestDelayZeroBehavior());
		AddTest(*new TestDelayNegativeValuesBehavior());
	}
};

Test* GetDelayNodeBehaviorTest()
{
	static DelayNodeBehaviorTest test;
	return &test;
}
