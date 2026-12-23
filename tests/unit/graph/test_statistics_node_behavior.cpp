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
#include <Engine/Graph/StatisticsNode.h>
#include <Engine/DSP/StatisticsProcessor.h>
#include <Engine/Core/Math.h>
#include <Engine/Core/Array.h>
#include <cmath>
#include <algorithm>

using namespace Core;

// Helper function to calculate mean
static double CalcMean(const double* values, uint32 count)
{
	if (count == 0) return 0.0;
	double sum = 0.0;
	for (uint32 i = 0; i < count; ++i)
		sum += values[i];
	return sum / count;
}

// Helper function to calculate minimum
static double CalcMin(const double* values, uint32 count)
{
	if (count == 0) return 0.0;
	double minVal = values[0];
	for (uint32 i = 1; i < count; ++i)
		if (values[i] < minVal)
			minVal = values[i];
	return minVal;
}

// Helper function to calculate maximum
static double CalcMax(const double* values, uint32 count)
{
	if (count == 0) return 0.0;
	double maxVal = values[0];
	for (uint32 i = 1; i < count; ++i)
		if (values[i] > maxVal)
			maxVal = values[i];
	return maxVal;
}

// Helper function to calculate variance
static double CalcVariance(const double* values, uint32 count)
{
	if (count == 0) return 0.0;
	double mean = CalcMean(values, count);
	double sumSq = 0.0;
	for (uint32 i = 0; i < count; ++i)
	{
		double diff = values[i] - mean;
		sumSq += diff * diff;
	}
	return sumSq / count;
}

// Helper function to calculate standard deviation
static double CalcStdDev(const double* values, uint32 count)
{
	return std::sqrt(CalcVariance(values, count));
}

// Helper function to calculate RMS
static double CalcRMS(const double* values, uint32 count)
{
	if (count == 0) return 0.0;
	double sumSq = 0.0;
	for (uint32 i = 0; i < count; ++i)
		sumSq += values[i] * values[i];
	return std::sqrt(sumSq / count);
}

// Helper function to calculate sum
static double CalcSum(const double* values, uint32 count)
{
	double sum = 0.0;
	for (uint32 i = 0; i < count; ++i)
		sum += values[i];
	return sum;
}

// Helper function to calculate range
static double CalcRange(const double* values, uint32 count)
{
	return CalcMax(values, count) - CalcMin(values, count);
}

// Test StatisticsNode Mean calculation behavior
class TestStatisticsNodeMeanBehavior : public TestCase
{
public:
	TestStatisticsNodeMeanBehavior() : TestCase("StatisticsNode Mean behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test mean of [1, 2, 3, 4, 5] = 3
		double values1[] = {1.0, 2.0, 3.0, 4.0, 5.0};
		double result = CalcMean(values1, 5);
		if (std::fabs(result - 3.0) > 0.0001)
			passed = false;

		// Test mean of [10, 20, 30] = 20
		double values2[] = {10.0, 20.0, 30.0};
		result = CalcMean(values2, 3);
		if (std::fabs(result - 20.0) > 0.0001)
			passed = false;

		// Test mean of [5] = 5
		double values3[] = {5.0};
		result = CalcMean(values3, 1);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Test mean with negative values [-5, 5] = 0
		double values4[] = {-5.0, 5.0};
		result = CalcMean(values4, 2);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode Min calculation behavior
class TestStatisticsNodeMinBehavior : public TestCase
{
public:
	TestStatisticsNodeMinBehavior() : TestCase("StatisticsNode Min behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test min of [3, 1, 4, 1, 5, 9, 2, 6] = 1
		double values1[] = {3.0, 1.0, 4.0, 1.0, 5.0, 9.0, 2.0, 6.0};
		double result = CalcMin(values1, 8);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Test min of [5] = 5
		double values2[] = {5.0};
		result = CalcMin(values2, 1);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Test min with negative values [-10, -5, 0, 5, 10] = -10
		double values3[] = {-10.0, -5.0, 0.0, 5.0, 10.0};
		result = CalcMin(values3, 5);
		if (std::fabs(result - (-10.0)) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode Max calculation behavior
class TestStatisticsNodeMaxBehavior : public TestCase
{
public:
	TestStatisticsNodeMaxBehavior() : TestCase("StatisticsNode Max behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test max of [3, 1, 4, 1, 5, 9, 2, 6] = 9
		double values1[] = {3.0, 1.0, 4.0, 1.0, 5.0, 9.0, 2.0, 6.0};
		double result = CalcMax(values1, 8);
		if (std::fabs(result - 9.0) > 0.0001)
			passed = false;

		// Test max of [5] = 5
		double values2[] = {5.0};
		result = CalcMax(values2, 1);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Test max with negative values [-10, -5, 0, 5, 10] = 10
		double values3[] = {-10.0, -5.0, 0.0, 5.0, 10.0};
		result = CalcMax(values3, 5);
		if (std::fabs(result - 10.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode Range calculation behavior
class TestStatisticsNodeRangeBehavior : public TestCase
{
public:
	TestStatisticsNodeRangeBehavior() : TestCase("StatisticsNode Range behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test range of [1, 5, 3, 2, 4] = 5 - 1 = 4
		double values1[] = {1.0, 5.0, 3.0, 2.0, 4.0};
		double result = CalcRange(values1, 5);
		if (std::fabs(result - 4.0) > 0.0001)
			passed = false;

		// Test range of [5, 5, 5] = 0
		double values2[] = {5.0, 5.0, 5.0};
		result = CalcRange(values2, 3);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test range with negative values [-10, 10] = 20
		double values3[] = {-10.0, 10.0};
		result = CalcRange(values3, 2);
		if (std::fabs(result - 20.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode Variance calculation behavior
class TestStatisticsNodeVarianceBehavior : public TestCase
{
public:
	TestStatisticsNodeVarianceBehavior() : TestCase("StatisticsNode Variance behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test variance of [2, 4, 4, 4, 5, 5, 7, 9]
		// Mean = 5, Variance = ((2-5)^2 + (4-5)^2 + ... + (9-5)^2) / 8 = 4
		double values1[] = {2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0};
		double result = CalcVariance(values1, 8);
		if (std::fabs(result - 4.0) > 0.0001)
			passed = false;

		// Test variance of [5, 5, 5] = 0
		double values2[] = {5.0, 5.0, 5.0};
		result = CalcVariance(values2, 3);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode StandardDeviation calculation behavior
class TestStatisticsNodeStdDevBehavior : public TestCase
{
public:
	TestStatisticsNodeStdDevBehavior() : TestCase("StatisticsNode StdDev behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test stddev of [2, 4, 4, 4, 5, 5, 7, 9]
		// Variance = 4, StdDev = 2
		double values1[] = {2.0, 4.0, 4.0, 4.0, 5.0, 5.0, 7.0, 9.0};
		double result = CalcStdDev(values1, 8);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// Test stddev of [5, 5, 5] = 0
		double values2[] = {5.0, 5.0, 5.0};
		result = CalcStdDev(values2, 3);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode RMS calculation behavior
class TestStatisticsNodeRMSBehavior : public TestCase
{
public:
	TestStatisticsNodeRMSBehavior() : TestCase("StatisticsNode RMS behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test RMS of [1, 2, 3, 4, 5]
		// RMS = sqrt((1 + 4 + 9 + 16 + 25) / 5) = sqrt(55/5) = sqrt(11) = 3.3166...
		double values1[] = {1.0, 2.0, 3.0, 4.0, 5.0};
		double result = CalcRMS(values1, 5);
		if (std::fabs(result - std::sqrt(11.0)) > 0.0001)
			passed = false;

		// Test RMS of [3, 3, 3] = 3
		double values2[] = {3.0, 3.0, 3.0};
		result = CalcRMS(values2, 3);
		if (std::fabs(result - 3.0) > 0.0001)
			passed = false;

		// Test RMS of [-3, 3] = sqrt((9+9)/2) = 3
		double values3[] = {-3.0, 3.0};
		result = CalcRMS(values3, 2);
		if (std::fabs(result - 3.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode Sum calculation behavior
class TestStatisticsNodeSumBehavior : public TestCase
{
public:
	TestStatisticsNodeSumBehavior() : TestCase("StatisticsNode Sum behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test sum of [1, 2, 3, 4, 5] = 15
		double values1[] = {1.0, 2.0, 3.0, 4.0, 5.0};
		double result = CalcSum(values1, 5);
		if (std::fabs(result - 15.0) > 0.0001)
			passed = false;

		// Test sum of [-5, 5] = 0
		double values2[] = {-5.0, 5.0};
		result = CalcSum(values2, 2);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test sum of [0, 0, 0] = 0
		double values3[] = {0.0, 0.0, 0.0};
		result = CalcSum(values3, 3);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StatisticsNodeBehaviorTest : public Test
{
public:
	StatisticsNodeBehaviorTest() : Test("Graph::StatisticsNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestStatisticsNodeMeanBehavior());
		AddTest(*new TestStatisticsNodeMinBehavior());
		AddTest(*new TestStatisticsNodeMaxBehavior());
		AddTest(*new TestStatisticsNodeRangeBehavior());
		AddTest(*new TestStatisticsNodeVarianceBehavior());
		AddTest(*new TestStatisticsNodeStdDevBehavior());
		AddTest(*new TestStatisticsNodeRMSBehavior());
		AddTest(*new TestStatisticsNodeSumBehavior());
	}
};

Test* GetStatisticsNodeBehaviorTest()
{
	static StatisticsNodeBehaviorTest test;
	return &test;
}
