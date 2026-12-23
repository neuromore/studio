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

using namespace Core;

// Test Timer construction
class TestTimerConstruction : public TestCase
{
public:
	TestTimerConstruction() : TestCase("Timer construction") {}

	bool Run() override
	{
		Timer timer;
		bool passed = true;  // Just verify construction doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test Timer GetTime
class TestTimerGetTime : public TestCase
{
public:
	TestTimerGetTime() : TestCase("Timer GetTime") {}

	bool Run() override
	{
		Timer timer;
		Time t = timer.GetTime();

		bool passed = (t.InSeconds() >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test Timer GetTimeDelta
class TestTimerGetTimeDelta : public TestCase
{
public:
	TestTimerGetTimeDelta() : TestCase("Timer GetTimeDelta") {}

	bool Run() override
	{
		Timer timer;
		Time delta = timer.GetTimeDelta();

		bool passed = (delta.InSeconds() >= 0.0);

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
		timer.Reset();

		Time t = timer.GetTime();
		bool passed = (t.InSeconds() >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test Timer multiple resets
class TestTimerMultipleResets : public TestCase
{
public:
	TestTimerMultipleResets() : TestCase("Timer multiple resets") {}

	bool Run() override
	{
		Timer timer;

		bool passed = true;
		for (int i = 0; i < 10; i++)
		{
			timer.Reset();
			Time t = timer.GetTime();
			passed = passed && (t.InSeconds() >= 0.0);
		}

		mPassed = passed;
		return passed;
	}
};

// Test Timer time increases
class TestTimerTimeIncreases : public TestCase
{
public:
	TestTimerTimeIncreases() : TestCase("Timer time increases") {}

	bool Run() override
	{
		Timer timer;

		Time t1 = timer.GetTime();
		// Small busy wait
		volatile int sum = 0;
		for (int i = 0; i < 1000000; i++)
			sum += i;
		Time t2 = timer.GetTime();

		bool passed = (t2.InSeconds() >= t1.InSeconds());

		mPassed = passed;
		return passed;
	}
};

// Main test class
class TimerExtendedTest : public Test
{
public:
	TimerExtendedTest() : Test("Core::Timer Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestTimerConstruction());
		AddTest(*new TestTimerGetTime());
		AddTest(*new TestTimerGetTimeDelta());
		AddTest(*new TestTimerReset());
		AddTest(*new TestTimerMultipleResets());
		AddTest(*new TestTimerTimeIncreases());
	}
};

Test* GetTimerExtendedTest()
{
	static TimerExtendedTest test;
	return &test;
}
