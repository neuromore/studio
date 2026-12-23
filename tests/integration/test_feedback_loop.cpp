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
#include <algorithm>

using namespace Core;

/**
 * Integration tests for feedback loop pipelines
 * Tests closed-loop signal processing with feedback mechanisms
 */

// Simple feedback controller (PID-like)
class FeedbackController
{
public:
	FeedbackController(double kp = 1.0, double ki = 0.1, double kd = 0.05)
		: mKp(kp), mKi(ki), mKd(kd)
		, mSetpoint(0.0)
		, mIntegral(0.0)
		, mLastError(0.0)
		, mOutput(0.0)
	{}

	void SetSetpoint(double setpoint) { mSetpoint = setpoint; }

	double Process(double measurement)
	{
		double error = mSetpoint - measurement;

		// Proportional
		double p = mKp * error;

		// Integral (with anti-windup)
		mIntegral += error;
		mIntegral = std::max(-10.0, std::min(10.0, mIntegral));
		double i = mKi * mIntegral;

		// Derivative
		double d = mKd * (error - mLastError);
		mLastError = error;

		mOutput = p + i + d;
		return mOutput;
	}

	void Reset()
	{
		mIntegral = 0.0;
		mLastError = 0.0;
		mOutput = 0.0;
	}

	double GetOutput() const { return mOutput; }

private:
	double mKp, mKi, mKd;
	double mSetpoint;
	double mIntegral;
	double mLastError;
	double mOutput;
};

// Neurofeedback session simulator
class NeurofeedbackSession
{
public:
	NeurofeedbackSession()
		: mTargetBandPower(0.5)
		, mCurrentPower(0.2)
		, mLearningRate(0.02)
		, mSessionTime(0.0)
	{}

	void SetTarget(double target) { mTargetBandPower = target; }

	// Simulate user response to feedback
	double Update(double feedbackSignal, double deltaTime)
	{
		mSessionTime += deltaTime;

		// User adjusts brain activity based on feedback
		// Positive feedback encourages more of the behavior
		double adjustment = mLearningRate * feedbackSignal;

		// Add some noise (brain variability)
		double noise = 0.02 * std::sin(mSessionTime * 10.0);

		// Fatigue factor (performance decreases over time)
		double fatigue = 1.0 - 0.1 * std::min(1.0, mSessionTime / 60.0);

		mCurrentPower += adjustment * fatigue + noise;

		// Clamp to valid range
		mCurrentPower = std::max(0.0, std::min(1.0, mCurrentPower));

		return mCurrentPower;
	}

	double GetCurrentPower() const { return mCurrentPower; }
	double GetTarget() const { return mTargetBandPower; }
	double GetError() const { return mTargetBandPower - mCurrentPower; }

private:
	double mTargetBandPower;
	double mCurrentPower;
	double mLearningRate;
	double mSessionTime;
};

// Test basic feedback loop convergence
class TestFeedbackLoopConvergence : public TestCase
{
public:
	TestFeedbackLoopConvergence() : TestCase("Feedback Loop Convergence to setpoint") {}

	bool Run() override
	{
		bool passed = true;

		FeedbackController controller(0.5, 0.1, 0.05);
		controller.SetSetpoint(1.0);

		double value = 0.0;
		std::vector<double> history;

		// Simulate feedback loop
		for (int i = 0; i < 100; ++i)
		{
			double control = controller.Process(value);
			// Simple plant: value moves toward control signal
			value += 0.1 * (control - value);
			history.push_back(value);
		}

		// Should converge close to setpoint
		double finalError = std::fabs(value - 1.0);
		if (finalError > 0.1)
			passed = false;

		// Value should be increasing (converging from below)
		if (history.back() < history[0])
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test feedback loop stability
class TestFeedbackLoopStability : public TestCase
{
public:
	TestFeedbackLoopStability() : TestCase("Feedback Loop Stability check") {}

	bool Run() override
	{
		bool passed = true;

		// High gains could cause instability
		FeedbackController controller(0.3, 0.05, 0.02);
		controller.SetSetpoint(0.5);

		double value = 0.0;
		double maxValue = 0.0;

		// Run for extended time
		for (int i = 0; i < 500; ++i)
		{
			double control = controller.Process(value);
			value += 0.1 * (control - value);

			if (std::fabs(value) > maxValue)
				maxValue = std::fabs(value);

			// Check for instability (value exploding)
			if (std::fabs(value) > 10.0)
			{
				passed = false;
				break;
			}
		}

		// Should stay bounded
		if (maxValue > 2.0)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test neurofeedback session simulation
class TestNeurofeedbackSession : public TestCase
{
public:
	TestNeurofeedbackSession() : TestCase("Feedback Loop Neurofeedback session") {}

	bool Run() override
	{
		bool passed = true;

		NeurofeedbackSession session;
		session.SetTarget(0.6);

		FeedbackController controller(1.0, 0.2, 0.1);
		controller.SetSetpoint(0.6);

		double deltaTime = 0.1;  // 100ms updates
		std::vector<double> powerHistory;

		// Simulate 30 seconds of neurofeedback
		for (int i = 0; i < 300; ++i)
		{
			double currentPower = session.GetCurrentPower();

			// Generate feedback signal
			double feedback = controller.Process(currentPower);

			// Update session with feedback
			session.Update(feedback, deltaTime);

			powerHistory.push_back(currentPower);
		}

		// Power should increase toward target (started at 0.2, target 0.6)
		double initialPower = powerHistory[0];
		double finalPower = powerHistory.back();

		if (finalPower <= initialPower)
			passed = false;

		// Should make progress toward target
		double initialError = std::fabs(0.6 - initialPower);
		double finalError = std::fabs(0.6 - finalPower);

		if (finalError >= initialError)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test feedback with signal processing chain
class TestFeedbackWithProcessing : public TestCase
{
public:
	TestFeedbackWithProcessing() : TestCase("Feedback Loop With signal processing") {}

	bool Run() override
	{
		bool passed = true;

		FeedbackController controller(0.5, 0.1, 0.05);
		controller.SetSetpoint(0.7);

		double rawValue = 0.0;
		double filteredValue = 0.0;
		double alpha = 0.2;  // Low-pass filter coefficient

		std::vector<double> rawHistory;
		std::vector<double> filteredHistory;

		// Simulate with noisy plant
		for (int i = 0; i < 200; ++i)
		{
			// Add measurement noise
			double noise = 0.1 * std::sin(i * 0.7);
			double measurement = rawValue + noise;

			// Low-pass filter
			filteredValue = alpha * measurement + (1.0 - alpha) * filteredValue;

			// Controller uses filtered value
			double control = controller.Process(filteredValue);

			// Plant response
			rawValue += 0.1 * (control - rawValue);

			rawHistory.push_back(rawValue);
			filteredHistory.push_back(filteredValue);
		}

		// Should still converge despite noise
		double finalError = std::fabs(rawValue - 0.7);
		if (finalError > 0.3)
			passed = false;

		// Verify we processed data and converged toward setpoint
		double initialValue = rawHistory[0];
		double finalValue = rawHistory.back();

		// Should have made progress toward 0.7
		if (finalValue <= initialValue)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test multi-band feedback (like alpha/theta training)
class TestMultiBandFeedback : public TestCase
{
public:
	TestMultiBandFeedback() : TestCase("Feedback Loop Multi-band training") {}

	bool Run() override
	{
		bool passed = true;

		// Alpha band controller (increase)
		FeedbackController alphaController(1.0, 0.1, 0.05);
		alphaController.SetSetpoint(0.6);

		// Theta band controller (decrease)
		FeedbackController thetaController(1.0, 0.1, 0.05);
		thetaController.SetSetpoint(0.3);

		double alphaPower = 0.3;
		double thetaPower = 0.5;

		// Simulate training session
		for (int i = 0; i < 200; ++i)
		{
			double alphaFeedback = alphaController.Process(alphaPower);
			double thetaFeedback = thetaController.Process(thetaPower);

			// Combined feedback affects both bands
			// Alpha should increase, theta should decrease
			alphaPower += 0.01 * alphaFeedback;
			thetaPower += 0.01 * thetaFeedback;

			// Clamp
			alphaPower = std::max(0.0, std::min(1.0, alphaPower));
			thetaPower = std::max(0.0, std::min(1.0, thetaPower));
		}

		// Alpha should have increased from initial 0.3
		if (alphaPower <= 0.3)
			passed = false;

		// Theta should have decreased from initial 0.5
		if (thetaPower >= 0.5)
			passed = false;

		// Alpha/theta ratio should have improved
		double initialRatio = 0.3 / 0.5;  // 0.6
		double finalRatio = alphaPower / thetaPower;

		if (finalRatio <= initialRatio)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FeedbackLoopIntegrationTest : public Test
{
public:
	FeedbackLoopIntegrationTest() : Test("Integration::Feedback Loop Tests") {}

	void Setup() override
	{
		AddTest(*new TestFeedbackLoopConvergence());
		AddTest(*new TestFeedbackLoopStability());
		AddTest(*new TestNeurofeedbackSession());
		AddTest(*new TestFeedbackWithProcessing());
		AddTest(*new TestMultiBandFeedback());
	}
};

Test* GetFeedbackLoopIntegrationTest()
{
	static FeedbackLoopIntegrationTest test;
	return &test;
}
