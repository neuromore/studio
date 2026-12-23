/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math exp log tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test ExpD with 0
class TestMathExpDZero : public TestCase
{
public:
	TestMathExpDZero() : TestCase("Math ExpD zero") {}

	bool Run() override
	{
		double result = Math::ExpD(0.0);
		bool passed = (std::fabs(result - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test ExpD with 1
class TestMathExpDOne : public TestCase
{
public:
	TestMathExpDOne() : TestCase("Math ExpD one") {}

	bool Run() override
	{
		double result = Math::ExpD(1.0);
		bool passed = (std::fabs(result - 2.71828) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test ExpD with 2
class TestMathExpDTwo : public TestCase
{
public:
	TestMathExpDTwo() : TestCase("Math ExpD two") {}

	bool Run() override
	{
		double result = Math::ExpD(2.0);
		bool passed = (std::fabs(result - 7.389) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test ExpD negative
class TestMathExpDNegative : public TestCase
{
public:
	TestMathExpDNegative() : TestCase("Math ExpD negative") {}

	bool Run() override
	{
		double result = Math::ExpD(-1.0);
		bool passed = (std::fabs(result - 0.36788) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test LogD with 1
class TestMathLogDOne : public TestCase
{
public:
	TestMathLogDOne() : TestCase("Math LogD one") {}

	bool Run() override
	{
		double result = Math::LogD(1.0);
		bool passed = (std::fabs(result - 0.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test LogD with e
class TestMathLogDE : public TestCase
{
public:
	TestMathLogDE() : TestCase("Math LogD e") {}

	bool Run() override
	{
		double result = Math::LogD(2.71828);
		bool passed = (std::fabs(result - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test LogD with 10
class TestMathLogDTen : public TestCase
{
public:
	TestMathLogDTen() : TestCase("Math LogD ten") {}

	bool Run() override
	{
		double result = Math::LogD(10.0);
		bool passed = (std::fabs(result - 2.3026) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test LogD with 100
class TestMathLogDHundred : public TestCase
{
public:
	TestMathLogDHundred() : TestCase("Math LogD hundred") {}

	bool Run() override
	{
		double result = Math::LogD(100.0);
		bool passed = (std::fabs(result - 4.605) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test ExpD and LogD inverse
class TestMathExpLogInverse : public TestCase
{
public:
	TestMathExpLogInverse() : TestCase("Math ExpLog inverse") {}

	bool Run() override
	{
		double x = 3.5;
		double result = Math::LogD(Math::ExpD(x));
		bool passed = (std::fabs(result - x) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test LogD ExpD inverse
class TestMathLogExpInverse : public TestCase
{
public:
	TestMathLogExpInverse() : TestCase("Math LogExp inverse") {}

	bool Run() override
	{
		double x = 5.0;
		double result = Math::ExpD(Math::LogD(x));
		bool passed = (std::fabs(result - x) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test ExpD small value
class TestMathExpDSmall : public TestCase
{
public:
	TestMathExpDSmall() : TestCase("Math ExpD small") {}

	bool Run() override
	{
		double result = Math::ExpD(0.001);
		bool passed = (std::fabs(result - 1.001) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test LogD small value
class TestMathLogDSmall : public TestCase
{
public:
	TestMathLogDSmall() : TestCase("Math LogD small") {}

	bool Run() override
	{
		double result = Math::LogD(0.5);
		bool passed = (std::fabs(result - (-0.693)) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathExpLogTest : public Test
{
public:
	MathExpLogTest() : Test("Core::Math ExpLog") {}

	void Setup() override
	{
		AddTest(*new TestMathExpDZero());
		AddTest(*new TestMathExpDOne());
		AddTest(*new TestMathExpDTwo());
		AddTest(*new TestMathExpDNegative());
		AddTest(*new TestMathLogDOne());
		AddTest(*new TestMathLogDE());
		AddTest(*new TestMathLogDTen());
		AddTest(*new TestMathLogDHundred());
		AddTest(*new TestMathExpLogInverse());
		AddTest(*new TestMathLogExpInverse());
		AddTest(*new TestMathExpDSmall());
		AddTest(*new TestMathLogDSmall());
	}
};

Test* GetMathExpLogTest()
{
	static MathExpLogTest test;
	return &test;
}
