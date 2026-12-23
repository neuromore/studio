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
#include <Engine/DSP/Histogram.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Histogram default constructor
class TestHistogramDefaultConstructor : public TestCase
{
public:
	TestHistogramDefaultConstructor() : TestCase("Histogram default constructor") {}

	bool Run() override
	{
		Histogram hist;

		bool passed = (hist.GetNumBins() == 0);
		passed = passed && (hist.GetNumValues() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Histogram parameterized constructor
class TestHistogramParamConstructor : public TestCase
{
public:
	TestHistogramParamConstructor() : TestCase("Histogram parameterized constructor") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		bool passed = (hist.GetNumBins() == 10);
		passed = passed && (Math::AbsD(hist.GetMinValue() - 0.0) < 0.001);
		passed = passed && (Math::AbsD(hist.GetMaxValue() - 100.0) < 0.001);
		passed = passed && (Math::AbsD(hist.GetBinWidth() - 10.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Histogram Init
class TestHistogramInit : public TestCase
{
public:
	TestHistogramInit() : TestCase("Histogram Init") {}

	bool Run() override
	{
		Histogram hist;
		hist.Init(20, -50.0, 50.0);

		bool passed = (hist.GetNumBins() == 20);
		passed = passed && (Math::AbsD(hist.GetMinValue() + 50.0) < 0.001);
		passed = passed && (Math::AbsD(hist.GetMaxValue() - 50.0) < 0.001);
		passed = passed && (Math::AbsD(hist.GetBinWidth() - 5.0) < 0.001);

		mPassed = passed;
		return passed;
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

		hist.AddValue(25.0);
		hist.AddValue(25.0);
		hist.AddValue(75.0);

		bool passed = (hist.GetNumValues() == 3);
		// 25.0 should be in bin 2 (20-30)
		// 75.0 should be in bin 7 (70-80)
		passed = passed && (hist.GetBin(2) == 2);
		passed = passed && (hist.GetBin(7) == 1);

		mPassed = passed;
		return passed;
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

		hist.AddValue(50.0);
		hist.AddValue(50.0);
		hist.AddValue(50.0);

		bool passed = (hist.GetNumValues() == 3);

		hist.RemoveValue(50.0);
		passed = passed && (hist.GetNumValues() == 2);

		hist.RemoveValue(50.0);
		passed = passed && (hist.GetNumValues() == 1);

		mPassed = passed;
		return passed;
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

		hist.AddValue(25.0);
		hist.AddValue(50.0);
		hist.AddValue(75.0);

		hist.Clear();

		bool passed = (hist.GetNumValues() == 0);
		for (uint32 i = 0; i < hist.GetNumBins(); i++)
		{
			passed = passed && (hist.GetBin(i) == 0);
		}

		mPassed = passed;
		return passed;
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

		bool passed = (hist.CalcBinIndex(5.0) == 0);   // 0-10
		passed = passed && (hist.CalcBinIndex(15.0) == 1);  // 10-20
		passed = passed && (hist.CalcBinIndex(95.0) == 9);  // 90-100

		mPassed = passed;
		return passed;
	}
};

// Test Histogram GetBinMinValue/MaxValue
class TestHistogramGetBinValues : public TestCase
{
public:
	TestHistogramGetBinValues() : TestCase("Histogram GetBinMinValue/MaxValue") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		// Bin 0: 0-10
		bool passed = (Math::AbsD(hist.GetBinMinValue(0) - 0.0) < 0.001);
		passed = passed && (Math::AbsD(hist.GetBinMaxValue(0) - 10.0) < 0.001);

		// Bin 5: 50-60
		passed = passed && (Math::AbsD(hist.GetBinMinValue(5) - 50.0) < 0.001);
		passed = passed && (Math::AbsD(hist.GetBinMaxValue(5) - 60.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Histogram basic bin access
class TestHistogramBinAccess : public TestCase
{
public:
	TestHistogramBinAccess() : TestCase("Histogram bin access") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		// Initially all bins should be 0
		bool passed = true;
		for (uint32 i = 0; i < hist.GetNumBins(); i++)
		{
			passed = passed && (hist.GetBin(i) == 0);
		}

		// Add some values and verify
		hist.AddValue(25.0);
		passed = passed && (hist.GetNumValues() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test Histogram CalcMinCount/MaxCount
class TestHistogramCalcCounts : public TestCase
{
public:
	TestHistogramCalcCounts() : TestCase("Histogram CalcMinCount/MaxCount") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		hist.AddValue(25.0);
		hist.AddValue(25.0);
		hist.AddValue(25.0);  // 3 values in bin 2

		hist.AddValue(50.0);  // 1 value in bin 5

		uint32 maxCount = hist.CalcMaxCount();
		uint32 minCount = hist.CalcMinCount();

		bool passed = (maxCount == 3);
		passed = passed && (minCount == 0);  // Most bins are empty

		mPassed = passed;
		return passed;
	}
};

// Test Histogram SetBin
class TestHistogramSetBin : public TestCase
{
public:
	TestHistogramSetBin() : TestCase("Histogram SetBin") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		hist.SetBin(5, 42);

		bool passed = (hist.GetBin(5) == 42);

		mPassed = passed;
		return passed;
	}
};

// Test Histogram with negative range
class TestHistogramNegativeRange : public TestCase
{
public:
	TestHistogramNegativeRange() : TestCase("Histogram negative range") {}

	bool Run() override
	{
		Histogram hist(10, -100.0, 0.0);

		bool passed = (Math::AbsD(hist.GetMinValue() + 100.0) < 0.001);
		passed = passed && (Math::AbsD(hist.GetMaxValue() - 0.0) < 0.001);

		hist.AddValue(-50.0);
		passed = passed && (hist.GetNumValues() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test Histogram uniform distribution
class TestHistogramUniformDistribution : public TestCase
{
public:
	TestHistogramUniformDistribution() : TestCase("Histogram uniform distribution") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		// Add one value to each bin
		for (int i = 0; i < 10; i++)
		{
			hist.AddValue(i * 10.0 + 5.0);
		}

		bool passed = (hist.GetNumValues() == 10);

		// Each bin should have exactly 1 value
		for (uint32 i = 0; i < hist.GetNumBins(); i++)
		{
			passed = passed && (hist.GetBin(i) == 1);
		}

		mPassed = passed;
		return passed;
	}
};

// Test Histogram edge values
class TestHistogramEdgeValues : public TestCase
{
public:
	TestHistogramEdgeValues() : TestCase("Histogram edge values") {}

	bool Run() override
	{
		Histogram hist(10, 0.0, 100.0);

		// Add edge values
		hist.AddValue(0.0);    // Should go to bin 0
		hist.AddValue(100.0);  // Should go to last bin

		bool passed = (hist.GetNumValues() == 2);
		passed = passed && (hist.GetBin(0) >= 1);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class HistogramExtendedTest : public Test
{
public:
	HistogramExtendedTest() : Test("DSP::Histogram Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestHistogramDefaultConstructor());
		AddTest(*new TestHistogramParamConstructor());
		AddTest(*new TestHistogramInit());
		AddTest(*new TestHistogramAddValue());
		AddTest(*new TestHistogramRemoveValue());
		AddTest(*new TestHistogramClear());
		AddTest(*new TestHistogramCalcBinIndex());
		AddTest(*new TestHistogramGetBinValues());
		AddTest(*new TestHistogramBinAccess());
		AddTest(*new TestHistogramCalcCounts());
		AddTest(*new TestHistogramSetBin());
		AddTest(*new TestHistogramNegativeRange());
		AddTest(*new TestHistogramUniformDistribution());
		AddTest(*new TestHistogramEdgeValues());
	}
};

Test* GetHistogramExtendedTest()
{
	static HistogramExtendedTest test;
	return &test;
}
