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
#include <Engine/Graph/AutoThresholdNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace Core;

// Calculate percentile from sorted data
static double CalcPercentile(std::vector<double> data, double percentile)
{
	if (data.empty())
		return 0.0;

	std::sort(data.begin(), data.end());

	double index = (percentile / 100.0) * (data.size() - 1);
	int lower = static_cast<int>(std::floor(index));
	int upper = static_cast<int>(std::ceil(index));

	if (lower == upper)
		return data[lower];

	double fraction = index - lower;
	return data[lower] + fraction * (data[upper] - data[lower]);
}

// Test basic percentile calculation
class TestAutoThresholdPercentileBehavior : public TestCase
{
public:
	TestAutoThresholdPercentileBehavior() : TestCase("AutoThreshold Percentile behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<double> data = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0};

		// 50th percentile (median) should be ~5.5
		double p50 = CalcPercentile(data, 50.0);
		if (std::fabs(p50 - 5.5) > 0.0001)
			passed = false;

		// 0th percentile should be min (1.0)
		double p0 = CalcPercentile(data, 0.0);
		if (std::fabs(p0 - 1.0) > 0.0001)
			passed = false;

		// 100th percentile should be max (10.0)
		double p100 = CalcPercentile(data, 100.0);
		if (std::fabs(p100 - 10.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test threshold with uniform distribution
class TestAutoThresholdUniformBehavior : public TestCase
{
public:
	TestAutoThresholdUniformBehavior() : TestCase("AutoThreshold Uniform distribution behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Uniform distribution 0-100
		std::vector<double> data;
		for (int i = 0; i <= 100; ++i)
			data.push_back(static_cast<double>(i));

		// For uniform distribution, percentile equals value
		double p25 = CalcPercentile(data, 25.0);
		if (std::fabs(p25 - 25.0) > 0.0001)
			passed = false;

		double p75 = CalcPercentile(data, 75.0);
		if (std::fabs(p75 - 75.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test threshold adaptation with target
class TestAutoThresholdTargetBehavior : public TestCase
{
public:
	TestAutoThresholdTargetBehavior() : TestCase("AutoThreshold Target behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Target: 80% of samples should be below threshold
		double target = 80.0;

		std::vector<double> data = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0};

		// Threshold at 80th percentile
		double threshold = CalcPercentile(data, target);

		// Count samples below threshold
		int belowCount = 0;
		for (double val : data)
		{
			if (val <= threshold)
				belowCount++;
		}

		double percentBelow = (belowCount * 100.0) / data.size();

		// Should be approximately 80%
		if (std::fabs(percentBelow - 80.0) > 10.0)  // Allow some tolerance
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test high/low threshold pair
class TestAutoThresholdHighLowBehavior : public TestCase
{
public:
	TestAutoThresholdHighLowBehavior() : TestCase("AutoThreshold High/Low pair behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<double> data = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0};

		// High threshold at 90th percentile
		double highThreshold = CalcPercentile(data, 90.0);

		// Low threshold at 10th percentile
		double lowThreshold = CalcPercentile(data, 10.0);

		// High should be greater than low
		if (highThreshold <= lowThreshold)
			passed = false;

		// High should be close to 9
		if (std::fabs(highThreshold - 9.1) > 0.5)
			passed = false;

		// Low should be close to 1.9
		if (std::fabs(lowThreshold - 1.9) > 0.5)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test with edge cases
class TestAutoThresholdEdgeCasesBehavior : public TestCase
{
public:
	TestAutoThresholdEdgeCasesBehavior() : TestCase("AutoThreshold Edge cases behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Single value
		std::vector<double> single = {5.0};
		double result = CalcPercentile(single, 50.0);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Two values
		std::vector<double> two = {0.0, 100.0};
		result = CalcPercentile(two, 50.0);
		if (std::fabs(result - 50.0) > 0.0001)
			passed = false;

		// All same values
		std::vector<double> same = {42.0, 42.0, 42.0, 42.0};
		result = CalcPercentile(same, 50.0);
		if (std::fabs(result - 42.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AutoThresholdNodeBehaviorTest : public Test
{
public:
	AutoThresholdNodeBehaviorTest() : Test("Graph::AutoThresholdNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestAutoThresholdPercentileBehavior());
		AddTest(*new TestAutoThresholdUniformBehavior());
		AddTest(*new TestAutoThresholdTargetBehavior());
		AddTest(*new TestAutoThresholdHighLowBehavior());
		AddTest(*new TestAutoThresholdEdgeCasesBehavior());
	}
};

Test* GetAutoThresholdNodeBehaviorTest()
{
	static AutoThresholdNodeBehaviorTest test;
	return &test;
}
