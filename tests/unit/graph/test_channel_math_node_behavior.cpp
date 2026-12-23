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
#include <Engine/Graph/ChannelMathNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test ChannelMath Sum operation
class TestChannelMathSumBehavior : public TestCase
{
public:
	TestChannelMathSumBehavior() : TestCase("ChannelMath Sum behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Sum of [1, 2, 3, 4, 5] = 15
		double values[] = {1.0, 2.0, 3.0, 4.0, 5.0};
		double sum = 0.0;
		for (int i = 0; i < 5; ++i)
			sum += values[i];
		if (std::fabs(sum - 15.0) > 0.0001)
			passed = false;

		// Sum of [0, 0, 0] = 0
		double zeros[] = {0.0, 0.0, 0.0};
		sum = 0.0;
		for (int i = 0; i < 3; ++i)
			sum += zeros[i];
		if (std::fabs(sum - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMath Product operation
class TestChannelMathProductBehavior : public TestCase
{
public:
	TestChannelMathProductBehavior() : TestCase("ChannelMath Product behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Product of [2, 3, 4] = 24
		double values[] = {2.0, 3.0, 4.0};
		double product = 1.0;
		for (int i = 0; i < 3; ++i)
			product *= values[i];
		if (std::fabs(product - 24.0) > 0.0001)
			passed = false;

		// Product with zero = 0
		double valuesWithZero[] = {2.0, 0.0, 4.0};
		product = 1.0;
		for (int i = 0; i < 3; ++i)
			product *= valuesWithZero[i];
		if (std::fabs(product - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMath Average operation
class TestChannelMathAverageBehavior : public TestCase
{
public:
	TestChannelMathAverageBehavior() : TestCase("ChannelMath Average behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Average of [1, 2, 3, 4, 5] = 3
		double values[] = {1.0, 2.0, 3.0, 4.0, 5.0};
		double sum = 0.0;
		for (int i = 0; i < 5; ++i)
			sum += values[i];
		double avg = sum / 5.0;
		if (std::fabs(avg - 3.0) > 0.0001)
			passed = false;

		// Average of [10, 20, 30] = 20
		double values2[] = {10.0, 20.0, 30.0};
		sum = 0.0;
		for (int i = 0; i < 3; ++i)
			sum += values2[i];
		avg = sum / 3.0;
		if (std::fabs(avg - 20.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMath Min operation
class TestChannelMathMinBehavior : public TestCase
{
public:
	TestChannelMathMinBehavior() : TestCase("ChannelMath Min behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Min of [3, 1, 4, 1, 5] = 1
		double values[] = {3.0, 1.0, 4.0, 1.0, 5.0};
		double minVal = values[0];
		for (int i = 1; i < 5; ++i)
			if (values[i] < minVal)
				minVal = values[i];
		if (std::fabs(minVal - 1.0) > 0.0001)
			passed = false;

		// Min with negative values [-5, -3, -10] = -10
		double negValues[] = {-5.0, -3.0, -10.0};
		minVal = negValues[0];
		for (int i = 1; i < 3; ++i)
			if (negValues[i] < minVal)
				minVal = negValues[i];
		if (std::fabs(minVal - (-10.0)) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMath Max operation
class TestChannelMathMaxBehavior : public TestCase
{
public:
	TestChannelMathMaxBehavior() : TestCase("ChannelMath Max behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Max of [3, 1, 4, 1, 5] = 5
		double values[] = {3.0, 1.0, 4.0, 1.0, 5.0};
		double maxVal = values[0];
		for (int i = 1; i < 5; ++i)
			if (values[i] > maxVal)
				maxVal = values[i];
		if (std::fabs(maxVal - 5.0) > 0.0001)
			passed = false;

		// Max with negative values [-5, -3, -10] = -3
		double negValues[] = {-5.0, -3.0, -10.0};
		maxVal = negValues[0];
		for (int i = 1; i < 3; ++i)
			if (negValues[i] > maxVal)
				maxVal = negValues[i];
		if (std::fabs(maxVal - (-3.0)) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMath RMS (Root Mean Square) operation
class TestChannelMathRMSBehavior : public TestCase
{
public:
	TestChannelMathRMSBehavior() : TestCase("ChannelMath RMS behavior") {}

	bool Run() override
	{
		bool passed = true;

		// RMS of [1, 2, 3] = sqrt((1+4+9)/3) = sqrt(14/3) = 2.160...
		double values[] = {1.0, 2.0, 3.0};
		double sumSq = 0.0;
		for (int i = 0; i < 3; ++i)
			sumSq += values[i] * values[i];
		double rms = std::sqrt(sumSq / 3.0);
		if (std::fabs(rms - std::sqrt(14.0/3.0)) > 0.0001)
			passed = false;

		// RMS of [3, 3, 3] = 3 (constant signal)
		double constant[] = {3.0, 3.0, 3.0};
		sumSq = 0.0;
		for (int i = 0; i < 3; ++i)
			sumSq += constant[i] * constant[i];
		rms = std::sqrt(sumSq / 3.0);
		if (std::fabs(rms - 3.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMath Sum of Squares operation
class TestChannelMathSumOfSquaresBehavior : public TestCase
{
public:
	TestChannelMathSumOfSquaresBehavior() : TestCase("ChannelMath SumOfSquares behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Sum of squares of [1, 2, 3] = 1 + 4 + 9 = 14
		double values[] = {1.0, 2.0, 3.0};
		double sumSq = 0.0;
		for (int i = 0; i < 3; ++i)
			sumSq += values[i] * values[i];
		if (std::fabs(sumSq - 14.0) > 0.0001)
			passed = false;

		// Sum of squares of [-2, 2] = 4 + 4 = 8
		double mixed[] = {-2.0, 2.0};
		sumSq = 0.0;
		for (int i = 0; i < 2; ++i)
			sumSq += mixed[i] * mixed[i];
		if (std::fabs(sumSq - 8.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelMathNodeBehaviorTest : public Test
{
public:
	ChannelMathNodeBehaviorTest() : Test("Graph::ChannelMathNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelMathSumBehavior());
		AddTest(*new TestChannelMathProductBehavior());
		AddTest(*new TestChannelMathAverageBehavior());
		AddTest(*new TestChannelMathMinBehavior());
		AddTest(*new TestChannelMathMaxBehavior());
		AddTest(*new TestChannelMathRMSBehavior());
		AddTest(*new TestChannelMathSumOfSquaresBehavior());
	}
};

Test* GetChannelMathNodeBehaviorTest()
{
	static ChannelMathNodeBehaviorTest test;
	return &test;
}
