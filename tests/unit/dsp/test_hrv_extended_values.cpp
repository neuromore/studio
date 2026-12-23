/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Channel extended tests for additional coverage
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <cstring>

using namespace Core;

// Test Channel with double samples
class TestChannelDoubleSamples : public TestCase
{
public:
	TestChannelDoubleSamples() : TestCase("Channel double samples") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 50; i++)
			channel.AddSample(i * 0.1);

		bool passed = (channel.GetNumSamples() == 50);
		mPassed = passed;
		return passed;
	}
};

// Test Channel get sample
class TestChannelGetSample : public TestCase
{
public:
	TestChannelGetSample() : TestCase("Channel get sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		channel.AddSample(1.5);
		channel.AddSample(2.5);
		channel.AddSample(3.5);

		double sample = channel.GetSample(1);
		bool passed = (std::fabs(sample - 2.5) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Channel last sample
class TestChannelLastSample : public TestCase
{
public:
	TestChannelLastSample() : TestCase("Channel last sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(9.99);

		double last = channel.GetLastSample();
		bool passed = (std::fabs(last - 9.99) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Channel sample rate
class TestChannelSampleRate : public TestCase
{
public:
	TestChannelSampleRate() : TestCase("Channel sample rate") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(256.0);

		bool passed = (std::fabs(channel.GetSampleRate() - 256.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Channel clear
class TestChannelClear : public TestCase
{
public:
	TestChannelClear() : TestCase("Channel clear") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 100; i++)
			channel.AddSample(i);

		channel.Clear();
		bool passed = (channel.GetNumSamples() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test Channel buffer size
class TestChannelBufferSize : public TestCase
{
public:
	TestChannelBufferSize() : TestCase("Channel buffer size") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(500);

		uint32 maxSize = channel.GetMaxSampleIndex();
		bool passed = (maxSize > 0);
		mPassed = passed;
		return passed;
	}
};

// Test Channel is empty
class TestChannelIsEmpty : public TestCase
{
public:
	TestChannelIsEmpty() : TestCase("Channel is empty") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		bool wasEmpty = (channel.GetNumSamples() == 0);
		channel.AddSample(1.0);
		bool notEmpty = (channel.GetNumSamples() == 1);

		bool passed = (wasEmpty && notEmpty);
		mPassed = passed;
		return passed;
	}
};

// Test Channel min value
class TestChannelMinValue : public TestCase
{
public:
	TestChannelMinValue() : TestCase("Channel min value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		channel.AddSample(5.0);
		channel.AddSample(2.0);
		channel.AddSample(8.0);
		channel.AddSample(1.5);
		channel.AddSample(10.0);

		double minVal;
		channel.CalculateMinimum(&minVal);
		bool passed = (std::fabs(minVal - 1.5) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Channel max value
class TestChannelMaxValue : public TestCase
{
public:
	TestChannelMaxValue() : TestCase("Channel max value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		channel.AddSample(5.0);
		channel.AddSample(2.0);
		channel.AddSample(8.0);
		channel.AddSample(1.5);
		channel.AddSample(10.0);

		double maxVal;
		channel.CalculateMaximum(&maxVal);
		bool passed = (std::fabs(maxVal - 10.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Channel average
class TestChannelAvgValue : public TestCase
{
public:
	TestChannelAvgValue() : TestCase("Channel average value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		channel.AddSample(2.0);
		channel.AddSample(4.0);
		channel.AddSample(6.0);
		channel.AddSample(8.0);

		double avgVal;
		channel.CalculateAverage(&avgVal);
		bool passed = (std::fabs(avgVal - 5.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Channel with sine wave
class TestChannelSineWave : public TestCase
{
public:
	TestChannelSineWave() : TestCase("Channel sine wave") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 100; i++)
			channel.AddSample(std::sin(2.0 * Math::pi * i / 100.0));

		bool passed = (channel.GetNumSamples() == 100);
		if (passed)
		{
			double sample50 = channel.GetSample(50);
			// sin(pi) should be close to 0
			passed = (std::fabs(sample50) < 0.1);
		}
		mPassed = passed;
		return passed;
	}
};

// Test Channel name
class TestChannelName : public TestCase
{
public:
	TestChannelName() : TestCase("Channel name") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetName("TestChannel");

		bool passed = (strcmp(channel.GetName(), "TestChannel") == 0);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class HRVExtendedValuesTest : public Test
{
public:
	HRVExtendedValuesTest() : Test("DSP::Channel Extended") {}

	void Setup() override
	{
		AddTest(*new TestChannelDoubleSamples());
		AddTest(*new TestChannelGetSample());
		AddTest(*new TestChannelLastSample());
		AddTest(*new TestChannelSampleRate());
		AddTest(*new TestChannelClear());
		AddTest(*new TestChannelBufferSize());
		AddTest(*new TestChannelIsEmpty());
		AddTest(*new TestChannelMinValue());
		AddTest(*new TestChannelMaxValue());
		AddTest(*new TestChannelAvgValue());
		AddTest(*new TestChannelSineWave());
		AddTest(*new TestChannelName());
	}
};

Test* GetHRVExtendedValuesTest()
{
	static HRVExtendedValuesTest test;
	return &test;
}
