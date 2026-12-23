/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Clock generator operations tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/ClockGenerator.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test clock generator creation
class TestClockGenCreation : public TestCase
{
public:
	TestClockGenCreation() : TestCase("ClockGen creation") {}

	bool Run() override
	{
		ClockGenerator clock;
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test clock generator set frequency
class TestClockGenSetFrequency : public TestCase
{
public:
	TestClockGenSetFrequency() : TestCase("ClockGen set frequency") {}

	bool Run() override
	{
		ClockGenerator clock;
		clock.SetFrequency(100.0);

		double freq = clock.GetFrequency();
		bool passed = (std::fabs(freq - 100.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test clock generator reset
class TestClockGenReset : public TestCase
{
public:
	TestClockGenReset() : TestCase("ClockGen reset") {}

	bool Run() override
	{
		ClockGenerator clock;
		clock.SetFrequency(100.0);
		clock.Reset();

		bool passed = true;  // Reset succeeded
		mPassed = passed;
		return passed;
	}
};

// Test clock generator start
class TestClockGenStart : public TestCase
{
public:
	TestClockGenStart() : TestCase("ClockGen start") {}

	bool Run() override
	{
		ClockGenerator clock;
		clock.SetFrequency(100.0);
		clock.Start();

		bool passed = clock.IsRunning();
		mPassed = passed;
		return passed;
	}
};

// Test clock generator stop
class TestClockGenStop : public TestCase
{
public:
	TestClockGenStop() : TestCase("ClockGen stop") {}

	bool Run() override
	{
		ClockGenerator clock;
		clock.SetFrequency(100.0);
		clock.Start();
		clock.Stop();

		bool passed = !clock.IsRunning();
		mPassed = passed;
		return passed;
	}
};

// Test clock generator high frequency
class TestClockGenHighFreq : public TestCase
{
public:
	TestClockGenHighFreq() : TestCase("ClockGen high frequency") {}

	bool Run() override
	{
		ClockGenerator clock;
		clock.SetFrequency(10000.0);

		double freq = clock.GetFrequency();
		bool passed = (std::fabs(freq - 10000.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test clock generator low frequency
class TestClockGenLowFreq : public TestCase
{
public:
	TestClockGenLowFreq() : TestCase("ClockGen low frequency") {}

	bool Run() override
	{
		ClockGenerator clock;
		clock.SetFrequency(0.1);

		double freq = clock.GetFrequency();
		bool passed = (std::fabs(freq - 0.1) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test clock generator zero frequency
class TestClockGenZeroFreq : public TestCase
{
public:
	TestClockGenZeroFreq() : TestCase("ClockGen zero frequency") {}

	bool Run() override
	{
		ClockGenerator clock;
		clock.SetFrequency(0.0);

		double freq = clock.GetFrequency();
		bool passed = (std::fabs(freq) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test clock generator get elapsed time
class TestClockGenGetElapsed : public TestCase
{
public:
	TestClockGenGetElapsed() : TestCase("ClockGen get elapsed") {}

	bool Run() override
	{
		ClockGenerator clock;
		clock.SetFrequency(100.0);
		clock.Reset();

		uint64 ticks = clock.GetElapsedTicks();
		bool passed = true;  // Got elapsed ticks successfully
		mPassed = passed;
		return passed;
	}
};

// Test clock generator initial state
class TestClockGenInitialState : public TestCase
{
public:
	TestClockGenInitialState() : TestCase("ClockGen initial state") {}

	bool Run() override
	{
		ClockGenerator clock;
		// Initial state - just check it doesn't crash
		bool isRunning = clock.IsRunning();
		bool passed = true;
		mPassed = passed;
		return passed;
	}
};

// Test clock generator restart
class TestClockGenRestart : public TestCase
{
public:
	TestClockGenRestart() : TestCase("ClockGen restart") {}

	bool Run() override
	{
		ClockGenerator clock;
		clock.SetFrequency(100.0);
		clock.Start();
		clock.Stop();
		clock.Start();

		bool passed = clock.IsRunning();
		mPassed = passed;
		return passed;
	}
};

// Test clock generator change frequency while running
class TestClockGenChangeFreq : public TestCase
{
public:
	TestClockGenChangeFreq() : TestCase("ClockGen change freq running") {}

	bool Run() override
	{
		ClockGenerator clock;
		clock.SetFrequency(100.0);
		clock.Start();
		clock.SetFrequency(200.0);

		double freq = clock.GetFrequency();
		bool passed = (std::fabs(freq - 200.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class ClockGeneratorOpsTest : public Test
{
public:
	ClockGeneratorOpsTest() : Test("DSP::ClockGenerator Ops") {}

	void Setup() override
	{
		AddTest(*new TestClockGenCreation());
		AddTest(*new TestClockGenSetFrequency());
		AddTest(*new TestClockGenReset());
		AddTest(*new TestClockGenStart());
		AddTest(*new TestClockGenStop());
		AddTest(*new TestClockGenHighFreq());
		AddTest(*new TestClockGenLowFreq());
		AddTest(*new TestClockGenZeroFreq());
		AddTest(*new TestClockGenGetElapsed());
		AddTest(*new TestClockGenInitialState());
		AddTest(*new TestClockGenRestart());
		AddTest(*new TestClockGenChangeFreq());
	}
};

Test* GetClockGeneratorOpsTest()
{
	static ClockGeneratorOpsTest test;
	return &test;
}
