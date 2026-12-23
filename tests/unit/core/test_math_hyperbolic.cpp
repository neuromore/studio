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

// Test Sinh function (float)
class TestSinhFloat : public TestCase
{
public:
	TestSinhFloat() : TestCase("Sinh float") {}

	bool Run() override
	{
		// Sinh(0) = 0
		bool passed = (Math::Abs(Math::Sinh(0.0f) - 0.0f) < 0.0001f);

		// Sinh(1) ≈ 1.1752
		passed = passed && (Math::Abs(Math::Sinh(1.0f) - 1.1752f) < 0.001f);

		// Sinh(-1) ≈ -1.1752
		passed = passed && (Math::Abs(Math::Sinh(-1.0f) + 1.1752f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Sinh function (double)
class TestSinhDouble : public TestCase
{
public:
	TestSinhDouble() : TestCase("SinhD double") {}

	bool Run() override
	{
		// SinhD(0) = 0
		bool passed = (Math::AbsD(Math::SinhD(0.0) - 0.0) < 0.0001);

		// SinhD(1) ≈ 1.17520119
		passed = passed && (Math::AbsD(Math::SinhD(1.0) - 1.17520119) < 0.0001);

		// SinhD(2) ≈ 3.62686041
		passed = passed && (Math::AbsD(Math::SinhD(2.0) - 3.62686041) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Cosh function (float)
class TestCoshFloat : public TestCase
{
public:
	TestCoshFloat() : TestCase("Cosh float") {}

	bool Run() override
	{
		// Cosh(0) = 1
		bool passed = (Math::Abs(Math::Cosh(0.0f) - 1.0f) < 0.0001f);

		// Cosh(1) ≈ 1.5431
		passed = passed && (Math::Abs(Math::Cosh(1.0f) - 1.5431f) < 0.001f);

		// Cosh is even: Cosh(-x) = Cosh(x)
		passed = passed && (Math::Abs(Math::Cosh(-1.0f) - Math::Cosh(1.0f)) < 0.0001f);

		mPassed = passed;
		return passed;
	}
};

// Test Cosh function (double)
class TestCoshDouble : public TestCase
{
public:
	TestCoshDouble() : TestCase("CoshD double") {}

	bool Run() override
	{
		// CoshD(0) = 1
		bool passed = (Math::AbsD(Math::CoshD(0.0) - 1.0) < 0.0001);

		// CoshD(1) ≈ 1.54308063
		passed = passed && (Math::AbsD(Math::CoshD(1.0) - 1.54308063) < 0.0001);

		// CoshD(2) ≈ 3.76219569
		passed = passed && (Math::AbsD(Math::CoshD(2.0) - 3.76219569) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ASinh function (float)
class TestASinhFloat : public TestCase
{
public:
	TestASinhFloat() : TestCase("ASinh float") {}

	bool Run() override
	{
		// ASinh(0) = 0
		bool passed = (Math::Abs(Math::ASinh(0.0f) - 0.0f) < 0.0001f);

		// ASinh(Sinh(1)) = 1
		float sinhVal = Math::Sinh(1.0f);
		passed = passed && (Math::Abs(Math::ASinh(sinhVal) - 1.0f) < 0.001f);

		// ASinh is odd: ASinh(-x) = -ASinh(x)
		passed = passed && (Math::Abs(Math::ASinh(-1.0f) + Math::ASinh(1.0f)) < 0.0001f);

		mPassed = passed;
		return passed;
	}
};

// Test ASinh function (double)
class TestASinhDouble : public TestCase
{
public:
	TestASinhDouble() : TestCase("ASinhD double") {}

	bool Run() override
	{
		// ASinhD(0) = 0
		bool passed = (Math::AbsD(Math::ASinhD(0.0) - 0.0) < 0.0001);

		// ASinhD(SinhD(2)) = 2
		double sinhVal = Math::SinhD(2.0);
		passed = passed && (Math::AbsD(Math::ASinhD(sinhVal) - 2.0) < 0.0001);

		// ASinhD(1) ≈ 0.88137359
		passed = passed && (Math::AbsD(Math::ASinhD(1.0) - 0.88137359) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ACosh function (float)
class TestACoshFloat : public TestCase
{
public:
	TestACoshFloat() : TestCase("ACosh float") {}

	bool Run() override
	{
		// ACosh(1) = 0
		bool passed = (Math::Abs(Math::ACosh(1.0f) - 0.0f) < 0.0001f);

		// ACosh(Cosh(1)) = 1
		float coshVal = Math::Cosh(1.0f);
		passed = passed && (Math::Abs(Math::ACosh(coshVal) - 1.0f) < 0.001f);

		// ACosh(2) ≈ 1.317
		passed = passed && (Math::Abs(Math::ACosh(2.0f) - 1.317f) < 0.01f);

		mPassed = passed;
		return passed;
	}
};

// Test ACosh function (double)
class TestACoshDouble : public TestCase
{
public:
	TestACoshDouble() : TestCase("ACoshD double") {}

	bool Run() override
	{
		// ACoshD(1) = 0
		bool passed = (Math::AbsD(Math::ACoshD(1.0) - 0.0) < 0.0001);

		// ACoshD(CoshD(2)) = 2
		double coshVal = Math::CoshD(2.0);
		passed = passed && (Math::AbsD(Math::ACoshD(coshVal) - 2.0) < 0.0001);

		// ACoshD(2) ≈ 1.31695790
		passed = passed && (Math::AbsD(Math::ACoshD(2.0) - 1.31695790) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test hyperbolic identity: cosh^2(x) - sinh^2(x) = 1
class TestHyperbolicIdentity : public TestCase
{
public:
	TestHyperbolicIdentity() : TestCase("Hyperbolic identity cosh^2 - sinh^2 = 1") {}

	bool Run() override
	{
		bool passed = true;

		for (double x = -2.0; x <= 2.0; x += 0.5)
		{
			double coshX = Math::CoshD(x);
			double sinhX = Math::SinhD(x);
			double identity = coshX * coshX - sinhX * sinhX;
			passed = passed && (Math::AbsD(identity - 1.0) < 0.0001);
		}

		mPassed = passed;
		return passed;
	}
};

// Test hyperbolic odd/even properties
class TestHyperbolicProperties : public TestCase
{
public:
	TestHyperbolicProperties() : TestCase("Hyperbolic odd/even properties") {}

	bool Run() override
	{
		bool passed = true;
		double x = 1.5;

		// Sinh is odd: sinh(-x) = -sinh(x)
		passed = passed && (Math::AbsD(Math::SinhD(-x) + Math::SinhD(x)) < 0.0001);

		// Cosh is even: cosh(-x) = cosh(x)
		passed = passed && (Math::AbsD(Math::CoshD(-x) - Math::CoshD(x)) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathHyperbolicTest : public Test
{
public:
	MathHyperbolicTest() : Test("Core::Math Hyperbolic Tests") {}

	void Setup() override
	{
		AddTest(*new TestSinhFloat());
		AddTest(*new TestSinhDouble());
		AddTest(*new TestCoshFloat());
		AddTest(*new TestCoshDouble());
		AddTest(*new TestASinhFloat());
		AddTest(*new TestASinhDouble());
		AddTest(*new TestACoshFloat());
		AddTest(*new TestACoshDouble());
		AddTest(*new TestHyperbolicIdentity());
		AddTest(*new TestHyperbolicProperties());
	}
};

Test* GetMathHyperbolicTest()
{
	static MathHyperbolicTest test;
	return &test;
}
