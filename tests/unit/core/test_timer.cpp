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
#include <Engine/Core/Timer.h>
#include <Engine/Core/Math.h>
#include <thread>
#include <chrono>

using namespace Core;

// Test Timer construction
class TestTimerConstruction : public TestCase
{
public:
	TestTimerConstruction() : TestCase("Timer construction") {}

	bool Run() override
	{
		Timer timer;
		Time t = timer.GetTime();

		// Time should be >= 0
		bool passed = (t.InSeconds() >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test Timer GetTime increases
class TestTimerTimeIncreases : public TestCase
{
public:
	TestTimerTimeIncreases() : TestCase("Timer time increases") {}

	bool Run() override
	{
		Timer timer;
		Time t1 = timer.GetTime();

		// Small delay
		std::this_thread::sleep_for(std::chrono::milliseconds(10));  // 10ms

		Time t2 = timer.GetTime();

		bool passed = (t2.InSeconds() > t1.InSeconds());

		mPassed = passed;
		return passed;
	}
};

// Test Timer GetTimeDelta
class TestTimerDelta : public TestCase
{
public:
	TestTimerDelta() : TestCase("Timer GetTimeDelta") {}

	bool Run() override
	{
		Timer timer;
		timer.GetTime();  // Initialize

		std::this_thread::sleep_for(std::chrono::milliseconds(10));  // 10ms delay

		Time delta = timer.GetTimeDelta();

		// Delta should be approximately 10ms (allow for variance)
		bool passed = (delta.InMilliseconds() >= 5.0);
		passed = passed && (delta.InMilliseconds() < 100.0);

		mPassed = passed;
		return passed;
	}
};

// Test Timer Reset
class TestTimerReset : public TestCase
{
public:
	TestTimerReset() : TestCase("Timer Reset") {}

	bool Run() override
	{
		Timer timer;

		std::this_thread::sleep_for(std::chrono::milliseconds(50));  // 50ms delay

		Time beforeReset = timer.GetTime();
		timer.Reset();
		Time afterReset = timer.GetTime();

		// After reset, time should be less than before
		bool passed = (afterReset.InSeconds() < beforeReset.InSeconds());

		mPassed = passed;
		return passed;
	}
};

// Test Timer consistency
class TestTimerConsistency : public TestCase
{
public:
	TestTimerConsistency() : TestCase("Timer consistency") {}

	bool Run() override
	{
		Timer timer;

		Time t1 = timer.GetTime();
		Time t2 = timer.GetTime();
		Time t3 = timer.GetTime();

		// Times should be monotonically increasing
		bool passed = (t2.InSeconds() >= t1.InSeconds());
		passed = passed && (t3.InSeconds() >= t2.InSeconds());

		mPassed = passed;
		return passed;
	}
};

// Test Timer multiple deltas
class TestTimerMultipleDeltas : public TestCase
{
public:
	TestTimerMultipleDeltas() : TestCase("Timer multiple deltas") {}

	bool Run() override
	{
		Timer timer;
		timer.GetTimeDelta();  // Initialize

		std::this_thread::sleep_for(std::chrono::milliseconds(10));
		Time delta1 = timer.GetTimeDelta();

		std::this_thread::sleep_for(std::chrono::milliseconds(10));
		Time delta2 = timer.GetTimeDelta();

		// Both deltas should be positive
		bool passed = (delta1.InMilliseconds() > 0.0);
		passed = passed && (delta2.InMilliseconds() > 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test Timer precision
class TestTimerPrecision : public TestCase
{
public:
	TestTimerPrecision() : TestCase("Timer precision") {}

	bool Run() override
	{
		Timer timer;

		// Get time in microseconds - should have reasonable precision
		Time t = timer.GetTime();
		double microseconds = t.InMicroseconds();

		// Should be able to measure time
		bool passed = (microseconds >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test Timer after long delay
class TestTimerLongDelay : public TestCase
{
public:
	TestTimerLongDelay() : TestCase("Timer long delay") {}

	bool Run() override
	{
		Timer timer;
		Time t1 = timer.GetTime();

		std::this_thread::sleep_for(std::chrono::milliseconds(100));  // 100ms delay

		Time t2 = timer.GetTime();
		double diff = t2.InMilliseconds() - t1.InMilliseconds();

		// Should measure approximately 100ms
		bool passed = (diff >= 90.0 && diff < 200.0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class TimerTest : public Test
{
public:
	TimerTest() : Test("Core::Timer Tests") {}

	void Setup() override
	{
		AddTest(*new TestTimerConstruction());
		AddTest(*new TestTimerTimeIncreases());
		AddTest(*new TestTimerDelta());
		AddTest(*new TestTimerReset());
		AddTest(*new TestTimerConsistency());
		AddTest(*new TestTimerMultipleDeltas());
		AddTest(*new TestTimerPrecision());
		AddTest(*new TestTimerLongDelay());
	}
};

Test* GetTimerTest()
{
	static TimerTest test;
	return &test;
}
