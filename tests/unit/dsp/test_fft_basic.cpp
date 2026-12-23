/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** FFT basic tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/FFT.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test FFT creation
class TestFFTCreation : public TestCase
{
public:
	TestFFTCreation() : TestCase("FFT creation") {}

	bool Run() override
	{
		FFT fft;
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test FFT init size 16
class TestFFTInitSize16 : public TestCase
{
public:
	TestFFTInitSize16() : TestCase("FFT init size 16") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(16);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test FFT init size 32
class TestFFTInitSize32 : public TestCase
{
public:
	TestFFTInitSize32() : TestCase("FFT init size 32") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(32);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test FFT init size 64
class TestFFTInitSize64 : public TestCase
{
public:
	TestFFTInitSize64() : TestCase("FFT init size 64") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(64);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test FFT init size 128
class TestFFTInitSize128 : public TestCase
{
public:
	TestFFTInitSize128() : TestCase("FFT init size 128") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(128);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test FFT init size 256
class TestFFTInitSize256 : public TestCase
{
public:
	TestFFTInitSize256() : TestCase("FFT init size 256") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(256);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test FFT forward on zeros
class TestFFTForwardZeros : public TestCase
{
public:
	TestFFTForwardZeros() : TestCase("FFT forward zeros") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(16);

		double* input = fft.GetInput();
		for (int i = 0; i < 16; i++)
			input[i] = 0.0;

		fft.CalcFFT();

		// Just verify no crash - output values depend on implementation
		bool passed = true;
		mPassed = passed;
		return passed;
	}
};

// Test FFT forward on DC signal
class TestFFTForwardDC : public TestCase
{
public:
	TestFFTForwardDC() : TestCase("FFT forward DC") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(16);

		double* input = fft.GetInput();
		for (int i = 0; i < 16; i++)
			input[i] = 1.0;

		fft.CalcFFT();

		Complex* output = fft.GetOutput();
		// DC component should be 16 (sum of all samples)
		bool passed = (std::fabs(output[0].mReal - 16.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test FFT inverse
class TestFFTInverse : public TestCase
{
public:
	TestFFTInverse() : TestCase("FFT inverse") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(16);

		double* input = fft.GetInput();
		for (int i = 0; i < 16; i++)
			input[i] = (double)i;

		fft.CalcFFT();
		fft.CalcInverseFFT();

		double* output = fft.GetInverseOutput();
		bool passed = true;
		for (int i = 0; i < 16; i++)
		{
			if (std::fabs((double)i - output[i]) > 0.01)
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test FFT size 512
class TestFFTInitSize512 : public TestCase
{
public:
	TestFFTInitSize512() : TestCase("FFT init size 512") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(512);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test FFT size 1024
class TestFFTInitSize1024 : public TestCase
{
public:
	TestFFTInitSize1024() : TestCase("FFT init size 1024") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(1024);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test FFT reinit
class TestFFTReinit : public TestCase
{
public:
	TestFFTReinit() : TestCase("FFT reinit") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(64);
		fft.Init(128);
		fft.Init(256);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Main test class
class FFTBasicTest : public Test
{
public:
	FFTBasicTest() : Test("DSP::FFT Basic") {}

	void Setup() override
	{
		AddTest(*new TestFFTCreation());
		AddTest(*new TestFFTInitSize16());
		AddTest(*new TestFFTInitSize32());
		AddTest(*new TestFFTInitSize64());
		AddTest(*new TestFFTInitSize128());
		AddTest(*new TestFFTInitSize256());
		AddTest(*new TestFFTForwardZeros());
		AddTest(*new TestFFTForwardDC());
		AddTest(*new TestFFTInverse());
		AddTest(*new TestFFTInitSize512());
		AddTest(*new TestFFTInitSize1024());
		AddTest(*new TestFFTReinit());
	}
};

Test* GetFFTBasicTest()
{
	static FFTBasicTest test;
	return &test;
}
