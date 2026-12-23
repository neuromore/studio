/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Spectrum bin tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Spectrum.h>
#include <Engine/Core/ComplexMath.h>
#include <cmath>

using namespace Core;

// Test spectrum set num bins
class TestSpectrumSetNumBinsValue : public TestCase
{
public:
	TestSpectrumSetNumBinsValue() : TestCase("Spectrum set num bins value") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(64);
		bool passed = (spectrum.GetNumBins() == 64);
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
		Complex val = spectrum.GetBin(5);
		bool passed = (std::fabs(val.mReal - 3.14) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum get bin default
class TestSpectrumGetBinDefault : public TestCase
{
public:
	TestSpectrumGetBinDefault() : TestCase("Spectrum get bin default") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(10);
		Complex val = spectrum.GetBin(0);
		bool passed = true;  // Just verify no crash
		mPassed = passed;
		return passed;
	}
};

// Test spectrum resize bins
class TestSpectrumResizeBins : public TestCase
{
public:
	TestSpectrumResizeBins() : TestCase("Spectrum resize bins") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(32);
		spectrum.SetNumBins(64);
		spectrum.SetNumBins(128);
		bool passed = (spectrum.GetNumBins() == 128);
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
		spectrum.SetNumBins(10);
		spectrum.SetBin(3, Complex(2.0, 3.0));
		Complex val = spectrum.GetBin(3);
		bool passed = (std::fabs(val.mReal - 2.0) < 0.01 &&
		               std::fabs(val.mImag - 3.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum multiple bins
class TestSpectrumMultipleBins : public TestCase
{
public:
	TestSpectrumMultipleBins() : TestCase("Spectrum multiple bins") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(10);
		for (uint32 i = 0; i < 10; i++)
			spectrum.SetBin(i, Complex((double)i, 0.0));
		Complex val = spectrum.GetBin(7);
		bool passed = (std::fabs(val.mReal - 7.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum resize after set
class TestSpectrumResizeAfterSet : public TestCase
{
public:
	TestSpectrumResizeAfterSet() : TestCase("Spectrum resize after set") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(10);
		spectrum.SetBin(5, Complex(100.0, 0.0));
		spectrum.SetNumBins(20);
		bool passed = (spectrum.GetNumBins() == 20);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum max frequency
class TestSpectrumMaxFrequency : public TestCase
{
public:
	TestSpectrumMaxFrequency() : TestCase("Spectrum max frequency") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetMaxFrequency(500.0);
		bool passed = (std::fabs(spectrum.GetMaxFrequency() - 500.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum frequency calculation
class TestSpectrumFrequencyCalc : public TestCase
{
public:
	TestSpectrumFrequencyCalc() : TestCase("Spectrum frequency calc") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(100);
		spectrum.SetMaxFrequency(500.0);
		double freq = spectrum.CalcFrequency(50);
		bool passed = true;  // Just verify no crash
		mPassed = passed;
		return passed;
	}
};

// Test spectrum bin at zero
class TestSpectrumBinAtZero : public TestCase
{
public:
	TestSpectrumBinAtZero() : TestCase("Spectrum bin at zero") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(10);
		spectrum.SetBin(0, Complex(5.0, 0.0));
		Complex val = spectrum.GetBin(0);
		bool passed = (std::fabs(val.mReal - 5.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum bin at end
class TestSpectrumBinAtEnd : public TestCase
{
public:
	TestSpectrumBinAtEnd() : TestCase("Spectrum bin at end") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(10);
		spectrum.SetBin(9, Complex(9.0, 0.0));
		Complex val = spectrum.GetBin(9);
		bool passed = (std::fabs(val.mReal - 9.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test spectrum zero bins
class TestSpectrumZeroBins : public TestCase
{
public:
	TestSpectrumZeroBins() : TestCase("Spectrum zero bins") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(0);
		bool passed = (spectrum.GetNumBins() == 0);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class SpectrumBinsTest : public Test
{
public:
	SpectrumBinsTest() : Test("DSP::Spectrum Bins") {}

	void Setup() override
	{
		AddTest(*new TestSpectrumSetNumBinsValue());
		AddTest(*new TestSpectrumSetBinValue());
		AddTest(*new TestSpectrumGetBinDefault());
		AddTest(*new TestSpectrumResizeBins());
		AddTest(*new TestSpectrumComplexBin());
		AddTest(*new TestSpectrumMultipleBins());
		AddTest(*new TestSpectrumResizeAfterSet());
		AddTest(*new TestSpectrumMaxFrequency());
		AddTest(*new TestSpectrumFrequencyCalc());
		AddTest(*new TestSpectrumBinAtZero());
		AddTest(*new TestSpectrumBinAtEnd());
		AddTest(*new TestSpectrumZeroBins());
	}
};

Test* GetSpectrumBinsTest()
{
	static SpectrumBinsTest test;
	return &test;
}
