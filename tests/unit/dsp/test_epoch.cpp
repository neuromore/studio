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
#include <Engine/DSP/Epoch.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Epoch default construction
class TestEpochConstruction : public TestCase
{
public:
	TestEpochConstruction() : TestCase("Epoch default construction") {}

	bool Run() override
	{
		Epoch epoch;

		bool passed = (!epoch.HasChannel());
		passed = passed && (epoch.GetLength() == 0);
		passed = passed && (epoch.GetWindowFunction() == nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch construction with parameters
class TestEpochConstructionWithParams : public TestCase
{
public:
	TestEpochConstructionWithParams() : TestCase("Epoch construction with parameters") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		Epoch epoch(&channel, 256);

		bool passed = (epoch.HasChannel());
		passed = passed && (epoch.GetLength() == 256);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch SetChannel
class TestEpochSetChannel : public TestCase
{
public:
	TestEpochSetChannel() : TestCase("Epoch SetChannel") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		Epoch epoch;
		epoch.SetChannel(&channel);

		bool passed = (epoch.HasChannel());

		mPassed = passed;
		return passed;
	}
};

// Test Epoch SetLength
class TestEpochSetLength : public TestCase
{
public:
	TestEpochSetLength() : TestCase("Epoch SetLength") {}

	bool Run() override
	{
		Epoch epoch;
		epoch.SetLength(512);

		bool passed = (epoch.GetLength() == 512);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch SetPosition
class TestEpochSetPosition : public TestCase
{
public:
	TestEpochSetPosition() : TestCase("Epoch SetPosition") {}

	bool Run() override
	{
		Epoch epoch;
		epoch.SetPosition(100);

		bool passed = (epoch.GetPosition() == 100);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch SetZeroPaddingEnabled
class TestEpochSetZeroPadding : public TestCase
{
public:
	TestEpochSetZeroPadding() : TestCase("Epoch SetZeroPaddingEnabled") {}

	bool Run() override
	{
		Epoch epoch;
		epoch.SetZeroPaddingEnabled(true);

		// If we got here without crash, setting was successful
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test Epoch statistics with simple data
class TestEpochStatistics : public TestCase
{
public:
	TestEpochStatistics() : TestCase("Epoch statistics with data") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// Add some simple data: 1, 2, 3, 4, 5
		for (int i = 1; i <= 5; i++)
		{
			channel.AddSample(static_cast<double>(i));
		}

		Epoch epoch(&channel, 5);
		epoch.SetPosition(4);

		// Sum = 1+2+3+4+5 = 15
		// Mean = 15/5 = 3
		// Min = 1, Max = 5
		// Range = 5-1 = 4

		bool passed = true;
		double sum = epoch.Sum();
		passed = passed && (Math::AbsD(sum - 15.0) < 0.001);

		double mean = epoch.Mean();
		passed = passed && (Math::AbsD(mean - 3.0) < 0.001);

		double minVal = epoch.Min();
		passed = passed && (Math::AbsD(minVal - 1.0) < 0.001);

		double maxVal = epoch.Max();
		passed = passed && (Math::AbsD(maxVal - 5.0) < 0.001);

		double range = epoch.Range();
		passed = passed && (Math::AbsD(range - 4.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch GetNumSamples
class TestEpochGetNumSamples : public TestCase
{
public:
	TestEpochGetNumSamples() : TestCase("Epoch GetNumSamples") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		for (int i = 0; i < 5; i++)
		{
			channel.AddSample(1.0);
		}

		Epoch epoch(&channel, 5);
		epoch.SetPosition(4);

		bool passed = (epoch.GetNumSamples() == 5);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch GetFirstSample and GetLastSample
class TestEpochFirstLastSample : public TestCase
{
public:
	TestEpochFirstLastSample() : TestCase("Epoch GetFirstSample and GetLastSample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);
		channel.AddSample(4.0);
		channel.AddSample(5.0);

		Epoch epoch(&channel, 5);
		epoch.SetPosition(4);

		bool passed = (Math::AbsD(epoch.GetFirstSample() - 1.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.GetLastSample() - 5.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class EpochTest : public Test
{
public:
	EpochTest() : Test("DSP::Epoch Tests") {}

	void Setup() override
	{
		AddTest(*new TestEpochConstruction());
		AddTest(*new TestEpochConstructionWithParams());
		AddTest(*new TestEpochSetChannel());
		AddTest(*new TestEpochSetLength());
		AddTest(*new TestEpochSetPosition());
		AddTest(*new TestEpochSetZeroPadding());
		AddTest(*new TestEpochStatistics());
		AddTest(*new TestEpochGetNumSamples());
		AddTest(*new TestEpochFirstLastSample());
	}
};

Test* GetEpochTest()
{
	static EpochTest test;
	return &test;
}
