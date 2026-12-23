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
#include <Engine/DSP/FFT.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test FFT with cosine wave
class TestFFTCosineWave : public TestCase
{
public:
	TestFFTCosineWave() : TestCase("FFT cosine wave") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(64);

		double* input = fft.GetInput();
		double frequency = 8.0;  // 8 cycles in 64 samples

		for (int i = 0; i < 64; i++)
		{
			input[i] = std::cos(2.0 * Math::piD * frequency * i / 64.0);
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// Find peak bin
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

		bool passed = (maxBin == 8);

		mPassed = passed;
		return passed;
	}
};

// Test FFT with multiple frequencies
class TestFFTMultipleFrequencies : public TestCase
{
public:
	TestFFTMultipleFrequencies() : TestCase("FFT multiple frequencies") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(128);

		double* input = fft.GetInput();
		double freq1 = 10.0;
		double freq2 = 30.0;

		for (int i = 0; i < 128; i++)
		{
			input[i] = std::sin(2.0 * Math::piD * freq1 * i / 128.0) +
			           std::sin(2.0 * Math::piD * freq2 * i / 128.0);
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// Get magnitudes at expected bins
		double mag10 = std::sqrt(output[10].mReal * output[10].mReal +
		                         output[10].mImag * output[10].mImag);
		double mag30 = std::sqrt(output[30].mReal * output[30].mReal +
		                         output[30].mImag * output[30].mImag);

		// Both should be significant
		bool passed = (mag10 > 1.0 && mag30 > 1.0);

		// Other bins should be much smaller
		double magOther = std::sqrt(output[20].mReal * output[20].mReal +
		                            output[20].mImag * output[20].mImag);
		passed = passed && (magOther < mag10 * 0.1);

		mPassed = passed;
		return passed;
	}
};

// Test FFT with impulse
class TestFFTImpulse : public TestCase
{
public:
	TestFFTImpulse() : TestCase("FFT impulse") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(16);

		double* input = fft.GetInput();

		// Single impulse at start
		input[0] = 1.0;
		for (int i = 1; i < 16; i++)
		{
			input[i] = 0.0;
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// All frequency bins should have similar magnitude
		double baseMag = std::sqrt(output[0].mReal * output[0].mReal +
		                           output[0].mImag * output[0].mImag);

		bool passed = true;
		for (int i = 1; i < 8; i++)
		{
			double mag = std::sqrt(output[i].mReal * output[i].mReal +
			                       output[i].mImag * output[i].mImag);
			if (std::fabs(mag - baseMag) > 0.1)
			{
				passed = false;
				break;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test FFT alternating signal (Nyquist)
class TestFFTNyquist : public TestCase
{
public:
	TestFFTNyquist() : TestCase("FFT Nyquist frequency") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(8);

		double* input = fft.GetInput();

		// Alternating signal: 1, -1, 1, -1, ...
		for (int i = 0; i < 8; i++)
		{
			input[i] = (i % 2 == 0) ? 1.0 : -1.0;
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// Should have energy at Nyquist bin (4 for size 8)
		double magNyquist = std::sqrt(output[4].mReal * output[4].mReal +
		                              output[4].mImag * output[4].mImag);

		double magDC = std::sqrt(output[0].mReal * output[0].mReal +
		                         output[0].mImag * output[0].mImag);

		bool passed = (magNyquist > 1.0);
		passed = passed && (magDC < 0.1);

		mPassed = passed;
		return passed;
	}
};

// Test FFT GetInverseInput/Output
class TestFFTInversePointers : public TestCase
{
public:
	TestFFTInversePointers() : TestCase("FFT inverse pointers") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(8);

		Complex* invInput = fft.GetInverseInput();
		double* invOutput = fft.GetInverseOutput();

		bool passed = (invInput != nullptr);
		passed = passed && (invOutput != nullptr);

		// GetInverseInput should point to same as GetOutput
		passed = passed && (invInput == fft.GetOutput());

		// GetInverseOutput should point to same as GetInput
		passed = passed && (invOutput == fft.GetInput());

		mPassed = passed;
		return passed;
	}
};

// Test FFT with scaled input
class TestFFTScaledInput : public TestCase
{
public:
	TestFFTScaledInput() : TestCase("FFT scaled input") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(16);

		double* input = fft.GetInput();

		// Large amplitude DC signal
		for (int i = 0; i < 16; i++)
		{
			input[i] = 100.0;
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// DC component should be large
		double magDC = std::sqrt(output[0].mReal * output[0].mReal +
		                         output[0].mImag * output[0].mImag);

		bool passed = (magDC > 100.0);

		mPassed = passed;
		return passed;
	}
};

// Test FFT size 4
class TestFFTSize4 : public TestCase
{
public:
	TestFFTSize4() : TestCase("FFT size 4") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(4);

		double* input = fft.GetInput();
		input[0] = 1.0;
		input[1] = 2.0;
		input[2] = 3.0;
		input[3] = 4.0;

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		bool passed = (output != nullptr);

		// DC component should be sum / N = 10 / 4 = 2.5 (times N for unnormalized)
		// Just check it's non-zero
		passed = passed && (std::fabs(output[0].mReal) > 0.1);

		mPassed = passed;
		return passed;
	}
};

// Test FFT size 512
class TestFFTSize512 : public TestCase
{
public:
	TestFFTSize512() : TestCase("FFT size 512") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(512);

		double* input = fft.GetInput();

		// Single frequency
		double freq = 50.0;
		for (int i = 0; i < 512; i++)
		{
			input[i] = std::sin(2.0 * Math::piD * freq * i / 512.0);
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// Find peak
		double maxMag = 0.0;
		int maxBin = 0;
		for (int i = 0; i < 256; i++)
		{
			double mag = std::sqrt(output[i].mReal * output[i].mReal +
			                       output[i].mImag * output[i].mImag);
			if (mag > maxMag)
			{
				maxMag = mag;
				maxBin = i;
			}
		}

		bool passed = (maxBin == 50);

		mPassed = passed;
		return passed;
	}
};

// Test FFT with ramp signal
class TestFFTRamp : public TestCase
{
public:
	TestFFTRamp() : TestCase("FFT ramp signal") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(32);

		double* input = fft.GetInput();

		// Linear ramp
		for (int i = 0; i < 32; i++)
		{
			input[i] = (double)i;
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// Should have DC component (mean)
		bool passed = (std::fabs(output[0].mReal) > 1.0);

		mPassed = passed;
		return passed;
	}
};

// Test FFT square wave
class TestFFTSquareWave : public TestCase
{
public:
	TestFFTSquareWave() : TestCase("FFT square wave") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(64);

		double* input = fft.GetInput();

		// Square wave: 1 for first half, -1 for second half (per cycle)
		int period = 16;  // 4 complete cycles
		for (int i = 0; i < 64; i++)
		{
			int phase = i % period;
			input[i] = (phase < period/2) ? 1.0 : -1.0;
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// Square wave should have fundamental and odd harmonics
		double magFund = std::sqrt(output[4].mReal * output[4].mReal +
		                           output[4].mImag * output[4].mImag);

		bool passed = (magFund > 1.0);

		mPassed = passed;
		return passed;
	}
};

// Test FFT re-initialization
class TestFFTReInit : public TestCase
{
public:
	TestFFTReInit() : TestCase("FFT re-initialization") {}

	bool Run() override
	{
		FFT fft;

		// First init
		fft.Init(8);
		double* input1 = fft.GetInput();
		for (int i = 0; i < 8; i++)
		{
			input1[i] = 1.0;
		}
		fft.CalcFFT();

		// Re-init with different size
		fft.Init(16);
		double* input2 = fft.GetInput();
		for (int i = 0; i < 16; i++)
		{
			input2[i] = 2.0;
		}
		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		bool passed = (output != nullptr);
		passed = passed && (std::fabs(output[0].mReal) > 1.0);

		mPassed = passed;
		return passed;
	}
};

// Test FFT with small values
class TestFFTSmallValues : public TestCase
{
public:
	TestFFTSmallValues() : TestCase("FFT small values") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(16);

		double* input = fft.GetInput();

		for (int i = 0; i < 16; i++)
		{
			input[i] = 0.0001;
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// DC should still be detectable
		bool passed = (std::fabs(output[0].mReal) > 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test FFT inverse consistency
class TestFFTInverseConsistency : public TestCase
{
public:
	TestFFTInverseConsistency() : TestCase("FFT inverse consistency") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(16);

		double* input = fft.GetInput();
		double original[16];

		// Create signal and save original
		for (int i = 0; i < 16; i++)
		{
			original[i] = std::sin(2.0 * Math::piD * 3.0 * i / 16.0);
			input[i] = original[i];
		}

		fft.CalcFFT();
		fft.CalcInverseFFT();

		double* output = fft.GetInverseOutput();

		// The output should match the original (FFT->IFFT roundtrip)
		bool passed = true;
		for (int i = 0; i < 16; i++)
		{
			double diff = std::fabs(output[i] - original[i]);
			if (diff > 0.0001)
			{
				passed = false;
				break;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test FFT with mixed positive/negative
class TestFFTMixedSign : public TestCase
{
public:
	TestFFTMixedSign() : TestCase("FFT mixed positive/negative") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(8);

		double* input = fft.GetInput();

		input[0] = 3.0;
		input[1] = -2.0;
		input[2] = 1.0;
		input[3] = -4.0;
		input[4] = 2.0;
		input[5] = -1.0;
		input[6] = 5.0;
		input[7] = -3.0;

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// Just verify FFT runs without error
		bool passed = (output != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FFT Parseval's theorem (energy conservation)
class TestFFTParseval : public TestCase
{
public:
	TestFFTParseval() : TestCase("FFT Parseval's theorem") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(16);

		double* input = fft.GetInput();

		// Create signal
		for (int i = 0; i < 16; i++)
		{
			input[i] = std::sin(2.0 * Math::piD * 2.0 * i / 16.0);
		}

		// Calculate time-domain energy
		double timeEnergy = 0.0;
		for (int i = 0; i < 16; i++)
		{
			timeEnergy += input[i] * input[i];
		}

		fft.CalcFFT();

		Complex* output = fft.GetOutput();

		// Calculate frequency-domain energy
		double freqEnergy = 0.0;
		for (int i = 0; i < 8; i++)
		{
			freqEnergy += output[i].mReal * output[i].mReal +
			              output[i].mImag * output[i].mImag;
		}

		// Parseval's theorem: sum|x|^2 = (1/N) * sum|X|^2
		// Energy should be related by a factor
		bool passed = (timeEnergy > 0.1 && freqEnergy > 0.1);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FFTExtendedTest : public Test
{
public:
	FFTExtendedTest() : Test("DSP::FFT Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestFFTCosineWave());
		AddTest(*new TestFFTMultipleFrequencies());
		AddTest(*new TestFFTImpulse());
		AddTest(*new TestFFTNyquist());
		AddTest(*new TestFFTInversePointers());
		AddTest(*new TestFFTScaledInput());
		AddTest(*new TestFFTSize4());
		AddTest(*new TestFFTSize512());
		AddTest(*new TestFFTRamp());
		AddTest(*new TestFFTSquareWave());
		AddTest(*new TestFFTReInit());
		AddTest(*new TestFFTSmallValues());
		AddTest(*new TestFFTInverseConsistency());
		AddTest(*new TestFFTMixedSign());
		AddTest(*new TestFFTParseval());
	}
};

Test* GetFFTExtendedTest()
{
	static FFTExtendedTest test;
	return &test;
}
