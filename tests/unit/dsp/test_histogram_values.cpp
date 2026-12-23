/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Histogram value tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Histogram.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test histogram creation
class TestHistogramCreate : public TestCase
{
public:
	TestHistogramCreate() : TestCase("Histogram create") {}

	bool Run() override
	{
		Histogram hist;
		bool passed = (hist.GetNumBins() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test histogram init
class TestHistogramInit : public TestCase
{
public:
	TestHistogramInit() : TestCase("Histogram init") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(100, 0.0, 100.0);

		bool passed = (hist.GetNumBins() == 100);
		mPassed = passed;
		return passed;
	}
};

// Test histogram range
class TestHistogramRange : public TestCase
{
public:
	TestHistogramRange() : TestCase("Histogram range") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(10, 0.0, 10.0);

		bool passed = (std::fabs(hist.GetMinValue() - 0.0) < 0.001);
		passed = passed && (std::fabs(hist.GetMaxValue() - 10.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test histogram add value
class TestHistogramAddValue : public TestCase
{
public:
	TestHistogramAddValue() : TestCase("Histogram add value") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(10, 0.0, 10.0);
		hist.Clear();

		hist.AddValue(5.0);

		uint32 count = hist.GetBin(5);
		bool passed = (count >= 1);
		mPassed = passed;
		return passed;
	}
};

// Test histogram clear
class TestHistogramClear : public TestCase
{
public:
	TestHistogramClear() : TestCase("Histogram clear") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(10, 0.0, 10.0);

		hist.AddValue(5.0);
		hist.AddValue(5.0);
		hist.Clear();

		uint32 total = 0;
		for (uint32 i = 0; i < 10; i++)
			total += hist.GetBin(i);

		bool passed = (total == 0);
		mPassed = passed;
		return passed;
	}
};

// Test histogram multiple values
class TestHistogramMultipleValues : public TestCase
{
public:
	TestHistogramMultipleValues() : TestCase("Histogram multiple values") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(100, 0.0, 100.0);
		hist.Clear();

		for (int i = 0; i < 1000; i++)
			hist.AddValue(50.0);

		uint32 count = hist.GetBin(50);
		bool passed = (count == 1000);
		mPassed = passed;
		return passed;
	}
};

// Test histogram bin width
class TestHistogramBinWidth : public TestCase
{
public:
	TestHistogramBinWidth() : TestCase("Histogram bin width") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(10, 0.0, 100.0);

		// Each bin should cover 10 units
		double width = hist.GetBinWidth();
		bool passed = (std::fabs(width - 10.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test histogram num values
class TestHistogramNumValues : public TestCase
{
public:
	TestHistogramNumValues() : TestCase("Histogram num values") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(10, 0.0, 10.0);
		hist.Clear();

		for (int i = 0; i < 100; i++)
			hist.AddValue(i % 10);

		uint32 total = hist.GetNumValues();
		bool passed = (total == 100);
		mPassed = passed;
		return passed;
	}
};

// Test histogram calc bin index
class TestHistogramCalcBinIndex : public TestCase
{
public:
	TestHistogramCalcBinIndex() : TestCase("Histogram calc bin index") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(10, 0.0, 100.0);

		uint32 idx = hist.CalcBinIndex(55.0);
		bool passed = (idx == 5);
		mPassed = passed;
		return passed;
	}
};

// Test histogram edge values
class TestHistogramEdgeValues : public TestCase
{
public:
	TestHistogramEdgeValues() : TestCase("Histogram edge values") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(10, 0.0, 10.0);
		hist.Clear();

		hist.AddValue(0.0);
		hist.AddValue(9.9);

		bool passed = (hist.GetNumValues() >= 2);
		mPassed = passed;
		return passed;
	}
};

// Test histogram uniform distribution
class TestHistogramUniform : public TestCase
{
public:
	TestHistogramUniform() : TestCase("Histogram uniform") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(10, 0.0, 10.0);
		hist.Clear();

		for (int i = 0; i < 10; i++)
			hist.AddValue(i + 0.5);

		// Each bin should have 1 value
		bool passed = true;
		for (uint32 i = 0; i < 10 && passed; i++)
		{
			if (hist.GetBin(i) != 1)
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test histogram large bins
class TestHistogramLargeBins : public TestCase
{
public:
	TestHistogramLargeBins() : TestCase("Histogram large bins") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(1000, 0.0, 1000.0);
		hist.Clear();

		for (int i = 0; i < 500; i++)
			hist.AddValue(i);

		bool passed = (hist.GetNumValues() == 500);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class HistogramValuesTest : public Test
{
public:
	HistogramValuesTest() : Test("DSP::Histogram Values") {}

	void Setup() override
	{
		AddTest(*new TestHistogramCreate());
		AddTest(*new TestHistogramInit());
		AddTest(*new TestHistogramRange());
		AddTest(*new TestHistogramAddValue());
		AddTest(*new TestHistogramClear());
		AddTest(*new TestHistogramMultipleValues());
		AddTest(*new TestHistogramBinWidth());
		AddTest(*new TestHistogramNumValues());
		AddTest(*new TestHistogramCalcBinIndex());
		AddTest(*new TestHistogramEdgeValues());
		AddTest(*new TestHistogramUniform());
		AddTest(*new TestHistogramLargeBins());
	}
};

Test* GetHistogramValuesTest()
{
	static HistogramValuesTest test;
	return &test;
}
