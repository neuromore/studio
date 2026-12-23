/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math power and root tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test pow function
class TestMathPow : public TestCase
{
public:
	TestMathPow() : TestCase("Math pow") {}

	bool Run() override
	{
		double result = Math::PowD(2.0, 3.0);
		bool passed = (std::fabs(result - 8.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test sqrt function
class TestMathSqrt : public TestCase
{
public:
	TestMathSqrt() : TestCase("Math sqrt") {}

	bool Run() override
	{
		double result = Math::SqrtD(25.0);
		bool passed = (std::fabs(result - 5.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test safe sqrt
class TestMathSafeSqrt : public TestCase
{
public:
	TestMathSafeSqrt() : TestCase("Math safe sqrt") {}

	bool Run() override
	{
		double result = Math::SafeSqrtD(-1.0);
		bool passed = (result >= 0.0);
		mPassed = passed;
		return passed;
	}
};

// Test pow with zero
class TestMathPowZero : public TestCase
{
public:
	TestMathPowZero() : TestCase("Math pow zero") {}

	bool Run() override
	{
		double result = Math::PowD(5.0, 0.0);
		bool passed = (std::fabs(result - 1.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test pow with one
class TestMathPowOne : public TestCase
{
public:
	TestMathPowOne() : TestCase("Math pow one") {}

	bool Run() override
	{
		double result = Math::PowD(5.0, 1.0);
		bool passed = (std::fabs(result - 5.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test pow negative exponent
class TestMathPowNegExp : public TestCase
{
public:
	TestMathPowNegExp() : TestCase("Math pow negative exponent") {}

	bool Run() override
	{
		double result = Math::PowD(2.0, -1.0);
		bool passed = (std::fabs(result - 0.5) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test pow fractional
class TestMathPowFractional : public TestCase
{
public:
	TestMathPowFractional() : TestCase("Math pow fractional") {}

	bool Run() override
	{
		double result = Math::PowD(4.0, 0.5);  // Square root
		bool passed = (std::fabs(result - 2.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test sqrt zero
class TestMathSqrtZero : public TestCase
{
public:
	TestMathSqrtZero() : TestCase("Math sqrt zero") {}

	bool Run() override
	{
		double result = Math::SqrtD(0.0);
		bool passed = (std::fabs(result) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test sqrt one
class TestMathSqrtOne : public TestCase
{
public:
	TestMathSqrtOne() : TestCase("Math sqrt one") {}

	bool Run() override
	{
		double result = Math::SqrtD(1.0);
		bool passed = (std::fabs(result - 1.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test inverse sqrt
class TestMathInvSqrt : public TestCase
{
public:
	TestMathInvSqrt() : TestCase("Math inverse sqrt") {}

	bool Run() override
	{
		double result = Math::InvSqrtD(4.0);
		bool passed = (std::fabs(result - 0.5) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test exp
class TestMathExp : public TestCase
{
public:
	TestMathExp() : TestCase("Math exp") {}

	bool Run() override
	{
		double result = Math::ExpD(0.0);
		bool passed = (std::fabs(result - 1.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test log
class TestMathLog : public TestCase
{
public:
	TestMathLog() : TestCase("Math log") {}

	bool Run() override
	{
		double result = Math::LogD(2.718281828);  // ln(e) ≈ 1
		bool passed = (std::fabs(result - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathPowerTest : public Test
{
public:
	MathPowerTest() : Test("Core::Math Power") {}

	void Setup() override
	{
		AddTest(*new TestMathPow());
		AddTest(*new TestMathSqrt());
		AddTest(*new TestMathSafeSqrt());
		AddTest(*new TestMathPowZero());
		AddTest(*new TestMathPowOne());
		AddTest(*new TestMathPowNegExp());
		AddTest(*new TestMathPowFractional());
		AddTest(*new TestMathSqrtZero());
		AddTest(*new TestMathSqrtOne());
		AddTest(*new TestMathInvSqrt());
		AddTest(*new TestMathExp());
		AddTest(*new TestMathLog());
	}
};

Test* GetMathPowerTest()
{
	static MathPowerTest test;
	return &test;
}
