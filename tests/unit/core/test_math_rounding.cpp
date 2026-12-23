/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math rounding tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test floor positive
class TestMathFloorPositive : public TestCase
{
public:
	TestMathFloorPositive() : TestCase("Math floor positive") {}

	bool Run() override
	{
		double result = Math::FloorD(3.7);
		bool passed = (std::fabs(result - 3.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test floor negative
class TestMathFloorNegative : public TestCase
{
public:
	TestMathFloorNegative() : TestCase("Math floor negative") {}

	bool Run() override
	{
		double result = Math::FloorD(-3.7);
		bool passed = (std::fabs(result - (-4.0)) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test floor whole number
class TestMathFloorWhole : public TestCase
{
public:
	TestMathFloorWhole() : TestCase("Math floor whole") {}

	bool Run() override
	{
		double result = Math::FloorD(5.0);
		bool passed = (std::fabs(result - 5.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test ceil positive
class TestMathCeilPositive : public TestCase
{
public:
	TestMathCeilPositive() : TestCase("Math ceil positive") {}

	bool Run() override
	{
		double result = Math::CeilD(3.2);
		bool passed = (std::fabs(result - 4.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test ceil negative
class TestMathCeilNegative : public TestCase
{
public:
	TestMathCeilNegative() : TestCase("Math ceil negative") {}

	bool Run() override
	{
		double result = Math::CeilD(-3.2);
		bool passed = (std::fabs(result - (-3.0)) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test ceil whole number
class TestMathCeilWhole : public TestCase
{
public:
	TestMathCeilWhole() : TestCase("Math ceil whole") {}

	bool Run() override
	{
		double result = Math::CeilD(5.0);
		bool passed = (std::fabs(result - 5.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test floor zero
class TestMathFloorZero : public TestCase
{
public:
	TestMathFloorZero() : TestCase("Math floor zero") {}

	bool Run() override
	{
		double result = Math::FloorD(0.0);
		bool passed = (std::fabs(result) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test ceil zero
class TestMathCeilZero : public TestCase
{
public:
	TestMathCeilZero() : TestCase("Math ceil zero") {}

	bool Run() override
	{
		double result = Math::CeilD(0.0);
		bool passed = (std::fabs(result) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test floor small decimal
class TestMathFloorSmall : public TestCase
{
public:
	TestMathFloorSmall() : TestCase("Math floor small") {}

	bool Run() override
	{
		double result = Math::FloorD(0.1);
		bool passed = (std::fabs(result) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test ceil small decimal
class TestMathCeilSmall : public TestCase
{
public:
	TestMathCeilSmall() : TestCase("Math ceil small") {}

	bool Run() override
	{
		double result = Math::CeilD(0.1);
		bool passed = (std::fabs(result - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test floor large number
class TestMathFloorLarge : public TestCase
{
public:
	TestMathFloorLarge() : TestCase("Math floor large") {}

	bool Run() override
	{
		double result = Math::FloorD(1000.9);
		bool passed = (std::fabs(result - 1000.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test ceil large number
class TestMathCeilLarge : public TestCase
{
public:
	TestMathCeilLarge() : TestCase("Math ceil large") {}

	bool Run() override
	{
		double result = Math::CeilD(1000.1);
		bool passed = (std::fabs(result - 1001.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathRoundingTest : public Test
{
public:
	MathRoundingTest() : Test("Core::Math Rounding") {}

	void Setup() override
	{
		AddTest(*new TestMathFloorPositive());
		AddTest(*new TestMathFloorNegative());
		AddTest(*new TestMathFloorWhole());
		AddTest(*new TestMathCeilPositive());
		AddTest(*new TestMathCeilNegative());
		AddTest(*new TestMathCeilWhole());
		AddTest(*new TestMathFloorZero());
		AddTest(*new TestMathCeilZero());
		AddTest(*new TestMathFloorSmall());
		AddTest(*new TestMathCeilSmall());
		AddTest(*new TestMathFloorLarge());
		AddTest(*new TestMathCeilLarge());
	}
};

Test* GetMathRoundingTest()
{
	static MathRoundingTest test;
	return &test;
}
