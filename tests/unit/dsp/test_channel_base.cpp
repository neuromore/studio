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
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelBase default construction (via Channel<double>)
class TestChannelBaseConstruction : public TestCase
{
public:
	TestChannelBaseConstruction() : TestCase("ChannelBase default construction") {}

	bool Run() override
	{
		Channel<double> channel;

		bool passed = (channel.GetNumSamples() == 0);
		passed = passed && (channel.IsEmpty());
		passed = passed && (channel.GetSampleCounter() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase SetName/GetName
class TestChannelBaseName : public TestCase
{
public:
	TestChannelBaseName() : TestCase("ChannelBase SetName/GetName") {}

	bool Run() override
	{
		Channel<double> channel;

		channel.SetName("TestChannel");

		bool passed = (String(channel.GetName()) == "TestChannel");

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase SetSampleRate/GetSampleRate
class TestChannelBaseSampleRate : public TestCase
{
public:
	TestChannelBaseSampleRate() : TestCase("ChannelBase SetSampleRate/GetSampleRate") {}

	bool Run() override
	{
		Channel<double> channel;

		channel.SetSampleRate(256.0);

		bool passed = (Math::AbsD(channel.GetSampleRate() - 256.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase SetMinValue/SetMaxValue
class TestChannelBaseMinMax : public TestCase
{
public:
	TestChannelBaseMinMax() : TestCase("ChannelBase SetMinValue/SetMaxValue") {}

	bool Run() override
	{
		Channel<double> channel;

		channel.SetMinValue(-1.0);
		channel.SetMaxValue(1.0);

		bool passed = (Math::AbsD(channel.GetMinValue() - (-1.0)) < 0.001);
		passed = passed && (Math::AbsD(channel.GetMaxValue() - 1.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase SetUnit/GetUnit
class TestChannelBaseUnit : public TestCase
{
public:
	TestChannelBaseUnit() : TestCase("ChannelBase SetUnit/GetUnit") {}

	bool Run() override
	{
		Channel<double> channel;

		channel.SetUnit("mV");

		bool passed = (String(channel.GetUnit()) == "mV");

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase SetColor/GetColor
class TestChannelBaseColor : public TestCase
{
public:
	TestChannelBaseColor() : TestCase("ChannelBase SetColor/GetColor") {}

	bool Run() override
	{
		Channel<double> channel;

		Color testColor(1.0f, 0.5f, 0.25f, 1.0f);
		channel.SetColor(testColor);

		Color& result = channel.GetColor();

		bool passed = (Math::Abs(result.r - 1.0f) < 0.001f);
		passed = passed && (Math::Abs(result.g - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(result.b - 0.25f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase IsHighlighted
class TestChannelBaseHighlighted : public TestCase
{
public:
	TestChannelBaseHighlighted() : TestCase("ChannelBase IsHighlighted") {}

	bool Run() override
	{
		Channel<double> channel;

		bool passed = (!channel.IsHighlighted());

		channel.SetIsHighlighted(true);
		passed = passed && (channel.IsHighlighted());

		channel.SetIsHighlighted(false);
		passed = passed && (!channel.IsHighlighted());

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase IsIndependent
class TestChannelBaseIndependent : public TestCase
{
public:
	TestChannelBaseIndependent() : TestCase("ChannelBase IsIndependent") {}

	bool Run() override
	{
		Channel<double> channel;

		channel.SetIndependent(true);
		bool passed = (channel.IsIndependent());

		channel.SetIndependent(false);
		passed = passed && (!channel.IsIndependent());

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase GetID
class TestChannelBaseGetID : public TestCase
{
public:
	TestChannelBaseGetID() : TestCase("ChannelBase GetID") {}

	bool Run() override
	{
		Channel<double> channel1;
		Channel<double> channel2;

		// Each channel should have a unique ID
		bool passed = (channel1.GetID() != channel2.GetID());

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase SetSourceName/GetSourceName
class TestChannelBaseSourceName : public TestCase
{
public:
	TestChannelBaseSourceName() : TestCase("ChannelBase SetSourceName/GetSourceName") {}

	bool Run() override
	{
		Channel<double> channel;

		channel.SetSourceName("EEG.Channel1");

		bool passed = (String(channel.GetSourceName()) == "EEG.Channel1");

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase Reset
class TestChannelBaseReset : public TestCase
{
public:
	TestChannelBaseReset() : TestCase("ChannelBase Reset") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		// Add some samples
		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		bool passed = (channel.GetNumSamples() == 3);

		channel.Reset();

		passed = passed && (channel.GetNumSamples() == 0);
		passed = passed && (channel.IsEmpty());

		mPassed = passed;
		return passed;
	}
};

// Test ChannelBase IsBuffer
class TestChannelBaseIsBuffer : public TestCase
{
public:
	TestChannelBaseIsBuffer() : TestCase("ChannelBase IsBuffer") {}

	bool Run() override
	{
		Channel<double> channel;

		bool passed = (!channel.IsBuffer());

		channel.SetBufferSize(100);
		passed = passed && (channel.IsBuffer());
		passed = passed && (channel.GetBufferSize() == 100);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelBaseTest : public Test
{
public:
	ChannelBaseTest() : Test("DSP::ChannelBase Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelBaseConstruction());
		AddTest(*new TestChannelBaseName());
		AddTest(*new TestChannelBaseSampleRate());
		AddTest(*new TestChannelBaseMinMax());
		AddTest(*new TestChannelBaseUnit());
		AddTest(*new TestChannelBaseColor());
		AddTest(*new TestChannelBaseHighlighted());
		AddTest(*new TestChannelBaseIndependent());
		AddTest(*new TestChannelBaseGetID());
		AddTest(*new TestChannelBaseSourceName());
		AddTest(*new TestChannelBaseReset());
		AddTest(*new TestChannelBaseIsBuffer());
	}
};

Test* GetChannelBaseTest()
{
	static ChannelBaseTest test;
	return &test;
}
