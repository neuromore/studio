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

// include required headers
#include <Engine/Core/Test.h>
#include <Engine/DSP/MultiChannel.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test basic MultiChannel construction and channel addition
class TestMultiChannelConstruction : public TestCase
{
public:
	TestMultiChannelConstruction() : TestCase("MultiChannel construction") {}

	bool Run() override
	{
		MultiChannel mc;

		// Test empty multichannel
		if (mc.GetNumChannels() != 0)
		{
			mPassed = false;
			return false;
		}

		// Add a channel
		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		mc.AddChannel(ch1);

		if (mc.GetNumChannels() != 1)
		{
			delete ch1;
			mPassed = false;
			return false;
		}

		// Verify we can get the channel back
		if (mc.GetChannel(0) != ch1)
		{
			delete ch1;
			mPassed = false;
			return false;
		}

		delete ch1;
		mPassed = true;
		return true;
	}
};

// Test adding multiple channels
class TestMultiChannelAddMultiple : public TestCase
{
public:
	TestMultiChannelAddMultiple() : TestCase("MultiChannel add multiple channels") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);
		Channel<double>* ch3 = new Channel<double>(100.0, 100);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);
		mc.AddChannel(ch3);

		bool passed = (mc.GetNumChannels() == 3 &&
		               mc.GetChannel(0) == ch1 &&
		               mc.GetChannel(1) == ch2 &&
		               mc.GetChannel(2) == ch3);

		delete ch1;
		delete ch2;
		delete ch3;

		mPassed = passed;
		return passed;
	}
};

// Test Clear functionality
class TestMultiChannelClear : public TestCase
{
public:
	TestMultiChannelClear() : TestCase("MultiChannel Clear") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		mc.Clear();

		bool passed = (mc.GetNumChannels() == 0);

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test GetSampleRate (should return sample rate of first channel)
class TestMultiChannelSampleRate : public TestCase
{
public:
	TestMultiChannelSampleRate() : TestCase("MultiChannel GetSampleRate") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(250.0, 100);
		Channel<double>* ch2 = new Channel<double>(250.0, 100);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		bool passed = Math::AbsD(mc.GetSampleRate() - 250.0) < 0.0001;

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test Reset functionality
class TestMultiChannelReset : public TestCase
{
public:
	TestMultiChannelReset() : TestCase("MultiChannel Reset") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		// Add samples
		ch1->AddSample(5.0);
		ch2->AddSample(10.0);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		// Reset all channels
		mc.Reset();

		bool passed = (ch1->GetNumSamples() == 0 && ch2->GetNumSamples() == 0);

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test SetBufferSize across all channels
class TestMultiChannelSetBufferSize : public TestCase
{
public:
	TestMultiChannelSetBufferSize() : TestCase("MultiChannel SetBufferSize") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 200);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		mc.SetBufferSize(500);

		bool passed = (ch1->GetBufferSize() == 500 && ch2->GetBufferSize() == 500);

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test GetMinBufferSize
class TestMultiChannelMinBufferSize : public TestCase
{
public:
	TestMultiChannelMinBufferSize() : TestCase("MultiChannel GetMinBufferSize") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 50);
		Channel<double>* ch3 = new Channel<double>(100.0, 200);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);
		mc.AddChannel(ch3);

		bool passed = (mc.GetMinBufferSize() == 50);

		delete ch1;
		delete ch2;
		delete ch3;

		mPassed = passed;
		return passed;
	}
};

// Test AddMultiChannel (adding one multichannel to another)
class TestMultiChannelAddMultiChannel : public TestCase
{
public:
	TestMultiChannelAddMultiChannel() : TestCase("MultiChannel AddMultiChannel") {}

	bool Run() override
	{
		MultiChannel mc1;
		MultiChannel mc2;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);
		Channel<double>* ch3 = new Channel<double>(100.0, 100);

		mc1.AddChannel(ch1);
		mc1.AddChannel(ch2);

		mc2.AddChannel(ch3);

		mc1.AddMultiChannel(&mc2);

		bool passed = (mc1.GetNumChannels() == 3 &&
		               mc1.GetChannel(0) == ch1 &&
		               mc1.GetChannel(1) == ch2 &&
		               mc1.GetChannel(2) == ch3);

		delete ch1;
		delete ch2;
		delete ch3;

		mPassed = passed;
		return passed;
	}
};

// Test SetMultiChannel (replacing channels)
class TestMultiChannelSetMultiChannel : public TestCase
{
public:
	TestMultiChannelSetMultiChannel() : TestCase("MultiChannel SetMultiChannel") {}

	bool Run() override
	{
		MultiChannel mc1;
		MultiChannel mc2;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);
		Channel<double>* ch3 = new Channel<double>(100.0, 100);

		mc1.AddChannel(ch1);
		mc1.AddChannel(ch2);

		mc2.AddChannel(ch3);

		mc1.SetMultiChannel(&mc2);

		bool passed = (mc1.GetNumChannels() == 1 &&
		               mc1.GetChannel(0) == ch3);

		delete ch1;
		delete ch2;
		delete ch3;

		mPassed = passed;
		return passed;
	}
};

// Test GetMinValue across all channels
class TestMultiChannelMinValue : public TestCase
{
public:
	TestMultiChannelMinValue() : TestCase("MultiChannel GetMinValue") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		ch1->SetMinValue(5.0);
		ch1->SetMaxValue(10.0);

		ch2->SetMinValue(2.0);  // Minimum value
		ch2->SetMaxValue(8.0);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		bool passed = Math::AbsD(mc.GetMinValue() - 2.0) < 0.0001;

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test GetMaxValue across all channels
class TestMultiChannelMaxValue : public TestCase
{
public:
	TestMultiChannelMaxValue() : TestCase("MultiChannel GetMaxValue") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		ch1->SetMinValue(5.0);
		ch1->SetMaxValue(10.0);

		ch2->SetMinValue(2.0);
		ch2->SetMaxValue(15.0);  // Maximum value

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		bool passed = Math::AbsD(mc.GetMaxValue() - 15.0) < 0.0001;

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test GetChannels array accessor
class TestMultiChannelGetChannels : public TestCase
{
public:
	TestMultiChannelGetChannels() : TestCase("MultiChannel GetChannels array") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		const Core::Array<ChannelBase*>& channels = mc.GetChannels();

		bool passed = (channels.Size() == 2 &&
		               channels[0] == ch1 &&
		               channels[1] == ch2);

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MultiChannelTest : public Test
{
public:
	MultiChannelTest() : Test("DSP::MultiChannel Tests") {}

	void Setup() override
	{
		AddTest(*new TestMultiChannelConstruction());
		AddTest(*new TestMultiChannelAddMultiple());
		AddTest(*new TestMultiChannelClear());
		AddTest(*new TestMultiChannelSampleRate());
		AddTest(*new TestMultiChannelReset());
		AddTest(*new TestMultiChannelSetBufferSize());
		AddTest(*new TestMultiChannelMinBufferSize());
		AddTest(*new TestMultiChannelAddMultiChannel());
		AddTest(*new TestMultiChannelSetMultiChannel());
		AddTest(*new TestMultiChannelMinValue());
		AddTest(*new TestMultiChannelMaxValue());
		AddTest(*new TestMultiChannelGetChannels());
	}
};

// Export function for test runner
Test* GetMultiChannelTest()
{
	static MultiChannelTest test;
	return &test;
}
