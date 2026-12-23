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
#include <Engine/DSP/Spectrum.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Spectrum construction
class TestSpectrumConstruction : public TestCase
{
public:
	TestSpectrumConstruction() : TestCase("Spectrum construction") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 8);

		if (spectrum.GetNumBins() != 8)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(spectrum.GetMaxFrequency() - 100.0) > 0.01)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test GetFrequencyDecibels with zero
class TestGetFrequencyDecibelsZero : public TestCase
{
public:
	TestGetFrequencyDecibelsZero() : TestCase("GetFrequencyDecibels with zero") {}

	bool Run() override
	{
		double db = Spectrum::GetFrequencyDecibels(0.0);

		// Should return -120dB for zero input (protection against log10(0))
		if (std::fabs(db - (-120.0)) > 0.01)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test GetFrequencyDecibels with valid values
class TestGetFrequencyDecibelsValid : public TestCase
{
public:
	TestGetFrequencyDecibelsValid() : TestCase("GetFrequencyDecibels with valid values") {}

	bool Run() override
	{
		double db1 = Spectrum::GetFrequencyDecibels(1.0);
		double db10 = Spectrum::GetFrequencyDecibels(10.0);

		if (!Math::IsValidNumberD(db1) || !Math::IsValidNumberD(db10))
		{
			mPassed = false;
			return false;
		}

		// db10 should be greater than db1
		if (db10 <= db1)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test CalcFrequency
class TestCalcFrequency : public TestCase
{
public:
	TestCalcFrequency() : TestCase("CalcFrequency") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 8);

		// Bin 0 should be 0 Hz (DC)
		double freq0 = spectrum.CalcFrequency(0);
		if (std::fabs(freq0 - 0.0) > 0.01)
		{
			mPassed = false;
			return false;
		}

		// Last bin should be max frequency
		double freq7 = spectrum.CalcFrequency(7);
		if (std::fabs(freq7 - 100.0) > 0.01)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test CalcBinIndex
class TestCalcBinIndex : public TestCase
{
public:
	TestCalcBinIndex() : TestCase("CalcBinIndex") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 8);

		// 0 Hz should map to bin 0
		uint32 bin0 = spectrum.CalcBinIndex(0.0);
		if (bin0 != 0)
		{
			mPassed = false;
			return false;
		}

		// 100 Hz should map to last bin
		uint32 bin100 = spectrum.CalcBinIndex(100.0);
		if (bin100 != 7)
		{
			mPassed = false;
			return false;
		}

		// Frequency beyond max should clamp to last bin
		uint32 binOver = spectrum.CalcBinIndex(200.0);
		if (binOver != 7)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test SetBin and GetBin
class TestSetGetBin : public TestCase
{
public:
	TestSetGetBin() : TestCase("SetBin and GetBin") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 8);

		// Set a complex value
		Complex value(3.0, 4.0);
		spectrum.SetBin(0, value);

		// GetBin returns the norm (magnitude)
		double magnitude = spectrum.GetBin(0);
		double expectedNorm = 5.0; // sqrt(3^2 + 4^2) = 5

		if (std::fabs(magnitude - expectedNorm) > 0.01)
		{
			mPassed = false;
			return false;
		}

		// GetComplexBin returns the complex value
		Complex retrieved = spectrum.GetComplexBin(0);
		if (std::fabs(retrieved.mReal - 3.0) > 0.01 || std::fabs(retrieved.mImag - 4.0) > 0.01)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Reset
class TestSpectrumReset : public TestCase
{
public:
	TestSpectrumReset() : TestCase("Spectrum Reset") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 8);

		// Set some values
		spectrum.SetBin(0, Complex(1.0, 1.0));
		spectrum.SetBin(1, Complex(2.0, 2.0));

		// Reset
		spectrum.Reset();

		// All bins should be zero
		for (uint32 i = 0; i < spectrum.GetNumBins(); i++)
		{
			Complex bin = spectrum.GetComplexBin(i);
			if (std::fabs(bin.mReal) > 0.01 || std::fabs(bin.mImag) > 0.01)
			{
				mPassed = false;
				return false;
			}
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class SpectrumTest : public Test
{
public:
	SpectrumTest() : Test("DSP::Spectrum Tests") {}

	void Setup() override
	{
		AddTest(*new TestSpectrumConstruction());
		AddTest(*new TestGetFrequencyDecibelsZero());
		AddTest(*new TestGetFrequencyDecibelsValid());
		AddTest(*new TestCalcFrequency());
		AddTest(*new TestCalcBinIndex());
		AddTest(*new TestSetGetBin());
		AddTest(*new TestSpectrumReset());
	}
};

// Export function for test runner
Test* GetSpectrumTest()
{
	static SpectrumTest* test = nullptr;
	if (test == nullptr)
	{
		test = new SpectrumTest();
	}
	return test;
}
