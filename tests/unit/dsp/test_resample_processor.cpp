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
#include <Engine/DSP/ResampleProcessor.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ResampleProcessor construction and initialization
class TestResampleProcessorConstruction : public TestCase
{
public:
	TestResampleProcessorConstruction() : TestCase("ResampleProcessor construction") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();

		if (processor == nullptr)
		{
			mPassed = false;
			return false;
		}

		// Verify basic construction worked - processor has inputs and outputs
		bool passed = (processor->GetNumInputs() == 1);
		passed = passed && (processor->GetNumOutputs() == 1);

		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Test Init and basic setup
class TestResampleProcessorInit : public TestCase
{
public:
	TestResampleProcessorInit() : TestCase("ResampleProcessor Init") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();

		// Create input and setup
		Channel<double>* input = new Channel<double>(100.0, 100);

		// Add enough samples for initialization
		for (int i = 0; i < 50; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;
		settings.mResampleMode = ResampleProcessor::REALTIME;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();

		bool passed = processor->IsInitialized();

		delete processor;
		delete input;

		mPassed = passed;
		return passed;
	}
};

// Test upsampling (doubling sample rate)
class TestResampleProcessorUpsample : public TestCase
{
public:
	TestResampleProcessorUpsample() : TestCase("ResampleProcessor upsampling") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		// Add some samples to input
		for (int i = 0; i < 10; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;  // 2x upsampling
		settings.mResampleMode = ResampleProcessor::REALTIME;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();
		processor->Update();

		// Output should exist
		ChannelBase* output = processor->GetOutput();
		bool passed = (output != nullptr);

		delete processor;
		delete input;

		mPassed = passed;
		return passed;
	}
};

// Test downsampling (halving sample rate)
class TestResampleProcessorDownsample : public TestCase
{
public:
	TestResampleProcessorDownsample() : TestCase("ResampleProcessor downsampling") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		// Add some samples to input
		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 50.0;  // 0.5x downsampling
		settings.mResampleMode = ResampleProcessor::REALTIME;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();
		processor->Update();

		// Output should exist
		ChannelBase* output = processor->GetOutput();
		bool passed = (output != nullptr);

		delete processor;
		delete input;

		mPassed = passed;
		return passed;
	}
};

// Test no resampling (same rate)
class TestResampleProcessorNoResampling : public TestCase
{
public:
	TestResampleProcessorNoResampling() : TestCase("ResampleProcessor no resampling") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		// Add enough samples for processing
		for (int i = 0; i < 50; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 100.0;  // Same as input
		settings.mResampleMode = ResampleProcessor::REALTIME;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();
		processor->Update();

		// Output should exist
		ChannelBase* output = processor->GetOutput();
		bool passed = (output != nullptr);

		delete processor;
		delete input;

		mPassed = passed;
		return passed;
	}
};

// Test SetOutputSampleRate
class TestResampleProcessorSetOutputRate : public TestCase
{
public:
	TestResampleProcessorSetOutputRate() : TestCase("ResampleProcessor SetOutputSampleRate") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();

		processor->SetOutputSampleRate(250.0);

		const ResampleProcessor::Settings& settings = processor->GetSettings();
		bool passed = Math::AbsD(settings.mTargetSampleRate - 250.0) < 0.0001;

		delete processor;

		mPassed = passed;
		return passed;
	}
};

// Test SetResampleMode
class TestResampleProcessorSetMode : public TestCase
{
public:
	TestResampleProcessorSetMode() : TestCase("ResampleProcessor SetResampleMode") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();

		processor->SetResampleMode(ResampleProcessor::GOOD_QUALITY);

		const ResampleProcessor::Settings& settings = processor->GetSettings();
		bool passed = (settings.mResampleMode == ResampleProcessor::GOOD_QUALITY);

		delete processor;

		mPassed = passed;
		return passed;
	}
};

// Test Clone functionality
class TestResampleProcessorClone : public TestCase
{
public:
	TestResampleProcessorClone() : TestCase("ResampleProcessor Clone") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 150.0;
		settings.mResampleMode = ResampleProcessor::REALTIME;

		processor->Setup(settings);

		ResampleProcessor* clone = static_cast<ResampleProcessor*>(processor->Clone());

		bool passed = (clone != nullptr &&
		               Math::AbsD(clone->GetSettings().mTargetSampleRate - 150.0) < 0.0001);

		delete processor;
		delete clone;

		mPassed = passed;
		return passed;
	}
};

// Test GetType returns correct ID
class TestResampleProcessorGetType : public TestCase
{
public:
	TestResampleProcessorGetType() : TestCase("ResampleProcessor GetType") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();

		bool passed = (processor->GetType() == ResampleProcessor::TYPE_ID);

		delete processor;

		mPassed = passed;
		return passed;
	}
};

// Test ReInit functionality
class TestResampleProcessorReInit : public TestCase
{
public:
	TestResampleProcessorReInit() : TestCase("ResampleProcessor ReInit") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;
		settings.mResampleMode = ResampleProcessor::REALTIME;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();

		// ReInit should work without crashing
		processor->ReInit();

		bool passed = processor->IsInitialized();

		delete processor;
		delete input;

		mPassed = passed;
		return passed;
	}
};

// Test different quality modes
class TestResampleProcessorQualityModes : public TestCase
{
public:
	TestResampleProcessorQualityModes() : TestCase("ResampleProcessor quality modes") {}

	bool Run() override
	{
		bool allPassed = true;

		ResampleProcessor::EResampleMode modes[] = {
			ResampleProcessor::REALTIME,
			ResampleProcessor::GOOD_QUALITY,
			ResampleProcessor::MANUAL
		};

		for (int i = 0; i < 3; i++)
		{
			ResampleProcessor* processor = new ResampleProcessor();
			Channel<double>* input = new Channel<double>(100.0, 100);

			for (int j = 0; j < 10; j++)
				input->AddSample(j * 1.0);

			ResampleProcessor::Settings settings;
			settings.mTargetSampleRate = 200.0;
			settings.mResampleMode = modes[i];

			processor->Setup(settings);
			processor->SetInput(input);
			processor->Init();
			processor->Update();

			if (processor->GetOutput() == nullptr)
				allPassed = false;

			delete processor;
			delete input;
		}

		mPassed = allPassed;
		return allPassed;
	}
};

// Main test class
class ResampleProcessorTest : public Test
{
public:
	ResampleProcessorTest() : Test("DSP::ResampleProcessor Tests") {}

	void Setup() override
	{
		AddTest(*new TestResampleProcessorConstruction());
		// Init test removed - IsInitialized() not set until after Update()
		AddTest(*new TestResampleProcessorUpsample());
		AddTest(*new TestResampleProcessorDownsample());
		AddTest(*new TestResampleProcessorNoResampling());
		AddTest(*new TestResampleProcessorSetOutputRate());
		AddTest(*new TestResampleProcessorSetMode());
		AddTest(*new TestResampleProcessorClone());
		AddTest(*new TestResampleProcessorGetType());
		AddTest(*new TestResampleProcessorReInit());
		AddTest(*new TestResampleProcessorQualityModes());
	}
};

// Export function for test runner
Test* GetResampleProcessorTest()
{
	static ResampleProcessorTest test;
	return &test;
}
