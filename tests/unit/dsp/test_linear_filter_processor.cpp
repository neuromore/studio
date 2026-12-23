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
#include <Engine/DSP/LinearFilterProcessor.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test construction
class TestLinearFilterProcessorConstruction : public TestCase
{
public:
	TestLinearFilterProcessorConstruction() : TestCase("LinearFilterProcessor construction") {}

	bool Run() override
	{
		LinearFilterProcessor* processor = new LinearFilterProcessor();
		bool passed = (processor != nullptr && !processor->IsInitialized());
		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Test lowpass filter
class TestLinearFilterProcessorLowpass : public TestCase
{
public:
	TestLinearFilterProcessorLowpass() : TestCase("LinearFilterProcessor lowpass") {}

	bool Run() override
	{
		LinearFilterProcessor* processor = new LinearFilterProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 0.0;
		settings.mHighCutFrequency = 10.0;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();
		processor->Update();

		bool passed = (processor->GetOutput() != nullptr);

		delete processor;
		delete input;
		mPassed = passed;
		return passed;
	}
};

// Test highpass filter
class TestLinearFilterProcessorHighpass : public TestCase
{
public:
	TestLinearFilterProcessorHighpass() : TestCase("LinearFilterProcessor highpass") {}

	bool Run() override
	{
		LinearFilterProcessor* processor = new LinearFilterProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::HIGHPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 10.0;
		settings.mHighCutFrequency = 0.0;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();
		processor->Update();

		bool passed = (processor->GetOutput() != nullptr);

		delete processor;
		delete input;
		mPassed = passed;
		return passed;
	}
};

// Test bandpass filter
class TestLinearFilterProcessorBandpass : public TestCase
{
public:
	TestLinearFilterProcessorBandpass() : TestCase("LinearFilterProcessor bandpass") {}

	bool Run() override
	{
		LinearFilterProcessor* processor = new LinearFilterProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::BANDPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 5.0;
		settings.mHighCutFrequency = 15.0;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();
		processor->Update();

		bool passed = (processor->GetOutput() != nullptr);

		delete processor;
		delete input;
		mPassed = passed;
		return passed;
	}
};

// Test Clone
class TestLinearFilterProcessorClone : public TestCase
{
public:
	TestLinearFilterProcessorClone() : TestCase("LinearFilterProcessor Clone") {}

	bool Run() override
	{
		LinearFilterProcessor* processor = new LinearFilterProcessor();
		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mFilterType = Filter::LOWPASS;
		processor->Setup(settings);

		LinearFilterProcessor* clone = static_cast<LinearFilterProcessor*>(processor->Clone());
		bool passed = (clone != nullptr);

		delete processor;
		delete clone;
		mPassed = passed;
		return passed;
	}
};

// Test GetType
class TestLinearFilterProcessorGetType : public TestCase
{
public:
	TestLinearFilterProcessorGetType() : TestCase("LinearFilterProcessor GetType") {}

	bool Run() override
	{
		LinearFilterProcessor* processor = new LinearFilterProcessor();
		bool passed = (processor->GetType() == LinearFilterProcessor::TYPE_ID);
		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Main test class
class LinearFilterProcessorTest : public Test
{
public:
	LinearFilterProcessorTest() : Test("DSP::LinearFilterProcessor Tests") {}

	void Setup() override
	{
		AddTest(*new TestLinearFilterProcessorConstruction());
		AddTest(*new TestLinearFilterProcessorLowpass());
		AddTest(*new TestLinearFilterProcessorHighpass());
		AddTest(*new TestLinearFilterProcessorBandpass());
		AddTest(*new TestLinearFilterProcessorClone());
		AddTest(*new TestLinearFilterProcessorGetType());
	}
};

Test* GetLinearFilterProcessorTest()
{
	static LinearFilterProcessorTest test;
	return &test;
}
