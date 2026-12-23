/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math log2 and log10 tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Log10 basic
class TestMathLog10 : public TestCase
{
public:
	TestMathLog10() : TestCase("Math Log10") {}

	bool Run() override
	{
		float result = Math::Log10(100.0f);
		bool passed = (std::fabs(result - 2.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Log10D basic
class TestMathLog10D : public TestCase
{
public:
	TestMathLog10D() : TestCase("Math Log10D") {}

	bool Run() override
	{
		double result = Math::Log10D(1000.0);
		bool passed = (std::fabs(result - 3.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Log10 with 1
class TestMathLog10One : public TestCase
{
public:
	TestMathLog10One() : TestCase("Math Log10 one") {}

	bool Run() override
	{
		float result = Math::Log10(1.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Log10 with 10
class TestMathLog10Ten : public TestCase
{
public:
	TestMathLog10Ten() : TestCase("Math Log10 ten") {}

	bool Run() override
	{
		float result = Math::Log10(10.0f);
		bool passed = (std::fabs(result - 1.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Log2 basic
class TestMathLog2 : public TestCase
{
public:
	TestMathLog2() : TestCase("Math Log2") {}

	bool Run() override
	{
		float result = Math::Log2(8.0f);
		bool passed = (std::fabs(result - 3.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Log2D basic
class TestMathLog2D : public TestCase
{
public:
	TestMathLog2D() : TestCase("Math Log2D") {}

	bool Run() override
	{
		double result = Math::Log2D(16.0);
		bool passed = (std::fabs(result - 4.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Log2 with 1
class TestMathLog2One : public TestCase
{
public:
	TestMathLog2One() : TestCase("Math Log2 one") {}

	bool Run() override
	{
		float result = Math::Log2(1.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Log2 with 2
class TestMathLog2Two : public TestCase
{
public:
	TestMathLog2Two() : TestCase("Math Log2 two") {}

	bool Run() override
	{
		float result = Math::Log2(2.0f);
		bool passed = (std::fabs(result - 1.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Log with e
class TestMathLogE : public TestCase
{
public:
	TestMathLogE() : TestCase("Math Log e") {}

	bool Run() override
	{
		float result = Math::Log(2.718281828f);
		bool passed = (std::fabs(result - 1.0f) < 0.01f);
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
		bool passed = (std::fabs(result) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Log10D with fraction
class TestMathLog10DFraction : public TestCase
{
public:
	TestMathLog10DFraction() : TestCase("Math Log10D fraction") {}

	bool Run() override
	{
		double result = Math::Log10D(0.1);
		bool passed = (std::fabs(result - (-1.0)) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Log2D with 64
class TestMathLog2D64 : public TestCase
{
public:
	TestMathLog2D64() : TestCase("Math Log2D 64") {}

	bool Run() override
	{
		double result = Math::Log2D(64.0);
		bool passed = (std::fabs(result - 6.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathLog2Test : public Test
{
public:
	MathLog2Test() : Test("Core::Math Log2") {}

	void Setup() override
	{
		AddTest(*new TestMathLog10());
		AddTest(*new TestMathLog10D());
		AddTest(*new TestMathLog10One());
		AddTest(*new TestMathLog10Ten());
		AddTest(*new TestMathLog2());
		AddTest(*new TestMathLog2D());
		AddTest(*new TestMathLog2One());
		AddTest(*new TestMathLog2Two());
		AddTest(*new TestMathLogE());
		AddTest(*new TestMathLogDOne());
		AddTest(*new TestMathLog10DFraction());
		AddTest(*new TestMathLog2D64());
	}
};

Test* GetMathLog2Test()
{
	static MathLog2Test test;
	return &test;
}
