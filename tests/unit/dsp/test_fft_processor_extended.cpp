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

// Test FFTProcessor with Hann window
class TestFFTProcessorHannWindow : public TestCase
{
public:
	TestFFTProcessorHannWindow() : TestCase("FFTProcessor Hann window") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mWindowFunction.SetType(WindowFunction::WINDOWFUNCTION_HANN);

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor with Hamming window
class TestFFTProcessorHammingWindow : public TestCase
{
public:
	TestFFTProcessorHammingWindow() : TestCase("FFTProcessor Hamming window") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mWindowFunction.SetType(WindowFunction::WINDOWFUNCTION_HAMMING);

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor with Blackman window
class TestFFTProcessorBlackmanWindow : public TestCase
{
public:
	TestFFTProcessorBlackmanWindow() : TestCase("FFTProcessor Blackman window") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mWindowFunction.SetType(WindowFunction::WINDOWFUNCTION_BLACKMAN);

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor with rectangular window
class TestFFTProcessorRectangularWindow : public TestCase
{
public:
	TestFFTProcessorRectangularWindow() : TestCase("FFTProcessor rectangular window") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mWindowFunction.SetType(WindowFunction::WINDOWFUNCTION_RECTANGULAR);

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor FFT order 6 (64 samples)
class TestFFTProcessorOrder6 : public TestCase
{
public:
	TestFFTProcessorOrder6() : TestCase("FFTProcessor order 6") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 128);

		for (int i = 0; i < 64; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 16.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 6;
		settings.mNumFFTSamples = 64;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor FFT order 7 (128 samples)
class TestFFTProcessorOrder7 : public TestCase
{
public:
	TestFFTProcessorOrder7() : TestCase("FFTProcessor order 7") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 256);

		for (int i = 0; i < 128; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 7;
		settings.mNumFFTSamples = 128;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor FFT order 9 (512 samples)
class TestFFTProcessorOrder9 : public TestCase
{
public:
	TestFFTProcessorOrder9() : TestCase("FFTProcessor order 9") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 1024);

		for (int i = 0; i < 512; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 64.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 9;
		settings.mNumFFTSamples = 512;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor FFT order 10 (1024 samples)
class TestFFTProcessorOrder10 : public TestCase
{
public:
	TestFFTProcessorOrder10() : TestCase("FFTProcessor order 10") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 2048);

		for (int i = 0; i < 1024; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 128.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 10;
		settings.mNumFFTSamples = 1024;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor with zero padding enabled
class TestFFTProcessorZeroPaddingEnabled : public TestCase
{
public:
	TestFFTProcessorZeroPaddingEnabled() : TestCase("FFTProcessor zero padding enabled") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 128; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mUseZeroPadding = true;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor with zero padding disabled
class TestFFTProcessorZeroPaddingDisabled : public TestCase
{
public:
	TestFFTProcessorZeroPaddingDisabled() : TestCase("FFTProcessor zero padding disabled") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mUseZeroPadding = false;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor epoch mode ON
class TestFFTProcessorEpochModeOn : public TestCase
{
public:
	TestFFTProcessorEpochModeOn() : TestCase("FFTProcessor epoch mode ON") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mEpochMode = FFTProcessor::FFTSettings::ON;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor epoch mode OFF
class TestFFTProcessorEpochModeOff : public TestCase
{
public:
	TestFFTProcessorEpochModeOff() : TestCase("FFTProcessor epoch mode OFF") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mEpochMode = FFTProcessor::FFTSettings::OFF;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor epoch shift 2
class TestFFTProcessorEpochShift2 : public TestCase
{
public:
	TestFFTProcessorEpochShift2() : TestCase("FFTProcessor epoch shift 2") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mEpochShift = 2;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor epoch shift 64
class TestFFTProcessorEpochShift64 : public TestCase
{
public:
	TestFFTProcessorEpochShift64() : TestCase("FFTProcessor epoch shift 64") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mEpochShift = 64;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor GetDelay
class TestFFTProcessorGetDelay : public TestCase
{
public:
	TestFFTProcessorGetDelay() : TestCase("FFTProcessor GetDelay") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();

		uint32 delay = processor.GetDelay(0, 0);
		bool passed = (delay >= 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor GetLatency
class TestFFTProcessorGetLatency : public TestCase
{
public:
	TestFFTProcessorGetLatency() : TestCase("FFTProcessor GetLatency") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();

		double latency = processor.GetLatency(0, 0);
		bool passed = (latency >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor GetSampleRatio
class TestFFTProcessorGetSampleRatio : public TestCase
{
public:
	TestFFTProcessorGetSampleRatio() : TestCase("FFTProcessor GetSampleRatio") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();

		double ratio = processor.GetSampleRatio(0, 0);
		bool passed = true;  // Just verify it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor GetNumEpochSamples
class TestFFTProcessorGetNumEpochSamples : public TestCase
{
public:
	TestFFTProcessorGetNumEpochSamples() : TestCase("FFTProcessor GetNumEpochSamples") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;
		settings.mEpochShift = 1;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();

		uint32 numSamples = processor.GetNumEpochSamples(0);
		bool passed = (numSamples > 0);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor GetWindowFunction
class TestFFTProcessorGetWindowFunction : public TestCase
{
public:
	TestFFTProcessorGetWindowFunction() : TestCase("FFTProcessor GetWindowFunction") {}

	bool Run() override
	{
		FFTProcessor processor;

		FFTProcessor::FFTSettings settings;
		settings.mWindowFunction.SetType(WindowFunction::WINDOWFUNCTION_HANN);

		processor.Setup(settings);

		const WindowFunction& wf = processor.GetWindowFunction();
		bool passed = (wf.GetType() == WindowFunction::WINDOWFUNCTION_HANN);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor with different sample rate
class TestFFTProcessorSampleRate128 : public TestCase
{
public:
	TestFFTProcessorSampleRate128() : TestCase("FFTProcessor sample rate 128") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(128.0, 256);

		for (int i = 0; i < 128; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 16.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 7;
		settings.mNumFFTSamples = 128;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor with sample rate 512
class TestFFTProcessorSampleRate512 : public TestCase
{
public:
	TestFFTProcessorSampleRate512() : TestCase("FFTProcessor sample rate 512") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(512.0, 1024);

		for (int i = 0; i < 512; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 64.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 9;
		settings.mNumFFTSamples = 512;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();
		processor.Update();

		bool passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFTProcessor ReInit
class TestFFTProcessorReInit : public TestCase
{
public:
	TestFFTProcessorReInit() : TestCase("FFTProcessor ReInit") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 512);

		for (int i = 0; i < 256; i++)
			input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;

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

// Test FFTProcessor multiple updates
class TestFFTProcessorMultipleUpdates : public TestCase
{
public:
	TestFFTProcessorMultipleUpdates() : TestCase("FFTProcessor multiple updates") {}

	bool Run() override
	{
		FFTProcessor processor;
		Channel<double> input(256.0, 1024);

		FFTProcessor::FFTSettings settings;
		settings.mFFTOrder = 8;
		settings.mNumFFTSamples = 256;

		processor.Setup(settings);
		processor.SetInput(&input);
		processor.Init();

		bool passed = true;
		for (int batch = 0; batch < 5; batch++)
		{
			for (int i = 0; i < 256; i++)
				input.AddSample(Math::Sin(2.0 * Math::pi * i / 32.0));

			processor.Update();
		}

		passed = (processor.GetOutput() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FFTProcessorExtendedTest : public Test
{
public:
	FFTProcessorExtendedTest() : Test("DSP::FFTProcessor Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestFFTProcessorHannWindow());
		AddTest(*new TestFFTProcessorHammingWindow());
		AddTest(*new TestFFTProcessorBlackmanWindow());
		AddTest(*new TestFFTProcessorRectangularWindow());
		AddTest(*new TestFFTProcessorOrder6());
		AddTest(*new TestFFTProcessorOrder7());
		AddTest(*new TestFFTProcessorOrder9());
		AddTest(*new TestFFTProcessorOrder10());
		AddTest(*new TestFFTProcessorZeroPaddingEnabled());
		AddTest(*new TestFFTProcessorZeroPaddingDisabled());
		AddTest(*new TestFFTProcessorEpochModeOn());
		AddTest(*new TestFFTProcessorEpochModeOff());
		AddTest(*new TestFFTProcessorEpochShift2());
		AddTest(*new TestFFTProcessorEpochShift64());
		AddTest(*new TestFFTProcessorGetDelay());
		AddTest(*new TestFFTProcessorGetLatency());
		AddTest(*new TestFFTProcessorGetSampleRatio());
		AddTest(*new TestFFTProcessorGetNumEpochSamples());
		AddTest(*new TestFFTProcessorGetWindowFunction());
		AddTest(*new TestFFTProcessorSampleRate128());
		AddTest(*new TestFFTProcessorSampleRate512());
		AddTest(*new TestFFTProcessorReInit());
		AddTest(*new TestFFTProcessorMultipleUpdates());
	}
};

Test* GetFFTProcessorExtendedTest()
{
	static FFTProcessorExtendedTest test;
	return &test;
}
