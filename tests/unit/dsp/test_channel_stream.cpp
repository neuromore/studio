/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Channel stream tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Channel.h>
#include <cmath>

using namespace Core;

// Test channel add single sample
class TestChannelAddSingleSample : public TestCase
{
public:
	TestChannelAddSingleSample() : TestCase("Channel add single sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.AddSample(1.0);
		bool passed = (channel.GetNumSamples() == 1);
		mPassed = passed;
		return passed;
	}
};

// Test channel add multiple samples
class TestChannelAddMultipleSamples : public TestCase
{
public:
	TestChannelAddMultipleSamples() : TestCase("Channel add multiple samples") {}

	bool Run() override
	{
		Channel<double> channel;
		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);
		bool passed = (channel.GetNumSamples() == 10);
		mPassed = passed;
		return passed;
	}
};

// Test channel get sample
class TestChannelGetSampleValue : public TestCase
{
public:
	TestChannelGetSampleValue() : TestCase("Channel get sample value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.AddSample(42.0);
		bool passed = (std::fabs(channel.GetSample(0) - 42.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test channel sample order
class TestChannelSampleOrder : public TestCase
{
public:
	TestChannelSampleOrder() : TestCase("Channel sample order") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);
		bool passed = (std::fabs(channel.GetSample(0) - 1.0) < 0.01 &&
		               std::fabs(channel.GetSample(1) - 2.0) < 0.01 &&
		               std::fabs(channel.GetSample(2) - 3.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test channel clear samples
class TestChannelClearSamples : public TestCase
{
public:
	TestChannelClearSamples() : TestCase("Channel clear samples") {}

	bool Run() override
	{
		Channel<double> channel;
		for (int i = 0; i < 5; i++)
			channel.AddSample((double)i);
		channel.Clear();
		bool passed = (channel.GetNumSamples() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test channel last sample
class TestChannelLastSample : public TestCase
{
public:
	TestChannelLastSample() : TestCase("Channel last sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.AddSample(10.0);
		channel.AddSample(20.0);
		channel.AddSample(30.0);
		bool passed = (std::fabs(channel.GetLastSample() - 30.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test channel set sample rate
class TestChannelSetSampleRateValue : public TestCase
{
public:
	TestChannelSetSampleRateValue() : TestCase("Channel set sample rate value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(256.0);
		bool passed = (std::fabs(channel.GetSampleRate() - 256.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test channel sample count after add
class TestChannelSampleCountAfterAdd : public TestCase
{
public:
	TestChannelSampleCountAfterAdd() : TestCase("Channel sample count after add") {}

	bool Run() override
	{
		Channel<double> channel;
		bool passed = (channel.GetNumSamples() == 0);
		channel.AddSample(1.0);
		passed = passed && (channel.GetNumSamples() == 1);
		channel.AddSample(2.0);
		passed = passed && (channel.GetNumSamples() == 2);
		mPassed = passed;
		return passed;
	}
};

// Test channel negative samples
class TestChannelNegativeSamples : public TestCase
{
public:
	TestChannelNegativeSamples() : TestCase("Channel negative samples") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.AddSample(-5.5);
		channel.AddSample(-10.2);
		bool passed = (std::fabs(channel.GetSample(0) - (-5.5)) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test channel zero samples
class TestChannelZeroSamples : public TestCase
{
public:
	TestChannelZeroSamples() : TestCase("Channel zero samples") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.AddSample(0.0);
		channel.AddSample(0.0);
		channel.AddSample(0.0);
		bool passed = (std::fabs(channel.GetSample(1)) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test channel large sample value
class TestChannelLargeSampleValue : public TestCase
{
public:
	TestChannelLargeSampleValue() : TestCase("Channel large sample value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.AddSample(1e10);
		bool passed = (std::fabs(channel.GetSample(0) - 1e10) < 1e5);
		mPassed = passed;
		return passed;
	}
};

// Test channel small sample value
class TestChannelSmallSampleValue : public TestCase
{
public:
	TestChannelSmallSampleValue() : TestCase("Channel small sample value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.AddSample(1e-10);
		bool passed = (std::fabs(channel.GetSample(0) - 1e-10) < 1e-15);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelStreamTest : public Test
{
public:
	ChannelStreamTest() : Test("DSP::Channel Stream") {}

	void Setup() override
	{
		AddTest(*new TestChannelAddSingleSample());
		AddTest(*new TestChannelAddMultipleSamples());
		AddTest(*new TestChannelGetSampleValue());
		AddTest(*new TestChannelSampleOrder());
		AddTest(*new TestChannelClearSamples());
		AddTest(*new TestChannelLastSample());
		AddTest(*new TestChannelSetSampleRateValue());
		AddTest(*new TestChannelSampleCountAfterAdd());
		AddTest(*new TestChannelNegativeSamples());
		AddTest(*new TestChannelZeroSamples());
		AddTest(*new TestChannelLargeSampleValue());
		AddTest(*new TestChannelSmallSampleValue());
	}
};

Test* GetChannelStreamTest()
{
	static ChannelStreamTest test;
	return &test;
}
