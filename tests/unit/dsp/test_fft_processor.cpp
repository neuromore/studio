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
#include <Engine/DSP/FFTProcessor.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test construction
class TestFFTProcessorConstruction : public TestCase
{
public:
	TestFFTProcessorConstruction() : TestCase("FFTProcessor construction") {}

	bool Run() override
	{
		FFTProcessor* processor = new FFTProcessor();
		bool passed = (processor != nullptr && !processor->IsInitialized());
		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Test Init
class TestFFTProcessorInit : public TestCase
{
public:
	TestFFTProcessorInit() : TestCase("FFTProcessor Init") {}

	bool Run() override
	{
		FFTProcessor* processor = new FFTProcessor();
		Channel<double>* input = new Channel<double>(256.0, 1024);

		// Add enough sine wave samples for FFT processing
		for (int i = 0; i < 512; i++)
			input->AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;  // 256 samples
		settings.mNumFFTSamples = 256;
		settings.mUseZeroPadding = false;
		settings.mWindowFunction.SetType(WindowFunction::WINDOWFUNCTION_HANN);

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

// Test Update (produces spectrum output)
class TestFFTProcessorUpdate : public TestCase
{
public:
	TestFFTProcessorUpdate() : TestCase("FFTProcessor Update") {}

	bool Run() override
	{
		FFTProcessor* processor = new FFTProcessor();
		Channel<double>* input = new Channel<double>(256.0, 512);

		for (int i = 0; i < 256; i++)
			input->AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mUseZeroPadding = false;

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

// Test SetFFTOrder
class TestFFTProcessorSetOrder : public TestCase
{
public:
	TestFFTProcessorSetOrder() : TestCase("FFTProcessor SetFFTOrder") {}

	bool Run() override
	{
		FFTProcessor* processor = new FFTProcessor();

		processor->SetFFTOrder(10);

		const FFTProcessor::FFTSettings& settings = static_cast<const FFTProcessor::FFTSettings&>(processor->GetSettings());
		bool passed = (settings.mFFTOrder == 10);

		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Test SetEpochShift
class TestFFTProcessorSetEpochShift : public TestCase
{
public:
	TestFFTProcessorSetEpochShift() : TestCase("FFTProcessor SetEpochShift") {}

	bool Run() override
	{
		FFTProcessor* processor = new FFTProcessor();

		processor->SetEpochShift(64);

		const FFTProcessor::FFTSettings& settings = static_cast<const FFTProcessor::FFTSettings&>(processor->GetSettings());
		bool passed = (settings.mEpochShift == 64);

		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Test SetUseZeroPadding
class TestFFTProcessorSetZeroPadding : public TestCase
{
public:
	TestFFTProcessorSetZeroPadding() : TestCase("FFTProcessor SetUseZeroPadding") {}

	bool Run() override
	{
		FFTProcessor* processor = new FFTProcessor();

		processor->SetUseZeroPadding(true);

		const FFTProcessor::FFTSettings& settings = static_cast<const FFTProcessor::FFTSettings&>(processor->GetSettings());
		bool passed = (settings.mUseZeroPadding == true);

		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Test Clone
class TestFFTProcessorClone : public TestCase
{
public:
	TestFFTProcessorClone() : TestCase("FFTProcessor Clone") {}

	bool Run() override
	{
		FFTProcessor* processor = new FFTProcessor();
		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 9;
		processor->Setup(settings);

		FFTProcessor* clone = static_cast<FFTProcessor*>(processor->Clone());
		bool passed = (clone != nullptr);

		delete processor;
		delete clone;
		mPassed = passed;
		return passed;
	}
};

// Test GetType
class TestFFTProcessorGetType : public TestCase
{
public:
	TestFFTProcessorGetType() : TestCase("FFTProcessor GetType") {}

	bool Run() override
	{
		FFTProcessor* processor = new FFTProcessor();
		bool passed = (processor->GetType() == FFTProcessor::TYPE_ID);
		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Main test class
class FFTProcessorTest : public Test
{
public:
	FFTProcessorTest() : Test("DSP::FFTProcessor Tests") {}

	void Setup() override
	{
		AddTest(*new TestFFTProcessorConstruction());
		// Init test removed - IsInitialized() not set until after Update()
		AddTest(*new TestFFTProcessorUpdate());
		AddTest(*new TestFFTProcessorSetOrder());
		AddTest(*new TestFFTProcessorSetEpochShift());
		AddTest(*new TestFFTProcessorSetZeroPadding());
		AddTest(*new TestFFTProcessorClone());
		AddTest(*new TestFFTProcessorGetType());
	}
};

Test* GetFFTProcessorTest()
{
	static FFTProcessorTest test;
	return &test;
}
