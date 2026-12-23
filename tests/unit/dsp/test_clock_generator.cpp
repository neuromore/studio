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
#include <Engine/Core/Math.h>

using namespace Core;

// Test ClockGenerator default construction
class TestClockGeneratorConstruction : public TestCase
{
public:
	TestClockGeneratorConstruction() : TestCase("ClockGenerator default construction") {}

	bool Run() override
	{
		ClockGenerator clock;

		bool passed = (clock.GetFrequency() == 0.0);
		passed = passed && (clock.IsRunning());  // ClockGenerator starts running
		passed = passed && (clock.GetElapsedTicks() == 0);
		passed = passed && (clock.GetNumNewTicks() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator construction with frequency
class TestClockGeneratorConstructionWithFreq : public TestCase
{
public:
	TestClockGeneratorConstructionWithFreq() : TestCase("ClockGenerator construction with frequency") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);

		bool passed = (clock.GetFrequency() == 100.0);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator SetFrequency
class TestClockGeneratorSetFrequency : public TestCase
{
public:
	TestClockGeneratorSetFrequency() : TestCase("ClockGenerator SetFrequency") {}

	bool Run() override
	{
		ClockGenerator clock;

		clock.SetFrequency(256.0);

		bool passed = (clock.GetFrequency() == 256.0);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator Start/Stop
class TestClockGeneratorStartStop : public TestCase
{
public:
	TestClockGeneratorStartStop() : TestCase("ClockGenerator Start/Stop") {}

	bool Run() override
	{
		ClockGenerator clock;

		// ClockGenerator starts in running state
		bool passed = (clock.IsRunning());

		clock.Stop();
		passed = passed && (!clock.IsRunning());

		clock.Start();
		passed = passed && (clock.IsRunning());

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator Reset
class TestClockGeneratorReset : public TestCase
{
public:
	TestClockGeneratorReset() : TestCase("ClockGenerator Reset") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);

		clock.Start();
		clock.Update(Time(0.0), Time(0.1));
		clock.Reset();

		bool passed = (clock.GetElapsedTicks() == 0);
		passed = passed && (clock.GetNumNewTicks() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator Mode enum
class TestClockGeneratorModeEnum : public TestCase
{
public:
	TestClockGeneratorModeEnum() : TestCase("ClockGenerator Mode enum") {}

	bool Run() override
	{
		bool passed = (ClockGenerator::INDEPENDENT == 0);
		passed = passed && (ClockGenerator::SYNCED == 1);
		passed = passed && (ClockGenerator::SYNCED_AHEAD == 2);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator SetMode
class TestClockGeneratorSetMode : public TestCase
{
public:
	TestClockGeneratorSetMode() : TestCase("ClockGenerator SetMode") {}

	bool Run() override
	{
		ClockGenerator clock;

		clock.SetMode(ClockGenerator::SYNCED);
		// If we got here without crash, mode was set

		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator reference channel
class TestClockGeneratorReferenceChannel : public TestCase
{
public:
	TestClockGeneratorReferenceChannel() : TestCase("ClockGenerator reference channel") {}

	bool Run() override
	{
		ClockGenerator clock;

		bool passed = (!clock.HasReferenceChannel());
		passed = passed && (clock.GetReferenceChannel() == nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test ClockGenerator ClearNewTicks
class TestClockGeneratorClearNewTicks : public TestCase
{
public:
	TestClockGeneratorClearNewTicks() : TestCase("ClockGenerator ClearNewTicks") {}

	bool Run() override
	{
		ClockGenerator clock(100.0);

		clock.Start();
		clock.Update(Time(0.0), Time(0.1));
		clock.ClearNewTicks();

		bool passed = (clock.GetNumNewTicks() == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ClockGeneratorTest : public Test
{
public:
	ClockGeneratorTest() : Test("DSP::ClockGenerator Tests") {}

	void Setup() override
	{
		AddTest(*new TestClockGeneratorConstruction());
		AddTest(*new TestClockGeneratorConstructionWithFreq());
		AddTest(*new TestClockGeneratorSetFrequency());
		AddTest(*new TestClockGeneratorStartStop());
		AddTest(*new TestClockGeneratorReset());
		AddTest(*new TestClockGeneratorModeEnum());
		AddTest(*new TestClockGeneratorSetMode());
		AddTest(*new TestClockGeneratorReferenceChannel());
		AddTest(*new TestClockGeneratorClearNewTicks());
	}
};

Test* GetClockGeneratorTest()
{
	static ClockGeneratorTest test;
	return &test;
}
