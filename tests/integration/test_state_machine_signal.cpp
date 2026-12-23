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
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

/**
 * Integration tests for state machine transitions with signal processing
 * Tests how signal thresholds trigger state transitions
 */

// Simulated signal processor for state transitions
class SignalStateProcessor
{
public:
	enum State { IDLE, LOW, MEDIUM, HIGH, ALERT };

	SignalStateProcessor()
		: mCurrentState(IDLE)
		, mLowThreshold(0.3)
		, mMediumThreshold(0.5)
		, mHighThreshold(0.7)
		, mAlertThreshold(0.9)
		, mHysteresis(0.05)
		, mTransitionCount(0)
	{}

	State ProcessSample(double value)
	{
		State newState = mCurrentState;

		// State transitions based on signal level with hysteresis
		switch (mCurrentState)
		{
		case IDLE:
			if (value >= mLowThreshold)
				newState = LOW;
			break;

		case LOW:
			if (value < mLowThreshold - mHysteresis)
				newState = IDLE;
			else if (value >= mMediumThreshold)
				newState = MEDIUM;
			break;

		case MEDIUM:
			if (value < mLowThreshold)
				newState = LOW;
			else if (value >= mHighThreshold)
				newState = HIGH;
			break;

		case HIGH:
			if (value < mMediumThreshold)
				newState = MEDIUM;
			else if (value >= mAlertThreshold)
				newState = ALERT;
			break;

		case ALERT:
			if (value < mHighThreshold)
				newState = HIGH;
			break;
		}

		if (newState != mCurrentState)
		{
			mTransitionCount++;
			mCurrentState = newState;
		}

		return mCurrentState;
	}

	State GetCurrentState() const { return mCurrentState; }
	int GetTransitionCount() const { return mTransitionCount; }
	void Reset() { mCurrentState = IDLE; mTransitionCount = 0; }

private:
	State mCurrentState;
	double mLowThreshold;
	double mMediumThreshold;
	double mHighThreshold;
	double mAlertThreshold;
	double mHysteresis;
	int mTransitionCount;
};

// Test state transitions with ramp signal
class TestStateMachineRampSignal : public TestCase
{
public:
	TestStateMachineRampSignal() : TestCase("StateMachine Signal Ramp transitions") {}

	bool Run() override
	{
		bool passed = true;

		SignalStateProcessor processor;

		// Ramp signal from 0 to 1
		std::vector<double> rampUp;
		for (int i = 0; i <= 100; ++i)
			rampUp.push_back(i / 100.0);

		// Process ramp up
		for (double val : rampUp)
			processor.ProcessSample(val);

		// Should end in ALERT state
		if (processor.GetCurrentState() != SignalStateProcessor::ALERT)
			passed = false;

		// Should have exactly 4 transitions (IDLE->LOW->MEDIUM->HIGH->ALERT)
		if (processor.GetTransitionCount() != 4)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test state transitions with oscillating signal
class TestStateMachineOscillatingSignal : public TestCase
{
public:
	TestStateMachineOscillatingSignal() : TestCase("StateMachine Signal Oscillating behavior") {}

	bool Run() override
	{
		bool passed = true;

		SignalStateProcessor processor;

		// Generate oscillating signal that crosses thresholds
		std::vector<double> signal;
		for (int i = 0; i < 200; ++i)
		{
			// Oscillate between 0.2 and 0.8
			double t = i / 50.0;
			signal.push_back(0.5 + 0.3 * std::sin(2.0 * Math::pi * t));
		}

		// Process signal
		for (double val : signal)
			processor.ProcessSample(val);

		// Should have multiple transitions due to oscillation
		if (processor.GetTransitionCount() < 4)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test hysteresis prevents rapid oscillation
class TestStateMachineHysteresis : public TestCase
{
public:
	TestStateMachineHysteresis() : TestCase("StateMachine Signal Hysteresis prevention") {}

	bool Run() override
	{
		bool passed = true;

		SignalStateProcessor processor;

		// Signal that hovers around LOW threshold (0.3)
		// Should not cause rapid state changes due to hysteresis
		std::vector<double> signal;
		for (int i = 0; i < 100; ++i)
		{
			// Small oscillation around threshold: 0.28 to 0.32
			signal.push_back(0.30 + 0.02 * std::sin(i * 0.5));
		}

		// First get into LOW state
		processor.ProcessSample(0.35);
		int initialTransitions = processor.GetTransitionCount();

		// Process hovering signal
		for (double val : signal)
			processor.ProcessSample(val);

		// Hysteresis should prevent excessive transitions
		// Only 1 transition to get to LOW, then stable
		if (processor.GetTransitionCount() > initialTransitions + 2)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test signal processing chain with state machine
class TestStateMachineWithFiltering : public TestCase
{
public:
	TestStateMachineWithFiltering() : TestCase("StateMachine Signal With filtering chain") {}

	bool Run() override
	{
		bool passed = true;

		// Generate noisy signal with underlying trend
		std::vector<double> noisySignal;
		for (int i = 0; i < 200; ++i)
		{
			double trend = i / 200.0;  // Linear ramp 0 to 1
			double noise = 0.1 * std::sin(i * 2.0);  // High freq noise
			noisySignal.push_back(trend + noise);
		}

		// Simple low-pass filter
		std::vector<double> filtered(noisySignal.size());
		double alpha = 0.1;
		filtered[0] = noisySignal[0];
		for (size_t i = 1; i < noisySignal.size(); ++i)
		{
			filtered[i] = alpha * noisySignal[i] + (1.0 - alpha) * filtered[i - 1];
		}

		// Process unfiltered signal
		SignalStateProcessor rawProcessor;
		for (double val : noisySignal)
			rawProcessor.ProcessSample(val);
		int rawTransitions = rawProcessor.GetTransitionCount();

		// Process filtered signal
		SignalStateProcessor filteredProcessor;
		for (double val : filtered)
			filteredProcessor.ProcessSample(val);
		int filteredTransitions = filteredProcessor.GetTransitionCount();

		// Filtered signal should have fewer transitions (smoother)
		if (filteredTransitions > rawTransitions)
			passed = false;

		// Both should end in high/alert state
		if (rawProcessor.GetCurrentState() < SignalStateProcessor::HIGH)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test multi-channel state machine synchronization
class TestStateMachineMultiChannel : public TestCase
{
public:
	TestStateMachineMultiChannel() : TestCase("StateMachine Signal Multi-channel sync") {}

	bool Run() override
	{
		bool passed = true;

		// Multiple signal processors (simulating multi-channel EEG)
		SignalStateProcessor ch1, ch2, ch3, ch4;

		// Generate different signals for each channel
		size_t numSamples = 100;
		for (size_t i = 0; i < numSamples; ++i)
		{
			double t = i / 100.0;

			// Channel 1: Slow ramp
			ch1.ProcessSample(t);

			// Channel 2: Fast ramp
			ch2.ProcessSample(t * 2.0 > 1.0 ? 1.0 : t * 2.0);

			// Channel 3: Oscillating
			ch3.ProcessSample(0.5 + 0.4 * std::sin(2.0 * Math::pi * t * 3.0));

			// Channel 4: Step function
			ch4.ProcessSample(t < 0.5 ? 0.2 : 0.8);
		}

		// Verify different channels have different state patterns
		bool channelsDiffer = (ch1.GetTransitionCount() != ch2.GetTransitionCount()) ||
							  (ch2.GetTransitionCount() != ch3.GetTransitionCount()) ||
							  (ch3.GetTransitionCount() != ch4.GetTransitionCount());

		if (!channelsDiffer)
			passed = false;

		// Channel 2 (fast ramp) should reach high state first
		if (ch2.GetCurrentState() < ch1.GetCurrentState())
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StateMachineSignalIntegrationTest : public Test
{
public:
	StateMachineSignalIntegrationTest() : Test("Integration::StateMachine Signal Tests") {}

	void Setup() override
	{
		AddTest(*new TestStateMachineRampSignal());
		AddTest(*new TestStateMachineOscillatingSignal());
		AddTest(*new TestStateMachineHysteresis());
		AddTest(*new TestStateMachineWithFiltering());
		AddTest(*new TestStateMachineMultiChannel());
	}
};

Test* GetStateMachineSignalIntegrationTest()
{
	static StateMachineSignalIntegrationTest test;
	return &test;
}
