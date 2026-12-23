/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** MultiChannel operations tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/MultiChannel.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test multichannel creation
class TestMultiChannelCreation : public TestCase
{
public:
	TestMultiChannelCreation() : TestCase("MultiChannel creation") {}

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
		channel->SetSampleRate(100.0);
		multi.AddChannel(channel);

		bool passed = (multi.GetNumChannels() == 1);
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
		channel->SetSampleRate(256.0);
		multi.AddChannel(channel);

		ChannelBase* retrieved = multi.GetChannel(0);
		bool passed = (retrieved != nullptr);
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
		MultiChannel multi;
		for (int i = 0; i < 5; i++)
		{
			Channel<double>* channel = new Channel<double>();
			channel->SetSampleRate(100.0);
			multi.AddChannel(channel);
		}

		bool passed = (multi.GetNumChannels() == 5);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel is empty check
class TestMultiChannelIsEmptyCheck : public TestCase
{
public:
	TestMultiChannelIsEmptyCheck() : TestCase("MultiChannel is empty check") {}

	bool Run() override
	{
		MultiChannel multi;
		bool wasEmpty = (multi.GetNumChannels() == 0);

		Channel<double>* channel = new Channel<double>();
		multi.AddChannel(channel);
		bool notEmpty = (multi.GetNumChannels() > 0);

		bool passed = wasEmpty && notEmpty;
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

// Test multichannel sample rate consistency
class TestMultiChannelSampleRate : public TestCase
{
public:
	TestMultiChannelSampleRate() : TestCase("MultiChannel sample rate") {}

	bool Run() override
	{
		MultiChannel multi;
		for (int i = 0; i < 3; i++)
		{
			Channel<double>* channel = new Channel<double>();
			channel->SetSampleRate(256.0);
			multi.AddChannel(channel);
		}

		double rate = multi.GetSampleRate();
		bool passed = (std::fabs(rate - 256.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel mixed sample rates
class TestMultiChannelMixedRates : public TestCase
{
public:
	TestMultiChannelMixedRates() : TestCase("MultiChannel mixed rates") {}

	bool Run() override
	{
		MultiChannel multi;

		Channel<double>* channel1 = new Channel<double>();
		channel1->SetSampleRate(100.0);
		multi.AddChannel(channel1);

		Channel<double>* channel2 = new Channel<double>();
		channel2->SetSampleRate(200.0);
		multi.AddChannel(channel2);

		// Should handle mixed rates
		bool passed = (multi.GetNumChannels() == 2);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel channel index validity
class TestMultiChannelIndexValid : public TestCase
{
public:
	TestMultiChannelIndexValid() : TestCase("MultiChannel index valid") {}

	bool Run() override
	{
		MultiChannel multi;
		for (int i = 0; i < 3; i++)
		{
			Channel<double>* channel = new Channel<double>();
			multi.AddChannel(channel);
		}

		bool valid0 = (multi.GetChannel(0) != nullptr);
		bool valid1 = (multi.GetChannel(1) != nullptr);
		bool valid2 = (multi.GetChannel(2) != nullptr);

		bool passed = valid0 && valid1 && valid2;
		mPassed = passed;
		return passed;
	}
};

// Test multichannel empty sample rate
class TestMultiChannelEmptyRate : public TestCase
{
public:
	TestMultiChannelEmptyRate() : TestCase("MultiChannel empty rate") {}

	bool Run() override
	{
		MultiChannel multi;
		double rate = multi.GetSampleRate();
		// Empty multichannel should return 0 sample rate
		bool passed = (rate == 0.0);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel add many channels
class TestMultiChannelAddMany : public TestCase
{
public:
	TestMultiChannelAddMany() : TestCase("MultiChannel add many") {}

	bool Run() override
	{
		MultiChannel multi;
		for (int i = 0; i < 64; i++)
		{
			Channel<double>* channel = new Channel<double>();
			channel->SetSampleRate(100.0);
			multi.AddChannel(channel);
		}

		bool passed = (multi.GetNumChannels() == 64);
		mPassed = passed;
		return passed;
	}
};

// Test multichannel channel data
class TestMultiChannelChannelData : public TestCase
{
public:
	TestMultiChannelChannelData() : TestCase("MultiChannel channel data") {}

	bool Run() override
	{
		MultiChannel multi;
		Channel<double>* channel = new Channel<double>();
		channel->SetSampleRate(100.0);
		for (int i = 0; i < 10; i++)
			channel->AddSample(i * 1.0);
		multi.AddChannel(channel);

		ChannelBase* retrieved = multi.GetChannel(0);
		bool passed = (retrieved != nullptr && retrieved->GetNumSamples() == 10);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MultiChannelOpsTest : public Test
{
public:
	MultiChannelOpsTest() : Test("DSP::MultiChannel Ops") {}

	void Setup() override
	{
		AddTest(*new TestMultiChannelCreation());
		AddTest(*new TestMultiChannelAddChannel());
		AddTest(*new TestMultiChannelGetChannel());
		AddTest(*new TestMultiChannelMultiple());
		AddTest(*new TestMultiChannelIsEmptyCheck());
		AddTest(*new TestMultiChannelClear());
		AddTest(*new TestMultiChannelSampleRate());
		AddTest(*new TestMultiChannelMixedRates());
		AddTest(*new TestMultiChannelIndexValid());
		AddTest(*new TestMultiChannelEmptyRate());
		AddTest(*new TestMultiChannelAddMany());
		AddTest(*new TestMultiChannelChannelData());
	}
};

Test* GetMultiChannelOpsTest()
{
	static MultiChannelOpsTest test;
	return &test;
}
