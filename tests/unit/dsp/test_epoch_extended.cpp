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
#include <Engine/DSP/Epoch.h>
#include <Engine/DSP/Channel.h>
#include <Engine/DSP/WindowFunction.h>
#include <Engine/Core/Math.h>
#include <Engine/Core/Array.h>

using namespace Core;

// Test Epoch Product
class TestEpochProduct : public TestCase
{
public:
	TestEpochProduct() : TestCase("Epoch Product") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// Add data: 1, 2, 3, 4
		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);
		channel.AddSample(4.0);

		Epoch epoch(&channel, 4);
		epoch.SetPosition(3);

		// Product = 1 * 2 * 3 * 4 = 24
		double product = epoch.Product();
		bool passed = (Math::AbsD(product - 24.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch SS (Sum of Squares)
class TestEpochSS : public TestCase
{
public:
	TestEpochSS() : TestCase("Epoch Sum of Squares") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// Add data: 1, 2, 3
		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		Epoch epoch(&channel, 3);
		epoch.SetPosition(2);

		// SS = 1^2 + 2^2 + 3^2 = 1 + 4 + 9 = 14
		double ss = epoch.SS();
		bool passed = (Math::AbsD(ss - 14.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch RMS
class TestEpochRMS : public TestCase
{
public:
	TestEpochRMS() : TestCase("Epoch RMS") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// Add data: 1, 2, 3
		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);

		Epoch epoch(&channel, 3);
		epoch.SetPosition(2);

		// RMS = sqrt(mean(SS)) = sqrt((1+4+9)/3) = sqrt(14/3) = sqrt(4.666...) ≈ 2.16
		double rms = epoch.RMS();
		double expected = Math::SqrtD(14.0 / 3.0);
		bool passed = (Math::AbsD(rms - expected) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch Variance
class TestEpochVariance : public TestCase
{
public:
	TestEpochVariance() : TestCase("Epoch Variance") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// Add data: 2, 4, 4, 4, 5, 5, 7, 9
		channel.AddSample(2.0);
		channel.AddSample(4.0);
		channel.AddSample(4.0);
		channel.AddSample(4.0);
		channel.AddSample(5.0);
		channel.AddSample(5.0);
		channel.AddSample(7.0);
		channel.AddSample(9.0);

		Epoch epoch(&channel, 8);
		epoch.SetPosition(7);

		// Mean = 5
		// Variance = sum((x - mean)^2) / (n-1)  (Bessel's correction)
		// = ((2-5)^2 + (4-5)^2 + (4-5)^2 + (4-5)^2 + (5-5)^2 + (5-5)^2 + (7-5)^2 + (9-5)^2) / 7
		// = (9 + 1 + 1 + 1 + 0 + 0 + 4 + 16) / 7 = 32 / 7 = 4.571...
		double variance = epoch.Variance();
		bool passed = (Math::AbsD(variance - 32.0/7.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch StdDev
class TestEpochStdDev : public TestCase
{
public:
	TestEpochStdDev() : TestCase("Epoch StdDev") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// Add data: 2, 4, 4, 4, 5, 5, 7, 9
		channel.AddSample(2.0);
		channel.AddSample(4.0);
		channel.AddSample(4.0);
		channel.AddSample(4.0);
		channel.AddSample(5.0);
		channel.AddSample(5.0);
		channel.AddSample(7.0);
		channel.AddSample(9.0);

		Epoch epoch(&channel, 8);
		epoch.SetPosition(7);

		// StdDev = sqrt(Variance) = sqrt(32/7) = 2.138...
		double stdDev = epoch.StdDev();
		bool passed = (Math::AbsD(stdDev - Math::SqrtD(32.0/7.0)) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch GeometricMean
class TestEpochGeometricMean : public TestCase
{
public:
	TestEpochGeometricMean() : TestCase("Epoch GeometricMean") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// Add data: 2, 8
		channel.AddSample(2.0);
		channel.AddSample(8.0);

		Epoch epoch(&channel, 2);
		epoch.SetPosition(1);

		// Geometric mean of 2 and 8 = sqrt(2*8) = sqrt(16) = 4
		double geomMean = epoch.GeometricMean();
		bool passed = (Math::AbsD(geomMean - 4.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch HarmonicMean
class TestEpochHarmonicMean : public TestCase
{
public:
	TestEpochHarmonicMean() : TestCase("Epoch HarmonicMean") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// Add data: 1, 4, 4
		channel.AddSample(1.0);
		channel.AddSample(4.0);
		channel.AddSample(4.0);

		Epoch epoch(&channel, 3);
		epoch.SetPosition(2);

		// Harmonic mean = n / sum(1/x) = 3 / (1/1 + 1/4 + 1/4) = 3 / 1.5 = 2
		double harmMean = epoch.HarmonicMean();
		bool passed = (Math::AbsD(harmMean - 2.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch Median
class TestEpochMedian : public TestCase
{
public:
	TestEpochMedian() : TestCase("Epoch Median") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// Add data: 1, 3, 3, 6, 7, 8, 9
		channel.AddSample(1.0);
		channel.AddSample(3.0);
		channel.AddSample(3.0);
		channel.AddSample(6.0);
		channel.AddSample(7.0);
		channel.AddSample(8.0);
		channel.AddSample(9.0);

		Epoch epoch(&channel, 7);
		epoch.SetPosition(6);

		Array<double> sortingArray;
		double median = epoch.Median(sortingArray);
		// Median of 7 elements is element at index 3 (0-indexed), which is 6
		bool passed = (Math::AbsD(median - 6.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch Percentile
class TestEpochPercentile : public TestCase
{
public:
	TestEpochPercentile() : TestCase("Epoch Percentile") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(20);

		// Add 10 values: 1, 2, 3, 4, 5, 6, 7, 8, 9, 10
		for (int i = 1; i <= 10; i++)
		{
			channel.AddSample(static_cast<double>(i));
		}

		Epoch epoch(&channel, 10);
		epoch.SetPosition(9);

		Array<double> sortingArray;

		// 50th percentile should be around 5.5 (median)
		double p50 = epoch.Percentile(50, sortingArray);
		bool passed = (p50 >= 5.0 && p50 <= 6.0);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch with uniform data
class TestEpochUniformData : public TestCase
{
public:
	TestEpochUniformData() : TestCase("Epoch uniform data") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// All values are 5
		for (int i = 0; i < 5; i++)
		{
			channel.AddSample(5.0);
		}

		Epoch epoch(&channel, 5);
		epoch.SetPosition(4);

		bool passed = (Math::AbsD(epoch.Mean() - 5.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.Min() - 5.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.Max() - 5.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.Range() - 0.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.Variance() - 0.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.StdDev() - 0.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch with single value
class TestEpochSingleValue : public TestCase
{
public:
	TestEpochSingleValue() : TestCase("Epoch single value") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		channel.AddSample(42.0);

		Epoch epoch(&channel, 1);
		epoch.SetPosition(0);

		bool passed = (Math::AbsD(epoch.Sum() - 42.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.Mean() - 42.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.Min() - 42.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.Max() - 42.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.GetFirstSample() - 42.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.GetLastSample() - 42.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch GetSample
class TestEpochGetSample : public TestCase
{
public:
	TestEpochGetSample() : TestCase("Epoch GetSample") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		channel.AddSample(1.0);
		channel.AddSample(2.0);
		channel.AddSample(3.0);
		channel.AddSample(4.0);
		channel.AddSample(5.0);

		Epoch epoch(&channel, 5);
		epoch.SetPosition(4);

		bool passed = (Math::AbsD(epoch.GetSample(0) - 1.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.GetSample(1) - 2.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.GetSample(2) - 3.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.GetSample(3) - 4.0) < 0.001);
		passed = passed && (Math::AbsD(epoch.GetSample(4) - 5.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch with negative values
class TestEpochNegativeValues : public TestCase
{
public:
	TestEpochNegativeValues() : TestCase("Epoch negative values") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		channel.AddSample(-5.0);
		channel.AddSample(-3.0);
		channel.AddSample(0.0);
		channel.AddSample(3.0);
		channel.AddSample(5.0);

		Epoch epoch(&channel, 5);
		epoch.SetPosition(4);

		// Sum = -5 + -3 + 0 + 3 + 5 = 0
		bool passed = (Math::AbsD(epoch.Sum() - 0.0) < 0.001);
		// Mean = 0
		passed = passed && (Math::AbsD(epoch.Mean() - 0.0) < 0.001);
		// Min = -5
		passed = passed && (Math::AbsD(epoch.Min() - (-5.0)) < 0.001);
		// Max = 5
		passed = passed && (Math::AbsD(epoch.Max() - 5.0) < 0.001);
		// Range = 10
		passed = passed && (Math::AbsD(epoch.Range() - 10.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch SetWindowFunction
class TestEpochSetWindowFunction : public TestCase
{
public:
	TestEpochSetWindowFunction() : TestCase("Epoch SetWindowFunction") {}

	bool Run() override
	{
		Epoch epoch;

		// Test initially nullptr
		bool passed = (epoch.GetWindowFunction() == nullptr);

		// Create static window function to avoid memory issues
		static WindowFunction wf;
		wf.SetType(WindowFunction::WINDOWFUNCTION_HANN);
		epoch.SetWindowFunction(&wf);

		passed = passed && (epoch.GetWindowFunction() == &wf);

		// Clear the window function
		epoch.SetWindowFunction(nullptr);
		passed = passed && (epoch.GetWindowFunction() == nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch Quantile
class TestEpochQuantile : public TestCase
{
public:
	TestEpochQuantile() : TestCase("Epoch Quantile") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		// Add data: 1, 2, 3, 4, 5, 6, 7, 8
		for (int i = 1; i <= 8; i++)
		{
			channel.AddSample(static_cast<double>(i));
		}

		Epoch epoch(&channel, 8);
		epoch.SetPosition(7);

		Array<double> sortingArray;

		// 4-quantile, n=2 should give approximate median
		double q = epoch.Quantile(4, 2, sortingArray);
		bool passed = (q >= 4.0 && q <= 5.0);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch with large values
class TestEpochLargeValues : public TestCase
{
public:
	TestEpochLargeValues() : TestCase("Epoch large values") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		channel.AddSample(1000000.0);
		channel.AddSample(2000000.0);
		channel.AddSample(3000000.0);

		Epoch epoch(&channel, 3);
		epoch.SetPosition(2);

		bool passed = (Math::AbsD(epoch.Sum() - 6000000.0) < 1.0);
		passed = passed && (Math::AbsD(epoch.Mean() - 2000000.0) < 1.0);
		passed = passed && (Math::AbsD(epoch.Min() - 1000000.0) < 1.0);
		passed = passed && (Math::AbsD(epoch.Max() - 3000000.0) < 1.0);

		mPassed = passed;
		return passed;
	}
};

// Test Epoch with small values
class TestEpochSmallValues : public TestCase
{
public:
	TestEpochSmallValues() : TestCase("Epoch small values") {}

	bool Run() override
	{
		Channel<double> channel;
		channel.SetSampleRate(100.0);
		channel.SetBufferSize(10);

		channel.AddSample(0.001);
		channel.AddSample(0.002);
		channel.AddSample(0.003);

		Epoch epoch(&channel, 3);
		epoch.SetPosition(2);

		bool passed = (Math::AbsD(epoch.Sum() - 0.006) < 0.0001);
		passed = passed && (Math::AbsD(epoch.Mean() - 0.002) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class EpochExtendedTest : public Test
{
public:
	EpochExtendedTest() : Test("DSP::Epoch Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestEpochProduct());
		AddTest(*new TestEpochSS());
		AddTest(*new TestEpochRMS());
		AddTest(*new TestEpochVariance());
		AddTest(*new TestEpochStdDev());
		AddTest(*new TestEpochGeometricMean());
		AddTest(*new TestEpochHarmonicMean());
		AddTest(*new TestEpochMedian());
		AddTest(*new TestEpochPercentile());
		AddTest(*new TestEpochUniformData());
		AddTest(*new TestEpochSingleValue());
		AddTest(*new TestEpochGetSample());
		AddTest(*new TestEpochNegativeValues());
		AddTest(*new TestEpochSetWindowFunction());
		AddTest(*new TestEpochQuantile());
		AddTest(*new TestEpochLargeValues());
		AddTest(*new TestEpochSmallValues());
	}
};

Test* GetEpochExtendedTest()
{
	static EpochExtendedTest test;
	return &test;
}
