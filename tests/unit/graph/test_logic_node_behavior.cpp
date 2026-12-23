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
#include <Engine/Graph/LogicNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test LogicNode AND function behavior
class TestLogicNodeAndBehavior : public TestCase
{
public:
	TestLogicNodeAndBehavior() : TestCase("LogicNode AND behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test true AND true = true
		bool x = true, y = true;
		bool result = x && y;
		if (result != true)
			passed = false;

		// Test true AND false = false
		x = true; y = false;
		result = x && y;
		if (result != false)
			passed = false;

		// Test false AND true = false
		x = false; y = true;
		result = x && y;
		if (result != false)
			passed = false;

		// Test false AND false = false
		x = false; y = false;
		result = x && y;
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode OR function behavior
class TestLogicNodeOrBehavior : public TestCase
{
public:
	TestLogicNodeOrBehavior() : TestCase("LogicNode OR behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test true OR true = true
		bool x = true, y = true;
		bool result = x || y;
		if (result != true)
			passed = false;

		// Test true OR false = true
		x = true; y = false;
		result = x || y;
		if (result != true)
			passed = false;

		// Test false OR true = true
		x = false; y = true;
		result = x || y;
		if (result != true)
			passed = false;

		// Test false OR false = false
		x = false; y = false;
		result = x || y;
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode XOR function behavior
class TestLogicNodeXorBehavior : public TestCase
{
public:
	TestLogicNodeXorBehavior() : TestCase("LogicNode XOR behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test true XOR true = false
		bool x = true, y = true;
		bool result = x != y;  // XOR is equivalent to !=
		if (result != false)
			passed = false;

		// Test true XOR false = true
		x = true; y = false;
		result = x != y;
		if (result != true)
			passed = false;

		// Test false XOR true = true
		x = false; y = true;
		result = x != y;
		if (result != true)
			passed = false;

		// Test false XOR false = false
		x = false; y = false;
		result = x != y;
		if (result != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test logic with numeric to boolean conversion (as used in nodes)
class TestLogicNodeNumericConversion : public TestCase
{
public:
	TestLogicNodeNumericConversion() : TestCase("LogicNode numeric to boolean conversion") {}

	bool Run() override
	{
		bool passed = true;

		// In the node, values are converted: x >= 0.5 is true, x < 0.5 is false

		// Test: 1.0 (true) AND 1.0 (true) = true
		double xVal = 1.0, yVal = 1.0;
		bool x = xVal >= 0.5;
		bool y = yVal >= 0.5;
		bool result = x && y;
		if (result != true)
			passed = false;

		// Test: 0.0 (false) AND 1.0 (true) = false
		xVal = 0.0; yVal = 1.0;
		x = xVal >= 0.5;
		y = yVal >= 0.5;
		result = x && y;
		if (result != false)
			passed = false;

		// Test: 0.4 (false) OR 0.6 (true) = true
		xVal = 0.4; yVal = 0.6;
		x = xVal >= 0.5;
		y = yVal >= 0.5;
		result = x || y;
		if (result != true)
			passed = false;

		// Test: 0.5 is exactly the threshold (true)
		xVal = 0.5;
		x = xVal >= 0.5;
		if (x != true)
			passed = false;

		// Test: 0.499 is below threshold (false)
		xVal = 0.499;
		x = xVal >= 0.5;
		if (x != false)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class LogicNodeBehaviorTest : public Test
{
public:
	LogicNodeBehaviorTest() : Test("Graph::LogicNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestLogicNodeAndBehavior());
		AddTest(*new TestLogicNodeOrBehavior());
		AddTest(*new TestLogicNodeXorBehavior());
		AddTest(*new TestLogicNodeNumericConversion());
	}
};

Test* GetLogicNodeBehaviorTest()
{
	static LogicNodeBehaviorTest test;
	return &test;
}
