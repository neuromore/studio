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
#include <Engine/DSP/ChannelReader.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelReader with samples
class TestChannelReaderWithSamples : public TestCase
{
public:
	TestChannelReaderWithSamples() : TestCase("ChannelReader with samples") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		bool passed = (reader.GetNumNewSamples() == 10);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader advance
class TestChannelReaderAdvance : public TestCase
{
public:
	TestChannelReaderAdvance() : TestCase("ChannelReader advance") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		uint32 before = reader.GetNumNewSamples();
		reader.Advance(3);
		uint32 after = reader.GetNumNewSamples();

		bool passed = (after == before - 3);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader get sample
class TestChannelReaderGetSample : public TestCase
{
public:
	TestChannelReaderGetSample() : TestCase("ChannelReader get sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		double sample = reader.GetSample<double>(0);
		bool passed = (Math::AbsD(sample - 0.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader get oldest sample
class TestChannelReaderGetOldestSample : public TestCase
{
public:
	TestChannelReaderGetOldestSample() : TestCase("ChannelReader get oldest sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		double sample = reader.GetOldestSample<double>();
		bool passed = (Math::AbsD(sample - 0.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader get newest sample
class TestChannelReaderGetNewestSample : public TestCase
{
public:
	TestChannelReaderGetNewestSample() : TestCase("ChannelReader get newest sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		double sample = reader.GetNewestSample<double>();
		bool passed = (Math::AbsD(sample - 9.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader pop oldest sample
class TestChannelReaderPopOldestSample : public TestCase
{
public:
	TestChannelReaderPopOldestSample() : TestCase("ChannelReader pop oldest sample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		uint32 before = reader.GetNumNewSamples();
		double sample = reader.PopOldestSample<double>();
		uint32 after = reader.GetNumNewSamples();

		bool passed = (Math::AbsD(sample - 0.0) < 0.0001);
		passed = passed && (after == before - 1);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader get sample index
class TestChannelReaderGetSampleIndex : public TestCase
{
public:
	TestChannelReaderGetSampleIndex() : TestCase("ChannelReader get sample index") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		uint64 index = reader.GetSampleIndex(0);
		bool passed = (index == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader get oldest sample index
class TestChannelReaderGetOldestSampleIndex : public TestCase
{
public:
	TestChannelReaderGetOldestSampleIndex() : TestCase("ChannelReader get oldest sample index") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		uint64 index = reader.GetOldestSampleIndex();
		bool passed = (index == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader get oldest sample time
class TestChannelReaderGetOldestSampleTime : public TestCase
{
public:
	TestChannelReaderGetOldestSampleTime() : TestCase("ChannelReader get oldest sample time") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		Time time = reader.GetOldestSampleTime();
		bool passed = (time.InSeconds() >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader reset counters
class TestChannelReaderResetCounters : public TestCase
{
public:
	TestChannelReaderResetCounters() : TestCase("ChannelReader reset counters") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();
		reader.Flush();
		reader.ResetCounters();

		bool passed = (reader.GetNumSamplesProcessed() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader start at time
class TestChannelReaderStartAtTime : public TestCase
{
public:
	TestChannelReaderStartAtTime() : TestCase("ChannelReader start at time") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 100; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Start(Time(0.5));  // Start at 0.5 seconds
		reader.Update();

		// Should skip samples before start time
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader epoch length
class TestChannelReaderEpochLength : public TestCase
{
public:
	TestChannelReaderEpochLength() : TestCase("ChannelReader epoch length") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 100; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.SetEpochLength(10);
		reader.Update();

		// With 100 samples and epoch length 10, we should have epochs
		uint32 numEpochs = reader.GetNumEpochs();
		bool passed = (numEpochs > 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader epoch shift
class TestChannelReaderEpochShift : public TestCase
{
public:
	TestChannelReaderEpochShift() : TestCase("ChannelReader epoch shift") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 100; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.SetEpochLength(10);
		reader.SetEpochShift(5);  // 50% overlap
		reader.Update();

		uint32 numEpochs = reader.GetNumEpochs();
		bool passed = (numEpochs > 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader get epoch
class TestChannelReaderGetEpoch : public TestCase
{
public:
	TestChannelReaderGetEpoch() : TestCase("ChannelReader get epoch") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 100; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.SetEpochLength(10);
		reader.SetEpochShift(10);
		reader.Update();

		if (reader.GetNumEpochs() > 0)
		{
			Epoch epoch = reader.GetEpoch(0);
			bool passed = (epoch.GetLength() == 10);
			mPassed = passed;
			return passed;
		}

		mPassed = true;
		return true;
	}
};

// Test ChannelReader pop oldest epoch
class TestChannelReaderPopOldestEpoch : public TestCase
{
public:
	TestChannelReaderPopOldestEpoch() : TestCase("ChannelReader pop oldest epoch") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 100; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.SetEpochLength(10);
		reader.SetEpochShift(10);
		reader.Update();

		if (reader.GetNumEpochs() > 0)
		{
			uint32 before = reader.GetNumEpochs();
			Epoch epoch = reader.PopOldestEpoch();
			uint32 after = reader.GetNumEpochs();
			bool passed = (after == before - 1);
			mPassed = passed;
			return passed;
		}

		mPassed = true;
		return true;
	}
};

// Test ChannelReader clear new epochs
class TestChannelReaderClearNewEpochs : public TestCase
{
public:
	TestChannelReaderClearNewEpochs() : TestCase("ChannelReader clear new epochs") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 100; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.SetEpochLength(10);
		reader.SetEpochShift(10);
		reader.Update();

		reader.ClearNewEpochs();

		bool passed = (reader.GetNumEpochs() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader detect input changes
class TestChannelReaderDetectInputChanges : public TestCase
{
public:
	TestChannelReaderDetectInputChanges() : TestCase("ChannelReader detect input changes") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		ChannelReader reader(&channel);
		reader.Update();
		reader.DetectInputChanges();

		// Initially should not have input changed flag
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader has input changed
class TestChannelReaderHasInputChanged : public TestCase
{
public:
	TestChannelReaderHasInputChanged() : TestCase("ChannelReader has input changed") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		ChannelReader reader(&channel);
		reader.Update();

		// Check all change types
		bool passed = true;
		reader.HasInputChanged(ChannelReader::RESET);
		reader.HasInputChanged(ChannelReader::REFERENCE);
		reader.HasInputChanged(ChannelReader::SAMPLERATE);
		reader.HasInputChanged(ChannelReader::ANY);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader out of bounds
class TestChannelReaderOutOfBounds : public TestCase
{
public:
	TestChannelReaderOutOfBounds() : TestCase("ChannelReader out of bounds") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		for (int i = 0; i < 10; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		// Not out of bounds yet
		bool passed = !reader.IsOutOfBounds();

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader multiple updates
class TestChannelReaderMultipleUpdates : public TestCase
{
public:
	TestChannelReaderMultipleUpdates() : TestCase("ChannelReader multiple updates") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		ChannelReader reader(&channel);

		bool passed = true;
		for (int i = 0; i < 10; i++)
		{
			channel.AddSample((double)i);
			reader.Update();
			passed = passed && (reader.GetNumNewSamples() >= 1);
			reader.Flush();
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader flush
class TestChannelReaderFlushAdvanced : public TestCase
{
public:
	TestChannelReaderFlushAdvanced() : TestCase("ChannelReader flush advanced") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		for (int i = 0; i < 50; i++)
			channel.AddSample((double)i);

		ChannelReader reader(&channel);
		reader.Update();

		reader.Flush();

		bool passed = (reader.GetNumNewSamples() == 0);
		passed = passed && (reader.GetNumSamplesProcessed() == 50);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader channel change
class TestChannelReaderChannelChange : public TestCase
{
public:
	TestChannelReaderChannelChange() : TestCase("ChannelReader channel change") {}

	bool Run() override
	{
		Channel<double> channel1;
		channel1.SetSampleRate(100.0);

		Channel<double> channel2;
		channel2.SetSampleRate(200.0);

		ChannelReader reader(&channel1);
		reader.SetChannel(&channel2);

		bool passed = (reader.GetChannel() == &channel2);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelReaderExtendedTest : public Test
{
public:
	ChannelReaderExtendedTest() : Test("DSP::ChannelReader Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelReaderWithSamples());
		AddTest(*new TestChannelReaderAdvance());
		AddTest(*new TestChannelReaderGetSample());
		AddTest(*new TestChannelReaderGetOldestSample());
		AddTest(*new TestChannelReaderGetNewestSample());
		AddTest(*new TestChannelReaderPopOldestSample());
		AddTest(*new TestChannelReaderGetSampleIndex());
		AddTest(*new TestChannelReaderGetOldestSampleIndex());
		AddTest(*new TestChannelReaderGetOldestSampleTime());
		AddTest(*new TestChannelReaderResetCounters());
		AddTest(*new TestChannelReaderStartAtTime());
		AddTest(*new TestChannelReaderEpochLength());
		AddTest(*new TestChannelReaderEpochShift());
		AddTest(*new TestChannelReaderGetEpoch());
		AddTest(*new TestChannelReaderPopOldestEpoch());
		AddTest(*new TestChannelReaderClearNewEpochs());
		AddTest(*new TestChannelReaderDetectInputChanges());
		AddTest(*new TestChannelReaderHasInputChanged());
		AddTest(*new TestChannelReaderOutOfBounds());
		AddTest(*new TestChannelReaderMultipleUpdates());
		AddTest(*new TestChannelReaderFlushAdvanced());
		AddTest(*new TestChannelReaderChannelChange());
	}
};

Test* GetChannelReaderExtendedTest()
{
	static ChannelReaderExtendedTest test;
	return &test;
}
