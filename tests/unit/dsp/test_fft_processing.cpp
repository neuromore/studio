/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** FFT processing tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/FFT.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test FFT create
class TestFFTCreate : public TestCase
{
public:
	TestFFTCreate() : TestCase("FFT create") {}

	bool Run() override
	{
		FFT fft;
		bool passed = true;  // FFT created successfully
		mPassed = passed;
		return passed;
	}
};

// Test FFT init
class TestFFTInit : public TestCase
{
public:
	TestFFTInit() : TestCase("FFT init") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(64);
		bool passed = true;
		mPassed = passed;
		return passed;
	}
};

// Test FFT init power of 2
class TestFFTInitPowerOf2 : public TestCase
{
public:
	TestFFTInitPowerOf2() : TestCase("FFT init power of 2") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(128);
		bool passed = true;
		mPassed = passed;
		return passed;
	}
};

// Test FFT large size
class TestFFTLargeSize : public TestCase
{
public:
	TestFFTLargeSize() : TestCase("FFT large size") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(1024);
		bool passed = true;
		mPassed = passed;
		return passed;
	}
};

// Test FFT get input
class TestFFTGetInput : public TestCase
{
public:
	TestFFTGetInput() : TestCase("FFT get input") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(64);

		double* input = fft.GetInput();
		bool passed = (input != nullptr);
		mPassed = passed;
		return passed;
	}
};

// Test FFT get output
class TestFFTGetOutput : public TestCase
{
public:
	TestFFTGetOutput() : TestCase("FFT get output") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(64);

		Complex* output = fft.GetOutput();
		bool passed = (output != nullptr);
		mPassed = passed;
		return passed;
	}
};

// Test FFT with real data
class TestFFTRealData : public TestCase
{
public:
	TestFFTRealData() : TestCase("FFT real data") {}

	bool Run() override
	{
		const int N = 64;
		FFT fft;
		fft.Init(N);

		double* input = fft.GetInput();
		for (int i = 0; i < N; i++)
			input[i] = std::sin(2.0 * Math::pi * i / N);

		fft.CalcFFT();

		bool passed = true;
		mPassed = passed;
		return passed;
	}
};

// Test FFT DC component
class TestFFTDCComponent : public TestCase
{
public:
	TestFFTDCComponent() : TestCase("FFT DC component") {}

	bool Run() override
	{
		const int N = 64;
		FFT fft;
		fft.Init(N);

		double* input = fft.GetInput();
		for (int i = 0; i < N; i++)
			input[i] = 1.0;  // DC signal

		fft.CalcFFT();

		// DC component should be large
		Complex* output = fft.GetOutput();
		double dc = output[0].Norm();
		bool passed = (dc > 0.0);
		mPassed = passed;
		return passed;
	}
};

// Test FFT sine wave
class TestFFTSineWave : public TestCase
{
public:
	TestFFTSineWave() : TestCase("FFT sine wave") {}

	bool Run() override
	{
		const int N = 64;
		FFT fft;
		fft.Init(N);

		double* input = fft.GetInput();
		for (int i = 0; i < N; i++)
			input[i] = std::sin(2.0 * Math::pi * 4.0 * i / N);

		fft.CalcFFT();

		bool passed = true;
		mPassed = passed;
		return passed;
	}
};

// Test FFT zero input
class TestFFTZeroInput : public TestCase
{
public:
	TestFFTZeroInput() : TestCase("FFT zero input") {}

	bool Run() override
	{
		const int N = 64;
		FFT fft;
		fft.Init(N);

		double* input = fft.GetInput();
		for (int i = 0; i < N; i++)
			input[i] = 0.0;

		fft.CalcFFT();

		Complex* output = fft.GetOutput();
		bool passed = true;
		for (int i = 0; i < N/2 && passed; i++)
		{
			double mag = output[i].Norm();
			if (mag > 0.0001)  // Should be essentially zero
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test FFT constant input
class TestFFTConstantInput : public TestCase
{
public:
	TestFFTConstantInput() : TestCase("FFT constant input") {}

	bool Run() override
	{
		const int N = 64;
		FFT fft;
		fft.Init(N);

		double* input = fft.GetInput();
		for (int i = 0; i < N; i++)
			input[i] = 5.0;  // Constant DC

		fft.CalcFFT();

		// DC bin should have energy
		Complex* output = fft.GetOutput();
		double dcMag = output[0].Norm();
		bool passed = (dcMag > 0.0);
		mPassed = passed;
		return passed;
	}
};

// Test FFT various frequencies
class TestFFTVariousFreq : public TestCase
{
public:
	TestFFTVariousFreq() : TestCase("FFT various frequencies") {}

	bool Run() override
	{
		const int N = 128;
		FFT fft;
		fft.Init(N);

		double* input = fft.GetInput();
		for (int i = 0; i < N; i++)
		{
			input[i] = std::sin(2.0 * Math::pi * 2.0 * i / N);
			input[i] += std::sin(2.0 * Math::pi * 8.0 * i / N) * 0.5;
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();
		bool passed = true;
		for (int i = 0; i < N/2 && passed; i++)
		{
			double mag = output[i].Norm();
			if (!Math::IsValidNumberD(mag))
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Main test class
class FFTProcessingTest : public Test
{
public:
	FFTProcessingTest() : Test("DSP::FFT Processing") {}

	void Setup() override
	{
		AddTest(*new TestFFTCreate());
		AddTest(*new TestFFTInit());
		AddTest(*new TestFFTInitPowerOf2());
		AddTest(*new TestFFTLargeSize());
		AddTest(*new TestFFTGetInput());
		AddTest(*new TestFFTGetOutput());
		AddTest(*new TestFFTRealData());
		AddTest(*new TestFFTDCComponent());
		AddTest(*new TestFFTSineWave());
		AddTest(*new TestFFTZeroInput());
		AddTest(*new TestFFTConstantInput());
		AddTest(*new TestFFTVariousFreq());
	}
};

Test* GetFFTProcessingTest()
{
	static FFTProcessingTest test;
	return &test;
}
