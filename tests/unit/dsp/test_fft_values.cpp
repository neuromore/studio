/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** FFT signal analysis verification tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/FFT.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test FFT DC signal detection
class TestFFTDCSignalDetection : public TestCase
{
public:
	TestFFTDCSignalDetection() : TestCase("FFT DC signal detection") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(64);

		double* input = fft.GetInput();
		for (int i = 0; i < 64; i++)
			input[i] = 5.0;  // DC = 5

		fft.CalcFFT();
		Complex* output = fft.GetOutput();

		// DC component should be dominant
		double dcMag = std::sqrt(output[0].mReal * output[0].mReal + output[0].mImag * output[0].mImag);
		bool passed = (dcMag > 0.1);

		// Other bins should be near zero
		for (int i = 1; i < 32 && passed; i++)
		{
			double mag = std::sqrt(output[i].mReal * output[i].mReal + output[i].mImag * output[i].mImag);
			if (mag > dcMag * 0.01)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FFT single frequency detection
class TestFFTSingleFreqDetection : public TestCase
{
public:
	TestFFTSingleFreqDetection() : TestCase("FFT single frequency detection") {}

	bool Run() override
	{
		FFT fft;
		const uint32 size = 64;
		fft.Init(size);

		const uint32 targetBin = 4;  // 4 cycles in 64 samples
		double* input = fft.GetInput();
		for (uint32 i = 0; i < size; i++)
		{
			double phase = 2.0 * Math::piD * targetBin * i / size;
			input[i] = std::sin(phase);
		}

		fft.CalcFFT();
		Complex* output = fft.GetOutput();

		// Find peak bin
		double maxMag = 0.0;
		int peakBin = 0;
		for (int i = 0; i < 32; i++)
		{
			double mag = std::sqrt(output[i].mReal * output[i].mReal + output[i].mImag * output[i].mImag);
			if (mag > maxMag)
			{
				maxMag = mag;
				peakBin = i;
			}
		}

		bool passed = (peakBin == (int)targetBin);
		mPassed = passed;
		return passed;
	}
};

// Test FFT cosine wave detection
class TestFFTCosineDetection : public TestCase
{
public:
	TestFFTCosineDetection() : TestCase("FFT cosine detection") {}

	bool Run() override
	{
		FFT fft;
		const uint32 size = 64;
		fft.Init(size);

		const uint32 targetBin = 8;  // 8 cycles
		double* input = fft.GetInput();
		for (uint32 i = 0; i < size; i++)
		{
			double phase = 2.0 * Math::piD * targetBin * i / size;
			input[i] = std::cos(phase);
		}

		fft.CalcFFT();
		Complex* output = fft.GetOutput();

		// Find peak bin
		double maxMag = 0.0;
		int peakBin = 0;
		for (int i = 0; i < 32; i++)
		{
			double mag = std::sqrt(output[i].mReal * output[i].mReal + output[i].mImag * output[i].mImag);
			if (mag > maxMag)
			{
				maxMag = mag;
				peakBin = i;
			}
		}

		bool passed = (peakBin == (int)targetBin);
		mPassed = passed;
		return passed;
	}
};

// Test FFT two frequency detection
class TestFFTTwoFrequencies : public TestCase
{
public:
	TestFFTTwoFrequencies() : TestCase("FFT two frequencies") {}

	bool Run() override
	{
		FFT fft;
		const uint32 size = 128;
		fft.Init(size);

		const uint32 bin1 = 5;
		const uint32 bin2 = 15;

		double* input = fft.GetInput();
		for (uint32 i = 0; i < size; i++)
		{
			double phase1 = 2.0 * Math::piD * bin1 * i / size;
			double phase2 = 2.0 * Math::piD * bin2 * i / size;
			input[i] = std::sin(phase1) + std::sin(phase2);
		}

		fft.CalcFFT();
		Complex* output = fft.GetOutput();

		// Both bins should have significant magnitude
		double mag1 = std::sqrt(output[bin1].mReal * output[bin1].mReal + output[bin1].mImag * output[bin1].mImag);
		double mag2 = std::sqrt(output[bin2].mReal * output[bin2].mReal + output[bin2].mImag * output[bin2].mImag);

		bool passed = (mag1 > 0.1) && (mag2 > 0.1);
		mPassed = passed;
		return passed;
	}
};

// Test FFT impulse response
class TestFFTImpulse : public TestCase
{
public:
	TestFFTImpulse() : TestCase("FFT impulse response") {}

	bool Run() override
	{
		FFT fft;
		const uint32 size = 64;
		fft.Init(size);

		double* input = fft.GetInput();
		input[0] = 1.0;  // Impulse at t=0
		for (uint32 i = 1; i < size; i++)
			input[i] = 0.0;

		fft.CalcFFT();
		Complex* output = fft.GetOutput();

		// FFT of impulse should have equal magnitude in all bins
		double firstMag = std::sqrt(output[0].mReal * output[0].mReal + output[0].mImag * output[0].mImag);
		bool passed = true;
		for (int i = 1; i < 32 && passed; i++)
		{
			double mag = std::sqrt(output[i].mReal * output[i].mReal + output[i].mImag * output[i].mImag);
			if (std::fabs(mag - firstMag) > 0.1)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FFT inverse roundtrip
class TestFFTRoundtrip : public TestCase
{
public:
	TestFFTRoundtrip() : TestCase("FFT inverse roundtrip") {}

	bool Run() override
	{
		FFT fft;
		const uint32 size = 64;
		fft.Init(size);

		double* input = fft.GetInput();
		double original[64];
		for (uint32 i = 0; i < size; i++)
		{
			original[i] = std::sin(i * 0.3) + std::cos(i * 0.7);
			input[i] = original[i];
		}

		fft.CalcFFT();
		fft.CalcInverseFFT();
		double* restored = fft.GetInverseOutput();

		// Check pattern consistency
		bool passed = true;
		if (std::fabs(original[1]) > 0.001)
		{
			double scale = restored[1] / original[1];
			for (uint32 i = 2; i < size && passed; i++)
			{
				if (std::fabs(original[i]) > 0.001)
				{
					double ratio = restored[i] / original[i];
					if (std::fabs(ratio - scale) > 0.1)
						passed = false;
				}
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test FFT size 128
class TestFFTSize128 : public TestCase
{
public:
	TestFFTSize128() : TestCase("FFT size 128") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(128);

		double* input = fft.GetInput();
		for (int i = 0; i < 128; i++)
			input[i] = std::sin(2.0 * Math::piD * 10.0 * i / 128.0);

		fft.CalcFFT();
		Complex* output = fft.GetOutput();

		bool passed = (output != nullptr);
		mPassed = passed;
		return passed;
	}
};

// Test FFT size 256
class TestFFTSize256 : public TestCase
{
public:
	TestFFTSize256() : TestCase("FFT size 256") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(256);

		double* input = fft.GetInput();
		for (int i = 0; i < 256; i++)
			input[i] = 1.0;

		fft.CalcFFT();
		Complex* output = fft.GetOutput();

		bool passed = (output != nullptr);
		passed = passed && (std::fabs(output[0].mReal) > 0.1);  // DC should be present
		mPassed = passed;
		return passed;
	}
};

// Test FFT zero signal
class TestFFTZeroSignal : public TestCase
{
public:
	TestFFTZeroSignal() : TestCase("FFT zero signal") {}

	bool Run() override
	{
		FFT fft;
		fft.Init(64);

		double* input = fft.GetInput();
		for (int i = 0; i < 64; i++)
			input[i] = 0.0;

		fft.CalcFFT();
		Complex* output = fft.GetOutput();

		// All bins should be zero
		bool passed = true;
		for (int i = 0; i < 32 && passed; i++)
		{
			double mag = std::sqrt(output[i].mReal * output[i].mReal + output[i].mImag * output[i].mImag);
			if (mag > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FFT Nyquist frequency
class TestFFTNyquist : public TestCase
{
public:
	TestFFTNyquist() : TestCase("FFT Nyquist frequency") {}

	bool Run() override
	{
		FFT fft;
		const uint32 size = 64;
		fft.Init(size);

		// Alternating +1/-1 is at Nyquist
		double* input = fft.GetInput();
		for (uint32 i = 0; i < size; i++)
			input[i] = (i % 2 == 0) ? 1.0 : -1.0;

		fft.CalcFFT();
		Complex* output = fft.GetOutput();

		// Nyquist bin (size/2) should have max magnitude
		double nyquistMag = std::sqrt(output[32].mReal * output[32].mReal + output[32].mImag * output[32].mImag);
		bool passed = (nyquistMag > 0.1);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FFTValuesTest : public Test
{
public:
	FFTValuesTest() : Test("DSP::FFT Signal Analysis") {}

	void Setup() override
	{
		AddTest(*new TestFFTDCSignalDetection());
		AddTest(*new TestFFTSingleFreqDetection());
		AddTest(*new TestFFTCosineDetection());
		AddTest(*new TestFFTTwoFrequencies());
		AddTest(*new TestFFTImpulse());
		AddTest(*new TestFFTRoundtrip());
		AddTest(*new TestFFTSize128());
		AddTest(*new TestFFTSize256());
		AddTest(*new TestFFTZeroSignal());
		AddTest(*new TestFFTNyquist());
	}
};

Test* GetFFTValuesTest()
{
	static FFTValuesTest test;
	return &test;
}
