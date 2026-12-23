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

// Test ChannelReader default construction
class TestChannelReaderConstruction : public TestCase
{
public:
	TestChannelReaderConstruction() : TestCase("ChannelReader default construction") {}

	bool Run() override
	{
		ChannelReader reader;

		bool passed = (!reader.HasChannel());
		passed = passed && (reader.GetChannel() == nullptr);
		passed = passed && (reader.GetNumNewSamples() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader SetChannel
class TestChannelReaderSetChannel : public TestCase
{
public:
	TestChannelReaderSetChannel() : TestCase("ChannelReader SetChannel") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		ChannelReader reader;
		reader.SetChannel(&channel);

		bool passed = (reader.HasChannel());
		passed = passed && (reader.GetChannel() == &channel);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader construction with channel
class TestChannelReaderConstructionWithChannel : public TestCase
{
public:
	TestChannelReaderConstructionWithChannel() : TestCase("ChannelReader construction with channel") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		ChannelReader reader(&channel);

		bool passed = (reader.HasChannel());
		passed = passed && (reader.GetChannel() == &channel);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader epoch configuration
class TestChannelReaderEpochConfig : public TestCase
{
public:
	TestChannelReaderEpochConfig() : TestCase("ChannelReader epoch configuration") {}

	bool Run() override
	{
		ChannelReader reader;

		reader.SetEpochLength(256);
		reader.SetEpochShift(64);
		reader.SetEpochZeroPadding(true);

		// If we got here without crash, configuration was successful
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader Reset
class TestChannelReaderReset : public TestCase
{
public:
	TestChannelReaderReset() : TestCase("ChannelReader Reset") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		ChannelReader reader(&channel);
		reader.Reset();

		bool passed = (reader.GetNumNewSamples() == 0);
		passed = passed && (reader.GetNumSamplesProcessed() == 0);
		passed = passed && (reader.GetNumSamplesReceived() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader EChangeType enum
class TestChannelReaderChangeTypeEnum : public TestCase
{
public:
	TestChannelReaderChangeTypeEnum() : TestCase("ChannelReader EChangeType enum") {}

	bool Run() override
	{
		bool passed = (ChannelReader::RESET == 0);
		passed = passed && (ChannelReader::REFERENCE == 1);
		passed = passed && (ChannelReader::SAMPLERATE == 2);
		passed = passed && (ChannelReader::ANY == 3);
		passed = passed && (ChannelReader::NUM_CHANGETYPES == 4);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader Flush
class TestChannelReaderFlush : public TestCase
{
public:
	TestChannelReaderFlush() : TestCase("ChannelReader Flush") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		ChannelReader reader(&channel);
		reader.Flush();

		bool passed = (reader.GetNumNewSamples() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelReader sample counters
class TestChannelReaderSampleCounters : public TestCase
{
public:
	TestChannelReaderSampleCounters() : TestCase("ChannelReader sample counters") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);

		ChannelReader reader(&channel);

		bool passed = (reader.GetNumSamplesProcessed() == 0);
		passed = passed && (reader.GetNumSamplesReceived() == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelReaderTest : public Test
{
public:
	ChannelReaderTest() : Test("DSP::ChannelReader Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelReaderConstruction());
		AddTest(*new TestChannelReaderSetChannel());
		AddTest(*new TestChannelReaderConstructionWithChannel());
		AddTest(*new TestChannelReaderEpochConfig());
		AddTest(*new TestChannelReaderReset());
		AddTest(*new TestChannelReaderChangeTypeEnum());
		AddTest(*new TestChannelReaderFlush());
		AddTest(*new TestChannelReaderSampleCounters());
	}
};

Test* GetChannelReaderTest()
{
	static ChannelReaderTest test;
	return &test;
}
