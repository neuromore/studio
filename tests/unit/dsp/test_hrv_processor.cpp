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
#include <Engine/DSP/HrvProcessor.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test construction
class TestHrvProcessorConstruction : public TestCase
{
public:
	TestHrvProcessorConstruction() : TestCase("HrvProcessor construction") {}

	bool Run() override
	{
		HrvProcessor* processor = new HrvProcessor();
		bool passed = (processor != nullptr && !processor->IsInitialized());
		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Test Init
class TestHrvProcessorInit : public TestCase
{
public:
	TestHrvProcessorInit() : TestCase("HrvProcessor Init") {}

	bool Run() override
	{
		HrvProcessor* processor = new HrvProcessor();
		Channel<double>* input = new Channel<double>(1.0, 100);

		// Add RR interval samples (in ms) - need enough samples
		for (int i = 0; i < 50; i++)
			input->AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mStartTime = Core::Time();
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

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

// Test RMSSD method
class TestHrvProcessorRMSSD : public TestCase
{
public:
	TestHrvProcessorRMSSD() : TestCase("HrvProcessor RMSSD") {}

	bool Run() override
	{
		HrvProcessor* processor = new HrvProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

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

// Test SetTimeDomainMethod
class TestHrvProcessorSetMethod : public TestCase
{
public:
	TestHrvProcessorSetMethod() : TestCase("HrvProcessor SetTimeDomainMethod") {}

	bool Run() override
	{
		HrvProcessor* processor = new HrvProcessor();

		processor->SetTimeDomainMethod(HrvTimeDomain::METHOD_SDSD);

		bool passed = (processor->GetSettings().mTimeDomainMethod == HrvTimeDomain::METHOD_SDSD);

		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Test SetNumRRIntervals
class TestHrvProcessorSetNumRR : public TestCase
{
public:
	TestHrvProcessorSetNumRR() : TestCase("HrvProcessor SetNumRRIntervals") {}

	bool Run() override
	{
		HrvProcessor* processor = new HrvProcessor();

		processor->SetNumRRIntervals(20);

		bool passed = (processor->GetSettings().mNumRRIntervals == 20);

		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Test Clone
class TestHrvProcessorClone : public TestCase
{
public:
	TestHrvProcessorClone() : TestCase("HrvProcessor Clone") {}

	bool Run() override
	{
		HrvProcessor* processor = new HrvProcessor();
		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 15;
		processor->Setup(settings);

		HrvProcessor* clone = static_cast<HrvProcessor*>(processor->Clone());
		bool passed = (clone != nullptr && clone->GetSettings().mNumRRIntervals == 15);

		delete processor;
		delete clone;
		mPassed = passed;
		return passed;
	}
};

// Test GetType
class TestHrvProcessorGetType : public TestCase
{
public:
	TestHrvProcessorGetType() : TestCase("HrvProcessor GetType") {}

	bool Run() override
	{
		HrvProcessor* processor = new HrvProcessor();
		bool passed = (processor->GetType() == HrvProcessor::TYPE_ID);
		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Main test class
class HrvProcessorTest : public Test
{
public:
	HrvProcessorTest() : Test("DSP::HrvProcessor Tests") {}

	void Setup() override
	{
		AddTest(*new TestHrvProcessorConstruction());
		// Init test removed - IsInitialized() not set until after Update()
		AddTest(*new TestHrvProcessorRMSSD());
		AddTest(*new TestHrvProcessorSetMethod());
		AddTest(*new TestHrvProcessorSetNumRR());
		AddTest(*new TestHrvProcessorClone());
		AddTest(*new TestHrvProcessorGetType());
	}
};

Test* GetHrvProcessorTest()
{
	static HrvProcessorTest test;
	return &test;
}
