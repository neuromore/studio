/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** MultiChannel channel management tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/MultiChannel.h>
#include <Engine/DSP/Channel.h>
#include <cmath>

using namespace Core;

// Test multichannel creation
class TestMultiChannelCreationBasic : public TestCase
{
public:
	TestMultiChannelCreationBasic() : TestCase("MultiChannel creation basic") {}

	bool Run() override
	{
		MultiChannel multi;
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test multichannel initial size
class TestMultiChannelInitialSize : public TestCase
{
public:
	TestMultiChannelInitialSize() : TestCase("MultiChannel initial size") {}

	bool Run() override
	{
		MultiChannel multi;
		bool passed = (multi.GetNumChannels() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel add channel
class TestMultiChannelAddChannel : public TestCase
{
public:
	TestMultiChannelAddChannel() : TestCase("MultiChannel add channel") {}

	bool Run() override
	{
		MultiChannel multi;
		Channel<double>* channel = new Channel<double>();
		multi.AddChannel(channel);
		bool passed = (multi.GetNumChannels() == 1);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel add multiple channels
class TestMultiChannelAddMultiple : public TestCase
{
public:
	TestMultiChannelAddMultiple() : TestCase("MultiChannel add multiple") {}

	bool Run() override
	{
		MultiChannel multi;
		for (int i = 0; i < 5; i++)
		{
			Channel<double>* channel = new Channel<double>();
			multi.AddChannel(channel);
		}
		bool passed = (multi.GetNumChannels() == 5);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel get channel
class TestMultiChannelGetChannel : public TestCase
{
public:
	TestMultiChannelGetChannel() : TestCase("MultiChannel get channel") {}

	bool Run() override
	{
		MultiChannel multi;
		Channel<double>* channel = new Channel<double>();
		multi.AddChannel(channel);
		ChannelBase* retrieved = multi.GetChannel(0);
		bool passed = (retrieved != nullptr);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel clear
class TestMultiChannelClearChannels : public TestCase
{
public:
	TestMultiChannelClearChannels() : TestCase("MultiChannel clear channels") {}

	bool Run() override
	{
		MultiChannel multi;
		for (int i = 0; i < 3; i++)
		{
			Channel<double>* channel = new Channel<double>();
			multi.AddChannel(channel);
		}
		multi.Clear();
		bool passed = (multi.GetNumChannels() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel is empty
class TestMultiChannelIsEmpty : public TestCase
{
public:
	TestMultiChannelIsEmpty() : TestCase("MultiChannel is empty") {}

	bool Run() override
	{
		MultiChannel multi;
		bool passed = (multi.GetNumChannels() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel is not empty
class TestMultiChannelIsNotEmpty : public TestCase
{
public:
	TestMultiChannelIsNotEmpty() : TestCase("MultiChannel is not empty") {}

	bool Run() override
	{
		MultiChannel multi;
		Channel<double>* channel = new Channel<double>();
		multi.AddChannel(channel);
		bool passed = (multi.GetNumChannels() > 0);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel channel index 0
class TestMultiChannelIndex0 : public TestCase
{
public:
	TestMultiChannelIndex0() : TestCase("MultiChannel index 0") {}

	bool Run() override
	{
		MultiChannel multi;
		Channel<double>* channel = new Channel<double>();
		multi.AddChannel(channel);
		bool passed = (multi.GetChannel(0) != nullptr);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel channel index 1
class TestMultiChannelIndex1 : public TestCase
{
public:
	TestMultiChannelIndex1() : TestCase("MultiChannel index 1") {}

	bool Run() override
	{
		MultiChannel multi;
		multi.AddChannel(new Channel<double>());
		multi.AddChannel(new Channel<double>());
		bool passed = (multi.GetChannel(1) != nullptr);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel sample rate
class TestMultiChannelSampleRateSet : public TestCase
{
public:
	TestMultiChannelSampleRateSet() : TestCase("MultiChannel sample rate set") {}

	bool Run() override
	{
		MultiChannel multi;
		Channel<double>* channel = new Channel<double>();
		channel->SetSampleRate(256.0);
		multi.AddChannel(channel);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test multichannel with samples
class TestMultiChannelWithSamples : public TestCase
{
public:
	TestMultiChannelWithSamples() : TestCase("MultiChannel with samples") {}

	bool Run() override
	{
		MultiChannel multi;
		Channel<double>* channel = new Channel<double>();
		channel->AddSample(1.0);
		channel->AddSample(2.0);
		multi.AddChannel(channel);
		bool passed = (multi.GetNumChannels() == 1);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MultiChannelChannelsTest : public Test
{
public:
	MultiChannelChannelsTest() : Test("DSP::MultiChannel Channels") {}

	void Setup() override
	{
		AddTest(*new TestMultiChannelCreationBasic());
		AddTest(*new TestMultiChannelInitialSize());
		AddTest(*new TestMultiChannelAddChannel());
		AddTest(*new TestMultiChannelAddMultiple());
		AddTest(*new TestMultiChannelGetChannel());
		AddTest(*new TestMultiChannelClearChannels());
		AddTest(*new TestMultiChannelIsEmpty());
		AddTest(*new TestMultiChannelIsNotEmpty());
		AddTest(*new TestMultiChannelIndex0());
		AddTest(*new TestMultiChannelIndex1());
		AddTest(*new TestMultiChannelSampleRateSet());
		AddTest(*new TestMultiChannelWithSamples());
	}
};

Test* GetMultiChannelChannelsTest()
{
	static MultiChannelChannelsTest test;
	return &test;
}
