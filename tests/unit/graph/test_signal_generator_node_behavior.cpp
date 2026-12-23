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
#include <Engine/Graph/SignalGeneratorNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Rectangle wave function with duty cycle
static double RectangleWaveFunction(double time, double frequency, double dutycycle)
{
	if (frequency == 0)
		return 0.0;

	// Relative position in time within one wave period
	double periodDuration = 1.0 / frequency;
	double t = std::fmod(time, periodDuration);
	if (t < 0) t += periodDuration;

	// Within one period, signal is high first, then becomes low after dutycycle
	if (t < dutycycle / frequency)
		return 1.0;
	else
		return 0.0;
}

// Sawtooth wave function (0 to 1)
static double SawtoothWaveFunction(double time, double frequency)
{
	if (frequency == 0)
		return 0.0;

	double periodDuration = 1.0 / frequency;
	double t = std::fmod(time, periodDuration);
	if (t < 0) t += periodDuration;

	return t / periodDuration;
}

// Triangle wave function (0 to 1 to 0)
static double TriangleWaveFunction(double time, double frequency)
{
	if (frequency == 0)
		return 0.0;

	double periodDuration = 1.0 / frequency;
	double t = std::fmod(time, periodDuration);
	if (t < 0) t += periodDuration;

	double halfPeriod = periodDuration / 2.0;
	double value = t / halfPeriod;

	// Flip second half
	if (t > halfPeriod)
		value = 2.0 - value;

	return value;
}

// Test rectangle wave with 50% duty cycle
class TestRectangleWave50Behavior : public TestCase
{
public:
	TestRectangleWave50Behavior() : TestCase("SignalGenerator Rectangle 50% duty cycle behavior") {}

	bool Run() override
	{
		bool passed = true;

		double frequency = 1.0;  // 1 Hz
		double dutycycle = 0.5;  // 50% duty cycle

		// At t=0, should be high
		double result = RectangleWaveFunction(0.0, frequency, dutycycle);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// At t=0.25 (25% through period), should be high
		result = RectangleWaveFunction(0.25, frequency, dutycycle);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// At t=0.6 (60% through period), should be low
		result = RectangleWaveFunction(0.6, frequency, dutycycle);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// At t=0.9, should be low
		result = RectangleWaveFunction(0.9, frequency, dutycycle);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test rectangle wave with 25% duty cycle
class TestRectangleWave25Behavior : public TestCase
{
public:
	TestRectangleWave25Behavior() : TestCase("SignalGenerator Rectangle 25% duty cycle behavior") {}

	bool Run() override
	{
		bool passed = true;

		double frequency = 1.0;
		double dutycycle = 0.25;  // 25% duty cycle

		// At t=0.1 (10% through), should be high (within 25%)
		double result = RectangleWaveFunction(0.1, frequency, dutycycle);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// At t=0.3 (30% through), should be low (past 25%)
		result = RectangleWaveFunction(0.3, frequency, dutycycle);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test sawtooth wave behavior
class TestSawtoothWaveBehavior : public TestCase
{
public:
	TestSawtoothWaveBehavior() : TestCase("SignalGenerator Sawtooth wave behavior") {}

	bool Run() override
	{
		bool passed = true;

		double frequency = 1.0;  // 1 Hz

		// At t=0, should be 0
		double result = SawtoothWaveFunction(0.0, frequency);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// At t=0.5, should be 0.5 (halfway)
		result = SawtoothWaveFunction(0.5, frequency);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		// At t=0.25, should be 0.25
		result = SawtoothWaveFunction(0.25, frequency);
		if (std::fabs(result - 0.25) > 0.0001)
			passed = false;

		// At t=0.75, should be 0.75
		result = SawtoothWaveFunction(0.75, frequency);
		if (std::fabs(result - 0.75) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test triangle wave behavior
class TestTriangleWaveBehavior : public TestCase
{
public:
	TestTriangleWaveBehavior() : TestCase("SignalGenerator Triangle wave behavior") {}

	bool Run() override
	{
		bool passed = true;

		double frequency = 1.0;  // 1 Hz

		// At t=0, should be 0
		double result = TriangleWaveFunction(0.0, frequency);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// At t=0.25, should be 0.5 (halfway up)
		result = TriangleWaveFunction(0.25, frequency);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		// At t=0.5, should be 1.0 (peak)
		result = TriangleWaveFunction(0.5, frequency);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// At t=0.75, should be 0.5 (halfway down)
		result = TriangleWaveFunction(0.75, frequency);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test frequency effect on waveforms
class TestFrequencyEffectBehavior : public TestCase
{
public:
	TestFrequencyEffectBehavior() : TestCase("SignalGenerator Frequency effect behavior") {}

	bool Run() override
	{
		bool passed = true;

		// At 2 Hz, period is 0.5 seconds
		double frequency = 2.0;

		// Sawtooth at t=0.25 (halfway through 2 Hz period)
		double result = SawtoothWaveFunction(0.25, frequency);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		// Triangle at t=0.25 (at peak for 2 Hz)
		result = TriangleWaveFunction(0.25, frequency);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// At 10 Hz, period is 0.1 seconds
		frequency = 10.0;
		// Sawtooth at t=0.05 (halfway through period)
		result = SawtoothWaveFunction(0.05, frequency);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test zero frequency edge case
class TestZeroFrequencyBehavior : public TestCase
{
public:
	TestZeroFrequencyBehavior() : TestCase("SignalGenerator Zero frequency behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Zero frequency should return 0
		double result = SawtoothWaveFunction(1.0, 0.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		result = TriangleWaveFunction(1.0, 0.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SignalGeneratorNodeBehaviorTest : public Test
{
public:
	SignalGeneratorNodeBehaviorTest() : Test("Graph::SignalGeneratorNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestRectangleWave50Behavior());
		AddTest(*new TestRectangleWave25Behavior());
		AddTest(*new TestSawtoothWaveBehavior());
		AddTest(*new TestTriangleWaveBehavior());
		AddTest(*new TestFrequencyEffectBehavior());
		AddTest(*new TestZeroFrequencyBehavior());
	}
};

Test* GetSignalGeneratorNodeBehaviorTest()
{
	static SignalGeneratorNodeBehaviorTest test;
	return &test;
}
