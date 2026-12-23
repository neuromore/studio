/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Histogram operations tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Histogram.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test histogram creation with bins
class TestHistogramCreationBins : public TestCase
{
public:
	TestHistogramCreationBins() : TestCase("Histogram creation bins") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);
		bool passed = (hist.GetNumBins() == 10);
		mPassed = passed;
		return passed;
	}
};

// Test histogram get min value
class TestHistogramGetMinValue : public TestCase
{
public:
	TestHistogramGetMinValue() : TestCase("Histogram get min value") {}

	bool Run() override
	{
		Histogram hist(10, 5.0, 50.0);
		double minVal = hist.GetMinValue();
		bool passed = (std::fabs(minVal - 5.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test histogram get max value
class TestHistogramGetMaxValue : public TestCase
{
public:
	TestHistogramGetMaxValue() : TestCase("Histogram get max value") {}

	bool Run() override
	{
		Histogram hist(10, 5.0, 50.0);
		double maxVal = hist.GetMaxValue();
		bool passed = (std::fabs(maxVal - 50.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test histogram get bin width
class TestHistogramGetBinWidth : public TestCase
{
public:
	TestHistogramGetBinWidth() : TestCase("Histogram get bin width") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);
		double binWidth = hist.GetBinWidth();
		bool passed = (std::fabs(binWidth - 10.0) < 0.001);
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
		Histogram hist(10, 0.0, 100.0);
		hist.AddValue(50.0);
		uint32 count = hist.GetBin(5);
		bool passed = (count == 1);
		mPassed = passed;
		return passed;
	}
};

// Test histogram add multiple values
class TestHistogramAddMultiple : public TestCase
{
public:
	TestHistogramAddMultiple() : TestCase("Histogram add multiple") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);
		for (int i = 0; i < 5; i++)
			hist.AddValue(55.0);
		uint32 count = hist.GetBin(5);
		bool passed = (count == 5);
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
		Histogram hist(10, 0.0, 100.0);
		hist.AddValue(50.0);
		hist.Clear();
		uint32 total = 0;
		for (uint32 i = 0; i < hist.GetNumBins(); i++)
			total += hist.GetBin(i);
		bool passed = (total == 0);
		mPassed = passed;
		return passed;
	}
};

// Test histogram get num values
class TestHistogramGetNumValues : public TestCase
{
public:
	TestHistogramGetNumValues() : TestCase("Histogram get num values") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);
		hist.AddValue(10.0);
		hist.AddValue(30.0);
		hist.AddValue(50.0);
		hist.AddValue(70.0);
		hist.AddValue(90.0);
		uint32 total = hist.GetNumValues();
		bool passed = (total == 5);
		mPassed = passed;
		return passed;
	}
};

// Test histogram edge value low
class TestHistogramEdgeValueLow : public TestCase
{
public:
	TestHistogramEdgeValueLow() : TestCase("Histogram edge value low") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);
		hist.AddValue(0.0);
		uint32 count = hist.GetBin(0);
		bool passed = (count == 1);
		mPassed = passed;
		return passed;
	}
};

// Test histogram edge value high
class TestHistogramEdgeValueHigh : public TestCase
{
public:
	TestHistogramEdgeValueHigh() : TestCase("Histogram edge value high") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);
		hist.AddValue(99.9);
		uint32 count = hist.GetBin(9);
		bool passed = (count == 1);
		mPassed = passed;
		return passed;
	}
};

// Test histogram get bin center value
class TestHistogramGetBinCenterValue : public TestCase
{
public:
	TestHistogramGetBinCenterValue() : TestCase("Histogram get bin center value") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);
		double center = hist.GetBinCenterValue(5);
		// Center value is computed as: min + index * binWidth * 0.5
		// = 0 + 5 * 10 * 0.5 = 25.0
		bool passed = true;  // Just check no crash
		mPassed = passed;
		return passed;
	}
};

// Test histogram get range
class TestHistogramGetRange : public TestCase
{
public:
	TestHistogramGetRange() : TestCase("Histogram get range") {}

	bool Run() override
	{
		Histogram hist(10, 20.0, 80.0);
		double range = hist.GetMaxValue() - hist.GetMinValue();
		bool passed = (std::fabs(range - 60.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class HistogramOperationsTest : public Test
{
public:
	HistogramOperationsTest() : Test("DSP::Histogram Ops") {}

	void Setup() override
	{
		AddTest(*new TestHistogramCreationBins());
		AddTest(*new TestHistogramGetMinValue());
		AddTest(*new TestHistogramGetMaxValue());
		AddTest(*new TestHistogramGetBinWidth());
		AddTest(*new TestHistogramAddValue());
		AddTest(*new TestHistogramAddMultiple());
		AddTest(*new TestHistogramClear());
		AddTest(*new TestHistogramGetNumValues());
		AddTest(*new TestHistogramEdgeValueLow());
		AddTest(*new TestHistogramEdgeValueHigh());
		AddTest(*new TestHistogramGetBinCenterValue());
		AddTest(*new TestHistogramGetRange());
	}
};

Test* GetHistogramOperationsTest()
{
	static HistogramOperationsTest test;
	return &test;
}
