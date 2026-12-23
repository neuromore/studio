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
#include <Engine/DSP/ResampleProcessor.h>
#include <Engine/DSP/Channel.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ResampleProcessor various upsample ratios
class TestResampleProcessorUpsampleRatios : public TestCase
{
public:
	TestResampleProcessorUpsampleRatios() : TestCase("ResampleProcessor various upsample ratios") {}

	bool Run() override
	{
		bool allPassed = true;
		double ratios[] = {2.0, 3.0, 4.0, 5.0};

		for (int r = 0; r < 4; r++)
		{
			ResampleProcessor* processor = new ResampleProcessor();
			Channel<double>* input = new Channel<double>(100.0, 100);

			for (int i = 0; i < 20; i++)
				input->AddSample(i * 1.0);

			ResampleProcessor::Settings settings;
			settings.mTargetSampleRate = 100.0 * ratios[r];
			settings.mResampleMode = ResampleProcessor::REALTIME;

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

// Test ResampleProcessor various downsample ratios
class TestResampleProcessorDownsampleRatios : public TestCase
{
public:
	TestResampleProcessorDownsampleRatios() : TestCase("ResampleProcessor various downsample ratios") {}

	bool Run() override
	{
		bool allPassed = true;
		double ratios[] = {0.5, 0.25, 0.1};

		for (int r = 0; r < 3; r++)
		{
			ResampleProcessor* processor = new ResampleProcessor();
			Channel<double>* input = new Channel<double>(100.0, 100);

			for (int i = 0; i < 50; i++)
				input->AddSample(i * 1.0);

			ResampleProcessor::Settings settings;
			settings.mTargetSampleRate = 100.0 * ratios[r];
			settings.mResampleMode = ResampleProcessor::REALTIME;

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

// Test ResampleProcessor SetResampleAlgo
class TestResampleProcessorSetAlgo : public TestCase
{
public:
	TestResampleProcessorSetAlgo() : TestCase("ResampleProcessor SetResampleAlgo") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();

		processor->SetResampleAlgo(ResampleProcessor::LINEAR_INTERPOLATE);

		const ResampleProcessor::Settings& settings = processor->GetSettings();
		bool passed = (settings.mResampleAlgo == ResampleProcessor::LINEAR_INTERPOLATE);

		delete processor;

		mPassed = passed;
		return passed;
	}
};

// Test ResampleProcessor SetStartTime
class TestResampleProcessorSetStartTime : public TestCase
{
public:
	TestResampleProcessorSetStartTime() : TestCase("ResampleProcessor SetStartTime") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();

		processor->SetStartTime(Time(1.0));

		const ResampleProcessor::Settings& settings = processor->GetSettings();
		bool passed = (settings.mStartTime.InSeconds() == 1.0);

		delete processor;

		mPassed = passed;
		return passed;
	}
};

// Test ResampleProcessor with sinusoidal input
class TestResampleProcessorSinusoidalInput : public TestCase
{
public:
	TestResampleProcessorSinusoidalInput() : TestCase("ResampleProcessor sinusoidal input") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		// Add sinusoidal samples
		for (int i = 0; i < 50; i++)
			input->AddSample(Math::Sin(2.0 * Math::piD * i / 50.0));

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;
		settings.mResampleMode = ResampleProcessor::GOOD_QUALITY;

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

// Test ResampleProcessor GetDelay
class TestResampleProcessorGetDelay : public TestCase
{
public:
	TestResampleProcessorGetDelay() : TestCase("ResampleProcessor GetDelay") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;
		settings.mResampleMode = ResampleProcessor::REALTIME;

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

// Test ResampleProcessor GetSampleRatio
class TestResampleProcessorGetSampleRatio : public TestCase
{
public:
	TestResampleProcessorGetSampleRatio() : TestCase("ResampleProcessor GetSampleRatio") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;
		settings.mResampleMode = ResampleProcessor::REALTIME;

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

// Test ResampleProcessor GetNumStartupSamples
class TestResampleProcessorGetNumStartupSamples : public TestCase
{
public:
	TestResampleProcessorGetNumStartupSamples() : TestCase("ResampleProcessor GetNumStartupSamples") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;
		settings.mResampleMode = ResampleProcessor::REALTIME;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();

		uint32 startupSamples = processor->GetNumStartupSamples(0);
		bool passed = true;  // Just verify it doesn't crash

		delete processor;
		delete input;

		mPassed = passed;
		return passed;
	}
};

// Test ResampleProcessor GetNumEpochSamples
class TestResampleProcessorGetNumEpochSamples : public TestCase
{
public:
	TestResampleProcessorGetNumEpochSamples() : TestCase("ResampleProcessor GetNumEpochSamples") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;
		settings.mResampleMode = ResampleProcessor::REALTIME;

		processor->Setup(settings);
		processor->SetInput(input);
		processor->Init();

		uint32 epochSamples = processor->GetNumEpochSamples(0);
		bool passed = true;  // Just verify it doesn't crash

		delete processor;
		delete input;

		mPassed = passed;
		return passed;
	}
};

// Test ResampleProcessor FORWARD algo
class TestResampleProcessorForwardAlgo : public TestCase
{
public:
	TestResampleProcessorForwardAlgo() : TestCase("ResampleProcessor FORWARD algo") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 100.0;  // Same rate triggers FORWARD
		settings.mResampleMode = ResampleProcessor::MANUAL;
		settings.mResampleAlgo = ResampleProcessor::FORWARD;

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

// Test ResampleProcessor OUTPUT_LAST algo
class TestResampleProcessorOutputLastAlgo : public TestCase
{
public:
	TestResampleProcessorOutputLastAlgo() : TestCase("ResampleProcessor OUTPUT_LAST algo") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;
		settings.mResampleMode = ResampleProcessor::MANUAL;
		settings.mResampleAlgo = ResampleProcessor::OUTPUT_LAST;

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

// Test ResampleProcessor NEAREST_NEIGHBOR algo
class TestResampleProcessorNearestNeighborAlgo : public TestCase
{
public:
	TestResampleProcessorNearestNeighborAlgo() : TestCase("ResampleProcessor NEAREST_NEIGHBOR algo") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;
		settings.mResampleMode = ResampleProcessor::MANUAL;
		settings.mResampleAlgo = ResampleProcessor::NEAREST_NEIGHBOR;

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

// Test ResampleProcessor LINEAR_INTERPOLATE algo
class TestResampleProcessorLinearInterpolateAlgo : public TestCase
{
public:
	TestResampleProcessorLinearInterpolateAlgo() : TestCase("ResampleProcessor LINEAR_INTERPOLATE algo") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 20; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 200.0;
		settings.mResampleMode = ResampleProcessor::MANUAL;
		settings.mResampleAlgo = ResampleProcessor::LINEAR_INTERPOLATE;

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

// Test ResampleProcessor BOXCAR algo
class TestResampleProcessorBoxcarAlgo : public TestCase
{
public:
	TestResampleProcessorBoxcarAlgo() : TestCase("ResampleProcessor BOXCAR algo") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(100.0, 100);

		for (int i = 0; i < 50; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 50.0;  // Downsampling
		settings.mResampleMode = ResampleProcessor::MANUAL;
		settings.mResampleAlgo = ResampleProcessor::BOXCAR;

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

// Test ResampleProcessor with high sample rate
class TestResampleProcessorHighSampleRate : public TestCase
{
public:
	TestResampleProcessorHighSampleRate() : TestCase("ResampleProcessor high sample rate") {}

	bool Run() override
	{
		ResampleProcessor* processor = new ResampleProcessor();
		Channel<double>* input = new Channel<double>(1000.0, 1000);

		for (int i = 0; i < 100; i++)
			input->AddSample(i * 1.0);

		ResampleProcessor::Settings settings;
		settings.mTargetSampleRate = 10000.0;  // 10x upsample
		settings.mResampleMode = ResampleProcessor::REALTIME;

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

// Test ResampleProcessor multiple updates
class TestResampleProcessorMultipleUpdates : public TestCase
{
public:
	TestResampleProcessorMultipleUpdates() : TestCase("ResampleProcessor multiple updates") {}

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

		bool allPassed = true;
		for (int batch = 0; batch < 10; batch++)
		{
			for (int i = 0; i < 10; i++)
				input->AddSample(batch * 10.0 + i);
			processor->Update();
			if (processor->GetOutput() == nullptr)
				allPassed = false;
		}

		delete processor;
		delete input;

		mPassed = allPassed;
		return allPassed;
	}
};

// Test ResampleProcessor settings TYPE_ID
class TestResampleProcessorSettingsTypeId : public TestCase
{
public:
	TestResampleProcessorSettingsTypeId() : TestCase("ResampleProcessor Settings TYPE_ID") {}

	bool Run() override
	{
		ResampleProcessor::Settings settings;
		bool passed = (settings.GetType() == ResampleProcessor::Settings::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleProcessor EResampleType enum
class TestResampleProcessorResampleTypeEnum : public TestCase
{
public:
	TestResampleProcessorResampleTypeEnum() : TestCase("ResampleProcessor EResampleType enum") {}

	bool Run() override
	{
		bool passed = true;
		passed = passed && (ResampleProcessor::NO_RESAMPLING == 0);
		passed = passed && (ResampleProcessor::NAIVE == 1);
		passed = passed && (ResampleProcessor::UPSAMPLE_INTEGER == 2);
		passed = passed && (ResampleProcessor::UPSAMPLE_FRACTIONAL == 3);
		passed = passed && (ResampleProcessor::DOWNSAMPLE_INTEGER == 4);
		passed = passed && (ResampleProcessor::DOWNSAMPLE_FRACTIONAL == 5);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleProcessor EResampleAlgo enum
class TestResampleProcessorResampleAlgoEnum : public TestCase
{
public:
	TestResampleProcessorResampleAlgoEnum() : TestCase("ResampleProcessor EResampleAlgo enum") {}

	bool Run() override
	{
		bool passed = true;
		passed = passed && (ResampleProcessor::FORWARD == 0);
		passed = passed && (ResampleProcessor::OUTPUT_LAST == 1);
		passed = passed && (ResampleProcessor::NEAREST_NEIGHBOR == 2);
		passed = passed && (ResampleProcessor::FIRST_ORDER_HOLD == 3);
		passed = passed && (ResampleProcessor::LINEAR_INTERPOLATE == 4);
		passed = passed && (ResampleProcessor::BOXCAR == 5);
		passed = passed && (ResampleProcessor::FIR == 6);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleProcessor EResampleMode enum
class TestResampleProcessorResampleModeEnum : public TestCase
{
public:
	TestResampleProcessorResampleModeEnum() : TestCase("ResampleProcessor EResampleMode enum") {}

	bool Run() override
	{
		bool passed = true;
		passed = passed && (ResampleProcessor::REALTIME == 0);
		passed = passed && (ResampleProcessor::GOOD_QUALITY == 1);
		passed = passed && (ResampleProcessor::BEST_QUALITY == 2);
		passed = passed && (ResampleProcessor::MANUAL == 3);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ResampleProcessorExtendedTest : public Test
{
public:
	ResampleProcessorExtendedTest() : Test("DSP::ResampleProcessor Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestResampleProcessorUpsampleRatios());
		AddTest(*new TestResampleProcessorDownsampleRatios());
		AddTest(*new TestResampleProcessorSetAlgo());
		AddTest(*new TestResampleProcessorSetStartTime());
		AddTest(*new TestResampleProcessorSinusoidalInput());
		AddTest(*new TestResampleProcessorGetDelay());
		AddTest(*new TestResampleProcessorGetSampleRatio());
		AddTest(*new TestResampleProcessorGetNumStartupSamples());
		AddTest(*new TestResampleProcessorGetNumEpochSamples());
		AddTest(*new TestResampleProcessorForwardAlgo());
		AddTest(*new TestResampleProcessorOutputLastAlgo());
		AddTest(*new TestResampleProcessorNearestNeighborAlgo());
		AddTest(*new TestResampleProcessorLinearInterpolateAlgo());
		AddTest(*new TestResampleProcessorBoxcarAlgo());
		AddTest(*new TestResampleProcessorHighSampleRate());
		AddTest(*new TestResampleProcessorMultipleUpdates());
		AddTest(*new TestResampleProcessorSettingsTypeId());
		AddTest(*new TestResampleProcessorResampleTypeEnum());
		AddTest(*new TestResampleProcessorResampleAlgoEnum());
		AddTest(*new TestResampleProcessorResampleModeEnum());
	}
};

Test* GetResampleProcessorExtendedTest()
{
	static ResampleProcessorExtendedTest test;
	return &test;
}
