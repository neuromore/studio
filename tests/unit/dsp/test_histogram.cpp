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
#include <Engine/DSP/Histogram.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Histogram initialization
class TestHistogramInit : public TestCase
{
public:
	TestHistogramInit() : TestCase("Histogram initialization") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		if (hist.GetNumBins() != 10)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(hist.GetMinValue() - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(hist.GetMaxValue() - 100.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Bin width should be 10.0
		if (std::fabs(hist.GetBinWidth() - 10.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Histogram AddValue
class TestHistogramAddValue : public TestCase
{
public:
	TestHistogramAddValue() : TestCase("Histogram AddValue") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		hist.AddValue(5.0);   // Should go to bin 0
		hist.AddValue(15.0);  // Should go to bin 1
		hist.AddValue(25.0);  // Should go to bin 2

		if (hist.GetNumValues() != 3)
		{
			mPassed = false;
			return false;
		}

		// Check bins
		if (hist.GetBin(0) != 1 || hist.GetBin(1) != 1 || hist.GetBin(2) != 1)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Histogram Clear
class TestHistogramClear : public TestCase
{
public:
	TestHistogramClear() : TestCase("Histogram Clear") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		hist.AddValue(5.0);
		hist.AddValue(15.0);
		hist.AddValue(25.0);

		hist.Clear();

		if (hist.GetNumValues() != 0)
		{
			mPassed = false;
			return false;
		}

		// All bins should be zero
		for (uint32 i = 0; i < hist.GetNumBins(); i++)
		{
			if (hist.GetBin(i) != 0)
			{
				mPassed = false;
				return false;
			}
		}

		mPassed = true;
		return true;
	}
};

// Test Histogram CalcBinIndex
class TestHistogramCalcBinIndex : public TestCase
{
public:
	TestHistogramCalcBinIndex() : TestCase("Histogram CalcBinIndex") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		// Value 5 should be in bin 0 (range 0-10)
		if (hist.CalcBinIndex(5.0) != 0)
		{
			mPassed = false;
			return false;
		}

		// Value 15 should be in bin 1 (range 10-20)
		if (hist.CalcBinIndex(15.0) != 1)
		{
			mPassed = false;
			return false;
		}

		// Value 95 should be in bin 9 (range 90-100)
		if (hist.CalcBinIndex(95.0) != 9)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Histogram RemoveValue
class TestHistogramRemoveValue : public TestCase
{
public:
	TestHistogramRemoveValue() : TestCase("Histogram RemoveValue") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		hist.AddValue(5.0);
		hist.AddValue(15.0);

		if (hist.GetNumValues() != 2)
		{
			mPassed = false;
			return false;
		}

		hist.RemoveValue(5.0);

		if (hist.GetNumValues() != 1)
		{
			mPassed = false;
			return false;
		}

		if (hist.GetBin(0) != 0)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Histogram GetBinMinMaxValue
class TestHistogramBinMinMax : public TestCase
{
public:
	TestHistogramBinMinMax() : TestCase("Histogram bin min/max") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		// Bin 0 should have range [0, 10]
		if (std::fabs(hist.GetBinMinValue(0) - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(hist.GetBinMaxValue(0) - 10.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Bin 5 should have range [50, 60]
		if (std::fabs(hist.GetBinMinValue(5) - 50.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(hist.GetBinMaxValue(5) - 60.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Histogram FindHighBin
class TestHistogramFindHighBin : public TestCase
{
public:
	TestHistogramFindHighBin() : TestCase("Histogram FindHighBin") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		hist.AddValue(5.0);
		hist.AddValue(15.0);
		hist.AddValue(15.0);
		hist.AddValue(15.0);
		hist.AddValue(25.0);

		// FindHighBin returns the highest bin index with non-zero count
		// Bin 2 (25.0) is the highest bin with a value
		if (hist.FindHighBin() != 2)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Histogram CalcMaxCount
class TestHistogramCalcMaxCount : public TestCase
{
public:
	TestHistogramCalcMaxCount() : TestCase("Histogram CalcMaxCount") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		hist.AddValue(5.0);
		hist.AddValue(15.0);
		hist.AddValue(15.0);
		hist.AddValue(15.0);
		hist.AddValue(25.0);

		// Max count should be 3 (bin 1)
		if (hist.CalcMaxCount() != 3)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class HistogramTest : public Test
{
public:
	HistogramTest() : Test("DSP::Histogram Tests") {}

	void Setup() override
	{
		AddTest(*new TestHistogramInit());
		AddTest(*new TestHistogramAddValue());
		AddTest(*new TestHistogramClear());
		AddTest(*new TestHistogramCalcBinIndex());
		AddTest(*new TestHistogramRemoveValue());
		AddTest(*new TestHistogramBinMinMax());
		AddTest(*new TestHistogramFindHighBin());
		AddTest(*new TestHistogramCalcMaxCount());
	}
};

// Export function for test runner
Test* GetHistogramTest()
{
	// Use static local to avoid global static initialization issues
	static HistogramTest test;
	return &test;
}
