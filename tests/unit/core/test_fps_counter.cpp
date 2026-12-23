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
#include <Engine/Core/FpsCounter.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test PerformanceStatistics default construction
class TestPerformanceStatisticsConstruction : public TestCase
{
public:
	TestPerformanceStatisticsConstruction() : TestCase("PerformanceStatistics default construction") {}

	bool Run() override
	{
		PerformanceStatistics stats;

		// Default values should be 0 or reset
		bool passed = (stats.mFps >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test PerformanceStatistics Reset
class TestPerformanceStatisticsReset : public TestCase
{
public:
	TestPerformanceStatisticsReset() : TestCase("PerformanceStatistics Reset") {}

	bool Run() override
	{
		PerformanceStatistics stats(60.0, 60.0, 0.016, 0.015, 0.017);

		stats.Reset();

		bool passed = (stats.mFps == 0.0);
		passed = passed && (stats.mTheoreticalFps == 0.0);
		passed = passed && (stats.mAveragedAlgorithmTime == 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter default construction
class TestFpsCounterConstruction : public TestCase
{
public:
	TestFpsCounterConstruction() : TestCase("FpsCounter default construction") {}

	bool Run() override
	{
		FpsCounter counter;

		// Initial FPS should be 0
		bool passed = (counter.GetFps() == 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter construction with custom interval
class TestFpsCounterConstructionWithInterval : public TestCase
{
public:
	TestFpsCounterConstructionWithInterval() : TestCase("FpsCounter construction with interval") {}

	bool Run() override
	{
		FpsCounter counter(0.5);  // Update every 0.5 seconds

		// Just test it doesn't crash
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter BeginTiming/StopTiming
class TestFpsCounterTiming : public TestCase
{
public:
	TestFpsCounterTiming() : TestCase("FpsCounter BeginTiming/StopTiming") {}

	bool Run() override
	{
		FpsCounter counter;

		counter.BeginTiming();
		counter.StopTiming();

		// Just test it doesn't crash
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter Pause/UnPause
class TestFpsCounterPauseUnPause : public TestCase
{
public:
	TestFpsCounterPauseUnPause() : TestCase("FpsCounter Pause/UnPause") {}

	bool Run() override
	{
		FpsCounter counter;

		counter.BeginTiming();
		counter.Pause();
		counter.UnPause();
		counter.StopTiming();

		// Just test it doesn't crash
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter GetStatistics
class TestFpsCounterGetStatistics : public TestCase
{
public:
	TestFpsCounterGetStatistics() : TestCase("FpsCounter GetStatistics") {}

	bool Run() override
	{
		FpsCounter counter;

		PerformanceStatistics stats = counter.GetStatistics();

		// Stats should have reasonable values
		bool passed = (stats.mFps >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter GetText
class TestFpsCounterGetText : public TestCase
{
public:
	TestFpsCounterGetText() : TestCase("FpsCounter GetText") {}

	bool Run() override
	{
		FpsCounter counter;

		const char* text = counter.GetText();

		// Text should be non-null (even if empty)
		bool passed = (text != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter GetTextString
class TestFpsCounterGetTextString : public TestCase
{
public:
	TestFpsCounterGetTextString() : TestCase("FpsCounter GetTextString") {}

	bool Run() override
	{
		FpsCounter counter;

		const String& text = counter.GetTextString();

		// Text string should exist (even if empty)
		bool passed = true;  // Just checking it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter accessors
class TestFpsCounterAccessors : public TestCase
{
public:
	TestFpsCounterAccessors() : TestCase("FpsCounter accessors") {}

	bool Run() override
	{
		FpsCounter counter;

		bool passed = (counter.GetFps() >= 0.0);
		passed = passed && (counter.GetTheoreticalFps() >= 0.0);
		passed = passed && (counter.GetAveragedTimeDelta() >= 0.0);
		passed = passed && (counter.GetBestCaseTiming() >= 0.0);
		passed = passed && (counter.GetWorstCaseTiming() >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FpsCounterTest : public Test
{
public:
	FpsCounterTest() : Test("Core::FpsCounter Tests") {}

	void Setup() override
	{
		AddTest(*new TestPerformanceStatisticsConstruction());
		AddTest(*new TestPerformanceStatisticsReset());
		AddTest(*new TestFpsCounterConstruction());
		AddTest(*new TestFpsCounterConstructionWithInterval());
		AddTest(*new TestFpsCounterTiming());
		AddTest(*new TestFpsCounterPauseUnPause());
		AddTest(*new TestFpsCounterGetStatistics());
		AddTest(*new TestFpsCounterGetText());
		AddTest(*new TestFpsCounterGetTextString());
		AddTest(*new TestFpsCounterAccessors());
	}
};

Test* GetFpsCounterTest()
{
	static FpsCounterTest test;
	return &test;
}
