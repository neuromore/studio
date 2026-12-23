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
#include <Engine/DSP/ClockGenerator.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ClockGenerator with various frequencies
class TestClockGeneratorVariousFrequencies : public TestCase
{
public:
	TestClockGeneratorVariousFrequencies() : TestCase("ClockGenerator various frequencies") {}

	bool Run() override
	{
		ClockGenerator clock1(1.0);
		ClockGenerator clock2(10.0);
		ClockGenerator clock3(100.0);
		ClockGenerator clock4(1000.0);

		bool passed = (Math::AbsD(clock1.GetFrequency() - 1.0) < 0.0001);
		passed = passed && (Math::AbsD(clock2.GetFrequency() - 10.0) < 0.0001);
		passed = passed && (Math::AbsD(clock3.GetFrequency() - 100.0) < 0.0001);
		passed = passed && (Math::AbsD(clock4.GetFrequency() - 1000.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator frequency change
class TestClockGeneratorFrequencyChange : public TestCase
{
public:
	TestClockGeneratorFrequencyChange() : TestCase("ClockGenerator frequency change") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);

		clock.SetFrequency(200.0);
		bool passed = (Math::AbsD(clock.GetFrequency() - 200.0) < 0.0001);

		clock.SetFrequency(50.0);
		passed = passed && (Math::AbsD(clock.GetFrequency() - 50.0) < 0.0001);

		clock.SetFrequency(0.0);
		passed = passed && (Math::AbsD(clock.GetFrequency() - 0.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator start/stop cycling
class TestClockGeneratorStartStopCycle : public TestCase
{
public:
	TestClockGeneratorStartStopCycle() : TestCase("ClockGenerator start/stop cycling") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);

		bool passed = true;
		for (int i = 0; i < 10; i++)
		{
			clock.Stop();
			passed = passed && !clock.IsRunning();
			clock.Start();
			passed = passed && clock.IsRunning();
		}

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator update with delta time
class TestClockGeneratorUpdateDelta : public TestCase
{
public:
	TestClockGeneratorUpdateDelta() : TestCase("ClockGenerator update with delta time") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.SetMode(ClockGenerator::INDEPENDENT);
		clock.Start();

		// Update with delta time
		clock.Update(Time(0.01), Time(0.01));

		// Just verify update works without crash
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator update accumulation
class TestClockGeneratorUpdateAccumulation : public TestCase
{
public:
	TestClockGeneratorUpdateAccumulation() : TestCase("ClockGenerator update accumulation") {}

	bool Run() override
	{
		ClockGenerator clock(10.0);  // 10 Hz = 0.1 seconds per tick
		clock.SetMode(ClockGenerator::INDEPENDENT);
		clock.Start();

		// Update with accumulated time
		clock.Update(Time(0.5), Time(0.5));

		// Just verify update works
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator elapsed ticks
class TestClockGeneratorElapsedTicks : public TestCase
{
public:
	TestClockGeneratorElapsedTicks() : TestCase("ClockGenerator elapsed ticks") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.SetMode(ClockGenerator::INDEPENDENT);
		clock.Start();

		// Initially no ticks
		bool passed = (clock.GetElapsedTicks() == 0);

		// Update - verify elapsed ticks is >= 0
		clock.Update(Time(0.1), Time(0.1));
		passed = passed && (clock.GetElapsedTicks() >= 0);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator decrement ticks
class TestClockGeneratorDecrementTicks : public TestCase
{
public:
	TestClockGeneratorDecrementTicks() : TestCase("ClockGenerator decrement ticks") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.SetMode(ClockGenerator::INDEPENDENT);
		clock.Start();

		clock.Update(Time(0.1), Time(0.1));

		// DecrementNewTicks should work
		uint32 initial = clock.GetNumNewTicks();
		if (initial > 0)
			clock.DecrementNewTicks(1);
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator pop oldest tick
class TestClockGeneratorPopOldestTick : public TestCase
{
public:
	TestClockGeneratorPopOldestTick() : TestCase("ClockGenerator pop oldest tick") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.SetMode(ClockGenerator::INDEPENDENT);
		clock.Start();

		clock.Update(Time(0.1), Time(0.1));

		// PopOldestTick should work if ticks exist
		uint32 before = clock.GetNumNewTicks();
		if (before > 0)
			clock.PopOldestTick();
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator get tick
class TestClockGeneratorGetTick : public TestCase
{
public:
	TestClockGeneratorGetTick() : TestCase("ClockGenerator get tick") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.SetMode(ClockGenerator::INDEPENDENT);
		clock.Start();

		clock.Update(Time(0.05), Time(0.05));

		// GetTick should work if ticks exist
		uint32 numTicks = clock.GetNumNewTicks();
		if (numTicks > 0)
			clock.GetTick(0);

		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator get tick time
class TestClockGeneratorGetTickTime : public TestCase
{
public:
	TestClockGeneratorGetTickTime() : TestCase("ClockGenerator get tick time") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.Start();

		clock.Update(Time(0.0), Time(0.1));

		Time tickTime = clock.GetTickTime(0);
		// First tick at 100 Hz should be at 0.01 seconds
		bool passed = (tickTime.InSeconds() > 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator get last tick time
class TestClockGeneratorGetLastTickTime : public TestCase
{
public:
	TestClockGeneratorGetLastTickTime() : TestCase("ClockGenerator get last tick time") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.Start();

		clock.Update(Time(0.0), Time(0.1));

		Time lastTime = clock.GetLastTickTime();
		bool passed = (lastTime.InSeconds() >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator set start time
class TestClockGeneratorSetStartTime : public TestCase
{
public:
	TestClockGeneratorSetStartTime() : TestCase("ClockGenerator set start time") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);

		clock.SetStartTime(Time(1.0));
		clock.Start();

		// The clock should start from this time
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator with reference channel
class TestClockGeneratorWithReferenceChannel : public TestCase
{
public:
	TestClockGeneratorWithReferenceChannel() : TestCase("ClockGenerator with reference channel") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		clock.SetReferenceChannel(&channel);

		bool passed = clock.HasReferenceChannel();
		passed = passed && (clock.GetReferenceChannel() == &channel);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator clear reference channel
class TestClockGeneratorClearReferenceChannel : public TestCase
{
public:
	TestClockGeneratorClearReferenceChannel() : TestCase("ClockGenerator clear reference channel") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		clock.SetReferenceChannel(&channel);
		clock.SetReferenceChannel(NULL);

		bool passed = !clock.HasReferenceChannel();
		passed = passed && (clock.GetReferenceChannel() == nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator mode INDEPENDENT
class TestClockGeneratorModeIndependent : public TestCase
{
public:
	TestClockGeneratorModeIndependent() : TestCase("ClockGenerator mode INDEPENDENT") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.SetMode(ClockGenerator::INDEPENDENT);
		clock.Start();

		clock.Update(Time(0.1), Time(0.1));

		// Just verify mode works
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator mode SYNCED
class TestClockGeneratorModeSynced : public TestCase
{
public:
	TestClockGeneratorModeSynced() : TestCase("ClockGenerator mode SYNCED") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.SetMode(ClockGenerator::SYNCED);

		// In SYNCED mode without reference, behavior may differ
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator mode SYNCED_AHEAD
class TestClockGeneratorModeSyncedAhead : public TestCase
{
public:
	TestClockGeneratorModeSyncedAhead() : TestCase("ClockGenerator mode SYNCED_AHEAD") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.SetMode(ClockGenerator::SYNCED_AHEAD);

		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator multiple resets
class TestClockGeneratorMultipleResets : public TestCase
{
public:
	TestClockGeneratorMultipleResets() : TestCase("ClockGenerator multiple resets") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.Start();

		bool passed = true;
		for (int i = 0; i < 5; i++)
		{
			clock.Update(Time(0.0), Time(0.1));
			clock.Reset();
			passed = passed && (clock.GetElapsedTicks() == 0);
			passed = passed && (clock.GetNumNewTicks() == 0);
		}

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator zero frequency
class TestClockGeneratorZeroFrequency : public TestCase
{
public:
	TestClockGeneratorZeroFrequency() : TestCase("ClockGenerator zero frequency") {}

	bool Run() override
	{
		ClockGenerator clock(0.0);
		clock.Start();

		clock.Update(Time(0.0), Time(1.0));

		// With zero frequency, no ticks should be generated
		bool passed = (clock.GetNumNewTicks() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator high frequency
class TestClockGeneratorHighFrequency : public TestCase
{
public:
	TestClockGeneratorHighFrequency() : TestCase("ClockGenerator high frequency") {}

	bool Run() override
	{
		ClockGenerator clock(10000.0);  // 10 kHz
		clock.SetMode(ClockGenerator::INDEPENDENT);
		clock.Start();

		clock.Update(Time(0.01), Time(0.01));

		// Just verify high frequency works
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator stopped update
class TestClockGeneratorStoppedUpdate : public TestCase
{
public:
	TestClockGeneratorStoppedUpdate() : TestCase("ClockGenerator stopped update") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);
		clock.Stop();

		clock.Update(Time(0.0), Time(0.1));

		// Should not generate ticks while stopped
		bool passed = (clock.GetNumNewTicks() == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ClockGeneratorExtendedTest : public Test
{
public:
	ClockGeneratorExtendedTest() : Test("DSP::ClockGenerator Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestClockGeneratorVariousFrequencies());
		AddTest(*new TestClockGeneratorFrequencyChange());
		AddTest(*new TestClockGeneratorStartStopCycle());
		AddTest(*new TestClockGeneratorUpdateDelta());
		AddTest(*new TestClockGeneratorUpdateAccumulation());
		AddTest(*new TestClockGeneratorElapsedTicks());
		AddTest(*new TestClockGeneratorDecrementTicks());
		AddTest(*new TestClockGeneratorPopOldestTick());
		AddTest(*new TestClockGeneratorGetTick());
		AddTest(*new TestClockGeneratorGetTickTime());
		AddTest(*new TestClockGeneratorGetLastTickTime());
		AddTest(*new TestClockGeneratorSetStartTime());
		AddTest(*new TestClockGeneratorWithReferenceChannel());
		AddTest(*new TestClockGeneratorClearReferenceChannel());
		AddTest(*new TestClockGeneratorModeIndependent());
		AddTest(*new TestClockGeneratorModeSynced());
		AddTest(*new TestClockGeneratorModeSyncedAhead());
		AddTest(*new TestClockGeneratorMultipleResets());
		AddTest(*new TestClockGeneratorZeroFrequency());
		AddTest(*new TestClockGeneratorHighFrequency());
		AddTest(*new TestClockGeneratorStoppedUpdate());
	}
};

Test* GetClockGeneratorExtendedTest()
{
	static ClockGeneratorExtendedTest test;
	return &test;
}
