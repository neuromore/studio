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

// Test LinearFilterProcessor bandstop filter
class TestLinearFilterProcessorBandstop : public TestCase
{
public:
	TestLinearFilterProcessorBandstop() : TestCase("LinearFilterProcessor bandstop") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::BANDSTOP;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 5.0;
		settings.mHighCutFrequency = 15.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor Bessel filter
class TestLinearFilterProcessorBessel : public TestCase
{
public:
	TestLinearFilterProcessorBessel() : TestCase("LinearFilterProcessor Bessel") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BESSEL;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor Chebyshev filter
class TestLinearFilterProcessorChebyshev : public TestCase
{
public:
	TestLinearFilterProcessorChebyshev() : TestCase("LinearFilterProcessor Chebyshev") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::CHEBYSHEV;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;
		settings.mChebyshevRipple = 1.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor Chebyshev II filter
class TestLinearFilterProcessorChebyshevII : public TestCase
{
public:
	TestLinearFilterProcessorChebyshevII() : TestCase("LinearFilterProcessor Chebyshev II") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::CHEBYSHEVII;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor Elliptic filter
class TestLinearFilterProcessorElliptic : public TestCase
{
public:
	TestLinearFilterProcessorElliptic() : TestCase("LinearFilterProcessor Elliptic") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::ELLIPTIC;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor order 1
class TestLinearFilterProcessorOrder1 : public TestCase
{
public:
	TestLinearFilterProcessorOrder1() : TestCase("LinearFilterProcessor order 1") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 1;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor order 4
class TestLinearFilterProcessorOrder4 : public TestCase
{
public:
	TestLinearFilterProcessorOrder4() : TestCase("LinearFilterProcessor order 4") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 4;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor order 6
class TestLinearFilterProcessorOrder6 : public TestCase
{
public:
	TestLinearFilterProcessorOrder6() : TestCase("LinearFilterProcessor order 6") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 6;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor order 8
class TestLinearFilterProcessorOrder8 : public TestCase
{
public:
	TestLinearFilterProcessorOrder8() : TestCase("LinearFilterProcessor order 8") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 8;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor high cutoff frequency
class TestLinearFilterProcessorHighCutoff : public TestCase
{
public:
	TestLinearFilterProcessorHighCutoff() : TestCase("LinearFilterProcessor high cutoff") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(256.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 100.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor low cutoff frequency
class TestLinearFilterProcessorLowCutoff : public TestCase
{
public:
	TestLinearFilterProcessorLowCutoff() : TestCase("LinearFilterProcessor low cutoff") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(256.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::HIGHPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 1.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor GetDelay
class TestLinearFilterProcessorGetDelay : public TestCase
{
public:
	TestLinearFilterProcessorGetDelay() : TestCase("LinearFilterProcessor GetDelay") {}

	bool Run() override
	{
		LinearFilterProcessor processor;

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);

		uint32 delay = processor.GetDelay(0, 0);
		bool passed = (delay == 0);  // Linear filter has zero delay

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor GetLatency
class TestLinearFilterProcessorGetLatency : public TestCase
{
public:
	TestLinearFilterProcessorGetLatency() : TestCase("LinearFilterProcessor GetLatency") {}

	bool Run() override
	{
		LinearFilterProcessor processor;

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);

		double latency = processor.GetLatency(0, 0);
		bool passed = (latency >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor GetSampleRatio
class TestLinearFilterProcessorGetSampleRatio : public TestCase
{
public:
	TestLinearFilterProcessorGetSampleRatio() : TestCase("LinearFilterProcessor GetSampleRatio") {}

	bool Run() override
	{
		LinearFilterProcessor processor;

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);

		double ratio = processor.GetSampleRatio(0, 0);
		bool passed = (Math::AbsD(ratio - 1.0) < 0.0001);  // Linear filter has 1:1 ratio

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor GetNumStartupSamples
class TestLinearFilterProcessorGetNumStartupSamples : public TestCase
{
public:
	TestLinearFilterProcessorGetNumStartupSamples() : TestCase("LinearFilterProcessor GetNumStartupSamples") {}

	bool Run() override
	{
		LinearFilterProcessor processor;

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);

		uint32 samples = processor.GetNumStartupSamples(0);
		bool passed = (samples >= 1);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor GetNumEpochSamples
class TestLinearFilterProcessorGetNumEpochSamples : public TestCase
{
public:
	TestLinearFilterProcessorGetNumEpochSamples() : TestCase("LinearFilterProcessor GetNumEpochSamples") {}

	bool Run() override
	{
		LinearFilterProcessor processor;

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);

		uint32 samples = processor.GetNumEpochSamples(0);
		bool passed = (samples >= 1);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor ReInit
class TestLinearFilterProcessorReInit : public TestCase
{
public:
	TestLinearFilterProcessorReInit() : TestCase("LinearFilterProcessor ReInit") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;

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

// Test LinearFilterProcessor multiple updates
class TestLinearFilterProcessorMultipleUpdates : public TestCase
{
public:
	TestLinearFilterProcessorMultipleUpdates() : TestCase("LinearFilterProcessor multiple updates") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(100.0, 200);

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 10.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();

		bool passed = true;
		for (int batch = 0; batch < 5; batch++)
		{
			for (int i = 0; i < 20; i++)
				input.AddSample(Math::Sin(i * 0.1));

			processor.Update();
		}

		passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor with sample rate 256
class TestLinearFilterProcessorSampleRate256 : public TestCase
{
public:
	TestLinearFilterProcessorSampleRate256() : TestCase("LinearFilterProcessor sample rate 256") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(256.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 30.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor with sample rate 512
class TestLinearFilterProcessorSampleRate512 : public TestCase
{
public:
	TestLinearFilterProcessorSampleRate512() : TestCase("LinearFilterProcessor sample rate 512") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(512.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 512.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mHighCutFrequency = 50.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor narrow bandpass
class TestLinearFilterProcessorNarrowBandpass : public TestCase
{
public:
	TestLinearFilterProcessorNarrowBandpass() : TestCase("LinearFilterProcessor narrow bandpass") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(256.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::BANDPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 8.0;
		settings.mHighCutFrequency = 12.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterProcessor wide bandpass
class TestLinearFilterProcessorWideBandpass : public TestCase
{
public:
	TestLinearFilterProcessorWideBandpass() : TestCase("LinearFilterProcessor wide bandpass") {}

	bool Run() override
	{
		LinearFilterProcessor processor;
		Channel<double> input(256.0, 100);

		for (int i = 0; i < 50; i++)
			input.AddSample(Math::Sin(i * 0.1));

		LinearFilterProcessor::LinearFilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::BANDPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 1.0;
		settings.mHighCutFrequency = 100.0;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class LinearFilterProcessorExtendedTest : public Test
{
public:
	LinearFilterProcessorExtendedTest() : Test("DSP::LinearFilterProcessor Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestLinearFilterProcessorBandstop());
		AddTest(*new TestLinearFilterProcessorBessel());
		AddTest(*new TestLinearFilterProcessorChebyshev());
		AddTest(*new TestLinearFilterProcessorChebyshevII());
		AddTest(*new TestLinearFilterProcessorElliptic());
		AddTest(*new TestLinearFilterProcessorOrder1());
		AddTest(*new TestLinearFilterProcessorOrder4());
		AddTest(*new TestLinearFilterProcessorOrder6());
		AddTest(*new TestLinearFilterProcessorOrder8());
		AddTest(*new TestLinearFilterProcessorHighCutoff());
		AddTest(*new TestLinearFilterProcessorLowCutoff());
		AddTest(*new TestLinearFilterProcessorGetDelay());
		AddTest(*new TestLinearFilterProcessorGetLatency());
		AddTest(*new TestLinearFilterProcessorGetSampleRatio());
		AddTest(*new TestLinearFilterProcessorGetNumStartupSamples());
		AddTest(*new TestLinearFilterProcessorGetNumEpochSamples());
		AddTest(*new TestLinearFilterProcessorReInit());
		AddTest(*new TestLinearFilterProcessorMultipleUpdates());
		AddTest(*new TestLinearFilterProcessorSampleRate256());
		AddTest(*new TestLinearFilterProcessorSampleRate512());
		AddTest(*new TestLinearFilterProcessorNarrowBandpass());
		AddTest(*new TestLinearFilterProcessorWideBandpass());
	}
};

Test* GetLinearFilterProcessorExtendedTest()
{
	static LinearFilterProcessorExtendedTest test;
	return &test;
}
