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

// include required headers
#include <Engine/Core/Test.h>
#include <Engine/DSP/FFT.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test FFT initialization
class TestFFTInit : public TestCase
{
public:
	TestFFTInit() : TestCase("FFT initialization") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(8);

		// Check that input and output pointers are valid
		if (fft.GetInput() == nullptr)
		{
			mPassed = false;
			return false;
		}

		if (fft.GetOutput() == nullptr)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test FFT with DC signal (all zeros except DC component)
class TestFFTDCSignal : public TestCase
{
public:
	TestFFTDCSignal() : TestCase("FFT DC signal") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(8);

		// Create a DC signal (constant value)
		double* input = fft.GetInput();
		for (int i = 0; i < 8; i++)
		{
			input[i] = 1.0;
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// DC component (bin 0) should be non-zero
		if (std::fabs(output[0].mReal) < 0.1)
		{
			mPassed = false;
			return false;
		}

		// All other bins should be near zero
		for (int i = 1; i < 4; i++)
		{
			if (std::fabs(output[i].mReal) > 0.1 || std::fabs(output[i].mImag) > 0.1)
			{
				mPassed = false;
				return false;
			}
		}

		mPassed = true;
		return true;
	}
};

// Test FFT inverse (roundtrip)
class TestFFTInverse : public TestCase
{
public:
	TestFFTInverse() : TestCase("FFT inverse roundtrip") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(8);

		// Create a simple signal
		double* input = fft.GetInput();
		double originalSignal[8];
		for (int i = 0; i < 8; i++)
		{
			originalSignal[i] = std::sin(2.0 * Math::piD * i / 8.0);
			input[i] = originalSignal[i];
		}

		// Forward FFT
		fft.CalcFFT();

		// Inverse FFT
		fft.CalcInverseFFT();

		// Check that we get back the original signal (with some scaling)
		double* output = fft.GetInverseOutput();

		// Compare output to original signal directly
		// The inverse FFT should return values very close to the original
		bool passed = true;
		for (int i = 0; i < 8; i++)
		{
			double diff = std::fabs(output[i] - originalSignal[i]);
			if (diff > 0.0001)
			{
				passed = false;
				break;
			}
		}

		if (!passed)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test FFT with power of 2 sizes
class TestFFTPowerOfTwoSizes : public TestCase
{
public:
	TestFFTPowerOfTwoSizes() : TestCase("FFT power of 2 sizes") {}

	bool Run() override
	{
		// Test various power-of-2 sizes
		uint32 sizes[] = {4, 8, 16, 32, 64, 128, 256};

		for (int s = 0; s < 7; s++)
		{
			FFT fft;
			fft.Init(sizes[s]);

			double* input = fft.GetInput();
			for (uint32 i = 0; i < sizes[s]; i++)
			{
				input[i] = 1.0;
			}

			fft.CalcFFT();

			Complex* output = fft.GetOutput();

			// DC component should be non-zero
			if (output == nullptr || std::fabs(output[0].mReal) < 0.1)
			{
				mPassed = false;
				return false;
			}
		}

		mPassed = true;
		return true;
	}
};

// Test FFT with zero input
class TestFFTZeroInput : public TestCase
{
public:
	TestFFTZeroInput() : TestCase("FFT zero input") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(8);

		// Create zero signal
		double* input = fft.GetInput();
		for (int i = 0; i < 8; i++)
		{
			input[i] = 0.0;
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// All bins should be zero
		for (int i = 0; i < 4; i++)
		{
			if (std::fabs(output[i].mReal) > 0.0001 || std::fabs(output[i].mImag) > 0.0001)
			{
				mPassed = false;
				return false;
			}
		}

		mPassed = true;
		return true;
	}
};

// Test FFT with sine wave
class TestFFTSineWave : public TestCase
{
public:
	TestFFTSineWave() : TestCase("FFT sine wave") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(64);

		// Create a sine wave at specific frequency
		double* input = fft.GetInput();
		double frequency = 5.0; // 5 complete cycles in 64 samples

		for (int i = 0; i < 64; i++)
		{
			input[i] = std::sin(2.0 * Math::piD * frequency * i / 64.0);
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// The peak should be at bin corresponding to the frequency
		// For 5 cycles in 64 samples, peak should be at bin 5
		double maxMagnitude = 0.0;
		int maxBin = 0;

		for (int i = 0; i < 32; i++)
		{
			double magnitude = std::sqrt(output[i].mReal * output[i].mReal +
			                             output[i].mImag * output[i].mImag);
			if (magnitude > maxMagnitude)
			{
				maxMagnitude = magnitude;
				maxBin = i;
			}
		}

		// Peak should be at bin 5 (or very close)
		if (maxBin != 5)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class FFTTest : public Test
{
public:
	FFTTest() : Test("DSP::FFT Tests") {}

	void Setup() override
	{
		AddTest(*new TestFFTInit());
		AddTest(*new TestFFTDCSignal());
		AddTest(*new TestFFTInverse());
		AddTest(*new TestFFTPowerOfTwoSizes());
		AddTest(*new TestFFTZeroInput());
		AddTest(*new TestFFTSineWave());
	}
};

// Export function for test runner
Test* GetFFTTest()
{
	static FFTTest* test = nullptr;
	if (test == nullptr)
	{
		test = new FFTTest();
	}
	return test;
}
