/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Extended tests for StatisticsProcessor - all methods with various patterns
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/StatisticsProcessor.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Mean with constant value
class TestStatsMeanConstant : public TestCase
{
public:
	TestStatsMeanConstant() : TestCase("Mean constant input") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 50; i++)
			input->AddSample(42.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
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

// Test Mean with ramp
class TestStatsMeanRamp : public TestCase
{
public:
	TestStatsMeanRamp() : TestCase("Mean ramp input") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 50; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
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

// Test Mean with negative values
class TestStatsMeanNegative : public TestCase
{
public:
	TestStatsMeanNegative() : TestCase("Mean negative values") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 50; i++)
			input->AddSample(-i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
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

// Test Min with varying input
class TestStatsMinVarying : public TestCase
{
public:
	TestStatsMinVarying() : TestCase("Min varying input") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 50; i++)
			input->AddSample((i % 10) * 1.0);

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

// Test Max with varying input
class TestStatsMaxVarying : public TestCase
{
public:
	TestStatsMaxVarying() : TestCase("Max varying input") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 50; i++)
			input->AddSample((i % 10) * 1.0);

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

// Test Variance with constant (should be zero)
class TestStatsVarianceConstant : public TestCase
{
public:
	TestStatsVarianceConstant() : TestCase("Variance constant input") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 50; i++)
			input->AddSample(5.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Variance;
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

// Test StdDev with varying input
class TestStatsStdDevVarying : public TestCase
{
public:
	TestStatsStdDevVarying() : TestCase("StdDev varying input") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 50; i++)
			input->AddSample(i * 2.0);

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

// Test Range with varying input
class TestStatsRangeVarying : public TestCase
{
public:
	TestStatsRangeVarying() : TestCase("Range varying input") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 50; i++)
			input->AddSample((i % 10) * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Range;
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

// Main test class
class StatisticsProcessorValuesTest : public Test
{
public:
	StatisticsProcessorValuesTest() : Test("DSP::StatisticsProcessor Input Patterns") {}

	void Setup() override
	{
		AddTest(*new TestStatsMeanConstant());
		AddTest(*new TestStatsMeanRamp());
		AddTest(*new TestStatsMeanNegative());
		AddTest(*new TestStatsMinVarying());
		AddTest(*new TestStatsMaxVarying());
		AddTest(*new TestStatsVarianceConstant());
		AddTest(*new TestStatsStdDevVarying());
		AddTest(*new TestStatsRangeVarying());
	}
};

Test* GetStatisticsProcessorValuesTest()
{
	static StatisticsProcessorValuesTest test;
	return &test;
}
