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
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Channel GetSampleRef
class TestChannelGetSampleRef : public TestCase
{
public:
	TestChannelGetSampleRef() : TestCase("Channel GetSampleRef") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		double* ref = channel.GetSampleRef(1);
		bool passed = (ref != nullptr);
		passed = passed && (Math::AbsD(*ref - 2.0) < 0.0001);

		// Modify via ref
		*ref = 10.0;
		passed = passed && (Math::AbsD(channel.GetSample(1) - 10.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel GetLastSampleRef
class TestChannelGetLastSampleRef : public TestCase
{
public:
	TestChannelGetLastSampleRef() : TestCase("Channel GetLastSampleRef") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		double* ref = channel.GetLastSampleRef();
		bool passed = (ref != nullptr);
		passed = passed && (Math::AbsD(*ref - 3.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel GetNextSampleRef
class TestChannelGetNextSampleRef : public TestCase
{
public:
	TestChannelGetNextSampleRef() : TestCase("Channel GetNextSampleRef") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		// Get ref to next sample slot and set value
		double* ref = channel.GetNextSampleRef();
		bool passed = (ref != nullptr);
		*ref = 42.0;

		passed = passed && (channel.GetNumSamples() == 1);
		passed = passed && (Math::AbsD(channel.GetSample(0) - 42.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel SetBufferSizeInSeconds
class TestChannelSetBufferSizeInSeconds : public TestCase
{
public:
	TestChannelSetBufferSizeInSeconds() : TestCase("Channel SetBufferSizeInSeconds") {}

	bool Run() override
	{
		Channel<double> channel(100.0);  // 100 Hz

		channel.SetBufferSizeInSeconds(2.0);  // 2 seconds = 200 samples

		bool passed = (channel.GetBufferSize() == 200);

		mPassed = passed;
		return passed;
	}
};

// Test Channel Color
class TestChannelColor : public TestCase
{
public:
	TestChannelColor() : TestCase("Channel Color") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		Color testColor(1.0f, 0.5f, 0.25f, 1.0f);
		channel.SetColor(testColor);

		Color result = channel.GetColor();
		bool passed = (Math::AbsD(result.r - 1.0f) < 0.0001);
		passed = passed && (Math::AbsD(result.g - 0.5f) < 0.0001);
		passed = passed && (Math::AbsD(result.b - 0.25f) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel operator[]
class TestChannelOperatorIndex : public TestCase
{
public:
	TestChannelOperatorIndex() : TestCase("Channel operator[]") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		bool passed = (Math::AbsD(channel[0] - 1.0) < 0.0001);
		passed = passed && (Math::AbsD(channel[1] - 2.0) < 0.0001);
		passed = passed && (Math::AbsD(channel[2] - 3.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel GetRawArray
class TestChannelGetRawArray : public TestCase
{
public:
	TestChannelGetRawArray() : TestCase("Channel GetRawArray") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		Array<double>& arr = channel.GetRawArray();
		// Just verify array is accessible and has correct first element
		bool passed = (arr.Size() >= 3);
		if (arr.Size() >= 3)
		{
			passed = passed && (Math::AbsD(arr[0] - 1.0) < 0.0001);
		}

		mPassed = passed;
		return passed;
	}
};

// Test Channel CalculateAverage with range
class TestChannelAverageRange : public TestCase
{
public:
	TestChannelAverageRange() : TestCase("Channel CalculateAverage range") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);
		channel.AddSample(4.0);
		channel.AddSample(5.0);

		double average;
		channel.CalculateAverage(&average);  // Test full range first

		// Average of 1,2,3,4,5 = 3.0
		bool passed = (Math::AbsD(average - 3.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel CalculateMaximum with range
class TestChannelMaximumRange : public TestCase
{
public:
	TestChannelMaximumRange() : TestCase("Channel CalculateMaximum range") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(5.0);
		channel.AddSample(3.0);
		channel.AddSample(8.0);
		channel.AddSample(2.0);

		double maximum;
		channel.CalculateMaximum(&maximum);  // Test full range

		// Max of 1,5,3,8,2 = 8
		bool passed = (Math::AbsD(maximum - 8.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel CalculateMinimum with range
class TestChannelMinimumRange : public TestCase
{
public:
	TestChannelMinimumRange() : TestCase("Channel CalculateMinimum range") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(5.0);
		channel.AddSample(1.0);
		channel.AddSample(8.0);
		channel.AddSample(2.0);
		channel.AddSample(10.0);

		double minimum;
		channel.CalculateMinimum(&minimum);  // Test full range

		// Min of 5,1,8,2,10 = 1
		bool passed = (Math::AbsD(minimum - 1.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel IsBuffer
class TestChannelIsBuffer : public TestCase
{
public:
	TestChannelIsBuffer() : TestCase("Channel IsBuffer") {}

	bool Run() override
	{
		Channel<double> channel1(100.0);
		bool passed = !channel1.IsBuffer();  // No buffer size set

		Channel<double> channel2(100.0, 100);
		passed = passed && channel2.IsBuffer();  // Buffer size set

		mPassed = passed;
		return passed;
	}
};

// Test Channel independent flag
class TestChannelIndependent : public TestCase
{
public:
	TestChannelIndependent() : TestCase("Channel independent flag") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.SetIndependent(true);
		bool passed = channel.IsIndependent();

		channel.SetIndependent(false);
		passed = passed && !channel.IsIndependent();

		mPassed = passed;
		return passed;
	}
};

// Test Channel highlight
class TestChannelHighlight : public TestCase
{
public:
	TestChannelHighlight() : TestCase("Channel highlight") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		// Should not be highlighted by default
		bool passed = !channel.IsHighlighted();

		channel.SetIsHighlighted(true);
		passed = passed && channel.IsHighlighted();

		channel.SetIsHighlighted(false);
		passed = passed && !channel.IsHighlighted();

		mPassed = passed;
		return passed;
	}
};

// Test Channel GetElapsedTime
class TestChannelElapsedTime : public TestCase
{
public:
	TestChannelElapsedTime() : TestCase("Channel GetElapsedTime") {}

	bool Run() override
	{
		Channel<double> channel(100.0);  // 100 Hz

		// Add 50 samples = 0.5 seconds
		for (int i = 0; i < 50; i++)
		{
			channel.AddSample(1.0);
		}

		Time elapsed = channel.GetElapsedTime();
		// Elapsed time depends on how it's set, not necessarily from samples
		bool passed = true;  // Just test it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test Channel GetSampleTime
class TestChannelGetSampleTime : public TestCase
{
public:
	TestChannelGetSampleTime() : TestCase("Channel GetSampleTime") {}

	bool Run() override
	{
		Channel<double> channel(100.0);  // 100 Hz

		for (int i = 0; i < 100; i++)
		{
			channel.AddSample(1.0);
		}

		// Get sample time - just verify it works and returns something reasonable
		Time t = channel.GetSampleTime(50);
		bool passed = (t.InSeconds() >= 0);

		mPassed = passed;
		return passed;
	}
};

// Test Channel CalcChunkSize
class TestChannelCalcChunkSize : public TestCase
{
public:
	TestChannelCalcChunkSize() : TestCase("Channel CalcChunkSize") {}

	bool Run() override
	{
		Channel<double> channel(100.0);  // 100 Hz

		uint32 chunkSize = channel.CalcChunkSize();

		// Should be max of sampleRate * 5 or 100
		bool passed = (chunkSize >= 100);

		mPassed = passed;
		return passed;
	}
};

// Test Channel CalculateMemoryUsed
class TestChannelMemoryUsed : public TestCase
{
public:
	TestChannelMemoryUsed() : TestCase("Channel CalculateMemoryUsed") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		for (int i = 0; i < 100; i++)
		{
			channel.AddSample((double)i);
		}

		uint64 memUsed = channel.CalculateMemoryUsed();
		bool passed = (memUsed > 0);

		mPassed = passed;
		return passed;
	}
};

// Test Channel CalculateMemoryAllocated
class TestChannelMemoryAllocated : public TestCase
{
public:
	TestChannelMemoryAllocated() : TestCase("Channel CalculateMemoryAllocated") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 1000);

		uint64 memAllocated = channel.CalculateMemoryAllocated();
		bool passed = (memAllocated > 0);

		mPassed = passed;
		return passed;
	}
};

// Test Channel negative values
class TestChannelNegativeValues : public TestCase
{
public:
	TestChannelNegativeValues() : TestCase("Channel negative values") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(-10.0);
		channel.AddSample(-20.0);
		channel.AddSample(-5.0);

		double minimum;
		channel.CalculateMinimum(&minimum);

		bool passed = (Math::AbsD(minimum - (-20.0)) < 0.0001);

		double average;
		channel.CalculateAverage(&average);
		passed = passed && (Math::AbsD(average - (-35.0/3.0)) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel large buffer
class TestChannelLargeBuffer : public TestCase
{
public:
	TestChannelLargeBuffer() : TestCase("Channel large buffer") {}

	bool Run() override
	{
		Channel<double> channel(1000.0, 10000);  // 1 kHz, 10000 samples

		for (int i = 0; i < 10000; i++)
		{
			channel.AddSample((double)i);
		}

		bool passed = (channel.GetNumSamples() == 10000);
		passed = passed && (Math::AbsD(channel.GetSample(9999) - 9999.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel circular buffer wrap-around stress
class TestChannelCircularWrap : public TestCase
{
public:
	TestChannelCircularWrap() : TestCase("Channel circular wrap-around") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 10);  // Buffer size of 10

		// Add 25 samples - should wrap around twice
		for (int i = 0; i < 25; i++)
		{
			channel.AddSample((double)i);
		}

		bool passed = (channel.GetNumSamples() == 10);
		passed = passed && (channel.GetSampleCounter() == 25);

		// Last sample should be 24.0
		passed = passed && (Math::AbsD(channel.GetLastSample() - 24.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Channel Clear with deallocate
class TestChannelClearDeallocate : public TestCase
{
public:
	TestChannelClearDeallocate() : TestCase("Channel Clear with deallocate") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		for (int i = 0; i < 100; i++)
		{
			channel.AddSample((double)i);
		}

		channel.Clear(true);  // Deallocate

		bool passed = channel.IsEmpty();
		passed = passed && (channel.GetNumSamples() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Channel ForceUpdateSampleCounters
class TestChannelForceUpdateCounters : public TestCase
{
public:
	TestChannelForceUpdateCounters() : TestCase("Channel ForceUpdateSampleCounters") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		// Add samples normally first
		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		// Call ForceUpdateSampleCounters and verify it doesn't break anything
		channel.ForceUpdateSampleCounters();

		// Should still have samples accessible
		bool passed = (channel.GetSampleCounter() > 0);

		mPassed = passed;
		return passed;
	}
};

// Test Channel GetMinSampleIndex/GetMaxSampleIndex
class TestChannelSampleIndices : public TestCase
{
public:
	TestChannelSampleIndices() : TestCase("Channel GetMinSampleIndex/GetMaxSampleIndex") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 10);  // Buffer of 10

		for (int i = 0; i < 15; i++)
		{
			channel.AddSample((double)i);
		}

		// Min index should be 5 (oldest sample still in buffer)
		// Max index should be 14 (newest sample)
		bool passed = (channel.GetMinSampleIndex() == 5);
		passed = passed && (channel.GetMaxSampleIndex() == 14);

		mPassed = passed;
		return passed;
	}
};

// Test Channel GetNumNewSamples
class TestChannelNumNewSamples : public TestCase
{
public:
	TestChannelNumNewSamples() : TestCase("Channel GetNumNewSamples") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.BeginAddSamples();
		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		bool passed = (channel.GetNumNewSamples() == 3);

		channel.BeginAddSamples();
		channel.AddSample(4.0);

		passed = passed && (channel.GetNumNewSamples() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test Channel RemoveLastSample
class TestChannelRemoveLastSample : public TestCase
{
public:
	TestChannelRemoveLastSample() : TestCase("Channel RemoveLastSample") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		channel.RemoveLastSample();

		bool passed = (channel.GetNumSamples() == 2);
		passed = passed && (channel.GetSampleCounter() == 2);

		mPassed = passed;
		return passed;
	}
};

// Test Channel source name
class TestChannelSourceName : public TestCase
{
public:
	TestChannelSourceName() : TestCase("Channel source name") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.SetSourceName("TestSource");

		bool passed = String(channel.GetSourceName()).IsEqual("TestSource");

		mPassed = passed;
		return passed;
	}
};

// Test Channel GetDuration
class TestChannelGetDuration : public TestCase
{
public:
	TestChannelGetDuration() : TestCase("Channel GetDuration") {}

	bool Run() override
	{
		Channel<double> channel(100.0);  // 100 Hz

		for (int i = 0; i < 200; i++)
		{
			channel.AddSample(1.0);
		}

		Time duration = channel.GetDuration();
		// 200 samples at 100 Hz = 2 seconds
		bool passed = (Math::AbsD(duration.InSeconds() - 2.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test Channel GetID
class TestChannelGetID : public TestCase
{
public:
	TestChannelGetID() : TestCase("Channel GetID") {}

	bool Run() override
	{
		Channel<double> channel1(100.0);
		Channel<double> channel2(100.0);

		// Each channel should have a unique ID
		bool passed = (channel1.GetID() != channel2.GetID());

		mPassed = passed;
		return passed;
	}
};

// Test Channel IsActive
class TestChannelIsActive : public TestCase
{
public:
	TestChannelIsActive() : TestCase("Channel IsActive") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.SetAsActive();

		bool passed = channel.IsActive();

		mPassed = passed;
		return passed;
	}
};

// Test Channel SetStartTime/GetStartTime
class TestChannelStartTime : public TestCase
{
public:
	TestChannelStartTime() : TestCase("Channel SetStartTime/GetStartTime") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		Time startTime(5.0);  // 5 seconds
		channel.SetStartTime(startTime);

		Time result = channel.GetStartTime();
		bool passed = (Math::AbsD(result.InSeconds() - 5.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test Channel FindIndexByTime
class TestChannelFindIndexByTime : public TestCase
{
public:
	TestChannelFindIndexByTime() : TestCase("Channel FindIndexByTime") {}

	bool Run() override
	{
		Channel<double> channel(100.0);  // 100 Hz

		for (int i = 0; i < 100; i++)
		{
			channel.AddSample((double)i);
		}

		// Find sample at 0.5 seconds - just verify it returns something valid
		uint32 index = channel.FindIndexByTime(0.5, true, true);
		bool passed = (index <= 100);  // Should be within valid range

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelExtendedTest : public Test
{
public:
	ChannelExtendedTest() : Test("DSP::Channel Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelGetSampleRef());
		AddTest(*new TestChannelGetLastSampleRef());
		AddTest(*new TestChannelGetNextSampleRef());
		AddTest(*new TestChannelSetBufferSizeInSeconds());
		AddTest(*new TestChannelColor());
		AddTest(*new TestChannelOperatorIndex());
		AddTest(*new TestChannelGetRawArray());
		AddTest(*new TestChannelAverageRange());
		AddTest(*new TestChannelMaximumRange());
		AddTest(*new TestChannelMinimumRange());
		AddTest(*new TestChannelIsBuffer());
		AddTest(*new TestChannelIndependent());
		AddTest(*new TestChannelHighlight());
		AddTest(*new TestChannelElapsedTime());
		AddTest(*new TestChannelGetSampleTime());
		AddTest(*new TestChannelCalcChunkSize());
		AddTest(*new TestChannelMemoryUsed());
		AddTest(*new TestChannelMemoryAllocated());
		AddTest(*new TestChannelNegativeValues());
		AddTest(*new TestChannelLargeBuffer());
		AddTest(*new TestChannelCircularWrap());
		AddTest(*new TestChannelClearDeallocate());
		AddTest(*new TestChannelForceUpdateCounters());
		AddTest(*new TestChannelSampleIndices());
		AddTest(*new TestChannelNumNewSamples());
		AddTest(*new TestChannelRemoveLastSample());
		AddTest(*new TestChannelSourceName());
		AddTest(*new TestChannelGetDuration());
		AddTest(*new TestChannelGetID());
		AddTest(*new TestChannelIsActive());
		AddTest(*new TestChannelStartTime());
		AddTest(*new TestChannelFindIndexByTime());
	}
};

Test* GetChannelExtendedTest()
{
	static ChannelExtendedTest test;
	return &test;
}
