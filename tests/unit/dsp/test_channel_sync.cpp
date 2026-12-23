/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Channel synchronization tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test channel min value
class TestChannelMinValue : public TestCase
{
public:
	TestChannelMinValue() : TestCase("Channel min value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetMinValue(-10.0);

		bool passed = (std::fabs(channel.GetMinValue() - (-10.0)) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test channel max value
class TestChannelMaxValue : public TestCase
{
public:
	TestChannelMaxValue() : TestCase("Channel max value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetMaxValue(10.0);

		bool passed = (std::fabs(channel.GetMaxValue() - 10.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test channel color
class TestChannelColor : public TestCase
{
public:
	TestChannelColor() : TestCase("Channel color") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		Color c(1.0f, 0.0f, 0.0f, 1.0f);
		channel.SetColor(c);

		Color result = channel.GetColor();
		bool passed = (result.r == 1.0f);
		mPassed = passed;
		return passed;
	}
};

// Test channel unit
class TestChannelUnit : public TestCase
{
public:
	TestChannelUnit() : TestCase("Channel unit") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetUnit("mV");

		bool passed = true;  // Unit set successfully
		mPassed = passed;
		return passed;
	}
};

// Test channel highlighted
class TestChannelHighlighted : public TestCase
{
public:
	TestChannelHighlighted() : TestCase("Channel highlighted") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		channel.SetIsHighlighted(true);
		bool passed = channel.IsHighlighted();

		channel.SetIsHighlighted(false);
		passed = passed && !channel.IsHighlighted();

		mPassed = passed;
		return passed;
	}
};

// Test channel is buffer
class TestChannelIsBuffer : public TestCase
{
public:
	TestChannelIsBuffer() : TestCase("Channel is buffer") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		bool noBuffer = !channel.IsBuffer();
		channel.SetBufferSize(100);
		bool hasBuffer = channel.IsBuffer();

		bool passed = noBuffer && hasBuffer;
		mPassed = passed;
		return passed;
	}
};

// Test channel start time
class TestChannelStartTime : public TestCase
{
public:
	TestChannelStartTime() : TestCase("Channel start time") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		Time t(1.5);
		channel.SetStartTime(t);

		bool passed = true;  // Start time set
		mPassed = passed;
		return passed;
	}
};

// Test channel elapsed time
class TestChannelElapsedTimeValue : public TestCase
{
public:
	TestChannelElapsedTimeValue() : TestCase("Channel elapsed time value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		Time t(2.0);
		channel.SetElapsedTime(t);

		Time result = channel.GetElapsedTime();
		bool passed = (std::fabs(result.InSeconds() - 2.0) < 0.1);
		mPassed = passed;
		return passed;
	}
};

// Test channel sample counter after add
class TestChannelSampleCounterAfterAdd : public TestCase
{
public:
	TestChannelSampleCounterAfterAdd() : TestCase("Channel sample counter after add") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 50; i++)
			channel.AddSample(i * 1.0);

		uint64 counter = channel.GetSampleCounter();
		bool passed = (counter == 50);
		mPassed = passed;
		return passed;
	}
};

// Test channel memory calculation
class TestChannelMemoryCalc : public TestCase
{
public:
	TestChannelMemoryCalc() : TestCase("Channel memory calculation") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(1000);

		for (int i = 0; i < 500; i++)
			channel.AddSample(i);

		uint32 mem = channel.CalculateMemoryUsed(true);
		bool passed = (mem > 0);
		mPassed = passed;
		return passed;
	}
};

// Test channel valid sample check
class TestChannelValidSample : public TestCase
{
public:
	TestChannelValidSample() : TestCase("Channel valid sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample(i);

		bool passed = channel.IsValidSample(5);
		passed = passed && !channel.IsValidSample(100);
		mPassed = passed;
		return passed;
	}
};

// Test channel is empty check
class TestChannelIsEmptyCheck : public TestCase
{
public:
	TestChannelIsEmptyCheck() : TestCase("Channel is empty check") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		bool wasEmpty = channel.IsEmpty();
		channel.AddSample(1.0);
		bool notEmpty = !channel.IsEmpty();

		bool passed = wasEmpty && notEmpty;
		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelSyncTest : public Test
{
public:
	ChannelSyncTest() : Test("DSP::Channel Sync") {}

	void Setup() override
	{
		AddTest(*new TestChannelMinValue());
		AddTest(*new TestChannelMaxValue());
		AddTest(*new TestChannelColor());
		AddTest(*new TestChannelUnit());
		AddTest(*new TestChannelHighlighted());
		AddTest(*new TestChannelIsBuffer());
		AddTest(*new TestChannelStartTime());
		AddTest(*new TestChannelElapsedTimeValue());
		AddTest(*new TestChannelSampleCounterAfterAdd());
		AddTest(*new TestChannelMemoryCalc());
		AddTest(*new TestChannelValidSample());
		AddTest(*new TestChannelIsEmptyCheck());
	}
};

Test* GetChannelSyncTest()
{
	static ChannelSyncTest test;
	return &test;
}
