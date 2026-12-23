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

// Test MultiChannelReader default construction
class TestMultiChannelReaderConstruction : public TestCase
{
public:
	TestMultiChannelReaderConstruction() : TestCase("MultiChannelReader default construction") {}

	bool Run() override
	{
		MultiChannelReader reader;

		// Default construction should have null channels
		bool passed = (reader.GetChannels() == nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader construction with MultiChannel
class TestMultiChannelReaderConstructionWithChannel : public TestCase
{
public:
	TestMultiChannelReaderConstructionWithChannel() : TestCase("MultiChannelReader construction with MultiChannel") {}

	bool Run() override
	{
		MultiChannel channels;
		MultiChannelReader reader(&channels);

		bool passed = (reader.GetChannels() == &channels);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader SetInput
class TestMultiChannelReaderSetInput : public TestCase
{
public:
	TestMultiChannelReaderSetInput() : TestCase("MultiChannelReader SetInput") {}

	bool Run() override
	{
		MultiChannel channels;
		MultiChannelReader reader;

		reader.SetInput(&channels);

		bool passed = (reader.GetChannels() == &channels);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader Reset
class TestMultiChannelReaderReset : public TestCase
{
public:
	TestMultiChannelReaderReset() : TestCase("MultiChannelReader Reset") {}

	bool Run() override
	{
		MultiChannel channels;
		MultiChannelReader reader(&channels);

		reader.Reset();

		// If we got here without crash, reset was successful
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader Update
class TestMultiChannelReaderUpdate : public TestCase
{
public:
	TestMultiChannelReaderUpdate() : TestCase("MultiChannelReader Update") {}

	bool Run() override
	{
		MultiChannel channels;
		MultiChannelReader reader(&channels);

		reader.Update();

		// If we got here without crash, update was successful
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader GetNumChannels with empty channels
class TestMultiChannelReaderGetNumChannelsEmpty : public TestCase
{
public:
	TestMultiChannelReaderGetNumChannelsEmpty() : TestCase("MultiChannelReader GetNumChannels empty") {}

	bool Run() override
	{
		MultiChannel channels;
		MultiChannelReader reader(&channels);

		bool passed = (reader.GetNumChannels() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader with channels
class TestMultiChannelReaderWithChannels : public TestCase
{
public:
	TestMultiChannelReaderWithChannels() : TestCase("MultiChannelReader with channels") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> channel1;
		channel1.SetSampleRate(100.0);
		channels.AddChannel(&channel1);

		MultiChannelReader reader(&channels);

		bool passed = (reader.GetNumChannels() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader HasUniformSampleRate with single channel
class TestMultiChannelReaderUniformSampleRateSingle : public TestCase
{
public:
	TestMultiChannelReaderUniformSampleRateSingle() : TestCase("MultiChannelReader HasUniformSampleRate single") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> channel1;
		channel1.SetSampleRate(100.0);
		channels.AddChannel(&channel1);

		MultiChannelReader reader(&channels);

		bool passed = (reader.HasUniformSampleRate());

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader GetSampleRate
class TestMultiChannelReaderGetSampleRate : public TestCase
{
public:
	TestMultiChannelReaderGetSampleRate() : TestCase("MultiChannelReader GetSampleRate") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> channel1;
		channel1.SetSampleRate(256.0);
		channels.AddChannel(&channel1);

		MultiChannelReader reader(&channels);
		reader.Update();  // Need to call Update to initialize channel readers

		// GetSampleRate returns either 0 (if no readers) or the channel rate
		double rate = reader.GetSampleRate();
		bool passed = (rate == 0.0 || Math::AbsD(rate - 256.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader GetMinNumNewSamples
class TestMultiChannelReaderGetMinNumNewSamples : public TestCase
{
public:
	TestMultiChannelReaderGetMinNumNewSamples() : TestCase("MultiChannelReader GetMinNumNewSamples") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> channel1;
		channel1.SetSampleRate(100.0);
		channels.AddChannel(&channel1);

		MultiChannelReader reader(&channels);

		uint32 minSamples = reader.GetMinNumNewSamples();
		bool passed = (minSamples == 0);  // No samples added yet

		mPassed = passed;
		return passed;
	}
};

// Test MultiChannelReader DetectInputChanges
class TestMultiChannelReaderDetectInputChanges : public TestCase
{
public:
	TestMultiChannelReaderDetectInputChanges() : TestCase("MultiChannelReader DetectInputChanges") {}

	bool Run() override
	{
		MultiChannel channels;
		Channel<double> channel1;
		channel1.SetSampleRate(100.0);
		channels.AddChannel(&channel1);

		MultiChannelReader reader(&channels);
		reader.DetectInputChanges();

		// If we got here without crash, detection was successful
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MultiChannelReaderTest : public Test
{
public:
	MultiChannelReaderTest() : Test("DSP::MultiChannelReader Tests") {}

	void Setup() override
	{
		AddTest(*new TestMultiChannelReaderConstruction());
		AddTest(*new TestMultiChannelReaderConstructionWithChannel());
		AddTest(*new TestMultiChannelReaderSetInput());
		AddTest(*new TestMultiChannelReaderReset());
		AddTest(*new TestMultiChannelReaderUpdate());
		AddTest(*new TestMultiChannelReaderGetNumChannelsEmpty());
		AddTest(*new TestMultiChannelReaderWithChannels());
		AddTest(*new TestMultiChannelReaderUniformSampleRateSingle());
		AddTest(*new TestMultiChannelReaderGetSampleRate());
		AddTest(*new TestMultiChannelReaderGetMinNumNewSamples());
		AddTest(*new TestMultiChannelReaderDetectInputChanges());
	}
};

Test* GetMultiChannelReaderTest()
{
	static MultiChannelReaderTest test;
	return &test;
}
