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
#include <Engine/DSP/MultiChannel.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test MultiChannel IsBuffer
class TestMultiChannelIsBuffer : public TestCase
{
public:
	TestMultiChannelIsBuffer() : TestCase("MultiChannel IsBuffer") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		bool passed = mc.IsBuffer();

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel GetType
class TestMultiChannelGetType : public TestCase
{
public:
	TestMultiChannelGetType() : TestCase("MultiChannel GetType") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch = new Channel<double>(100.0, 100);
		mc.AddChannel(ch);

		uint32 type = mc.GetType();
		bool passed = (type == Channel<double>::TYPE_ID);

		delete ch;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel IsActive
class TestMultiChannelIsActive : public TestCase
{
public:
	TestMultiChannelIsActive() : TestCase("MultiChannel IsActive") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch = new Channel<double>(100.0, 100);
		ch->AddSample(1.0);
		ch->SetAsActive();  // Mark as active
		mc.AddChannel(ch);

		bool passed = mc.IsActive();

		delete ch;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel IsHighlighted
class TestMultiChannelIsHighlighted : public TestCase
{
public:
	TestMultiChannelIsHighlighted() : TestCase("MultiChannel IsHighlighted") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch = new Channel<double>(100.0, 100);
		mc.AddChannel(ch);

		// Should not be highlighted by default
		bool passed = !mc.IsHighlighted();

		delete ch;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel SetBufferSizeInSeconds
class TestMultiChannelBufferSeconds : public TestCase
{
public:
	TestMultiChannelBufferSeconds() : TestCase("MultiChannel SetBufferSizeInSeconds") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		mc.SetBufferSizeInSeconds(2.0);  // 2 seconds = 200 samples at 100 Hz

		bool passed = (ch1->GetBufferSize() == 200);
		passed = passed && (ch2->GetBufferSize() == 200);

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel IsCompatible
class TestMultiChannelCompatible : public TestCase
{
public:
	TestMultiChannelCompatible() : TestCase("MultiChannel IsCompatible") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		mc.AddChannel(ch1);

		// Same type and sample rate should be compatible
		bool passed = mc.IsCompatible(ch2);

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel CalculateMemoryUsed
class TestMultiChannelMemoryUsed : public TestCase
{
public:
	TestMultiChannelMemoryUsed() : TestCase("MultiChannel CalculateMemoryUsed") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		for (int i = 0; i < 50; i++)
		{
			ch1->AddSample((double)i);
			ch2->AddSample((double)i);
		}

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		uint32 memUsed = mc.CalculateMemoryUsed();
		bool passed = (memUsed > 0);

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel CalculateMemoryAllocated
class TestMultiChannelMemoryAllocated : public TestCase
{
public:
	TestMultiChannelMemoryAllocated() : TestCase("MultiChannel CalculateMemoryAllocated") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		uint32 memAlloc = mc.CalculateMemoryAllocated();
		bool passed = (memAlloc > 0);

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel GetMinValue edge case
class TestMultiChannelMinValueEdge : public TestCase
{
public:
	TestMultiChannelMinValueEdge() : TestCase("MultiChannel GetMinValue edge") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);
		Channel<double>* ch3 = new Channel<double>(100.0, 100);

		ch1->SetMinValue(-100.0);
		ch2->SetMinValue(-50.0);
		ch3->SetMinValue(-200.0);  // Minimum

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);
		mc.AddChannel(ch3);

		bool passed = (Math::AbsD(mc.GetMinValue() - (-200.0)) < 0.0001);

		delete ch1;
		delete ch2;
		delete ch3;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel GetMaxValue edge case
class TestMultiChannelMaxValueEdge : public TestCase
{
public:
	TestMultiChannelMaxValueEdge() : TestCase("MultiChannel GetMaxValue edge") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);
		Channel<double>* ch3 = new Channel<double>(100.0, 100);

		ch1->SetMaxValue(100.0);
		ch2->SetMaxValue(200.0);  // Maximum
		ch3->SetMaxValue(50.0);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);
		mc.AddChannel(ch3);

		bool passed = (Math::AbsD(mc.GetMaxValue() - 200.0) < 0.0001);

		delete ch1;
		delete ch2;
		delete ch3;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel with many channels
class TestMultiChannelManyChannels : public TestCase
{
public:
	TestMultiChannelManyChannels() : TestCase("MultiChannel many channels") {}

	bool Run() override
	{
		MultiChannel mc;

		const int numChannels = 32;
		Array<Channel<double>*> channels;

		for (int i = 0; i < numChannels; i++)
		{
			Channel<double>* ch = new Channel<double>(100.0, 100);
			channels.Add(ch);
			mc.AddChannel(ch);
		}

		bool passed = (mc.GetNumChannels() == (uint32)numChannels);

		for (int i = 0; i < numChannels; i++)
		{
			passed = passed && (mc.GetChannel(i) == channels[i]);
		}

		for (int i = 0; i < numChannels; i++)
		{
			delete channels[i];
		}

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel with spectrum channels
class TestMultiChannelSpectrum : public TestCase
{
public:
	TestMultiChannelSpectrum() : TestCase("MultiChannel with spectrum channels") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<Spectrum>* specCh = new Channel<Spectrum>(100.0, 10);

		mc.AddChannel(specCh);

		bool passed = (mc.GetNumChannels() == 1);
		passed = passed && (mc.GetChannel(0) == specCh);

		delete specCh;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel Reset with samples
class TestMultiChannelResetSamples : public TestCase
{
public:
	TestMultiChannelResetSamples() : TestCase("MultiChannel Reset with samples") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0);
		Channel<double>* ch2 = new Channel<double>(100.0);

		for (int i = 0; i < 50; i++)
		{
			ch1->AddSample((double)i);
			ch2->AddSample((double)i * 2);
		}

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		mc.Reset();

		bool passed = (ch1->GetNumSamples() == 0);
		passed = passed && (ch2->GetNumSamples() == 0);
		passed = passed && ch1->IsEmpty();
		passed = passed && ch2->IsEmpty();

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel GetMinBufferSize with varied sizes
class TestMultiChannelMinBufferVaried : public TestCase
{
public:
	TestMultiChannelMinBufferVaried() : TestCase("MultiChannel GetMinBufferSize varied") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 50);
		Channel<double>* ch2 = new Channel<double>(100.0, 25);
		Channel<double>* ch3 = new Channel<double>(100.0, 100);
		Channel<double>* ch4 = new Channel<double>(100.0, 75);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);
		mc.AddChannel(ch3);
		mc.AddChannel(ch4);

		bool passed = (mc.GetMinBufferSize() == 25);

		delete ch1;
		delete ch2;
		delete ch3;
		delete ch4;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel after Clear
class TestMultiChannelAfterClear : public TestCase
{
public:
	TestMultiChannelAfterClear() : TestCase("MultiChannel after Clear") {}

	bool Run() override
	{
		MultiChannel mc;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);

		mc.AddChannel(ch1);
		mc.AddChannel(ch2);

		mc.Clear();

		bool passed = (mc.GetNumChannels() == 0);

		// Can add channels again after clear
		mc.AddChannel(ch1);
		passed = passed && (mc.GetNumChannels() == 1);

		delete ch1;
		delete ch2;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel SetMultiChannel replaces
class TestMultiChannelSetReplace : public TestCase
{
public:
	TestMultiChannelSetReplace() : TestCase("MultiChannel SetMultiChannel replaces") {}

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

		// SetMultiChannel should replace all channels
		mc1.SetMultiChannel(&mc2);

		bool passed = (mc1.GetNumChannels() == 1);
		passed = passed && (mc1.GetChannel(0) == ch3);

		delete ch1;
		delete ch2;
		delete ch3;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannel AddMultiChannel appends
class TestMultiChannelAddAppend : public TestCase
{
public:
	TestMultiChannelAddAppend() : TestCase("MultiChannel AddMultiChannel appends") {}

	bool Run() override
	{
		MultiChannel mc1;
		MultiChannel mc2;

		Channel<double>* ch1 = new Channel<double>(100.0, 100);
		Channel<double>* ch2 = new Channel<double>(100.0, 100);
		Channel<double>* ch3 = new Channel<double>(100.0, 100);
		Channel<double>* ch4 = new Channel<double>(100.0, 100);

		mc1.AddChannel(ch1);
		mc1.AddChannel(ch2);

		mc2.AddChannel(ch3);
		mc2.AddChannel(ch4);

		mc1.AddMultiChannel(&mc2);

		bool passed = (mc1.GetNumChannels() == 4);
		passed = passed && (mc1.GetChannel(0) == ch1);
		passed = passed && (mc1.GetChannel(3) == ch4);

		delete ch1;
		delete ch2;
		delete ch3;
		delete ch4;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MultiChannelExtendedTest : public Test
{
public:
	MultiChannelExtendedTest() : Test("DSP::MultiChannel Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestMultiChannelIsBuffer());
		AddTest(*new TestMultiChannelGetType());
		AddTest(*new TestMultiChannelIsActive());
		AddTest(*new TestMultiChannelIsHighlighted());
		AddTest(*new TestMultiChannelBufferSeconds());
		AddTest(*new TestMultiChannelCompatible());
		AddTest(*new TestMultiChannelMemoryUsed());
		AddTest(*new TestMultiChannelMemoryAllocated());
		AddTest(*new TestMultiChannelMinValueEdge());
		AddTest(*new TestMultiChannelMaxValueEdge());
		AddTest(*new TestMultiChannelManyChannels());
		AddTest(*new TestMultiChannelSpectrum());
		AddTest(*new TestMultiChannelResetSamples());
		AddTest(*new TestMultiChannelMinBufferVaried());
		AddTest(*new TestMultiChannelAfterClear());
		AddTest(*new TestMultiChannelSetReplace());
		AddTest(*new TestMultiChannelAddAppend());
	}
};

Test* GetMultiChannelExtendedTest()
{
	static MultiChannelExtendedTest test;
	return &test;
}
