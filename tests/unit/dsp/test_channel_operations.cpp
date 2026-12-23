/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Channel operations and edge case tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test channel with large sample count
class TestChannelLargeSampleCount : public TestCase
{
public:
	TestChannelLargeSampleCount() : TestCase("Large sample count") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 10000);

		for (int i = 0; i < 5000; i++)
			channel.AddSample(i * 1.0);

		bool passed = (channel.GetNumSamples() == 5000);
		passed = passed && (std::fabs(channel.GetLastSample() - 4999.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test channel wraparound
class TestChannelWraparound : public TestCase
{
public:
	TestChannelWraparound() : TestCase("Buffer wraparound") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 100);  // 100 sample buffer

		// Add more samples than buffer size
		for (int i = 0; i < 250; i++)
			channel.AddSample(i * 1.0);

		// Should only have last 100 samples
		bool passed = (channel.GetNumSamples() == 100);
		passed = passed && (std::fabs(channel.GetLastSample() - 249.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test channel average calculation
class TestChannelAverageOps : public TestCase
{
public:
	TestChannelAverageOps() : TestCase("Calculate average") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 100);

		// Add 1, 2, 3, 4, 5 -> avg = 3
		for (int i = 1; i <= 5; i++)
			channel.AddSample(i * 1.0);

		double avg;
		channel.CalculateAverage(&avg);
		bool passed = (std::fabs(avg - 3.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test channel min/max
class TestChannelMinMaxOps : public TestCase
{
public:
	TestChannelMinMaxOps() : TestCase("Calculate min/max") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 100);

		channel.AddSample(5.0);
		channel.AddSample(-3.0);
		channel.AddSample(10.0);
		channel.AddSample(2.0);
		channel.AddSample(-7.0);

		double min, max;
		channel.CalculateMinimum(&min);
		channel.CalculateMaximum(&max);

		bool passed = (std::fabs(min - (-7.0)) < 0.01);
		passed = passed && (std::fabs(max - 10.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test channel clear
class TestChannelClearOps : public TestCase
{
public:
	TestChannelClearOps() : TestCase("Channel clear") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 100);

		for (int i = 0; i < 50; i++)
			channel.AddSample(i * 1.0);

		channel.Clear();

		bool passed = (channel.GetNumSamples() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test channel sample rate
class TestChannelSampleRateOps : public TestCase
{
public:
	TestChannelSampleRateOps() : TestCase("Sample rate") {}

	bool Run() override
	{
		Channel<double> channel(256.0, 100);

		bool passed = (std::fabs(channel.GetSampleRate() - 256.0) < 0.01);

		channel.SetSampleRate(512.0);
		passed = passed && (std::fabs(channel.GetSampleRate() - 512.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test channel with negative values
class TestChannelNegativeValues : public TestCase
{
public:
	TestChannelNegativeValues() : TestCase("Negative values") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 100);

		for (int i = -10; i <= 10; i++)
			channel.AddSample(i * 1.0);

		double avg;
		channel.CalculateAverage(&avg);
		bool passed = (std::fabs(avg) < 0.01);  // Average should be ~0

		mPassed = passed;
		return passed;
	}
};

// Test channel with very small values
class TestChannelSmallValues : public TestCase
{
public:
	TestChannelSmallValues() : TestCase("Very small values") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 100);

		for (int i = 0; i < 10; i++)
			channel.AddSample(1e-10 * i);

		bool passed = (channel.GetNumSamples() == 10);
		passed = passed && (channel.GetLastSample() < 1e-8);

		mPassed = passed;
		return passed;
	}
};

// Test channel with very large values
class TestChannelLargeValues : public TestCase
{
public:
	TestChannelLargeValues() : TestCase("Very large values") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 100);

		for (int i = 0; i < 10; i++)
			channel.AddSample(1e10 * i);

		bool passed = (channel.GetNumSamples() == 10);
		passed = passed && (channel.GetLastSample() > 1e10);

		mPassed = passed;
		return passed;
	}
};

// Test channel sample access
class TestChannelSampleAccess : public TestCase
{
public:
	TestChannelSampleAccess() : TestCase("Sample access") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 100);

		for (int i = 0; i < 10; i++)
			channel.AddSample(i * 10.0);

		bool passed = true;
		for (int i = 0; i < 10; i++)
		{
			double sample = channel.GetSample(i);
			if (std::fabs(sample - i * 10.0) > 0.01)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test channel buffer size
class TestChannelBufferSizeOps : public TestCase
{
public:
	TestChannelBufferSizeOps() : TestCase("Buffer size") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 500);

		bool passed = (channel.GetBufferSize() == 500);

		mPassed = passed;
		return passed;
	}
};

// Test channel GetFirst/GetLast
class TestChannelFirstLastOps : public TestCase
{
public:
	TestChannelFirstLastOps() : TestCase("First and last sample") {}

	bool Run() override
	{
		Channel<double> channel(100.0, 100);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);
		channel.AddSample(4.0);
		channel.AddSample(5.0);

		bool passed = (std::fabs(channel.GetSample(0) - 1.0) < 0.01);
		passed = passed && (std::fabs(channel.GetLastSample() - 5.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelOperationsTest : public Test
{
public:
	ChannelOperationsTest() : Test("DSP::Channel Operations") {}

	void Setup() override
	{
		AddTest(*new TestChannelLargeSampleCount());
		AddTest(*new TestChannelWraparound());
		AddTest(*new TestChannelAverageOps());
		AddTest(*new TestChannelMinMaxOps());
		AddTest(*new TestChannelClearOps());
		AddTest(*new TestChannelSampleRateOps());
		AddTest(*new TestChannelNegativeValues());
		AddTest(*new TestChannelSmallValues());
		AddTest(*new TestChannelLargeValues());
		AddTest(*new TestChannelSampleAccess());
		AddTest(*new TestChannelBufferSizeOps());
		AddTest(*new TestChannelFirstLastOps());
	}
};

Test* GetChannelOperationsTest()
{
	static ChannelOperationsTest test;
	return &test;
}
