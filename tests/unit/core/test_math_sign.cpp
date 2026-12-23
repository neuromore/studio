/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math comparison tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Abs positive
class TestMathAbsPositive : public TestCase
{
public:
	TestMathAbsPositive() : TestCase("Math Abs positive") {}

	bool Run() override
	{
		float result = Math::Abs(5.5f);
		bool passed = (std::fabs(result - 5.5f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Abs negative
class TestMathAbsNegative : public TestCase
{
public:
	TestMathAbsNegative() : TestCase("Math Abs negative") {}

	bool Run() override
	{
		float result = Math::Abs(-5.5f);
		bool passed = (std::fabs(result - 5.5f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Abs zero
class TestMathAbsZero : public TestCase
{
public:
	TestMathAbsZero() : TestCase("Math Abs zero") {}

	bool Run() override
	{
		float result = Math::Abs(0.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Ceil positive
class TestMathCeilPositive : public TestCase
{
public:
	TestMathCeilPositive() : TestCase("Math Ceil positive") {}

	bool Run() override
	{
		float result = Math::Ceil(3.2f);
		bool passed = (std::fabs(result - 4.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Ceil negative
class TestMathCeilNegative : public TestCase
{
public:
	TestMathCeilNegative() : TestCase("Math Ceil negative") {}

	bool Run() override
	{
		float result = Math::Ceil(-3.2f);
		bool passed = (std::fabs(result - (-3.0f)) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Floor positive
class TestMathFloorPositive : public TestCase
{
public:
	TestMathFloorPositive() : TestCase("Math Floor positive") {}

	bool Run() override
	{
		float result = Math::Floor(3.8f);
		bool passed = (std::fabs(result - 3.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Floor negative
class TestMathFloorNegative : public TestCase
{
public:
	TestMathFloorNegative() : TestCase("Math Floor negative") {}

	bool Run() override
	{
		float result = Math::Floor(-3.2f);
		bool passed = (std::fabs(result - (-4.0f)) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Sqrt positive
class TestMathSqrtPositive : public TestCase
{
public:
	TestMathSqrtPositive() : TestCase("Math Sqrt positive") {}

	bool Run() override
	{
		float result = Math::Sqrt(4.0f);
		bool passed = (std::fabs(result - 2.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Sqrt one
class TestMathSqrtOne : public TestCase
{
public:
	TestMathSqrtOne() : TestCase("Math Sqrt one") {}

	bool Run() override
	{
		float result = Math::Sqrt(1.0f);
		bool passed = (std::fabs(result - 1.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Sqrt zero
class TestMathSqrtZero : public TestCase
{
public:
	TestMathSqrtZero() : TestCase("Math Sqrt zero") {}

	bool Run() override
	{
		float result = Math::Sqrt(0.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Pow
class TestMathPow : public TestCase
{
public:
	TestMathPow() : TestCase("Math Pow") {}

	bool Run() override
	{
		float result = Math::Pow(2.0f, 3.0f);
		bool passed = (std::fabs(result - 8.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Exp
class TestMathExp : public TestCase
{
public:
	TestMathExp() : TestCase("Math Exp") {}

	bool Run() override
	{
		float result = Math::Exp(1.0f);
		bool passed = (std::fabs(result - 2.71828f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathSignTest : public Test
{
public:
	MathSignTest() : Test("Core::Math Sign") {}

	void Setup() override
	{
		AddTest(*new TestMathAbsPositive());
		AddTest(*new TestMathAbsNegative());
		AddTest(*new TestMathAbsZero());
		AddTest(*new TestMathCeilPositive());
		AddTest(*new TestMathCeilNegative());
		AddTest(*new TestMathFloorPositive());
		AddTest(*new TestMathFloorNegative());
		AddTest(*new TestMathSqrtPositive());
		AddTest(*new TestMathSqrtOne());
		AddTest(*new TestMathSqrtZero());
		AddTest(*new TestMathPow());
		AddTest(*new TestMathExp());
	}
};

Test* GetMathSignTest()
{
	static MathSignTest test;
	return &test;
}
