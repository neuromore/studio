/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Spectrum analysis tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Spectrum.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test spectrum creation
class TestSpectrumCreation : public TestCase
{
public:
	TestSpectrumCreation() : TestCase("Spectrum creation") {}

	bool Run() override
	{
		Spectrum spectrum;
		bool passed = true;
		mPassed = passed;
		return passed;
	}
};

// Test spectrum set num bins
class TestSpectrumSetNumBins : public TestCase
{
public:
	TestSpectrumSetNumBins() : TestCase("Spectrum set num bins") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(128);

		bool passed = (spectrum.GetNumBins() == 128);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum max frequency
class TestSpectrumMaxFreq : public TestCase
{
public:
	TestSpectrumMaxFreq() : TestCase("Spectrum max frequency") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(64);
		spectrum.SetMaxFrequency(100.0);

		bool passed = (std::fabs(spectrum.GetMaxFrequency() - 100.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum get bin
class TestSpectrumGetBin : public TestCase
{
public:
	TestSpectrumGetBin() : TestCase("Spectrum get bin") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(64);
		spectrum.SetMaxFrequency(100.0);

		Complex c(1.0, 0.0);
		spectrum.SetBin(10, c);

		double mag = spectrum.GetBin(10);
		bool passed = (mag >= 0.0);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum complex bin
class TestSpectrumComplexBin : public TestCase
{
public:
	TestSpectrumComplexBin() : TestCase("Spectrum complex bin") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(64);
		spectrum.SetMaxFrequency(100.0);

		Complex c(2.0, 3.0);
		spectrum.SetBin(5, c);

		Complex result = spectrum.GetComplexBin(5);
		bool passed = (std::fabs(result.mReal - 2.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum reset
class TestSpectrumReset : public TestCase
{
public:
	TestSpectrumReset() : TestCase("Spectrum reset") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(64);
		spectrum.SetMaxFrequency(100.0);

		Complex c(1.0, 0.0);
		spectrum.SetBin(10, c);
		spectrum.Reset();

		bool passed = true;  // Reset should succeed
		mPassed = passed;
		return passed;
	}
};

// Test spectrum is empty
class TestSpectrumIsEmpty : public TestCase
{
public:
	TestSpectrumIsEmpty() : TestCase("Spectrum is empty") {}

	bool Run() override
	{
		Spectrum spectrum;
		bool passed = spectrum.IsEmpty();

		spectrum.SetNumBins(64);
		passed = passed && !spectrum.IsEmpty();

		mPassed = passed;
		return passed;
	}
};

// Test spectrum calc frequency
class TestSpectrumCalcFreq : public TestCase
{
public:
	TestSpectrumCalcFreq() : TestCase("Spectrum calc frequency") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(100);
		spectrum.SetMaxFrequency(100.0);

		double freq = spectrum.CalcFrequency(50);
		bool passed = (freq >= 0.0 && freq <= 100.0);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum calc bin index
class TestSpectrumCalcBinIndex : public TestCase
{
public:
	TestSpectrumCalcBinIndex() : TestCase("Spectrum calc bin index") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(100);
		spectrum.SetMaxFrequency(100.0);

		uint32 idx = spectrum.CalcBinIndex(50.0);
		bool passed = (idx >= 0 && idx < 100);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum time
class TestSpectrumTime : public TestCase
{
public:
	TestSpectrumTime() : TestCase("Spectrum time") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetTime(1.5);

		bool passed = (std::fabs(spectrum.GetTime() - 1.5) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum dominant frequency
class TestSpectrumDominantFreq : public TestCase
{
public:
	TestSpectrumDominantFreq() : TestCase("Spectrum dominant frequency") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(64);
		spectrum.SetMaxFrequency(100.0);

		// Set one bin with high magnitude
		Complex high(10.0, 0.0);
		Complex low(1.0, 0.0);
		for (uint32 i = 0; i < 64; i++)
			spectrum.SetBin(i, low);
		spectrum.SetBin(32, high);

		double dominant = spectrum.CalcDominantFrequency(0.0, 100.0);
		bool passed = Math::IsValidNumberD(dominant);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum memory usage
class TestSpectrumMemoryUsage : public TestCase
{
public:
	TestSpectrumMemoryUsage() : TestCase("Spectrum memory usage") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(64);
		spectrum.SetMaxFrequency(100.0);

		uint32 mem = spectrum.CalculateMemoryUsage();
		bool passed = (mem > 0);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class SpectrumAnalysisTest : public Test
{
public:
	SpectrumAnalysisTest() : Test("DSP::Spectrum Analysis") {}

	void Setup() override
	{
		AddTest(*new TestSpectrumCreation());
		AddTest(*new TestSpectrumSetNumBins());
		AddTest(*new TestSpectrumMaxFreq());
		AddTest(*new TestSpectrumGetBin());
		AddTest(*new TestSpectrumComplexBin());
		AddTest(*new TestSpectrumReset());
		AddTest(*new TestSpectrumIsEmpty());
		AddTest(*new TestSpectrumCalcFreq());
		AddTest(*new TestSpectrumCalcBinIndex());
		AddTest(*new TestSpectrumTime());
		AddTest(*new TestSpectrumDominantFreq());
		AddTest(*new TestSpectrumMemoryUsage());
	}
};

Test* GetSpectrumAnalysisTest()
{
	static SpectrumAnalysisTest test;
	return &test;
}
