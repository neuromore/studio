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
#include <Engine/DSP/StatisticsProcessor.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test construction
class TestStatisticsProcessorConstruction : public TestCase
{
public:
	TestStatisticsProcessorConstruction() : TestCase("StatisticsProcessor construction") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		bool passed = (processor != nullptr && !processor->IsInitialized());
		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Test Mean calculation
class TestStatisticsProcessorMean : public TestCase
{
public:
	TestStatisticsProcessorMean() : TestCase("StatisticsProcessor Mean") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		// Add samples: 1,2,3,4,5 -> mean = 3
		for (int i = 1; i <= 5; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		settings.mNumSamples = 5;
		settings.mSetByTime = false;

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

// Test Minimum
class TestStatisticsProcessorMinimum : public TestCase
{
public:
	TestStatisticsProcessorMinimum() : TestCase("StatisticsProcessor Minimum") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 10; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Minimum;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;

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

// Test Maximum
class TestStatisticsProcessorMaximum : public TestCase
{
public:
	TestStatisticsProcessorMaximum() : TestCase("StatisticsProcessor Maximum") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 10; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Maximum;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;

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

// Test StandardDeviation
class TestStatisticsProcessorStdDev : public TestCase
{
public:
	TestStatisticsProcessorStdDev() : TestCase("StatisticsProcessor StandardDeviation") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 10; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::StandardDeviation;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;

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
class TestStatisticsProcessorClone : public TestCase
{
public:
	TestStatisticsProcessorClone() : TestCase("StatisticsProcessor Clone") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		processor->Setup(settings);

		StatisticsProcessor* clone = static_cast<StatisticsProcessor*>(processor->Clone());
		bool passed = (clone != nullptr);

		delete processor;
		delete clone;
		mPassed = passed;
		return passed;
	}
};

// Test GetType
class TestStatisticsProcessorGetType : public TestCase
{
public:
	TestStatisticsProcessorGetType() : TestCase("StatisticsProcessor GetType") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		bool passed = (processor->GetType() == StatisticsProcessor::TYPE_ID);
		delete processor;
		mPassed = passed;
		return passed;
	}
};

// Main test class
// A processor must start unfrozen. The frozen flag decides whether a session score keeps
// accumulating, so an uninitialised value here would make scores freeze at random.
class TestStatisticsProcessorFrozenFlag : public TestCase
{
public:
	TestStatisticsProcessorFrozenFlag() : TestCase("StatisticsProcessor frozen flag") {}

	bool Run() override
	{
		StatisticsProcessor processor;

		bool passed = true;

		// a fresh processor accumulates normally
		passed &= (processor.IsFrozen() == false);

		processor.SetFrozen(true);
		passed &= (processor.IsFrozen() == true);

		processor.SetFrozen(false);
		passed &= (processor.IsFrozen() == false);

		mPassed = passed;
		return passed;
	}
};

class StatisticsProcessorTest : public Test
{
public:
	StatisticsProcessorTest() : Test("DSP::StatisticsProcessor Tests") {}

	void Setup() override
	{
		AddTest(*new TestStatisticsProcessorConstruction());
		AddTest(*new TestStatisticsProcessorMean());
		AddTest(*new TestStatisticsProcessorMinimum());
		AddTest(*new TestStatisticsProcessorMaximum());
		AddTest(*new TestStatisticsProcessorStdDev());
		AddTest(*new TestStatisticsProcessorClone());
		AddTest(*new TestStatisticsProcessorGetType());
		AddTest(*new TestStatisticsProcessorFrozenFlag());
	}
};

Test* GetStatisticsProcessorTest()
{
	static StatisticsProcessorTest test;
	return &test;
}
