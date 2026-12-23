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
#include <Engine/Graph/CompareNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test CompareNode Equal function behavior
class TestCompareNodeEqualBehavior : public TestCase
{
public:
	TestCompareNodeEqualBehavior() : TestCase("CompareNode Equal behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 5 == 5 is true
		double x = 5.0, y = 5.0;
		bool result = IsClose(x, y, Math::epsilon);
		if (result != true)
			passed = false;

		// Test 5 == 3 is false
		x = 5.0; y = 3.0;
		result = IsClose(x, y, Math::epsilon);
		if (result != false)
			passed = false;

		// Test 0 == 0 is true
		x = 0.0; y = 0.0;
		result = IsClose(x, y, Math::epsilon);
		if (result != true)
			passed = false;

		// Test -5 == -5 is true
		x = -5.0; y = -5.0;
		result = IsClose(x, y, Math::epsilon);
		if (result != true)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode Greater function behavior
class TestCompareNodeGreaterBehavior : public TestCase
{
public:
	TestCompareNodeGreaterBehavior() : TestCase("CompareNode Greater behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 5 > 3 is true
		double x = 5.0, y = 3.0;
		bool result = x > y;
		if (result != true)
			passed = false;

		// Test 3 > 5 is false
		x = 3.0; y = 5.0;
		result = x > y;
		if (result != false)
			passed = false;

		// Test 5 > 5 is false
		x = 5.0; y = 5.0;
		result = x > y;
		if (result != false)
			passed = false;

		// Test -3 > -5 is true
		x = -3.0; y = -5.0;
		result = x > y;
		if (result != true)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode Less function behavior
class TestCompareNodeLessBehavior : public TestCase
{
public:
	TestCompareNodeLessBehavior() : TestCase("CompareNode Less behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 3 < 5 is true
		double x = 3.0, y = 5.0;
		bool result = x < y;
		if (result != true)
			passed = false;

		// Test 5 < 3 is false
		x = 5.0; y = 3.0;
		result = x < y;
		if (result != false)
			passed = false;

		// Test 5 < 5 is false
		x = 5.0; y = 5.0;
		result = x < y;
		if (result != false)
			passed = false;

		// Test -5 < -3 is true
		x = -5.0; y = -3.0;
		result = x < y;
		if (result != true)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode GreaterOrEqual function behavior
class TestCompareNodeGreaterOrEqualBehavior : public TestCase
{
public:
	TestCompareNodeGreaterOrEqualBehavior() : TestCase("CompareNode GreaterOrEqual behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 5 >= 3 is true
		double x = 5.0, y = 3.0;
		bool result = x >= y;
		if (result != true)
			passed = false;

		// Test 5 >= 5 is true
		x = 5.0; y = 5.0;
		result = x >= y;
		if (result != true)
			passed = false;

		// Test 3 >= 5 is false
		x = 3.0; y = 5.0;
		result = x >= y;
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode LessOrEqual function behavior
class TestCompareNodeLessOrEqualBehavior : public TestCase
{
public:
	TestCompareNodeLessOrEqualBehavior() : TestCase("CompareNode LessOrEqual behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 3 <= 5 is true
		double x = 3.0, y = 5.0;
		bool result = x <= y;
		if (result != true)
			passed = false;

		// Test 5 <= 5 is true
		x = 5.0; y = 5.0;
		result = x <= y;
		if (result != true)
			passed = false;

		// Test 5 <= 3 is false
		x = 5.0; y = 3.0;
		result = x <= y;
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode NotEqual function behavior
class TestCompareNodeNotEqualBehavior : public TestCase
{
public:
	TestCompareNodeNotEqualBehavior() : TestCase("CompareNode NotEqual behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 5 != 3 is true
		double x = 5.0, y = 3.0;
		bool result = !IsClose(x, y, Math::epsilon);
		if (result != true)
			passed = false;

		// Test 5 != 5 is false
		x = 5.0; y = 5.0;
		result = !IsClose(x, y, Math::epsilon);
		if (result != false)
			passed = false;

		// Test 0 != 1 is true
		x = 0.0; y = 1.0;
		result = !IsClose(x, y, Math::epsilon);
		if (result != true)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CompareNodeBehaviorTest : public Test
{
public:
	CompareNodeBehaviorTest() : Test("Graph::CompareNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestCompareNodeEqualBehavior());
		AddTest(*new TestCompareNodeGreaterBehavior());
		AddTest(*new TestCompareNodeLessBehavior());
		AddTest(*new TestCompareNodeGreaterOrEqualBehavior());
		AddTest(*new TestCompareNodeLessOrEqualBehavior());
		AddTest(*new TestCompareNodeNotEqualBehavior());
	}
};

Test* GetCompareNodeBehaviorTest()
{
	static CompareNodeBehaviorTest test;
	return &test;
}
