/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Epoch operations tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Epoch.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test epoch creation with default
class TestEpochCreationDefault : public TestCase
{
public:
	TestEpochCreationDefault() : TestCase("Epoch creation default") {}

	bool Run() override
	{
		Epoch epoch;
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test epoch creation with channel
class TestEpochCreationChannel : public TestCase
{
public:
	TestEpochCreationChannel() : TestCase("Epoch creation channel") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		Epoch epoch(&channel, 10);
		bool passed = (epoch.GetLength() == 10);
		mPassed = passed;
		return passed;
	}
};

// Test epoch set length
class TestEpochSetLength : public TestCase
{
public:
	TestEpochSetLength() : TestCase("Epoch set length") {}

	bool Run() override
	{
		Epoch epoch;
		epoch.SetLength(200);
		bool passed = (epoch.GetLength() == 200);
		mPassed = passed;
		return passed;
	}
};

// Test epoch set channel
class TestEpochSetChannel : public TestCase
{
public:
	TestEpochSetChannel() : TestCase("Epoch set channel") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		Epoch epoch;
		epoch.SetChannel(&channel);
		bool passed = epoch.HasChannel();
		mPassed = passed;
		return passed;
	}
};

// Test epoch has channel false
class TestEpochHasChannelFalse : public TestCase
{
public:
	TestEpochHasChannelFalse() : TestCase("Epoch has channel false") {}

	bool Run() override
	{
		Epoch epoch;
		bool passed = !epoch.HasChannel();
		mPassed = passed;
		return passed;
	}
};

// Test epoch set position
class TestEpochSetPosition : public TestCase
{
public:
	TestEpochSetPosition() : TestCase("Epoch set position") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		for (int i = 0; i < 20; i++)
			channel.AddSample(i);

		Epoch epoch(&channel, 10);
		epoch.SetPosition(15);
		bool passed = (epoch.GetPosition() == 15);
		mPassed = passed;
		return passed;
	}
};

// Test epoch get sample
class TestEpochGetSample : public TestCase
{
public:
	TestEpochGetSample() : TestCase("Epoch get sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		for (int i = 0; i < 20; i++)
			channel.AddSample((double)i);

		Epoch epoch(&channel, 10);
		epoch.SetPosition(19);  // End of epoch is at sample 19
		// Epoch samples [10, 11, ..., 19]
		double sample = epoch.GetSample(0);  // Should be 10
		bool passed = (std::fabs(sample - 10.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test epoch get last sample
class TestEpochGetLastSample : public TestCase
{
public:
	TestEpochGetLastSample() : TestCase("Epoch get last sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		for (int i = 0; i < 20; i++)
			channel.AddSample((double)i);

		Epoch epoch(&channel, 10);
		epoch.SetPosition(19);
		double sample = epoch.GetLastSample();  // Should be 19
		bool passed = (std::fabs(sample - 19.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test epoch get first sample
class TestEpochGetFirstSample : public TestCase
{
public:
	TestEpochGetFirstSample() : TestCase("Epoch get first sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		for (int i = 0; i < 20; i++)
			channel.AddSample((double)i);

		Epoch epoch(&channel, 10);
		epoch.SetPosition(19);
		double sample = epoch.GetFirstSample();  // Should be 10
		bool passed = (std::fabs(sample - 10.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test epoch mean
class TestEpochMean : public TestCase
{
public:
	TestEpochMean() : TestCase("Epoch mean") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		Epoch epoch(&channel, 10);
		epoch.SetPosition(9);
		double mean = epoch.Mean();  // Mean of 0-9 = 4.5
		bool passed = (std::fabs(mean - 4.5) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test epoch sum
class TestEpochSum : public TestCase
{
public:
	TestEpochSum() : TestCase("Epoch sum") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		Epoch epoch(&channel, 10);
		epoch.SetPosition(9);
		double sum = epoch.Sum();  // Sum of 0-9 = 45
		bool passed = (std::fabs(sum - 45.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test epoch get num samples
class TestEpochGetNumSamples : public TestCase
{
public:
	TestEpochGetNumSamples() : TestCase("Epoch get num samples") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		for (int i = 0; i < 20; i++)
			channel.AddSample((double)i);

		Epoch epoch(&channel, 10);
		epoch.SetPosition(19);
		uint32 numSamples = epoch.GetNumSamples();
		bool passed = (numSamples == 10);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class EpochOperationsTest : public Test
{
public:
	EpochOperationsTest() : Test("DSP::Epoch Ops") {}

	void Setup() override
	{
		AddTest(*new TestEpochCreationDefault());
		AddTest(*new TestEpochCreationChannel());
		AddTest(*new TestEpochSetLength());
		AddTest(*new TestEpochSetChannel());
		AddTest(*new TestEpochHasChannelFalse());
		AddTest(*new TestEpochSetPosition());
		AddTest(*new TestEpochGetSample());
		AddTest(*new TestEpochGetLastSample());
		AddTest(*new TestEpochGetFirstSample());
		AddTest(*new TestEpochMean());
		AddTest(*new TestEpochSum());
		AddTest(*new TestEpochGetNumSamples());
	}
};

Test* GetEpochOperationsTest()
{
	static EpochOperationsTest test;
	return &test;
}
