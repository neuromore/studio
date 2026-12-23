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
#include <Engine/DSP/MultiChannelReader.h>
#include <Engine/DSP/MultiChannel.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test MultiChannelReader with multiple channels
class TestMultiChannelReaderMultipleChannels : public TestCase
{
public:
	TestMultiChannelReaderMultipleChannels() : TestCase("MultiChannelReader multiple channels") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1, ch2, ch3;
		ch1.SetSampleRate(100.0);
		ch2.SetSampleRate(100.0);
		ch3.SetSampleRate(100.0);

		channels.AddChannel(&ch1);
		channels.AddChannel(&ch2);
		channels.AddChannel(&ch3);

		MultiChannelReader reader(&channels);

		bool passed = (reader.GetNumChannels() == 3);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader GetChannel
class TestMultiChannelReaderGetChannel : public TestCase
{
public:
	TestMultiChannelReaderGetChannel() : TestCase("MultiChannelReader GetChannel") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1, ch2;
		ch1.SetSampleRate(100.0);
		ch2.SetSampleRate(100.0);

		channels.AddChannel(&ch1);
		channels.AddChannel(&ch2);

		MultiChannelReader reader(&channels);
		reader.DetectInputChanges();  // Must call this to populate readers

		ChannelBase* retrieved = reader.GetChannel(0);
		bool passed = (retrieved == &ch1);

		retrieved = reader.GetChannel(1);
		passed = passed && (retrieved == &ch2);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader GetReader
class TestMultiChannelReaderGetReader : public TestCase
{
public:
	TestMultiChannelReaderGetReader() : TestCase("MultiChannelReader GetReader") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1;
		ch1.SetSampleRate(100.0);
		channels.AddChannel(&ch1);

		MultiChannelReader reader(&channels);
		reader.DetectInputChanges();  // Must call this to populate readers
		reader.Update();

		ChannelReader* chReader = reader.GetReader(0);
		bool passed = (chReader != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader FindReader
class TestMultiChannelReaderFindReader : public TestCase
{
public:
	TestMultiChannelReaderFindReader() : TestCase("MultiChannelReader FindReader") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1;
		ch1.SetSampleRate(100.0);
		channels.AddChannel(&ch1);

		MultiChannelReader reader(&channels);
		reader.DetectInputChanges();  // Must call this to populate readers
		reader.Update();

		ChannelReader* chReader = reader.FindReader(&ch1);
		bool passed = (chReader != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader Start
class TestMultiChannelReaderStart : public TestCase
{
public:
	TestMultiChannelReaderStart() : TestCase("MultiChannelReader Start") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1;
		ch1.SetSampleRate(100.0);
		channels.AddChannel(&ch1);

		MultiChannelReader reader(&channels);
		reader.Start(Time(0.5));
		reader.Update();

		// If we got here without crash, start was successful
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader Advance
class TestMultiChannelReaderAdvance : public TestCase
{
public:
	TestMultiChannelReaderAdvance() : TestCase("MultiChannelReader Advance") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1;
		ch1.SetSampleRate(100.0);

		for (int i = 0; i < 20; i++)
			ch1.AddSample(i * 1.0);

		channels.AddChannel(&ch1);

		MultiChannelReader reader(&channels);
		reader.Update();

		reader.Advance(5);

		// If we got here without crash, advance was successful
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader Flush
class TestMultiChannelReaderFlush : public TestCase
{
public:
	TestMultiChannelReaderFlush() : TestCase("MultiChannelReader Flush") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1;
		ch1.SetSampleRate(100.0);

		for (int i = 0; i < 20; i++)
			ch1.AddSample(i * 1.0);

		channels.AddChannel(&ch1);

		MultiChannelReader reader(&channels);
		reader.Update();

		reader.Flush();

		bool passed = (reader.GetMinNumNewSamples() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader Flush independent
class TestMultiChannelReaderFlushIndependent : public TestCase
{
public:
	TestMultiChannelReaderFlushIndependent() : TestCase("MultiChannelReader Flush independent") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1, ch2;
		ch1.SetSampleRate(100.0);
		ch2.SetSampleRate(100.0);

		for (int i = 0; i < 20; i++)
		{
			ch1.AddSample(i * 1.0);
			ch2.AddSample(i * 2.0);
		}

		channels.AddChannel(&ch1);
		channels.AddChannel(&ch2);

		MultiChannelReader reader(&channels);
		reader.Update();

		reader.Flush(true);  // Independent flush

		bool passed = (reader.GetMinNumNewSamples() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader HasUniformSampleRate with different rates
class TestMultiChannelReaderNonUniformSampleRate : public TestCase
{
public:
	TestMultiChannelReaderNonUniformSampleRate() : TestCase("MultiChannelReader non-uniform sample rate") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1, ch2;
		ch1.SetSampleRate(100.0);
		ch2.SetSampleRate(200.0);  // Different rate

		channels.AddChannel(&ch1);
		channels.AddChannel(&ch2);

		MultiChannelReader reader(&channels);
		reader.DetectInputChanges();  // Must call this to populate readers

		bool passed = (!reader.HasUniformSampleRate());

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader HasInputChanged
class TestMultiChannelReaderHasInputChanged : public TestCase
{
public:
	TestMultiChannelReaderHasInputChanged() : TestCase("MultiChannelReader HasInputChanged") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1;
		ch1.SetSampleRate(100.0);
		channels.AddChannel(&ch1);

		MultiChannelReader reader(&channels);
		reader.Update();

		// Check different change types
		reader.HasInputChanged(ChannelReader::RESET);
		reader.HasInputChanged(ChannelReader::REFERENCE);
		reader.HasInputChanged(ChannelReader::SAMPLERATE);
		reader.HasInputChanged(ChannelReader::ANY);

		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader FindMinLastSampleTime
class TestMultiChannelReaderFindMinLastSampleTime : public TestCase
{
public:
	TestMultiChannelReaderFindMinLastSampleTime() : TestCase("MultiChannelReader FindMinLastSampleTime") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1, ch2;
		ch1.SetSampleRate(100.0);
		ch2.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
		{
			ch1.AddSample(i * 1.0);
			ch2.AddSample(i * 2.0);
		}

		channels.AddChannel(&ch1);
		channels.AddChannel(&ch2);

		MultiChannelReader reader(&channels);
		reader.Update();

		Time minTime = reader.FindMinLastSampleTime();
		bool passed = (minTime.InSeconds() >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader FindMaxLastSampleTime
class TestMultiChannelReaderFindMaxLastSampleTime : public TestCase
{
public:
	TestMultiChannelReaderFindMaxLastSampleTime() : TestCase("MultiChannelReader FindMaxLastSampleTime") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1, ch2;
		ch1.SetSampleRate(100.0);
		ch2.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
		{
			ch1.AddSample(i * 1.0);
			ch2.AddSample(i * 2.0);
		}

		channels.AddChannel(&ch1);
		channels.AddChannel(&ch2);

		MultiChannelReader reader(&channels);
		reader.Update();

		Time maxTime = reader.FindMaxLastSampleTime();
		bool passed = (maxTime.InSeconds() >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader CalcReaderSyncOffset
class TestMultiChannelReaderCalcReaderSyncOffset : public TestCase
{
public:
	TestMultiChannelReaderCalcReaderSyncOffset() : TestCase("MultiChannelReader CalcReaderSyncOffset") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1, ch2;
		ch1.SetSampleRate(100.0);
		ch2.SetSampleRate(100.0);

		for (int i = 0; i < 10; i++)
		{
			ch1.AddSample(i * 1.0);
			ch2.AddSample(i * 2.0);
		}

		channels.AddChannel(&ch1);
		channels.AddChannel(&ch2);

		MultiChannelReader reader(&channels);
		reader.Update();

		Time syncOffset = reader.CalcReaderSyncOffset();
		bool passed = true;  // Just verify it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader multiple updates
class TestMultiChannelReaderMultipleUpdates : public TestCase
{
public:
	TestMultiChannelReaderMultipleUpdates() : TestCase("MultiChannelReader multiple updates") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> ch1;
		ch1.SetSampleRate(100.0);
		channels.AddChannel(&ch1);

		MultiChannelReader reader(&channels);

		bool passed = true;
		for (int batch = 0; batch < 10; batch++)
		{
			for (int i = 0; i < 5; i++)
				ch1.AddSample(batch * 5.0 + i);

			reader.Update();
			reader.Flush();
		}

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader with many channels
class TestMultiChannelReaderManyChannels : public TestCase
{
public:
	TestMultiChannelReaderManyChannels() : TestCase("MultiChannelReader many channels") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> chArray[16];

		for (int i = 0; i < 16; i++)
		{
			chArray[i].SetSampleRate(100.0);
			for (int j = 0; j < 10; j++)
				chArray[i].AddSample(i * 10.0 + j);
			channels.AddChannel(&chArray[i]);
		}

		MultiChannelReader reader(&channels);
		reader.Update();

		bool passed = (reader.GetNumChannels() == 16);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader input change
class TestMultiChannelReaderInputChange : public TestCase
{
public:
	TestMultiChannelReaderInputChange() : TestCase("MultiChannelReader input change") {}

	bool Run() override
	{
		MultiChannel channels1;
		Channel<double> ch1;
		ch1.SetSampleRate(100.0);
		channels1.AddChannel(&ch1);

		MultiChannel channels2;
		Channel<double> ch2;
		ch2.SetSampleRate(200.0);
		channels2.AddChannel(&ch2);

		MultiChannelReader reader(&channels1);
		reader.Update();

		reader.SetInput(&channels2);
		reader.Update();

		bool passed = (reader.GetChannels() == &channels2);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MultiChannelReaderExtendedTest : public Test
{
public:
	MultiChannelReaderExtendedTest() : Test("DSP::MultiChannelReader Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestMultiChannelReaderMultipleChannels());
		AddTest(*new TestMultiChannelReaderGetChannel());
		AddTest(*new TestMultiChannelReaderGetReader());
		AddTest(*new TestMultiChannelReaderFindReader());
		AddTest(*new TestMultiChannelReaderStart());
		AddTest(*new TestMultiChannelReaderAdvance());
		AddTest(*new TestMultiChannelReaderFlush());
		AddTest(*new TestMultiChannelReaderFlushIndependent());
		AddTest(*new TestMultiChannelReaderNonUniformSampleRate());
		AddTest(*new TestMultiChannelReaderHasInputChanged());
		AddTest(*new TestMultiChannelReaderFindMinLastSampleTime());
		AddTest(*new TestMultiChannelReaderFindMaxLastSampleTime());
		AddTest(*new TestMultiChannelReaderCalcReaderSyncOffset());
		AddTest(*new TestMultiChannelReaderMultipleUpdates());
		AddTest(*new TestMultiChannelReaderManyChannels());
		AddTest(*new TestMultiChannelReaderInputChange());
	}
};

Test* GetMultiChannelReaderExtendedTest()
{
	static MultiChannelReaderExtendedTest test;
	return &test;
}
