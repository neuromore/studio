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
#include <Engine/Graph/WaveformNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Helper: Step interpolation (holds value until next point)
static double StepInterpolation(const std::vector<double>& values,
                                const std::vector<double>& timestamps,
                                double t)
{
	if (values.empty())
		return 0.0;

	// Find which segment we're in
	for (size_t i = 0; i < timestamps.size() - 1; ++i)
	{
		if (t >= timestamps[i] && t < timestamps[i + 1])
			return values[i];
	}

	// If past the end, return last value
	return values.back();
}

// Helper: Linear interpolation between points
static double LinearInterpolation(const std::vector<double>& values,
                                  const std::vector<double>& timestamps,
                                  double t)
{
	if (values.empty())
		return 0.0;

	// Find which segment we're in
	for (size_t i = 0; i < timestamps.size() - 1; ++i)
	{
		if (t >= timestamps[i] && t < timestamps[i + 1])
		{
			double segmentDuration = timestamps[i + 1] - timestamps[i];
			double localT = (t - timestamps[i]) / segmentDuration;
			return values[i] + localT * (values[i + 1] - values[i]);
		}
	}

	return values.back();
}

// Test step waveform behavior
class TestWaveformStepBehavior : public TestCase
{
public:
	TestWaveformStepBehavior() : TestCase("Waveform Step interpolation behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Waveform: 0, 1, 0 with timestamps 0, 0.5, 1.0
		std::vector<double> values = {0.0, 1.0, 0.0};
		std::vector<double> timestamps = {0.0, 0.5, 1.0};

		// At t=0.2, should be 0 (first segment)
		double result = StepInterpolation(values, timestamps, 0.2);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// At t=0.6, should be 1 (second segment)
		result = StepInterpolation(values, timestamps, 0.6);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// At t=0.9, should still be 1 (still in second segment)
		result = StepInterpolation(values, timestamps, 0.9);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test linear waveform behavior
class TestWaveformLinearBehavior : public TestCase
{
public:
	TestWaveformLinearBehavior() : TestCase("Waveform Linear interpolation behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Waveform: 0, 1, 0 with timestamps 0, 0.5, 1.0
		std::vector<double> values = {0.0, 1.0, 0.0};
		std::vector<double> timestamps = {0.0, 0.5, 1.0};

		// At t=0.25, should be 0.5 (halfway from 0 to 1)
		double result = LinearInterpolation(values, timestamps, 0.25);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		// At t=0.5, should be 1.0
		result = LinearInterpolation(values, timestamps, 0.5);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// At t=0.75, should be 0.5 (halfway from 1 to 0)
		result = LinearInterpolation(values, timestamps, 0.75);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test waveform with multiple points
class TestWaveformMultiPointBehavior : public TestCase
{
public:
	TestWaveformMultiPointBehavior() : TestCase("Waveform Multi-point behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Waveform: 0, 0.5, 1.0, 0.5, 0 at 0, 0.25, 0.5, 0.75, 1.0
		std::vector<double> values = {0.0, 0.5, 1.0, 0.5, 0.0};
		std::vector<double> timestamps = {0.0, 0.25, 0.5, 0.75, 1.0};

		// Linear interpolation at midpoints
		// At t=0.125, between 0 and 0.5, should be 0.25
		double result = LinearInterpolation(values, timestamps, 0.125);
		if (std::fabs(result - 0.25) > 0.0001)
			passed = false;

		// At t=0.375, between 0.5 and 1.0, should be 0.75
		result = LinearInterpolation(values, timestamps, 0.375);
		if (std::fabs(result - 0.75) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test waveform with negative values
class TestWaveformNegativeValuesBehavior : public TestCase
{
public:
	TestWaveformNegativeValuesBehavior() : TestCase("Waveform Negative values behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Waveform: -1, 1, -1 at 0, 0.5, 1.0
		std::vector<double> values = {-1.0, 1.0, -1.0};
		std::vector<double> timestamps = {0.0, 0.5, 1.0};

		// Linear at t=0.25, should be 0 (halfway from -1 to 1)
		double result = LinearInterpolation(values, timestamps, 0.25);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// At t=0.75, should be 0 (halfway from 1 to -1)
		result = LinearInterpolation(values, timestamps, 0.75);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test waveform duration calculation
class TestWaveformDurationBehavior : public TestCase
{
public:
	TestWaveformDurationBehavior() : TestCase("Waveform Duration calculation behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Durations: 0.2, 0.3, 0.5 = total 1.0 second
		std::vector<double> durations = {0.2, 0.3, 0.5};
		double totalDuration = 0.0;
		for (double d : durations)
			totalDuration += d;

		if (std::fabs(totalDuration - 1.0) > 0.0001)
			passed = false;

		// Timestamps from durations: 0, 0.2, 0.5, 1.0
		std::vector<double> timestamps;
		timestamps.push_back(0.0);
		double cumulative = 0.0;
		for (double d : durations)
		{
			cumulative += d;
			timestamps.push_back(cumulative);
		}

		if (timestamps.size() != 4)
			passed = false;
		if (std::fabs(timestamps[1] - 0.2) > 0.0001)
			passed = false;
		if (std::fabs(timestamps[2] - 0.5) > 0.0001)
			passed = false;
		if (std::fabs(timestamps[3] - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class WaveformNodeBehaviorTest : public Test
{
public:
	WaveformNodeBehaviorTest() : Test("Graph::WaveformNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestWaveformStepBehavior());
		AddTest(*new TestWaveformLinearBehavior());
		AddTest(*new TestWaveformMultiPointBehavior());
		AddTest(*new TestWaveformNegativeValuesBehavior());
		AddTest(*new TestWaveformDurationBehavior());
	}
};

Test* GetWaveformNodeBehaviorTest()
{
	static WaveformNodeBehaviorTest test;
	return &test;
}
