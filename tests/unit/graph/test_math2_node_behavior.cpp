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
#include <Engine/Graph/Math2Node.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Math2Node Add function behavior
class TestMath2NodeAddBehavior : public TestCase
{
public:
	TestMath2NodeAddBehavior() : TestCase("Math2Node Add behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 2 + 3 = 5
		double x = 2.0, y = 3.0;
		double result = x + y;
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Test 0 + 0 = 0
		x = 0.0; y = 0.0;
		result = x + y;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test -5 + 3 = -2
		x = -5.0; y = 3.0;
		result = x + y;
		if (std::fabs(result - (-2.0)) > 0.0001)
			passed = false;

		// Test 0.5 + 0.25 = 0.75
		x = 0.5; y = 0.25;
		result = x + y;
		if (std::fabs(result - 0.75) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node Subtract function behavior
class TestMath2NodeSubtractBehavior : public TestCase
{
public:
	TestMath2NodeSubtractBehavior() : TestCase("Math2Node Subtract behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 5 - 3 = 2
		double x = 5.0, y = 3.0;
		double result = x - y;
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// Test 3 - 5 = -2
		x = 3.0; y = 5.0;
		result = x - y;
		if (std::fabs(result - (-2.0)) > 0.0001)
			passed = false;

		// Test 0 - 0 = 0
		x = 0.0; y = 0.0;
		result = x - y;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node Multiply function behavior
class TestMath2NodeMultiplyBehavior : public TestCase
{
public:
	TestMath2NodeMultiplyBehavior() : TestCase("Math2Node Multiply behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 2 * 3 = 6
		double x = 2.0, y = 3.0;
		double result = x * y;
		if (std::fabs(result - 6.0) > 0.0001)
			passed = false;

		// Test 0 * 5 = 0
		x = 0.0; y = 5.0;
		result = x * y;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test -2 * 3 = -6
		x = -2.0; y = 3.0;
		result = x * y;
		if (std::fabs(result - (-6.0)) > 0.0001)
			passed = false;

		// Test -2 * -3 = 6
		x = -2.0; y = -3.0;
		result = x * y;
		if (std::fabs(result - 6.0) > 0.0001)
			passed = false;

		// Test 0.5 * 0.5 = 0.25
		x = 0.5; y = 0.5;
		result = x * y;
		if (std::fabs(result - 0.25) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node Divide function behavior
class TestMath2NodeDivideBehavior : public TestCase
{
public:
	TestMath2NodeDivideBehavior() : TestCase("Math2Node Divide behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 6 / 2 = 3
		double x = 6.0, y = 2.0;
		double result = x / y;
		if (std::fabs(result - 3.0) > 0.0001)
			passed = false;

		// Test 1 / 4 = 0.25
		x = 1.0; y = 4.0;
		result = x / y;
		if (std::fabs(result - 0.25) > 0.0001)
			passed = false;

		// Test 0 / 5 = 0
		x = 0.0; y = 5.0;
		result = x / y;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test -6 / 2 = -3
		x = -6.0; y = 2.0;
		result = x / y;
		if (std::fabs(result - (-3.0)) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node Average function behavior
class TestMath2NodeAverageBehavior : public TestCase
{
public:
	TestMath2NodeAverageBehavior() : TestCase("Math2Node Average behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test (2 + 4) / 2 = 3
		double x = 2.0, y = 4.0;
		double result = (x + y) / 2.0;
		if (std::fabs(result - 3.0) > 0.0001)
			passed = false;

		// Test (0 + 0) / 2 = 0
		x = 0.0; y = 0.0;
		result = (x + y) / 2.0;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test (5 + 5) / 2 = 5
		x = 5.0; y = 5.0;
		result = (x + y) / 2.0;
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Test (-2 + 4) / 2 = 1
		x = -2.0; y = 4.0;
		result = (x + y) / 2.0;
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node Mod function behavior
class TestMath2NodeModBehavior : public TestCase
{
public:
	TestMath2NodeModBehavior() : TestCase("Math2Node Mod behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 7 % 3 = 1
		double x = 7.0, y = 3.0;
		double result = Math::FModD(x, y);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Test 10 % 5 = 0
		x = 10.0; y = 5.0;
		result = Math::FModD(x, y);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test 2.5 % 1.0 = 0.5
		x = 2.5; y = 1.0;
		result = Math::FModD(x, y);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node Min function behavior
class TestMath2NodeMinBehavior : public TestCase
{
public:
	TestMath2NodeMinBehavior() : TestCase("Math2Node Min behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test min(2, 5) = 2
		double x = 2.0, y = 5.0;
		double result = Min(x, y);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// Test min(5, 2) = 2
		x = 5.0; y = 2.0;
		result = Min(x, y);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// Test min(-3, 3) = -3
		x = -3.0; y = 3.0;
		result = Min(x, y);
		if (std::fabs(result - (-3.0)) > 0.0001)
			passed = false;

		// Test min(5, 5) = 5
		x = 5.0; y = 5.0;
		result = Min(x, y);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node Max function behavior
class TestMath2NodeMaxBehavior : public TestCase
{
public:
	TestMath2NodeMaxBehavior() : TestCase("Math2Node Max behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test max(2, 5) = 5
		double x = 2.0, y = 5.0;
		double result = Max(x, y);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Test max(5, 2) = 5
		x = 5.0; y = 2.0;
		result = Max(x, y);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Test max(-3, 3) = 3
		x = -3.0; y = 3.0;
		result = Max(x, y);
		if (std::fabs(result - 3.0) > 0.0001)
			passed = false;

		// Test max(5, 5) = 5
		x = 5.0; y = 5.0;
		result = Max(x, y);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node Pow function behavior
class TestMath2NodePowBehavior : public TestCase
{
public:
	TestMath2NodePowBehavior() : TestCase("Math2Node Pow behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 2^3 = 8
		double x = 2.0, y = 3.0;
		double result = Math::PowD(x, y);
		if (std::fabs(result - 8.0) > 0.0001)
			passed = false;

		// Test 5^0 = 1
		x = 5.0; y = 0.0;
		result = Math::PowD(x, y);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Test 2^-1 = 0.5
		x = 2.0; y = -1.0;
		result = Math::PowD(x, y);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		// Test 9^0.5 = 3
		x = 9.0; y = 0.5;
		result = Math::PowD(x, y);
		if (std::fabs(result - 3.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class Math2NodeBehaviorTest : public Test
{
public:
	Math2NodeBehaviorTest() : Test("Graph::Math2Node Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestMath2NodeAddBehavior());
		AddTest(*new TestMath2NodeSubtractBehavior());
		AddTest(*new TestMath2NodeMultiplyBehavior());
		AddTest(*new TestMath2NodeDivideBehavior());
		AddTest(*new TestMath2NodeAverageBehavior());
		AddTest(*new TestMath2NodeModBehavior());
		AddTest(*new TestMath2NodeMinBehavior());
		AddTest(*new TestMath2NodeMaxBehavior());
		AddTest(*new TestMath2NodePowBehavior());
	}
};

Test* GetMath2NodeBehaviorTest()
{
	static Math2NodeBehaviorTest test;
	return &test;
}
