/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Channel timing tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Time.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test channel calc sample time
class TestChannelCalcSampleTime : public TestCase
{
public:
	TestChannelCalcSampleTime() : TestCase("Channel calc sample time") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 100; i++)
			channel.AddSample(i);

		// Sample 50 at 100Hz should be at 0.5 seconds
		Time t = channel.GetSampleTime(50);
		bool passed = (std::fabs(t.InSeconds() - 0.5) < 0.1);
		mPassed = passed;
		return passed;
	}
};

// Test channel sample rate
class TestChannelSampleRateSet : public TestCase
{
public:
	TestChannelSampleRateSet() : TestCase("Channel sample rate set") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(256.0);

		bool passed = (std::fabs(channel.GetSampleRate() - 256.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test channel sample duration
class TestChannelSampleDuration : public TestCase
{
public:
	TestChannelSampleDuration() : TestCase("Channel sample duration") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		// At 100Hz, each sample should be 0.01 seconds
		double duration = 1.0 / channel.GetSampleRate();
		bool passed = (std::fabs(duration - 0.01) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test channel latest sample time
class TestChannelLatestSampleTime : public TestCase
{
public:
	TestChannelLatestSampleTime() : TestCase("Channel latest sample time") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 200; i++)
			channel.AddSample(i);

		Time t = channel.GetLastSampleTime();
		bool passed = (std::fabs(t.InSeconds() - 2.0) < 0.1);
		mPassed = passed;
		return passed;
	}
};

// Test channel time range with buffer
class TestChannelTimeRangeBuffer : public TestCase
{
public:
	TestChannelTimeRangeBuffer() : TestCase("Channel time range buffer") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(50);  // 0.5 second buffer

		for (int i = 0; i < 100; i++)
			channel.AddSample(i);

		bool passed = (channel.GetNumSamples() <= 50);
		mPassed = passed;
		return passed;
	}
};

// Test channel zero sample rate
class TestChannelZeroSampleRate : public TestCase
{
public:
	TestChannelZeroSampleRate() : TestCase("Channel zero sample rate") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(0.0);

		// Should handle zero sample rate gracefully
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test channel high sample rate
class TestChannelHighSampleRate : public TestCase
{
public:
	TestChannelHighSampleRate() : TestCase("Channel high sample rate") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(44100.0);  // Audio rate

		bool passed = (std::fabs(channel.GetSampleRate() - 44100.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test channel sample time at zero
class TestChannelSampleTimeZero : public TestCase
{
public:
	TestChannelSampleTimeZero() : TestCase("Channel sample time zero") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.AddSample(1.0);

		Time t = channel.GetSampleTime(0);
		bool passed = (t.InSeconds() >= 0.0);
		mPassed = passed;
		return passed;
	}
};

// Test channel time after clear
class TestChannelTimeAfterClear : public TestCase
{
public:
	TestChannelTimeAfterClear() : TestCase("Channel time after clear") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 100; i++)
			channel.AddSample(i);

		channel.Clear();

		bool passed = channel.IsEmpty();
		mPassed = passed;
		return passed;
	}
};

// Test channel duration calculation
class TestChannelDurationCalc : public TestCase
{
public:
	TestChannelDurationCalc() : TestCase("Channel duration calc") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 300; i++)
			channel.AddSample(i);

		// 300 samples at 100Hz = 3 seconds
		double numSamples = channel.GetNumSamples();
		double duration = numSamples / channel.GetSampleRate();
		bool passed = (std::fabs(duration - 3.0) < 0.1);
		mPassed = passed;
		return passed;
	}
};

// Test channel low sample rate
class TestChannelLowSampleRate : public TestCase
{
public:
	TestChannelLowSampleRate() : TestCase("Channel low sample rate") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(1.0);  // 1 Hz

		for (int i = 0; i < 10; i++)
			channel.AddSample(i);

		// 10 samples at 1Hz = 10 seconds
		double duration = channel.GetNumSamples() / channel.GetSampleRate();
		bool passed = (std::fabs(duration - 10.0) < 0.1);
		mPassed = passed;
		return passed;
	}
};

// Test channel fractional sample rate
class TestChannelFractionalRate : public TestCase
{
public:
	TestChannelFractionalRate() : TestCase("Channel fractional rate") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(128.5);

		bool passed = (std::fabs(channel.GetSampleRate() - 128.5) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelTimingTest : public Test
{
public:
	ChannelTimingTest() : Test("DSP::Channel Timing") {}

	void Setup() override
	{
		AddTest(*new TestChannelCalcSampleTime());
		AddTest(*new TestChannelSampleRateSet());
		AddTest(*new TestChannelSampleDuration());
		AddTest(*new TestChannelLatestSampleTime());
		AddTest(*new TestChannelTimeRangeBuffer());
		AddTest(*new TestChannelZeroSampleRate());
		AddTest(*new TestChannelHighSampleRate());
		AddTest(*new TestChannelSampleTimeZero());
		AddTest(*new TestChannelTimeAfterClear());
		AddTest(*new TestChannelDurationCalc());
		AddTest(*new TestChannelLowSampleRate());
		AddTest(*new TestChannelFractionalRate());
	}
};

Test* GetChannelTimingTest()
{
	static ChannelTimingTest test;
	return &test;
}
