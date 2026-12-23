/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Spectrum statistics tests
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
		bool passed = true;  // No crash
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
		spectrum.SetNumBins(100);
		bool passed = (spectrum.GetNumBins() == 100);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum set max frequency
class TestSpectrumSetMaxFreq : public TestCase
{
public:
	TestSpectrumSetMaxFreq() : TestCase("Spectrum set max freq") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetMaxFrequency(128.0);
		double maxFreq = spectrum.GetMaxFrequency();
		bool passed = (std::fabs(maxFreq - 128.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum set bin value
class TestSpectrumSetBinValue : public TestCase
{
public:
	TestSpectrumSetBinValue() : TestCase("Spectrum set bin value") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(10);
		spectrum.SetBin(5, Complex(3.14, 0.0));
		double value = spectrum.GetBin(5);
		bool passed = (std::fabs(value - 3.14) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum calc frequency
class TestSpectrumCalcFrequency : public TestCase
{
public:
	TestSpectrumCalcFrequency() : TestCase("Spectrum calc frequency") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(100);
		spectrum.SetMaxFrequency(100.0);
		double freq = spectrum.CalcFrequency(50);
		bool passed = (std::fabs(freq - 50.0) < 1.0);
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
		spectrum.SetNumBins(10);
		for (uint32 i = 0; i < 10; i++)
			spectrum.SetBin(i, Complex(5.0, 0.0));
		spectrum.Reset();
		bool passed = true;  // Just check no crash
		mPassed = passed;
		return passed;
	}
};

// Test spectrum calc max bin
class TestSpectrumCalcMaxBin : public TestCase
{
public:
	TestSpectrumCalcMaxBin() : TestCase("Spectrum calc max bin") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(10);
		for (uint32 i = 0; i < 10; i++)
			spectrum.SetBin(i, Complex((double)i, 0.0));
		double maxVal = spectrum.CalcMaxBin();
		bool passed = (std::fabs(maxVal - 9.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum calc min bin
class TestSpectrumCalcMinBin : public TestCase
{
public:
	TestSpectrumCalcMinBin() : TestCase("Spectrum calc min bin") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(10);
		for (uint32 i = 0; i < 10; i++)
			spectrum.SetBin(i, Complex((double)(i + 5), 0.0));
		double minVal = spectrum.CalcMinBin();
		bool passed = (std::fabs(minVal - 5.0) < 0.001);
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
		mPassed = passed;
		return passed;
	}
};

// Test spectrum is not empty
class TestSpectrumIsNotEmpty : public TestCase
{
public:
	TestSpectrumIsNotEmpty() : TestCase("Spectrum is not empty") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(10);
		bool passed = !spectrum.IsEmpty();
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
		uint32 index = spectrum.CalcBinIndex(50.0);
		bool passed = (index == 50);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum set time
class TestSpectrumSetTime : public TestCase
{
public:
	TestSpectrumSetTime() : TestCase("Spectrum set time") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetTime(123.456);
		double time = spectrum.GetTime();
		bool passed = (std::fabs(time - 123.456) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class SpectrumStatisticsTest : public Test
{
public:
	SpectrumStatisticsTest() : Test("DSP::Spectrum Stats") {}

	void Setup() override
	{
		AddTest(*new TestSpectrumCreation());
		AddTest(*new TestSpectrumSetNumBins());
		AddTest(*new TestSpectrumSetMaxFreq());
		AddTest(*new TestSpectrumSetBinValue());
		AddTest(*new TestSpectrumCalcFrequency());
		AddTest(*new TestSpectrumReset());
		AddTest(*new TestSpectrumCalcMaxBin());
		AddTest(*new TestSpectrumCalcMinBin());
		AddTest(*new TestSpectrumIsEmpty());
		AddTest(*new TestSpectrumIsNotEmpty());
		AddTest(*new TestSpectrumCalcBinIndex());
		AddTest(*new TestSpectrumSetTime());
	}
};

Test* GetSpectrumStatisticsTest()
{
	static SpectrumStatisticsTest test;
	return &test;
}
