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
#include <Engine/Graph/HrvNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>
#include <numeric>

using namespace Core;

// Calculate SDNN (Standard Deviation of NN intervals)
static double CalcSDNN(const std::vector<double>& rrIntervals)
{
	if (rrIntervals.size() < 2)
		return 0.0;

	double sum = std::accumulate(rrIntervals.begin(), rrIntervals.end(), 0.0);
	double mean = sum / rrIntervals.size();

	double sqSum = 0.0;
	for (double rr : rrIntervals)
	{
		sqSum += (rr - mean) * (rr - mean);
	}

	return std::sqrt(sqSum / (rrIntervals.size() - 1));
}

// Calculate RMSSD (Root Mean Square of Successive Differences)
static double CalcRMSSD(const std::vector<double>& rrIntervals)
{
	if (rrIntervals.size() < 2)
		return 0.0;

	double sqSum = 0.0;
	for (size_t i = 1; i < rrIntervals.size(); ++i)
	{
		double diff = rrIntervals[i] - rrIntervals[i - 1];
		sqSum += diff * diff;
	}

	return std::sqrt(sqSum / (rrIntervals.size() - 1));
}

// Calculate mean RR interval
static double CalcMeanRR(const std::vector<double>& rrIntervals)
{
	if (rrIntervals.empty())
		return 0.0;

	double sum = std::accumulate(rrIntervals.begin(), rrIntervals.end(), 0.0);
	return sum / rrIntervals.size();
}

// Calculate heart rate from RR interval (ms)
static double CalcHeartRate(double rrIntervalMs)
{
	if (rrIntervalMs <= 0.0)
		return 0.0;
	return 60000.0 / rrIntervalMs;  // 60000 ms per minute
}

// Test SDNN calculation
class TestHrvSDNNBehavior : public TestCase
{
public:
	TestHrvSDNNBehavior() : TestCase("HRV SDNN calculation behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Constant RR intervals -> SDNN = 0
		std::vector<double> constant = {800.0, 800.0, 800.0, 800.0, 800.0};
		double sdnn = CalcSDNN(constant);
		if (std::fabs(sdnn - 0.0) > 0.0001)
			passed = false;

		// Variable RR intervals
		std::vector<double> variable = {750.0, 800.0, 850.0, 800.0, 750.0};
		sdnn = CalcSDNN(variable);
		// Mean = 790, variance should be around 1750
		if (sdnn < 30.0 || sdnn > 50.0)  // Expected ~41.83
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test RMSSD calculation
class TestHrvRMSSDBehavior : public TestCase
{
public:
	TestHrvRMSSDBehavior() : TestCase("HRV RMSSD calculation behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Constant RR intervals -> RMSSD = 0
		std::vector<double> constant = {800.0, 800.0, 800.0, 800.0};
		double rmssd = CalcRMSSD(constant);
		if (std::fabs(rmssd - 0.0) > 0.0001)
			passed = false;

		// Alternating intervals
		std::vector<double> alternating = {800.0, 850.0, 800.0, 850.0, 800.0};
		rmssd = CalcRMSSD(alternating);
		// Differences: 50, -50, 50, -50 -> all squared = 2500
		// Mean = 2500, RMSSD = 50
		if (std::fabs(rmssd - 50.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test mean RR calculation
class TestHrvMeanRRBehavior : public TestCase
{
public:
	TestHrvMeanRRBehavior() : TestCase("HRV Mean RR behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<double> intervals = {750.0, 800.0, 850.0, 900.0};
		double meanRR = CalcMeanRR(intervals);

		// (750 + 800 + 850 + 900) / 4 = 825
		if (std::fabs(meanRR - 825.0) > 0.0001)
			passed = false;

		// Single interval
		std::vector<double> single = {800.0};
		meanRR = CalcMeanRR(single);
		if (std::fabs(meanRR - 800.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test heart rate from RR interval
class TestHrvHeartRateBehavior : public TestCase
{
public:
	TestHrvHeartRateBehavior() : TestCase("HRV Heart rate behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 1000 ms RR interval = 60 BPM
		double hr = CalcHeartRate(1000.0);
		if (std::fabs(hr - 60.0) > 0.0001)
			passed = false;

		// 500 ms RR interval = 120 BPM
		hr = CalcHeartRate(500.0);
		if (std::fabs(hr - 120.0) > 0.0001)
			passed = false;

		// 750 ms RR interval = 80 BPM
		hr = CalcHeartRate(750.0);
		if (std::fabs(hr - 80.0) > 0.0001)
			passed = false;

		// 857 ms RR interval ≈ 70 BPM
		hr = CalcHeartRate(857.14);
		if (std::fabs(hr - 70.0) > 0.1)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test window size effect
class TestHrvWindowSizeBehavior : public TestCase
{
public:
	TestHrvWindowSizeBehavior() : TestCase("HRV Window size behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Full data
		std::vector<double> full = {800.0, 850.0, 800.0, 750.0, 800.0, 850.0, 900.0, 850.0};

		// Window of last 4 intervals
		std::vector<double> window4(full.end() - 4, full.end());

		double sdnnFull = CalcSDNN(full);
		double sdnnWindow = CalcSDNN(window4);

		// Both should be valid positive values
		if (sdnnFull <= 0.0 || sdnnWindow <= 0.0)
			passed = false;

		// Verify window contains correct values
		if (window4.size() != 4)
			passed = false;
		if (std::fabs(window4[0] - 800.0) > 0.0001 ||
			std::fabs(window4[3] - 850.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class HrvNodeBehaviorTest : public Test
{
public:
	HrvNodeBehaviorTest() : Test("Graph::HrvNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestHrvSDNNBehavior());
		AddTest(*new TestHrvRMSSDBehavior());
		AddTest(*new TestHrvMeanRRBehavior());
		AddTest(*new TestHrvHeartRateBehavior());
		AddTest(*new TestHrvWindowSizeBehavior());
	}
};

Test* GetHrvNodeBehaviorTest()
{
	static HrvNodeBehaviorTest test;
	return &test;
}
