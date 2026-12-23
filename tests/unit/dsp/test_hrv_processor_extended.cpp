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

// Test HrvProcessor SDSD method
class TestHrvProcessorSDSD : public TestCase
{
public:
	TestHrvProcessorSDSD() : TestCase("HrvProcessor SDSD") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_SDSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor EBC method
class TestHrvProcessorEBC : public TestCase
{
public:
	TestHrvProcessorEBC() : TestCase("HrvProcessor EBC") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_EBC;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor RR50 method
class TestHrvProcessorRR50 : public TestCase
{
public:
	TestHrvProcessorRR50() : TestCase("HrvProcessor RR50") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		// Create RR intervals with some differences > 50ms
		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 3 == 0 ? 60.0 : -20.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RR50;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor pRR50 method
class TestHrvProcessorpRR50 : public TestCase
{
public:
	TestHrvProcessorpRR50() : TestCase("HrvProcessor pRR50") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 3 == 0 ? 60.0 : -20.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_pRR50;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor pRR20 method
class TestHrvProcessorpRR20 : public TestCase
{
public:
	TestHrvProcessorpRR20() : TestCase("HrvProcessor pRR20") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 25.0 : -25.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_pRR20;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor with 5 RR intervals
class TestHrvProcessorRR5 : public TestCase
{
public:
	TestHrvProcessorRR5() : TestCase("HrvProcessor 5 RR intervals") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 5;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor with 20 RR intervals
class TestHrvProcessorRR20 : public TestCase
{
public:
	TestHrvProcessorRR20() : TestCase("HrvProcessor 20 RR intervals") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 20;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor with 50 RR intervals
class TestHrvProcessorRR50Intervals : public TestCase
{
public:
	TestHrvProcessorRR50Intervals() : TestCase("HrvProcessor 50 RR intervals") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 200);

		for (int i = 0; i < 100; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 50;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor output sample rate 2.0
class TestHrvProcessorOutputRate2 : public TestCase
{
public:
	TestHrvProcessorOutputRate2() : TestCase("HrvProcessor output rate 2.0") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 2.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor output sample rate 10.0
class TestHrvProcessorOutputRate10 : public TestCase
{
public:
	TestHrvProcessorOutputRate10() : TestCase("HrvProcessor output rate 10.0") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 10.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor GetNumEpochSamples
class TestHrvProcessorGetNumEpochSamples : public TestCase
{
public:
	TestHrvProcessorGetNumEpochSamples() : TestCase("HrvProcessor GetNumEpochSamples") {}

	bool Run() override
	{
		HrvProcessor processor;

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 15;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);

		uint32 numSamples = processor.GetNumEpochSamples(0);
		bool passed = (numSamples == 16);  // mNumRRIntervals + 1

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor with start time
class TestHrvProcessorStartTime : public TestCase
{
public:
	TestHrvProcessorStartTime() : TestCase("HrvProcessor with start time") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mStartTime = Core::Time(1.0);
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor ReInit
class TestHrvProcessorReInit : public TestCase
{
public:
	TestHrvProcessorReInit() : TestCase("HrvProcessor ReInit") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.ReInit();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor multiple updates
class TestHrvProcessorMultipleUpdates : public TestCase
{
public:
	TestHrvProcessorMultipleUpdates() : TestCase("HrvProcessor multiple updates") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 200);

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();

		bool passed = true;
		for (int batch = 0; batch < 5; batch++)
		{
			for (int i = 0; i < 20; i++)
				input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

			processor.Update();
		}

		passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor with variable RR intervals
class TestHrvProcessorVariableRR : public TestCase
{
public:
	TestHrvProcessorVariableRR() : TestCase("HrvProcessor variable RR") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		// More variable RR intervals
		for (int i = 0; i < 50; i++)
			input.AddSample(700.0 + (i * 5) % 200);

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor with constant RR intervals
class TestHrvProcessorConstantRR : public TestCase
{
public:
	TestHrvProcessorConstantRR() : TestCase("HrvProcessor constant RR") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		// Constant RR intervals (no variability)
		for (int i = 0; i < 50; i++)
			input.AddSample(800.0);

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor with high heart rate
class TestHrvProcessorHighHeartRate : public TestCase
{
public:
	TestHrvProcessorHighHeartRate() : TestCase("HrvProcessor high heart rate") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		// Short RR intervals (high heart rate ~150 bpm)
		for (int i = 0; i < 50; i++)
			input.AddSample(400.0 + (i % 2 == 0 ? 5.0 : -5.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor with low heart rate
class TestHrvProcessorLowHeartRate : public TestCase
{
public:
	TestHrvProcessorLowHeartRate() : TestCase("HrvProcessor low heart rate") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		// Long RR intervals (low heart rate ~50 bpm)
		for (int i = 0; i < 50; i++)
			input.AddSample(1200.0 + (i % 2 == 0 ? 20.0 : -20.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test HrvProcessor Update with elapsed/delta
class TestHrvProcessorUpdateElapsedDelta : public TestCase
{
public:
	TestHrvProcessorUpdateElapsedDelta() : TestCase("HrvProcessor Update elapsed/delta") {}

	bool Run() override
	{
		HrvProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(800.0 + (i % 2 == 0 ? 10.0 : -10.0));

		HrvProcessor::Settings settings;
		settings.mNumRRIntervals = 10;
		settings.mOutputSampleRate = 1.0;
		settings.mTimeDomainMethod = HrvTimeDomain::METHOD_RMSSD;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update(Time(0.1), Time(0.01));

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class HrvProcessorExtendedTest : public Test
{
public:
	HrvProcessorExtendedTest() : Test("DSP::HrvProcessor Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestHrvProcessorSDSD());
		AddTest(*new TestHrvProcessorEBC());
		AddTest(*new TestHrvProcessorRR50());
		AddTest(*new TestHrvProcessorpRR50());
		AddTest(*new TestHrvProcessorpRR20());
		AddTest(*new TestHrvProcessorRR5());
		AddTest(*new TestHrvProcessorRR20());
		AddTest(*new TestHrvProcessorRR50Intervals());
		AddTest(*new TestHrvProcessorOutputRate2());
		AddTest(*new TestHrvProcessorOutputRate10());
		AddTest(*new TestHrvProcessorGetNumEpochSamples());
		AddTest(*new TestHrvProcessorStartTime());
		AddTest(*new TestHrvProcessorReInit());
		AddTest(*new TestHrvProcessorMultipleUpdates());
		AddTest(*new TestHrvProcessorVariableRR());
		AddTest(*new TestHrvProcessorConstantRR());
		AddTest(*new TestHrvProcessorHighHeartRate());
		AddTest(*new TestHrvProcessorLowHeartRate());
		AddTest(*new TestHrvProcessorUpdateElapsedDelta());
	}
};

Test* GetHrvProcessorExtendedTest()
{
	static HrvProcessorExtendedTest test;
	return &test;
}
