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
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Log2 function (float)
class TestLog2Float : public TestCase
{
public:
	TestLog2Float() : TestCase("Log2 float") {}

	bool Run() override
	{
		// Log2(1) = 0
		bool passed = (Math::Abs(Math::Log2(1.0f) - 0.0f) < 0.0001f);

		// Log2(2) = 1
		passed = passed && (Math::Abs(Math::Log2(2.0f) - 1.0f) < 0.0001f);

		// Log2(4) = 2
		passed = passed && (Math::Abs(Math::Log2(4.0f) - 2.0f) < 0.0001f);

		// Log2(8) = 3
		passed = passed && (Math::Abs(Math::Log2(8.0f) - 3.0f) < 0.0001f);

		// Log2(0.5) = -1
		passed = passed && (Math::Abs(Math::Log2(0.5f) + 1.0f) < 0.0001f);

		mPassed = passed;
		return passed;
	}
};

// Test Log2D function (double)
class TestLog2Double : public TestCase
{
public:
	TestLog2Double() : TestCase("Log2D double") {}

	bool Run() override
	{
		// Log2D(1) = 0
		bool passed = (Math::AbsD(Math::Log2D(1.0) - 0.0) < 0.0001);

		// Log2D(2) = 1
		passed = passed && (Math::AbsD(Math::Log2D(2.0) - 1.0) < 0.0001);

		// Log2D(1024) = 10
		passed = passed && (Math::AbsD(Math::Log2D(1024.0) - 10.0) < 0.0001);

		// Log2D(256) = 8
		passed = passed && (Math::AbsD(Math::Log2D(256.0) - 8.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Log function (float)
class TestLogFloat : public TestCase
{
public:
	TestLogFloat() : TestCase("Log float") {}

	bool Run() override
	{
		// Log(1) = 0
		bool passed = (Math::Abs(Math::Log(1.0f) - 0.0f) < 0.0001f);

		// Log(e) = 1
		float e = Math::Exp(1.0f);
		passed = passed && (Math::Abs(Math::Log(e) - 1.0f) < 0.0001f);

		// Log(e^2) = 2
		float e2 = Math::Exp(2.0f);
		passed = passed && (Math::Abs(Math::Log(e2) - 2.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Log10 function (float)
class TestLog10Float : public TestCase
{
public:
	TestLog10Float() : TestCase("Log10 float") {}

	bool Run() override
	{
		// Log10(1) = 0
		bool passed = (Math::Abs(Math::Log10(1.0f) - 0.0f) < 0.0001f);

		// Log10(10) = 1
		passed = passed && (Math::Abs(Math::Log10(10.0f) - 1.0f) < 0.0001f);

		// Log10(100) = 2
		passed = passed && (Math::Abs(Math::Log10(100.0f) - 2.0f) < 0.0001f);

		// Log10(1000) = 3
		passed = passed && (Math::Abs(Math::Log10(1000.0f) - 3.0f) < 0.0001f);

		mPassed = passed;
		return passed;
	}
};

// Test NiceNumberCeil
class TestNiceNumberCeil : public TestCase
{
public:
	TestNiceNumberCeil() : TestCase("NiceNumberCeil") {}

	bool Run() override
	{
		// 1.5 -> 2
		bool passed = (Math::AbsD(Math::NiceNumberCeil(1.5) - 2.0) < 0.0001);

		// 3 -> 5
		passed = passed && (Math::AbsD(Math::NiceNumberCeil(3.0) - 5.0) < 0.0001);

		// 7 -> 10
		passed = passed && (Math::AbsD(Math::NiceNumberCeil(7.0) - 10.0) < 0.0001);

		// 15 -> 20
		passed = passed && (Math::AbsD(Math::NiceNumberCeil(15.0) - 20.0) < 0.0001);

		// 35 -> 50
		passed = passed && (Math::AbsD(Math::NiceNumberCeil(35.0) - 50.0) < 0.0001);

		// 75 -> 100
		passed = passed && (Math::AbsD(Math::NiceNumberCeil(75.0) - 100.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test NiceNumberFloor
class TestNiceNumberFloor : public TestCase
{
public:
	TestNiceNumberFloor() : TestCase("NiceNumberFloor") {}

	bool Run() override
	{
		// 1.5 -> 1
		bool passed = (Math::AbsD(Math::NiceNumberFloor(1.5) - 1.0) < 0.0001);

		// 3 -> 2
		passed = passed && (Math::AbsD(Math::NiceNumberFloor(3.0) - 2.0) < 0.0001);

		// 7 -> 5
		passed = passed && (Math::AbsD(Math::NiceNumberFloor(7.0) - 5.0) < 0.0001);

		// 15 -> 10 (actually 15 normalized is 1.5 which rounds to 1, so result is 10)
		// Let me recalculate: magnitude = 10^(ceil(log10(15))-1) = 10^(2-1) = 10
		// normedValue = 15/10 = 1.5 -> 1
		// result = 1 * 10 = 10
		passed = passed && (Math::AbsD(Math::NiceNumberFloor(15.0) - 10.0) < 0.0001);

		// 55 -> 50
		passed = passed && (Math::AbsD(Math::NiceNumberFloor(55.0) - 50.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test NiceNumberCeil small values
class TestNiceNumberCeilSmall : public TestCase
{
public:
	TestNiceNumberCeilSmall() : TestCase("NiceNumberCeil small values") {}

	bool Run() override
	{
		// 0.015 -> 0.02
		bool passed = (Math::AbsD(Math::NiceNumberCeil(0.015) - 0.02) < 0.0001);

		// 0.035 -> 0.05
		passed = passed && (Math::AbsD(Math::NiceNumberCeil(0.035) - 0.05) < 0.0001);

		// 0.07 -> 0.1
		passed = passed && (Math::AbsD(Math::NiceNumberCeil(0.07) - 0.1) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test logarithm properties: log(a*b) = log(a) + log(b)
class TestLogProperties : public TestCase
{
public:
	TestLogProperties() : TestCase("Log properties") {}

	bool Run() override
	{
		double a = 5.0;
		double b = 3.0;

		// log(a*b) = log(a) + log(b)
		double lhs = Math::LogD(a * b);
		double rhs = Math::LogD(a) + Math::LogD(b);
		bool passed = (Math::AbsD(lhs - rhs) < 0.0001);

		// log(a^n) = n * log(a)
		double n = 3.0;
		lhs = Math::LogD(Math::PowD(a, n));
		rhs = n * Math::LogD(a);
		passed = passed && (Math::AbsD(lhs - rhs) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Log2 relationship with Log
class TestLog2Relationship : public TestCase
{
public:
	TestLog2Relationship() : TestCase("Log2 relationship with Log") {}

	bool Run() override
	{
		// Log2(x) = Log(x) / Log(2)
		double x = 7.5;
		double log2_x = Math::Log2D(x);
		double log_x_over_log_2 = Math::LogD(x) / Math::LogD(2.0);

		bool passed = (Math::AbsD(log2_x - log_x_over_log_2) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Exp and Log are inverses
class TestExpLogInverse : public TestCase
{
public:
	TestExpLogInverse() : TestCase("Exp and Log are inverses") {}

	bool Run() override
	{
		bool passed = true;

		for (double x = 0.5; x <= 5.0; x += 0.5)
		{
			// Log(Exp(x)) = x
			double result = Math::LogD(Math::ExpD(x));
			passed = passed && (Math::AbsD(result - x) < 0.0001);

			// Exp(Log(x)) = x
			result = Math::ExpD(Math::LogD(x));
			passed = passed && (Math::AbsD(result - x) < 0.0001);
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathLogarithmsTest : public Test
{
public:
	MathLogarithmsTest() : Test("Core::Math Logarithm Tests") {}

	void Setup() override
	{
		AddTest(*new TestLog2Float());
		AddTest(*new TestLog2Double());
		AddTest(*new TestLogFloat());
		AddTest(*new TestLog10Float());
		AddTest(*new TestNiceNumberCeil());
		AddTest(*new TestNiceNumberFloor());
		AddTest(*new TestNiceNumberCeilSmall());
		AddTest(*new TestLogProperties());
		AddTest(*new TestLog2Relationship());
		AddTest(*new TestExpLogInverse());
	}
};

Test* GetMathLogarithmsTest()
{
	static MathLogarithmsTest test;
	return &test;
}
