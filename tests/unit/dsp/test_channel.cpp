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
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Channel construction and initialization
class TestChannelConstruction : public TestCase
{
public:
	TestChannelConstruction() : TestCase("Channel construction") {}

	bool Run() override
	{
		// Default constructor
		Channel<double>* channel1 = new Channel<double>();
		if (channel1->GetSampleRate() != 0.0 || channel1->GetBufferSize() != 0)
		{
			delete channel1;
			mPassed = false;
			return false;
		}
		delete channel1;

		// Constructor with sample rate
		Channel<double>* channel2 = new Channel<double>(100.0);
		if (channel2->GetSampleRate() != 100.0)
		{
			delete channel2;
			mPassed = false;
			return false;
		}
		delete channel2;

		// Constructor with sample rate and buffer size
		Channel<double>* channel3 = new Channel<double>(100.0, 1000);
		if (channel3->GetSampleRate() != 100.0 || channel3->GetBufferSize() != 1000)
		{
			delete channel3;
			mPassed = false;
			return false;
		}
		delete channel3;

		mPassed = true;
		return true;
	}
};

// Test adding samples
class TestChannelAddSamples : public TestCase
{
public:
	TestChannelAddSamples() : TestCase("Channel AddSample") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		// Add samples
		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		if (channel.GetNumSamples() != 3)
		{
			mPassed = false;
			return false;
		}

		if (channel.GetSampleCounter() != 3)
		{
			mPassed = false;
			return false;
		}

		// Check values
		if (std::fabs(channel.GetSample(0) - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(channel.GetSample(1) - 2.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(channel.GetSample(2) - 3.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test GetLastSample
class TestChannelLastSample : public TestCase
{
public:
	TestChannelLastSample() : TestCase("Channel GetLastSample") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		if (std::fabs(channel.GetLastSample() - 3.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test circular buffer behavior
class TestChannelCircularBuffer : public TestCase
{
public:
	TestChannelCircularBuffer() : TestCase("Channel circular buffer") {}

	bool Run() override
	{
		// Create channel with buffer size of 5
		Channel<double> channel(100.0, 5);

		// Add 5 samples (buffer full)
		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);
		channel.AddSample(4.0);
		channel.AddSample(5.0);

		// Should have 5 samples
		if (channel.GetNumSamples() != 5)
		{
			mPassed = false;
			return false;
		}

		// Add one more (should wrap around)
		channel.AddSample(6.0);

		// Still should have 5 samples
		if (channel.GetNumSamples() != 5)
		{
			mPassed = false;
			return false;
		}

		// Sample counter should be 6
		if (channel.GetSampleCounter() != 6)
		{
			mPassed = false;
			return false;
		}

		// Oldest sample (index 1) should now be 2.0
		// Latest sample (index 5) should be 6.0
		if (std::fabs(channel.GetLastSample() - 6.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Clear
class TestChannelClear : public TestCase
{
public:
	TestChannelClear() : TestCase("Channel Clear") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		channel.Clear();

		if (!channel.IsEmpty())
		{
			mPassed = false;
			return false;
		}

		if (channel.GetNumSamples() != 0)
		{
			mPassed = false;
			return false;
		}

		if (channel.GetSampleCounter() != 0)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test IsEmpty
class TestChannelIsEmpty : public TestCase
{
public:
	TestChannelIsEmpty() : TestCase("Channel IsEmpty") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		if (!channel.IsEmpty())
		{
			mPassed = false;
			return false;
		}

		channel.AddSample(1.0);

		if (channel.IsEmpty())
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test SetBufferSize
class TestChannelSetBufferSize : public TestCase
{
public:
	TestChannelSetBufferSize() : TestCase("Channel SetBufferSize") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.SetBufferSize(100);

		if (channel.GetBufferSize() != 100)
		{
			mPassed = false;
			return false;
		}

		if (!channel.IsBuffer())
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test sample rate operations
class TestChannelSampleRate : public TestCase
{
public:
	TestChannelSampleRate() : TestCase("Channel sample rate") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		if (channel.GetSampleRate() != 100.0)
		{
			mPassed = false;
			return false;
		}

		channel.SetSampleRate(256.0);

		if (channel.GetSampleRate() != 256.0)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test GetDuration
class TestChannelDuration : public TestCase
{
public:
	TestChannelDuration() : TestCase("Channel duration") {}

	bool Run() override
	{
		Channel<double> channel(100.0); // 100 Hz sample rate

		// Add 100 samples = 1 second of data
		for (int i = 0; i < 100; i++)
		{
			channel.AddSample(1.0);
		}

		Core::Time duration = channel.GetDuration();

		// Duration should be approximately 1 second (100 samples / 100 Hz)
		if (std::fabs(duration.InSeconds() - 1.0) > 0.01)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test CalculateAverage
class TestChannelAverage : public TestCase
{
public:
	TestChannelAverage() : TestCase("Channel CalculateAverage") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);
		channel.AddSample(4.0);
		channel.AddSample(5.0);

		double average;
		channel.CalculateAverage(&average);

		// Average should be 3.0
		if (std::fabs(average - 3.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test CalculateMaximum
class TestChannelMaximum : public TestCase
{
public:
	TestChannelMaximum() : TestCase("Channel CalculateMaximum") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(5.0);
		channel.AddSample(3.0);
		channel.AddSample(2.0);

		double maximum;
		channel.CalculateMaximum(&maximum);

		if (std::fabs(maximum - 5.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test CalculateMinimum
class TestChannelMinimum : public TestCase
{
public:
	TestChannelMinimum() : TestCase("Channel CalculateMinimum") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(3.0);
		channel.AddSample(1.0);
		channel.AddSample(5.0);
		channel.AddSample(2.0);

		double minimum;
		channel.CalculateMinimum(&minimum);

		if (std::fabs(minimum - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test channel name operations
class TestChannelName : public TestCase
{
public:
	TestChannelName() : TestCase("Channel name") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.SetName("TestChannel");

		if (!String(channel.GetName()).IsEqual("TestChannel"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test min/max value operations
class TestChannelMinMaxValues : public TestCase
{
public:
	TestChannelMinMaxValues() : TestCase("Channel min/max values") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.SetMinValue(-1.0);
		channel.SetMaxValue(1.0);

		if (std::fabs(channel.GetMinValue() - (-1.0)) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(channel.GetMaxValue() - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test unit string
class TestChannelUnit : public TestCase
{
public:
	TestChannelUnit() : TestCase("Channel unit") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.SetUnit("mV");

		if (!String(channel.GetUnit()).IsEqual("mV"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test IsValidSample
class TestChannelIsValidSample : public TestCase
{
public:
	TestChannelIsValidSample() : TestCase("Channel IsValidSample") {}

	bool Run() override
	{
		Channel<double> channel(100.0);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		// Valid indices
		if (!channel.IsValidSample(0))
		{
			mPassed = false;
			return false;
		}

		if (!channel.IsValidSample(2))
		{
			mPassed = false;
			return false;
		}

		// Invalid index (beyond samples)
		if (channel.IsValidSample(10))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class ChannelTest : public Test
{
public:
	ChannelTest() : Test("DSP::Channel Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelConstruction());
		AddTest(*new TestChannelAddSamples());
		AddTest(*new TestChannelLastSample());
		AddTest(*new TestChannelCircularBuffer());
		AddTest(*new TestChannelClear());
		AddTest(*new TestChannelIsEmpty());
		AddTest(*new TestChannelSetBufferSize());
		AddTest(*new TestChannelSampleRate());
		AddTest(*new TestChannelDuration());
		AddTest(*new TestChannelAverage());
		AddTest(*new TestChannelMaximum());
		AddTest(*new TestChannelMinimum());
		AddTest(*new TestChannelName());
		AddTest(*new TestChannelMinMaxValues());
		AddTest(*new TestChannelUnit());
		AddTest(*new TestChannelIsValidSample());
	}
};

// Export function for test runner
Test* GetChannelTest()
{
	static ChannelTest test;
	return &test;
}
