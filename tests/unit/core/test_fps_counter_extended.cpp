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

// Test PerformanceStatistics construction with values
class TestPerformanceStatisticsConstructionWithValues : public TestCase
{
public:
	TestPerformanceStatisticsConstructionWithValues() : TestCase("PerformanceStatistics construction with values") {}

	bool Run() override
	{
		PerformanceStatistics stats(60.0, 120.0, 0.016, 0.010, 0.025);

		bool passed = (Math::Abs(stats.mFps - 60.0) < 0.001);
		passed = passed && (Math::Abs(stats.mTheoreticalFps - 120.0) < 0.001);
		passed = passed && (Math::Abs(stats.mAveragedAlgorithmTime - 0.016) < 0.0001);
		passed = passed && (Math::Abs(stats.mBestCaseTiming - 0.010) < 0.0001);
		passed = passed && (Math::Abs(stats.mWorstCaseTiming - 0.025) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter multiple timing cycles
class TestFpsCounterMultipleCycles : public TestCase
{
public:
	TestFpsCounterMultipleCycles() : TestCase("FpsCounter multiple timing cycles") {}

	bool Run() override
	{
		FpsCounter counter;

		bool passed = true;
		for (int i = 0; i < 10; i++)
		{
			counter.BeginTiming();
			// Small busy wait
			volatile int sum = 0;
			for (int j = 0; j < 1000; j++)
				sum += j;
			counter.StopTiming();
		}

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter with small interval
class TestFpsCounterSmallInterval : public TestCase
{
public:
	TestFpsCounterSmallInterval() : TestCase("FpsCounter small interval") {}

	bool Run() override
	{
		FpsCounter counter(0.1);  // Update every 0.1 seconds

		bool passed = (counter.GetFps() >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter with large interval
class TestFpsCounterLargeInterval : public TestCase
{
public:
	TestFpsCounterLargeInterval() : TestCase("FpsCounter large interval") {}

	bool Run() override
	{
		FpsCounter counter(10.0);  // Update every 10 seconds

		bool passed = (counter.GetFps() >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter Pause without Unpause
class TestFpsCounterPauseOnly : public TestCase
{
public:
	TestFpsCounterPauseOnly() : TestCase("FpsCounter Pause only") {}

	bool Run() override
	{
		FpsCounter counter;

		counter.BeginTiming();
		counter.Pause();
		counter.StopTiming();

		bool passed = true;  // Just checking it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter multiple Pause/UnPause
class TestFpsCounterMultiplePauseUnPause : public TestCase
{
public:
	TestFpsCounterMultiplePauseUnPause() : TestCase("FpsCounter multiple Pause/UnPause") {}

	bool Run() override
	{
		FpsCounter counter;

		counter.BeginTiming();
		counter.Pause();
		counter.UnPause();
		counter.Pause();
		counter.UnPause();
		counter.Pause();
		counter.UnPause();
		counter.StopTiming();

		bool passed = true;  // Just checking it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter timing without stop
class TestFpsCounterTimingWithoutStop : public TestCase
{
public:
	TestFpsCounterTimingWithoutStop() : TestCase("FpsCounter timing without stop") {}

	bool Run() override
	{
		FpsCounter counter;

		counter.BeginTiming();
		// Don't call StopTiming, just start another cycle
		counter.BeginTiming();
		counter.StopTiming();

		bool passed = true;  // Just checking it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter GetTheoreticalFps
class TestFpsCounterGetTheoreticalFps : public TestCase
{
public:
	TestFpsCounterGetTheoreticalFps() : TestCase("FpsCounter GetTheoreticalFps") {}

	bool Run() override
	{
		FpsCounter counter;

		double theoreticalFps = counter.GetTheoreticalFps();

		bool passed = (theoreticalFps >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter GetAveragedTimeDelta
class TestFpsCounterGetAveragedTimeDelta : public TestCase
{
public:
	TestFpsCounterGetAveragedTimeDelta() : TestCase("FpsCounter GetAveragedTimeDelta") {}

	bool Run() override
	{
		FpsCounter counter;

		double avgTimeDelta = counter.GetAveragedTimeDelta();

		bool passed = (avgTimeDelta >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter GetBestCaseTiming
class TestFpsCounterGetBestCaseTiming : public TestCase
{
public:
	TestFpsCounterGetBestCaseTiming() : TestCase("FpsCounter GetBestCaseTiming") {}

	bool Run() override
	{
		FpsCounter counter;

		double bestCase = counter.GetBestCaseTiming();

		bool passed = (bestCase >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter GetWorstCaseTiming
class TestFpsCounterGetWorstCaseTiming : public TestCase
{
public:
	TestFpsCounterGetWorstCaseTiming() : TestCase("FpsCounter GetWorstCaseTiming") {}

	bool Run() override
	{
		FpsCounter counter;

		double worstCase = counter.GetWorstCaseTiming();

		bool passed = (worstCase >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter consecutive BeginTiming
class TestFpsCounterConsecutiveBegin : public TestCase
{
public:
	TestFpsCounterConsecutiveBegin() : TestCase("FpsCounter consecutive BeginTiming") {}

	bool Run() override
	{
		FpsCounter counter;

		counter.BeginTiming();
		counter.BeginTiming();
		counter.BeginTiming();
		counter.StopTiming();

		bool passed = true;  // Just checking it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter consecutive StopTiming
class TestFpsCounterConsecutiveStop : public TestCase
{
public:
	TestFpsCounterConsecutiveStop() : TestCase("FpsCounter consecutive StopTiming") {}

	bool Run() override
	{
		FpsCounter counter;

		counter.BeginTiming();
		counter.StopTiming();
		counter.StopTiming();
		counter.StopTiming();

		bool passed = true;  // Just checking it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter text string length
class TestFpsCounterTextStringLength : public TestCase
{
public:
	TestFpsCounterTextStringLength() : TestCase("FpsCounter text string length") {}

	bool Run() override
	{
		FpsCounter counter;

		const String& text = counter.GetTextString();

		bool passed = true;  // String should exist, length can be 0 initially

		mPassed = passed;
		return passed;
	}
};

// Test PerformanceStatistics member values after reset
class TestPerformanceStatisticsResetValues : public TestCase
{
public:
	TestPerformanceStatisticsResetValues() : TestCase("PerformanceStatistics reset values") {}

	bool Run() override
	{
		PerformanceStatistics stats(100.0, 200.0, 0.01, 0.005, 0.02);

		stats.Reset();

		bool passed = (stats.mFps == 0.0);
		passed = passed && (stats.mTheoreticalFps == 0.0);
		passed = passed && (stats.mAveragedAlgorithmTime == 0.0);
		passed = passed && (stats.mBestCaseTiming == 0.0);
		passed = passed && (stats.mWorstCaseTiming == 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter with zero interval
class TestFpsCounterZeroInterval : public TestCase
{
public:
	TestFpsCounterZeroInterval() : TestCase("FpsCounter zero interval") {}

	bool Run() override
	{
		// Very small interval
		FpsCounter counter(0.001);

		counter.BeginTiming();
		counter.StopTiming();

		bool passed = true;  // Just checking it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter rapid cycles
class TestFpsCounterRapidCycles : public TestCase
{
public:
	TestFpsCounterRapidCycles() : TestCase("FpsCounter rapid cycles") {}

	bool Run() override
	{
		FpsCounter counter(0.1);

		bool passed = true;
		for (int i = 0; i < 100; i++)
		{
			counter.BeginTiming();
			counter.StopTiming();
		}

		mPassed = passed;
		return passed;
	}
};

// Test FpsCounter stats after cycles
class TestFpsCounterStatsAfterCycles : public TestCase
{
public:
	TestFpsCounterStatsAfterCycles() : TestCase("FpsCounter stats after cycles") {}

	bool Run() override
	{
		FpsCounter counter;

		for (int i = 0; i < 5; i++)
		{
			counter.BeginTiming();
			volatile int sum = 0;
			for (int j = 0; j < 10000; j++)
				sum += j;
			counter.StopTiming();
		}

		PerformanceStatistics stats = counter.GetStatistics();

		bool passed = (stats.mFps >= 0.0);
		passed = passed && (stats.mTheoreticalFps >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FpsCounterExtendedTest : public Test
{
public:
	FpsCounterExtendedTest() : Test("Core::FpsCounter Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestPerformanceStatisticsConstructionWithValues());
		AddTest(*new TestFpsCounterMultipleCycles());
		AddTest(*new TestFpsCounterSmallInterval());
		AddTest(*new TestFpsCounterLargeInterval());
		AddTest(*new TestFpsCounterPauseOnly());
		AddTest(*new TestFpsCounterMultiplePauseUnPause());
		AddTest(*new TestFpsCounterTimingWithoutStop());
		AddTest(*new TestFpsCounterGetTheoreticalFps());
		AddTest(*new TestFpsCounterGetAveragedTimeDelta());
		AddTest(*new TestFpsCounterGetBestCaseTiming());
		AddTest(*new TestFpsCounterGetWorstCaseTiming());
		AddTest(*new TestFpsCounterConsecutiveBegin());
		AddTest(*new TestFpsCounterConsecutiveStop());
		AddTest(*new TestFpsCounterTextStringLength());
		AddTest(*new TestPerformanceStatisticsResetValues());
		AddTest(*new TestFpsCounterZeroInterval());
		AddTest(*new TestFpsCounterRapidCycles());
		AddTest(*new TestFpsCounterStatsAfterCycles());
	}
};

Test* GetFpsCounterExtendedTest()
{
	static FpsCounterExtendedTest test;
	return &test;
}
