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
#include <Engine/DSP/Spectrum.h>
#include <Engine/Core/Math.h>
#include <Engine/Core/ComplexMath.h>

using namespace Core;

// Test Spectrum construction with parameters
class TestSpectrumParameterConstruction : public TestCase
{
public:
	TestSpectrumParameterConstruction() : TestCase("Spectrum parameterized construction") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 32);

		bool passed = (spectrum.GetNumBins() == 32);
		passed = passed && (Math::AbsD(spectrum.GetMaxFrequency() - 100.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum Reset
class TestSpectrumReset : public TestCase
{
public:
	TestSpectrumReset() : TestCase("Spectrum Reset") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 8);

		// Set some values
		for (uint32 i = 0; i < 8; i++)
			spectrum.SetBin(i, Complex((double)i, 0.0));

		spectrum.Reset();

		bool passed = spectrum.IsEmpty();

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum SetBin/GetBin
class TestSpectrumBins : public TestCase
{
public:
	TestSpectrumBins() : TestCase("Spectrum SetBin/GetBin") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 8);

		spectrum.SetBin(0, Complex(1.5, 0.0));
		spectrum.SetBin(7, Complex(3.14, 0.0));

		bool passed = (Math::AbsD(spectrum.GetBin(0) - 1.5) < 0.001);
		passed = passed && (Math::AbsD(spectrum.GetBin(7) - 3.14) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum CalcFrequency
class TestSpectrumCalcFrequency : public TestCase
{
public:
	TestSpectrumCalcFrequency() : TestCase("Spectrum CalcFrequency") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 10);

		// First bin should be at frequency 0
		double freq0 = spectrum.CalcFrequency(0);
		bool passed = (Math::AbsD(freq0 - 0.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum CalcBinIndex
class TestSpectrumCalcBinIndex : public TestCase
{
public:
	TestSpectrumCalcBinIndex() : TestCase("Spectrum CalcBinIndex") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 10);

		// Frequency 0 should be bin 0
		uint32 bin0 = spectrum.CalcBinIndex(0.0);
		bool passed = (bin0 == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum GetFrequencyDecibels
class TestSpectrumDecibels : public TestCase
{
public:
	TestSpectrumDecibels() : TestCase("Spectrum GetFrequencyDecibels") {}

	bool Run() override
	{
		// 0 amplitude = -120 dB (minimum)
		double db0 = Spectrum::GetFrequencyDecibels(0.0);
		bool passed = (Math::AbsD(db0 - (-120.0)) < 0.01);

		// 1.0 amplitude = 0 dB
		double db1 = Spectrum::GetFrequencyDecibels(1.0);
		passed = passed && (Math::AbsD(db1 - 0.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum CalcMaxBin
class TestSpectrumCalcMaxBin : public TestCase
{
public:
	TestSpectrumCalcMaxBin() : TestCase("Spectrum CalcMaxBin") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 4);

		spectrum.SetBin(0, Complex(1.0, 0.0));
		spectrum.SetBin(1, Complex(5.0, 0.0));
		spectrum.SetBin(2, Complex(3.0, 0.0));
		spectrum.SetBin(3, Complex(2.0, 0.0));

		double maxVal = spectrum.CalcMaxBin(0, 3);

		bool passed = (Math::AbsD(maxVal - 5.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum CalcMinBin
class TestSpectrumCalcMinBin : public TestCase
{
public:
	TestSpectrumCalcMinBin() : TestCase("Spectrum CalcMinBin") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 4);

		spectrum.SetBin(0, Complex(5.0, 0.0));
		spectrum.SetBin(1, Complex(2.0, 0.0));
		spectrum.SetBin(2, Complex(8.0, 0.0));
		spectrum.SetBin(3, Complex(3.0, 0.0));

		double minVal = spectrum.CalcMinBin(0, 3);

		bool passed = (Math::AbsD(minVal - 2.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum GetComplexBin
class TestSpectrumGetComplexBin : public TestCase
{
public:
	TestSpectrumGetComplexBin() : TestCase("Spectrum GetComplexBin") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 4);

		Complex val(3.0, 4.0);
		spectrum.SetBin(0, val);

		Complex result = spectrum.GetComplexBin(0);

		bool passed = (Math::AbsD(result.mReal - 3.0) < 0.001);
		passed = passed && (Math::AbsD(result.mImag - 4.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum IsEmpty
class TestSpectrumIsEmpty : public TestCase
{
public:
	TestSpectrumIsEmpty() : TestCase("Spectrum IsEmpty") {}

	bool Run() override
	{
		Spectrum spectrum1;
		bool passed = spectrum1.IsEmpty();

		Spectrum spectrum2(0.0, 100.0, 8);
		passed = passed && (!spectrum2.IsEmpty());

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum SetNumBins
class TestSpectrumSetNumBins : public TestCase
{
public:
	TestSpectrumSetNumBins() : TestCase("Spectrum SetNumBins") {}

	bool Run() override
	{
		Spectrum spectrum;

		spectrum.SetNumBins(16);

		bool passed = (spectrum.GetNumBins() == 16);

		spectrum.SetNumBins(32);
		passed = passed && (spectrum.GetNumBins() == 32);

		mPassed = passed;
		return passed;
	}
};

// Test Spectrum Time
class TestSpectrumTime : public TestCase
{
public:
	TestSpectrumTime() : TestCase("Spectrum SetTime/GetTime") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 100.0, 8);

		spectrum.SetTime(1.5);

		bool passed = (Math::AbsD(spectrum.GetTime() - 1.5) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SpectrumExtendedTest : public Test
{
public:
	SpectrumExtendedTest() : Test("DSP::Spectrum Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestSpectrumParameterConstruction());
		AddTest(*new TestSpectrumReset());
		AddTest(*new TestSpectrumBins());
		AddTest(*new TestSpectrumCalcFrequency());
		AddTest(*new TestSpectrumCalcBinIndex());
		AddTest(*new TestSpectrumDecibels());
		AddTest(*new TestSpectrumCalcMaxBin());
		AddTest(*new TestSpectrumCalcMinBin());
		AddTest(*new TestSpectrumGetComplexBin());
		AddTest(*new TestSpectrumIsEmpty());
		AddTest(*new TestSpectrumSetNumBins());
		AddTest(*new TestSpectrumTime());
	}
};

Test* GetSpectrumExtendedTest()
{
	static SpectrumExtendedTest test;
	return &test;
}
