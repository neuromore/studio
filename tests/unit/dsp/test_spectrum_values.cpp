/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Spectrum value tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Spectrum.h>
#include <Engine/Core/Math.h>
#include <Engine/Core/ComplexMath.h>
#include <cmath>

using namespace Core;

// Test Spectrum creation
class TestSpectrumCreate : public TestCase
{
public:
	TestSpectrumCreate() : TestCase("Spectrum create") {}

	bool Run() override
	{
		Spectrum spectrum;
		bool passed = (spectrum.GetNumBins() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test Spectrum set num bins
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

// Test Spectrum max frequency
class TestSpectrumMaxFrequency : public TestCase
{
public:
	TestSpectrumMaxFrequency() : TestCase("Spectrum max frequency") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetMaxFrequency(50.0);
		bool passed = (std::fabs(spectrum.GetMaxFrequency() - 50.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Spectrum set/get bin
class TestSpectrumSetGetBin : public TestCase
{
public:
	TestSpectrumSetGetBin() : TestCase("Spectrum set/get bin") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(64);
		spectrum.SetBin(10, Complex(3.0, 4.0));

		double mag = spectrum.GetBin(10);
		// Magnitude of (3,4) = 5
		bool passed = (std::fabs(mag - 5.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Spectrum is empty
class TestSpectrumIsEmpty : public TestCase
{
public:
	TestSpectrumIsEmpty() : TestCase("Spectrum is empty") {}

	bool Run() override
	{
		Spectrum spectrum;
		bool wasEmpty = spectrum.IsEmpty();
		spectrum.SetNumBins(32);
		bool notEmpty = !spectrum.IsEmpty();

		bool passed = (wasEmpty && notEmpty);
		mPassed = passed;
		return passed;
	}
};

// Test Spectrum reset
class TestSpectrumReset : public TestCase
{
public:
	TestSpectrumReset() : TestCase("Spectrum reset") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(64);
		spectrum.SetMaxFrequency(100.0);
		spectrum.Reset();

		bool passed = spectrum.IsEmpty();
		mPassed = passed;
		return passed;
	}
};

// Test Spectrum time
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

// Test Spectrum calc frequency
class TestSpectrumCalcFrequency : public TestCase
{
public:
	TestSpectrumCalcFrequency() : TestCase("Spectrum calc frequency") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(100);
		spectrum.SetMaxFrequency(50.0);

		// Bin at index 50 should be at 25 Hz (halfway)
		double freq = spectrum.CalcFrequency(50);
		bool passed = (std::fabs(freq - 25.0) < 0.5);
		mPassed = passed;
		return passed;
	}
};

// Test Spectrum calc bin index
class TestSpectrumCalcBinIndex : public TestCase
{
public:
	TestSpectrumCalcBinIndex() : TestCase("Spectrum calc bin index") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(100);
		spectrum.SetMaxFrequency(50.0);

		uint32 idx = spectrum.CalcBinIndex(25.0);
		bool passed = (idx == 50);
		mPassed = passed;
		return passed;
	}
};

// Test Spectrum multiple bins
class TestSpectrumMultipleBins : public TestCase
{
public:
	TestSpectrumMultipleBins() : TestCase("Spectrum multiple bins") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(256);
		spectrum.SetMaxFrequency(128.0);

		bool passed = true;
		for (uint32 i = 0; i < 256; i++)
		{
			spectrum.SetBin(i, Complex(1.0, 0.0));
			if (std::fabs(spectrum.GetBin(i) - 1.0) > 0.001)
			{
				passed = false;
				break;
			}
		}
		mPassed = passed;
		return passed;
	}
};

// Test Spectrum complex bin
class TestSpectrumComplexBin : public TestCase
{
public:
	TestSpectrumComplexBin() : TestCase("Spectrum complex bin") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(32);
		spectrum.SetBin(5, Complex(1.0, 1.0));

		Complex c = spectrum.GetComplexBin(5);
		bool passed = (std::fabs(c.mReal - 1.0) < 0.001 && std::fabs(c.mImag - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Spectrum memory usage
class TestSpectrumMemoryUsage : public TestCase
{
public:
	TestSpectrumMemoryUsage() : TestCase("Spectrum memory usage") {}

	bool Run() override
	{
		Spectrum spectrum;
		spectrum.SetNumBins(512);

		uint32 memUsage = spectrum.CalculateMemoryUsage();
		bool passed = (memUsage > 0);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class SpectrumValuesTest : public Test
{
public:
	SpectrumValuesTest() : Test("DSP::Spectrum Values") {}

	void Setup() override
	{
		AddTest(*new TestSpectrumCreate());
		AddTest(*new TestSpectrumSetNumBins());
		AddTest(*new TestSpectrumMaxFrequency());
		AddTest(*new TestSpectrumSetGetBin());
		AddTest(*new TestSpectrumIsEmpty());
		AddTest(*new TestSpectrumReset());
		AddTest(*new TestSpectrumTime());
		AddTest(*new TestSpectrumCalcFrequency());
		AddTest(*new TestSpectrumCalcBinIndex());
		AddTest(*new TestSpectrumMultipleBins());
		AddTest(*new TestSpectrumComplexBin());
		AddTest(*new TestSpectrumMemoryUsage());
	}
};

Test* GetSpectrumValuesTest()
{
	static SpectrumValuesTest test;
	return &test;
}
