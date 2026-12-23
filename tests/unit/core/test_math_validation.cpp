/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math validation and special value tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <limits>

using namespace Core;

// Test IsNaN with NaN
class TestMathIsNaN : public TestCase
{
public:
	TestMathIsNaN() : TestCase("Math IsNaN") {}

	bool Run() override
	{
		float nan = std::numeric_limits<float>::quiet_NaN();
		bool passed = Math::IsNaN(nan);
		mPassed = passed;
		return passed;
	}
};

// Test IsNaN with valid number
class TestMathIsNaNValid : public TestCase
{
public:
	TestMathIsNaNValid() : TestCase("Math IsNaN valid") {}

	bool Run() override
	{
		bool passed = !Math::IsNaN(1.0f);
		mPassed = passed;
		return passed;
	}
};

// Test IsNaND with NaN
class TestMathIsNaND : public TestCase
{
public:
	TestMathIsNaND() : TestCase("Math IsNaND") {}

	bool Run() override
	{
		double nan = std::numeric_limits<double>::quiet_NaN();
		bool passed = Math::IsNaND(nan);
		mPassed = passed;
		return passed;
	}
};

// Test IsNaND with valid number
class TestMathIsNaNDValid : public TestCase
{
public:
	TestMathIsNaNDValid() : TestCase("Math IsNaND valid") {}

	bool Run() override
	{
		bool passed = !Math::IsNaND(1.0);
		mPassed = passed;
		return passed;
	}
};

// Test IsInf with infinity
class TestMathIsInf : public TestCase
{
public:
	TestMathIsInf() : TestCase("Math IsInf") {}

	bool Run() override
	{
		float inf = std::numeric_limits<float>::infinity();
		bool passed = Math::IsInf(inf);
		mPassed = passed;
		return passed;
	}
};

// Test IsInf with valid number
class TestMathIsInfValid : public TestCase
{
public:
	TestMathIsInfValid() : TestCase("Math IsInf valid") {}

	bool Run() override
	{
		bool passed = !Math::IsInf(1.0f);
		mPassed = passed;
		return passed;
	}
};

// Test IsInfD with infinity
class TestMathIsInfD : public TestCase
{
public:
	TestMathIsInfD() : TestCase("Math IsInfD") {}

	bool Run() override
	{
		double inf = std::numeric_limits<double>::infinity();
		bool passed = Math::IsInfD(inf);
		mPassed = passed;
		return passed;
	}
};

// Test IsInfD with valid number
class TestMathIsInfDValid : public TestCase
{
public:
	TestMathIsInfDValid() : TestCase("Math IsInfD valid") {}

	bool Run() override
	{
		bool passed = !Math::IsInfD(1.0);
		mPassed = passed;
		return passed;
	}
};

// Test IsValidNumber with valid
class TestMathIsValidNumber : public TestCase
{
public:
	TestMathIsValidNumber() : TestCase("Math IsValidNumber") {}

	bool Run() override
	{
		bool passed = Math::IsValidNumber(1.0f);
		mPassed = passed;
		return passed;
	}
};

// Test IsValidNumber with NaN
class TestMathIsValidNumberNaN : public TestCase
{
public:
	TestMathIsValidNumberNaN() : TestCase("Math IsValidNumber NaN") {}

	bool Run() override
	{
		float nan = std::numeric_limits<float>::quiet_NaN();
		bool passed = !Math::IsValidNumber(nan);
		mPassed = passed;
		return passed;
	}
};

// Test IsValidNumberD with valid
class TestMathIsValidNumberD : public TestCase
{
public:
	TestMathIsValidNumberD() : TestCase("Math IsValidNumberD") {}

	bool Run() override
	{
		bool passed = Math::IsValidNumberD(1.0);
		mPassed = passed;
		return passed;
	}
};

// Test IsValidNumberD with infinity
class TestMathIsValidNumberDInf : public TestCase
{
public:
	TestMathIsValidNumberDInf() : TestCase("Math IsValidNumberD inf") {}

	bool Run() override
	{
		double inf = std::numeric_limits<double>::infinity();
		bool passed = !Math::IsValidNumberD(inf);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathValidationTest : public Test
{
public:
	MathValidationTest() : Test("Core::Math Validation") {}

	void Setup() override
	{
		AddTest(*new TestMathIsNaN());
		AddTest(*new TestMathIsNaNValid());
		AddTest(*new TestMathIsNaND());
		AddTest(*new TestMathIsNaNDValid());
		AddTest(*new TestMathIsInf());
		AddTest(*new TestMathIsInfValid());
		AddTest(*new TestMathIsInfD());
		AddTest(*new TestMathIsInfDValid());
		AddTest(*new TestMathIsValidNumber());
		AddTest(*new TestMathIsValidNumberNaN());
		AddTest(*new TestMathIsValidNumberD());
		AddTest(*new TestMathIsValidNumberDInf());
	}
};

Test* GetMathValidationTest()
{
	static MathValidationTest test;
	return &test;
}
