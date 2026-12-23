/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math edge case and boundary tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <limits>

using namespace Core;

// Test SafeSqrt with negative
class TestSafeSqrtNegative : public TestCase
{
public:
	TestSafeSqrtNegative() : TestCase("SafeSqrt negative input") {}

	bool Run() override
	{
		double result = Math::SafeSqrtD(-4.0);
		bool passed = (result == 0.0);
		mPassed = passed;
		return passed;
	}
};

// Test SafeSqrt with zero
class TestSafeSqrtZero : public TestCase
{
public:
	TestSafeSqrtZero() : TestCase("SafeSqrt zero input") {}

	bool Run() override
	{
		double result = Math::SafeSqrtD(0.0);
		bool passed = (result == 0.0);
		mPassed = passed;
		return passed;
	}
};

// Test SafeSqrt with large value
class TestSafeSqrtLarge : public TestCase
{
public:
	TestSafeSqrtLarge() : TestCase("SafeSqrt large input") {}

	bool Run() override
	{
		double result = Math::SafeSqrtD(1e20);
		bool passed = (std::fabs(result - 1e10) < 1e5);
		mPassed = passed;
		return passed;
	}
};

// Test Sin values
class TestSinValues : public TestCase
{
public:
	TestSinValues() : TestCase("Sin at key angles") {}

	bool Run() override
	{
		bool passed = true;
		const double eps = 0.0001;

		// Sin(0) = 0
		if (std::fabs(Math::SinD(0.0)) > eps) passed = false;
		// Sin(pi/2) = 1
		if (std::fabs(Math::SinD(Math::halfPi) - 1.0) > eps) passed = false;
		// Sin(pi) = 0
		if (std::fabs(Math::SinD(Math::pi)) > eps) passed = false;
		// Sin(3pi/2) = -1
		if (std::fabs(Math::SinD(Math::pi * 1.5) - (-1.0)) > eps) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Cos values
class TestCosValues : public TestCase
{
public:
	TestCosValues() : TestCase("Cos at key angles") {}

	bool Run() override
	{
		bool passed = true;
		const double eps = 0.0001;

		// Cos(0) = 1
		if (std::fabs(Math::CosD(0.0) - 1.0) > eps) passed = false;
		// Cos(pi/2) = 0
		if (std::fabs(Math::CosD(Math::halfPi)) > eps) passed = false;
		// Cos(pi) = -1
		if (std::fabs(Math::CosD(Math::pi) - (-1.0)) > eps) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Tan values
class TestTanValues : public TestCase
{
public:
	TestTanValues() : TestCase("Tan at key angles") {}

	bool Run() override
	{
		bool passed = true;
		const double eps = 0.0001;

		// Tan(0) = 0
		if (std::fabs(Math::TanD(0.0)) > eps) passed = false;
		// Tan(pi/4) = 1
		if (std::fabs(Math::TanD(Math::pi / 4.0) - 1.0) > eps) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Floor/Ceil
class TestFloorCeil : public TestCase
{
public:
	TestFloorCeil() : TestCase("Floor and Ceil") {}

	bool Run() override
	{
		bool passed = true;

		if (Math::FloorD(3.7) != 3.0) passed = false;
		if (Math::FloorD(-3.7) != -4.0) passed = false;
		if (Math::CeilD(3.2) != 4.0) passed = false;
		if (Math::CeilD(-3.2) != -3.0) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Pow edge cases
class TestPowEdgeCases : public TestCase
{
public:
	TestPowEdgeCases() : TestCase("Pow edge cases") {}

	bool Run() override
	{
		bool passed = true;
		const double eps = 0.0001;

		// x^0 = 1
		if (std::fabs(Math::PowD(5.0, 0.0) - 1.0) > eps) passed = false;
		// x^1 = x
		if (std::fabs(Math::PowD(5.0, 1.0) - 5.0) > eps) passed = false;
		// 0^x = 0 (for x > 0)
		if (std::fabs(Math::PowD(0.0, 5.0)) > eps) passed = false;
		// 1^x = 1
		if (std::fabs(Math::PowD(1.0, 100.0) - 1.0) > eps) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Log edge cases
class TestLogEdgeCases : public TestCase
{
public:
	TestLogEdgeCases() : TestCase("Log edge cases") {}

	bool Run() override
	{
		bool passed = true;
		const double eps = 0.0001;

		// Log(1) = 0
		if (std::fabs(Math::LogD(1.0)) > eps) passed = false;
		// Log(e) = 1
		if (std::fabs(Math::LogD(std::exp(1.0)) - 1.0) > eps) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Exp edge cases
class TestExpEdgeCases : public TestCase
{
public:
	TestExpEdgeCases() : TestCase("Exp edge cases") {}

	bool Run() override
	{
		bool passed = true;
		const double eps = 0.0001;

		// Exp(0) = 1
		if (std::fabs(Math::ExpD(0.0) - 1.0) > eps) passed = false;
		// Exp(1) = e
		if (std::fabs(Math::ExpD(1.0) - std::exp(1.0)) > eps) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Lerp
class TestLerp : public TestCase
{
public:
	TestLerp() : TestCase("Linear interpolation") {}

	bool Run() override
	{
		bool passed = true;
		const double eps = 0.0001;

		// Lerp at 0
		if (std::fabs(LinearInterpolate(0.0, 10.0, 0.0f) - 0.0) > eps) passed = false;
		// Lerp at 1
		if (std::fabs(LinearInterpolate(0.0, 10.0, 1.0f) - 10.0) > eps) passed = false;
		// Lerp at 0.5
		if (std::fabs(LinearInterpolate(0.0, 10.0, 0.5f) - 5.0) > eps) passed = false;
		// Lerp at 0.25
		if (std::fabs(LinearInterpolate(0.0, 100.0, 0.25f) - 25.0) > eps) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Mod
class TestModValues : public TestCase
{
public:
	TestModValues() : TestCase("Mod values") {}

	bool Run() override
	{
		bool passed = true;
		const double eps = 0.0001;

		if (std::fabs(Math::FModD(10.0, 3.0) - 1.0) > eps) passed = false;
		if (std::fabs(Math::FModD(7.5, 2.5) - 0.0) > eps) passed = false;
		if (std::fabs(Math::FModD(5.5, 1.5) - 1.0) > eps) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test IsValidNumber
class TestIsValidNumber : public TestCase
{
public:
	TestIsValidNumber() : TestCase("IsValidNumber") {}

	bool Run() override
	{
		bool passed = true;

		if (!Math::IsValidNumberD(0.0)) passed = false;
		if (!Math::IsValidNumberD(1.0)) passed = false;
		if (!Math::IsValidNumberD(-1e10)) passed = false;
		if (Math::IsValidNumberD(std::numeric_limits<double>::quiet_NaN())) passed = false;
		if (Math::IsValidNumberD(std::numeric_limits<double>::infinity())) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Abs
class TestAbsValues : public TestCase
{
public:
	TestAbsValues() : TestCase("Abs values") {}

	bool Run() override
	{
		bool passed = true;
		const double eps = 0.0001;

		if (std::fabs(Math::AbsD(5.0) - 5.0) > eps) passed = false;
		if (std::fabs(Math::AbsD(-5.0) - 5.0) > eps) passed = false;
		if (std::fabs(Math::AbsD(0.0)) > eps) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Clamp
class TestClampEdgeCases : public TestCase
{
public:
	TestClampEdgeCases() : TestCase("Clamp edge cases") {}

	bool Run() override
	{
		bool passed = true;
		const double eps = 0.0001;

		// Value below range
		if (std::fabs(Clamp(-5.0, 0.0, 10.0) - 0.0) > eps) passed = false;
		// Value above range
		if (std::fabs(Clamp(15.0, 0.0, 10.0) - 10.0) > eps) passed = false;
		// Value in range
		if (std::fabs(Clamp(5.0, 0.0, 10.0) - 5.0) > eps) passed = false;
		// Value at boundary
		if (std::fabs(Clamp(0.0, 0.0, 10.0) - 0.0) > eps) passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathEdgeCasesTest : public Test
{
public:
	MathEdgeCasesTest() : Test("Core::Math Edge Cases") {}

	void Setup() override
	{
		AddTest(*new TestSafeSqrtNegative());
		AddTest(*new TestSafeSqrtZero());
		AddTest(*new TestSafeSqrtLarge());
		AddTest(*new TestSinValues());
		AddTest(*new TestCosValues());
		AddTest(*new TestTanValues());
		AddTest(*new TestFloorCeil());
		AddTest(*new TestPowEdgeCases());
		AddTest(*new TestLogEdgeCases());
		AddTest(*new TestExpEdgeCases());
		AddTest(*new TestLerp());
		AddTest(*new TestModValues());
		AddTest(*new TestIsValidNumber());
		AddTest(*new TestAbsValues());
		AddTest(*new TestClampEdgeCases());
	}
};

Test* GetMathEdgeCasesTest()
{
	static MathEdgeCasesTest test;
	return &test;
}
