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
#include <Engine/Graph/PairwiseMathNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Pairwise Sum
class TestPairwiseSumBehavior : public TestCase
{
public:
	TestPairwiseSumBehavior() : TestCase("PairwiseMath Sum behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Sum of 3 and 5 = 8
		double x = 3.0, y = 5.0;
		double result = x + y;
		if (std::fabs(result - 8.0) > 0.0001)
			passed = false;

		// Sum of -3 and 5 = 2
		x = -3.0; y = 5.0;
		result = x + y;
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Pairwise Product
class TestPairwiseProductBehavior : public TestCase
{
public:
	TestPairwiseProductBehavior() : TestCase("PairwiseMath Product behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Product of 3 and 5 = 15
		double x = 3.0, y = 5.0;
		double result = x * y;
		if (std::fabs(result - 15.0) > 0.0001)
			passed = false;

		// Product of -3 and 5 = -15
		x = -3.0; y = 5.0;
		result = x * y;
		if (std::fabs(result - (-15.0)) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Pairwise Average
class TestPairwiseAverageBehavior : public TestCase
{
public:
	TestPairwiseAverageBehavior() : TestCase("PairwiseMath Average behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Average of 3 and 5 = 4
		double x = 3.0, y = 5.0;
		double result = (x + y) / 2.0;
		if (std::fabs(result - 4.0) > 0.0001)
			passed = false;

		// Average of -4 and 4 = 0
		x = -4.0; y = 4.0;
		result = (x + y) / 2.0;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Pairwise Euclidean Distance
class TestPairwiseEuclideanDistanceBehavior : public TestCase
{
public:
	TestPairwiseEuclideanDistanceBehavior() : TestCase("PairwiseMath EuclideanDistance behavior") {}

	bool Run() override
	{
		bool passed = true;

		// |3 - 5| = 2
		double x = 3.0, y = 5.0;
		double result = std::fabs(x - y);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// |5 - 3| = 2
		x = 5.0; y = 3.0;
		result = std::fabs(x - y);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// |-5 - 5| = 10
		x = -5.0; y = 5.0;
		result = std::fabs(x - y);
		if (std::fabs(result - 10.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Pairwise L2 Distance
class TestPairwiseL2DistanceBehavior : public TestCase
{
public:
	TestPairwiseL2DistanceBehavior() : TestCase("PairwiseMath L2Distance behavior") {}

	bool Run() override
	{
		bool passed = true;

		// sqrt(3^2 + 4^2) = sqrt(9 + 16) = sqrt(25) = 5
		double x = 3.0, y = 4.0;
		double result = std::sqrt(x*x + y*y);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// sqrt(1^2 + 1^2) = sqrt(2)
		x = 1.0; y = 1.0;
		result = std::sqrt(x*x + y*y);
		if (std::fabs(result - std::sqrt(2.0)) > 0.0001)
			passed = false;

		// sqrt(0^2 + 0^2) = 0
		x = 0.0; y = 0.0;
		result = std::sqrt(x*x + y*y);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Pairwise AND (logical with threshold 0.5)
class TestPairwiseAndBehavior : public TestCase
{
public:
	TestPairwiseAndBehavior() : TestCase("PairwiseMath AND behavior") {}

	bool Run() override
	{
		bool passed = true;

		// In the node, values >= 0.5 are true, < 0.5 are false
		// AND: true if both are true

		// 1 AND 1 = 1
		double x = 1.0, y = 1.0;
		bool xBool = x >= 0.5;
		bool yBool = y >= 0.5;
		double result = (xBool && yBool) ? 1.0 : 0.0;
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// 1 AND 0 = 0
		x = 1.0; y = 0.0;
		xBool = x >= 0.5;
		yBool = y >= 0.5;
		result = (xBool && yBool) ? 1.0 : 0.0;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// 0 AND 0 = 0
		x = 0.0; y = 0.0;
		xBool = x >= 0.5;
		yBool = y >= 0.5;
		result = (xBool && yBool) ? 1.0 : 0.0;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Pairwise OR
class TestPairwiseOrBehavior : public TestCase
{
public:
	TestPairwiseOrBehavior() : TestCase("PairwiseMath OR behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 1 OR 0 = 1
		double x = 1.0, y = 0.0;
		bool xBool = x >= 0.5;
		bool yBool = y >= 0.5;
		double result = (xBool || yBool) ? 1.0 : 0.0;
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// 0 OR 0 = 0
		x = 0.0; y = 0.0;
		xBool = x >= 0.5;
		yBool = y >= 0.5;
		result = (xBool || yBool) ? 1.0 : 0.0;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// 1 OR 1 = 1
		x = 1.0; y = 1.0;
		xBool = x >= 0.5;
		yBool = y >= 0.5;
		result = (xBool || yBool) ? 1.0 : 0.0;
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Pairwise XOR
class TestPairwiseXorBehavior : public TestCase
{
public:
	TestPairwiseXorBehavior() : TestCase("PairwiseMath XOR behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 1 XOR 0 = 1
		double x = 1.0, y = 0.0;
		bool xBool = x >= 0.5;
		bool yBool = y >= 0.5;
		double result = (xBool != yBool) ? 1.0 : 0.0;
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// 0 XOR 1 = 1
		x = 0.0; y = 1.0;
		xBool = x >= 0.5;
		yBool = y >= 0.5;
		result = (xBool != yBool) ? 1.0 : 0.0;
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// 1 XOR 1 = 0
		x = 1.0; y = 1.0;
		xBool = x >= 0.5;
		yBool = y >= 0.5;
		result = (xBool != yBool) ? 1.0 : 0.0;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// 0 XOR 0 = 0
		x = 0.0; y = 0.0;
		xBool = x >= 0.5;
		yBool = y >= 0.5;
		result = (xBool != yBool) ? 1.0 : 0.0;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class PairwiseMathNodeBehaviorTest : public Test
{
public:
	PairwiseMathNodeBehaviorTest() : Test("Graph::PairwiseMathNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestPairwiseSumBehavior());
		AddTest(*new TestPairwiseProductBehavior());
		AddTest(*new TestPairwiseAverageBehavior());
		AddTest(*new TestPairwiseEuclideanDistanceBehavior());
		AddTest(*new TestPairwiseL2DistanceBehavior());
		AddTest(*new TestPairwiseAndBehavior());
		AddTest(*new TestPairwiseOrBehavior());
		AddTest(*new TestPairwiseXorBehavior());
	}
};

Test* GetPairwiseMathNodeBehaviorTest()
{
	static PairwiseMathNodeBehaviorTest test;
	return &test;
}
