/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** MultiChannel value tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/MultiChannel.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <cstring>

using namespace Core;

// Test multichannel creation
class TestMultiChannelCreate : public TestCase
{
public:
	TestMultiChannelCreate() : TestCase("MultiChannel creation") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		bool passed = (multiChannel.GetNumChannels() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel add channel
class TestMultiChannelAdd : public TestCase
{
public:
	TestMultiChannelAdd() : TestCase("MultiChannel add channel") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		multiChannel.AddChannel(&channel);

		bool passed = (multiChannel.GetNumChannels() == 1);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel multiple channels
class TestMultiChannelMultiple : public TestCase
{
public:
	TestMultiChannelMultiple() : TestCase("MultiChannel multiple") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> ch1, ch2, ch3;
		ch1.SetSampleRate(100.0);
		ch2.SetSampleRate(100.0);
		ch3.SetSampleRate(100.0);

		multiChannel.AddChannel(&ch1);
		multiChannel.AddChannel(&ch2);
		multiChannel.AddChannel(&ch3);

		bool passed = (multiChannel.GetNumChannels() == 3);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel get channel
class TestMultiChannelGet : public TestCase
{
public:
	TestMultiChannelGet() : TestCase("MultiChannel get channel") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> channel;
		channel.SetSampleRate(256.0);
		channel.SetName("TestChannel");

		multiChannel.AddChannel(&channel);

		ChannelBase* retrieved = multiChannel.GetChannel(0);
		bool passed = (retrieved != nullptr);
		passed = passed && (strcmp(retrieved->GetName(), "TestChannel") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test multichannel clear
class TestMultiChannelClear : public TestCase
{
public:
	TestMultiChannelClear() : TestCase("MultiChannel clear") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> ch1, ch2;
		ch1.SetSampleRate(100.0);
		ch2.SetSampleRate(100.0);

		multiChannel.AddChannel(&ch1);
		multiChannel.AddChannel(&ch2);
		multiChannel.Clear();

		bool passed = (multiChannel.GetNumChannels() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel reset
class TestMultiChannelReset : public TestCase
{
public:
	TestMultiChannelReset() : TestCase("MultiChannel reset") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> ch;
		ch.SetSampleRate(100.0);
		ch.AddSample(1.0);
		ch.AddSample(2.0);

		multiChannel.AddChannel(&ch);
		multiChannel.Reset();

		// Reset clears samples but keeps channels
		bool passed = (multiChannel.GetNumChannels() == 1);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel sample rate
class TestMultiChannelSampleRate : public TestCase
{
public:
	TestMultiChannelSampleRate() : TestCase("MultiChannel sample rate") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> ch1, ch2;
		ch1.SetSampleRate(256.0);
		ch2.SetSampleRate(256.0);

		multiChannel.AddChannel(&ch1);
		multiChannel.AddChannel(&ch2);

		double rate = multiChannel.GetSampleRate();
		bool passed = (std::fabs(rate - 256.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel min value
class TestMultiChannelMinValue : public TestCase
{
public:
	TestMultiChannelMinValue() : TestCase("MultiChannel min value") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> ch;
		ch.SetSampleRate(100.0);
		ch.AddSample(5.0);
		ch.AddSample(-3.0);
		ch.AddSample(10.0);

		multiChannel.AddChannel(&ch);

		double minVal = multiChannel.GetMinValue();
		bool passed = (std::fabs(minVal - (-3.0)) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel max value
class TestMultiChannelMaxValue : public TestCase
{
public:
	TestMultiChannelMaxValue() : TestCase("MultiChannel max value") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> ch;
		ch.SetSampleRate(100.0);
		ch.AddSample(5.0);
		ch.AddSample(-3.0);
		ch.AddSample(10.0);

		multiChannel.AddChannel(&ch);

		double maxVal = multiChannel.GetMaxValue();
		bool passed = (std::fabs(maxVal - 10.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel is buffer
class TestMultiChannelIsBuffer : public TestCase
{
public:
	TestMultiChannelIsBuffer() : TestCase("MultiChannel is buffer") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> ch;
		ch.SetSampleRate(100.0);
		ch.SetBufferSize(500);

		multiChannel.AddChannel(&ch);

		bool passed = multiChannel.IsBuffer();
		mPassed = passed;
		return passed;
	}
};

// Test multichannel memory usage
class TestMultiChannelMemoryUsage : public TestCase
{
public:
	TestMultiChannelMemoryUsage() : TestCase("MultiChannel memory usage") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> ch;
		ch.SetSampleRate(100.0);
		ch.SetBufferSize(1000);

		for (int i = 0; i < 100; i++)
			ch.AddSample(i * 0.1);

		multiChannel.AddChannel(&ch);

		uint32 memUsed = multiChannel.CalculateMemoryUsed(true);
		bool passed = (memUsed > 0);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel data access
class TestMultiChannelData : public TestCase
{
public:
	TestMultiChannelData() : TestCase("MultiChannel data access") {}

	bool Run() override
	{
		MultiChannel multiChannel;
		Channel<double> ch;
		ch.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			ch.AddSample(i * 1.0);

		multiChannel.AddChannel(&ch);

		Channel<double>* retrieved = multiChannel.GetChannel(0)->AsType<double>();
		bool passed = (retrieved->GetNumSamples() == 10);
		passed = passed && (std::fabs(retrieved->GetSample(5) - 5.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MultiChannelValuesTest : public Test
{
public:
	MultiChannelValuesTest() : Test("DSP::MultiChannel Values") {}

	void Setup() override
	{
		AddTest(*new TestMultiChannelCreate());
		AddTest(*new TestMultiChannelAdd());
		AddTest(*new TestMultiChannelMultiple());
		AddTest(*new TestMultiChannelGet());
		AddTest(*new TestMultiChannelClear());
		AddTest(*new TestMultiChannelReset());
		AddTest(*new TestMultiChannelSampleRate());
		AddTest(*new TestMultiChannelMinValue());
		AddTest(*new TestMultiChannelMaxValue());
		AddTest(*new TestMultiChannelIsBuffer());
		AddTest(*new TestMultiChannelMemoryUsage());
		AddTest(*new TestMultiChannelData());
	}
};

Test* GetMultiChannelValuesTest()
{
	static MultiChannelValuesTest test;
	return &test;
}
