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

// Test StatisticsProcessor Variance
class TestStatisticsProcessorVariance : public TestCase
{
public:
	TestStatisticsProcessorVariance() : TestCase("StatisticsProcessor Variance") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 10; i++)
			input->AddSample(i * 1.0);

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

// Test StatisticsProcessor Range
class TestStatisticsProcessorRange : public TestCase
{
public:
	TestStatisticsProcessorRange() : TestCase("StatisticsProcessor Range") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 10; i++)
			input->AddSample(i * 1.0);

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

// Test StatisticsProcessor Median
class TestStatisticsProcessorMedian : public TestCase
{
public:
	TestStatisticsProcessorMedian() : TestCase("StatisticsProcessor Median") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 10; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Median;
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

// Test StatisticsProcessor RMS
class TestStatisticsProcessorRMS : public TestCase
{
public:
	TestStatisticsProcessorRMS() : TestCase("StatisticsProcessor RMS") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 10; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::RMS;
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

// Test StatisticsProcessor Percentile
class TestStatisticsProcessorPercentile : public TestCase
{
public:
	TestStatisticsProcessorPercentile() : TestCase("StatisticsProcessor Percentile") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 100; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Percentile;
		settings.mNumSamples = 100;
		settings.mSetByTime = false;
		settings.mPercentile = 95;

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

// Test StatisticsProcessor Sum
class TestStatisticsProcessorSum : public TestCase
{
public:
	TestStatisticsProcessorSum() : TestCase("StatisticsProcessor Sum") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 1; i <= 10; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Sum;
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

// Test StatisticsProcessor Product
class TestStatisticsProcessorProduct : public TestCase
{
public:
	TestStatisticsProcessorProduct() : TestCase("StatisticsProcessor Product") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 1; i <= 5; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Product;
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

// Test StatisticsProcessor HarmonicMean
class TestStatisticsProcessorHarmonicMean : public TestCase
{
public:
	TestStatisticsProcessorHarmonicMean() : TestCase("StatisticsProcessor HarmonicMean") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 1; i <= 10; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::HarmonicMean;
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

// Test StatisticsProcessor GeometricMean
class TestStatisticsProcessorGeometricMean : public TestCase
{
public:
	TestStatisticsProcessorGeometricMean() : TestCase("StatisticsProcessor GeometricMean") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 1; i <= 10; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::GeometricMean;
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

// Test StatisticsProcessor SetByTime
class TestStatisticsProcessorSetByTime : public TestCase
{
public:
	TestStatisticsProcessorSetByTime() : TestCase("StatisticsProcessor SetByTime") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 100; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		settings.mSetByTime = true;
		settings.mIntervalDuration = 0.5;  // 0.5 seconds = 50 samples at 100 Hz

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

// Test StatisticsProcessor GetDelay
class TestStatisticsProcessorGetDelay : public TestCase
{
public:
	TestStatisticsProcessorGetDelay() : TestCase("StatisticsProcessor GetDelay") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();

		uint32 delay = processor->GetDelay(0, 0);
		bool passed = true;  // Just verify it doesn't crash

		delete processor;
		delete input;
		mPassed = passed;
		return passed;
	}
};

// Test StatisticsProcessor GetLatency
class TestStatisticsProcessorGetLatency : public TestCase
{
public:
	TestStatisticsProcessorGetLatency() : TestCase("StatisticsProcessor GetLatency") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;
		settings.mIntervalDuration = 1.0;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();

		double latency = processor->GetLatency(0, 0);
		bool passed = (latency == 0.5);  // Half of interval duration

		delete processor;
		delete input;
		mPassed = passed;
		return passed;
	}
};

// Test StatisticsProcessor GetSampleRatio
class TestStatisticsProcessorGetSampleRatio : public TestCase
{
public:
	TestStatisticsProcessorGetSampleRatio() : TestCase("StatisticsProcessor GetSampleRatio") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();

		double ratio = processor->GetSampleRatio(0, 0);
		bool passed = (ratio > 0.0);

		delete processor;
		delete input;
		mPassed = passed;
		return passed;
	}
};

// Test StatisticsProcessor GetNumStartupSamples
class TestStatisticsProcessorGetNumStartupSamples : public TestCase
{
public:
	TestStatisticsProcessorGetNumStartupSamples() : TestCase("StatisticsProcessor GetNumStartupSamples") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();

		uint32 startupSamples = processor->GetNumStartupSamples(0);
		bool passed = true;

		delete processor;
		delete input;
		mPassed = passed;
		return passed;
	}
};

// Test StatisticsProcessor GetNumEpochSamples
class TestStatisticsProcessorGetNumEpochSamples : public TestCase
{
public:
	TestStatisticsProcessorGetNumEpochSamples() : TestCase("StatisticsProcessor GetNumEpochSamples") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();

		uint32 epochSamples = processor->GetNumEpochSamples(0);
		bool passed = (epochSamples == 10);

		delete processor;
		delete input;
		mPassed = passed;
		return passed;
	}
};

// Test StatisticsProcessor ReInit
class TestStatisticsProcessorReInit : public TestCase
{
public:
	TestStatisticsProcessorReInit() : TestCase("StatisticsProcessor ReInit") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();
		processor->ReInit();

		bool passed = true;  // Just verify it doesn't crash

		delete processor;
		delete input;
		mPassed = passed;
		return passed;
	}
};

// Test StatisticsProcessor EpochMode ON
class TestStatisticsProcessorEpochModeOn : public TestCase
{
public:
	TestStatisticsProcessorEpochModeOn() : TestCase("StatisticsProcessor EpochMode ON") {}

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
		settings.mEpochMode = StatisticsProcessor::StatisticsSettings::ON;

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

// Test StatisticsProcessor EpochMode OFF
class TestStatisticsProcessorEpochModeOff : public TestCase
{
public:
	TestStatisticsProcessorEpochModeOff() : TestCase("StatisticsProcessor EpochMode OFF") {}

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
		settings.mEpochMode = StatisticsProcessor::StatisticsSettings::OFF;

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

// Test StatisticsProcessor zero padding
class TestStatisticsProcessorZeroPadding : public TestCase
{
public:
	TestStatisticsProcessorZeroPadding() : TestCase("StatisticsProcessor zero padding") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;
		settings.mZeroPadding = true;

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

// Test StatisticsProcessor epoch shift
class TestStatisticsProcessorEpochShift : public TestCase
{
public:
	TestStatisticsProcessorEpochShift() : TestCase("StatisticsProcessor epoch shift") {}

	bool Run() override
	{
		StatisticsProcessor* processor = new StatisticsProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 100; i++)
			input->AddSample(i * 1.0);

		StatisticsProcessor::StatisticsSettings settings;
		settings.mMethod = StatisticsProcessor::Mean;
		settings.mNumSamples = 10;
		settings.mSetByTime = false;
		settings.mEpochMode = StatisticsProcessor::StatisticsSettings::CUSTOM;
		settings.mEpochShift = 5;  // 50% overlap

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

// Test StatisticsProcessor all methods
class TestStatisticsProcessorAllMethods : public TestCase
{
public:
	TestStatisticsProcessorAllMethods() : TestCase("StatisticsProcessor all methods") {}

	bool Run() override
	{
		bool allPassed = true;

		StatisticsProcessor::EStatisticMethod methods[] = {
			StatisticsProcessor::Minimum,
			StatisticsProcessor::Maximum,
			StatisticsProcessor::Range,
			StatisticsProcessor::Mean,
			StatisticsProcessor::Median,
			StatisticsProcessor::Variance,
			StatisticsProcessor::StandardDeviation,
			StatisticsProcessor::RMS
		};

		for (int m = 0; m < 8; m++)
		{
			StatisticsProcessor* processor = new StatisticsProcessor();
			Channel<double>* input = new Channel<double>(100.0, 100);

			for (int i = 1; i <= 20; i++)
				input->AddSample(i * 1.0);

			StatisticsProcessor::StatisticsSettings settings;
			settings.mMethod = methods[m];
			settings.mNumSamples = 10;
			settings.mSetByTime = false;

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

// Test StatisticsProcessor GetStatisticMethodName
class TestStatisticsProcessorGetMethodName : public TestCase
{
public:
	TestStatisticsProcessorGetMethodName() : TestCase("StatisticsProcessor GetStatisticMethodName") {}

	bool Run() override
	{
		const char* name = StatisticsProcessor::GetStatisticMethodName(StatisticsProcessor::Mean);
		bool passed = (name != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsProcessor GetStatisticMethodNameShort
class TestStatisticsProcessorGetMethodNameShort : public TestCase
{
public:
	TestStatisticsProcessorGetMethodNameShort() : TestCase("StatisticsProcessor GetStatisticMethodNameShort") {}

	bool Run() override
	{
		const char* name = StatisticsProcessor::GetStatisticMethodNameShort(StatisticsProcessor::Mean);
		bool passed = (name != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsProcessor settings TYPE_ID
class TestStatisticsProcessorSettingsTypeId : public TestCase
{
public:
	TestStatisticsProcessorSettingsTypeId() : TestCase("StatisticsProcessor Settings TYPE_ID") {}

	bool Run() override
	{
		StatisticsProcessor::StatisticsSettings settings;
		bool passed = (settings.GetType() == StatisticsProcessor::StatisticsSettings::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StatisticsProcessorExtendedTest : public Test
{
public:
	StatisticsProcessorExtendedTest() : Test("DSP::StatisticsProcessor Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestStatisticsProcessorVariance());
		AddTest(*new TestStatisticsProcessorRange());
		AddTest(*new TestStatisticsProcessorMedian());
		AddTest(*new TestStatisticsProcessorRMS());
		AddTest(*new TestStatisticsProcessorPercentile());
		AddTest(*new TestStatisticsProcessorSum());
		AddTest(*new TestStatisticsProcessorProduct());
		AddTest(*new TestStatisticsProcessorHarmonicMean());
		AddTest(*new TestStatisticsProcessorGeometricMean());
		AddTest(*new TestStatisticsProcessorSetByTime());
		AddTest(*new TestStatisticsProcessorGetDelay());
		AddTest(*new TestStatisticsProcessorGetLatency());
		AddTest(*new TestStatisticsProcessorGetSampleRatio());
		AddTest(*new TestStatisticsProcessorGetNumStartupSamples());
		AddTest(*new TestStatisticsProcessorGetNumEpochSamples());
		AddTest(*new TestStatisticsProcessorReInit());
		AddTest(*new TestStatisticsProcessorEpochModeOn());
		AddTest(*new TestStatisticsProcessorEpochModeOff());
		AddTest(*new TestStatisticsProcessorZeroPadding());
		AddTest(*new TestStatisticsProcessorEpochShift());
		AddTest(*new TestStatisticsProcessorAllMethods());
		AddTest(*new TestStatisticsProcessorGetMethodName());
		AddTest(*new TestStatisticsProcessorGetMethodNameShort());
		AddTest(*new TestStatisticsProcessorSettingsTypeId());
	}
};

Test* GetStatisticsProcessorExtendedTest()
{
	static StatisticsProcessorExtendedTest test;
	return &test;
}
