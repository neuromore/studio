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

// Test RadiansToDegrees basic conversions
class TestRadiansToDegrees : public TestCase
{
public:
	TestRadiansToDegrees() : TestCase("RadiansToDegrees basic") {}

	bool Run() override
	{
		// 0 radians = 0 degrees
		bool passed = (Math::Abs(Math::RadiansToDegrees(0.0f) - 0.0f) < 0.001f);

		// π radians = 180 degrees
		passed = passed && (Math::Abs(Math::RadiansToDegrees(Math::pi) - 180.0f) < 0.001f);

		// π/2 radians = 90 degrees
		passed = passed && (Math::Abs(Math::RadiansToDegrees(Math::halfPi) - 90.0f) < 0.001f);

		// 2π radians = 360 degrees
		passed = passed && (Math::Abs(Math::RadiansToDegrees(Math::twoPi) - 360.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test DegreesToRadians basic conversions
class TestDegreesToRadians : public TestCase
{
public:
	TestDegreesToRadians() : TestCase("DegreesToRadians basic") {}

	bool Run() override
	{
		// 0 degrees = 0 radians
		bool passed = (Math::Abs(Math::DegreesToRadians(0.0f) - 0.0f) < 0.0001f);

		// 180 degrees = π radians
		passed = passed && (Math::Abs(Math::DegreesToRadians(180.0f) - Math::pi) < 0.0001f);

		// 90 degrees = π/2 radians
		passed = passed && (Math::Abs(Math::DegreesToRadians(90.0f) - Math::halfPi) < 0.0001f);

		// 360 degrees = 2π radians
		passed = passed && (Math::Abs(Math::DegreesToRadians(360.0f) - Math::twoPi) < 0.0001f);

		mPassed = passed;
		return passed;
	}
};

// Test conversion round trip
class TestAngleConversionRoundTrip : public TestCase
{
public:
	TestAngleConversionRoundTrip() : TestCase("Angle conversion round trip") {}

	bool Run() override
	{
		bool passed = true;

		// Test round trip for various degree values
		for (float deg = 0.0f; deg <= 360.0f; deg += 45.0f)
		{
			float rad = Math::DegreesToRadians(deg);
			float backToDeg = Math::RadiansToDegrees(rad);
			passed = passed && (Math::Abs(backToDeg - deg) < 0.001f);
		}

		// Test round trip for various radian values
		for (float rad = 0.0f; rad <= Math::twoPi; rad += Math::halfPi / 2.0f)
		{
			float deg = Math::RadiansToDegrees(rad);
			float backToRad = Math::DegreesToRadians(deg);
			passed = passed && (Math::Abs(backToRad - rad) < 0.0001f);
		}

		mPassed = passed;
		return passed;
	}
};

// Test negative angles
class TestNegativeAngles : public TestCase
{
public:
	TestNegativeAngles() : TestCase("Negative angle conversion") {}

	bool Run() override
	{
		// -180 degrees = -π radians
		bool passed = (Math::Abs(Math::DegreesToRadians(-180.0f) + Math::pi) < 0.0001f);

		// -π/2 radians = -90 degrees
		passed = passed && (Math::Abs(Math::RadiansToDegrees(-Math::halfPi) + 90.0f) < 0.001f);

		// -90 degrees = -π/2 radians
		passed = passed && (Math::Abs(Math::DegreesToRadians(-90.0f) + Math::halfPi) < 0.0001f);

		mPassed = passed;
		return passed;
	}
};

// Test common angles
class TestCommonAngles : public TestCase
{
public:
	TestCommonAngles() : TestCase("Common angle conversions") {}

	bool Run() override
	{
		// 30 degrees = π/6 radians
		bool passed = (Math::Abs(Math::DegreesToRadians(30.0f) - Math::pi / 6.0f) < 0.0001f);

		// 45 degrees = π/4 radians
		passed = passed && (Math::Abs(Math::DegreesToRadians(45.0f) - Math::pi / 4.0f) < 0.0001f);

		// 60 degrees = π/3 radians
		passed = passed && (Math::Abs(Math::DegreesToRadians(60.0f) - Math::pi / 3.0f) < 0.0001f);

		// 120 degrees = 2π/3 radians
		passed = passed && (Math::Abs(Math::DegreesToRadians(120.0f) - 2.0f * Math::pi / 3.0f) < 0.0001f);

		// 270 degrees = 3π/2 radians
		passed = passed && (Math::Abs(Math::DegreesToRadians(270.0f) - 3.0f * Math::halfPi) < 0.0001f);

		mPassed = passed;
		return passed;
	}
};

// Test trigonometric consistency
class TestTrigConsistency : public TestCase
{
public:
	TestTrigConsistency() : TestCase("Trig consistency with angle conversion") {}

	bool Run() override
	{
		// sin(45 degrees) = sin(π/4) = √2/2 ≈ 0.7071
		float rad45 = Math::DegreesToRadians(45.0f);
		bool passed = (Math::Abs(Math::Sin(rad45) - Math::sqrtHalf) < 0.0001f);

		// cos(60 degrees) = cos(π/3) = 0.5
		float rad60 = Math::DegreesToRadians(60.0f);
		passed = passed && (Math::Abs(Math::Cos(rad60) - 0.5f) < 0.0001f);

		// sin(30 degrees) = sin(π/6) = 0.5
		float rad30 = Math::DegreesToRadians(30.0f);
		passed = passed && (Math::Abs(Math::Sin(rad30) - 0.5f) < 0.0001f);

		mPassed = passed;
		return passed;
	}
};

// Test Math::pi constant accuracy
class TestPiConstant : public TestCase
{
public:
	TestPiConstant() : TestCase("Math::pi constant accuracy") {}

	bool Run() override
	{
		// pi should be approximately 3.14159265359
		bool passed = (Math::Abs(Math::pi - 3.14159265f) < 0.00001f);

		// twoPi should be 2 * pi
		passed = passed && (Math::Abs(Math::twoPi - 2.0f * Math::pi) < 0.00001f);

		// halfPi should be pi / 2
		passed = passed && (Math::Abs(Math::halfPi - Math::pi / 2.0f) < 0.00001f);

		// invPi should be 1 / pi
		passed = passed && (Math::Abs(Math::invPi - 1.0f / Math::pi) < 0.00001f);

		mPassed = passed;
		return passed;
	}
};

// Test large angle values
class TestLargeAngles : public TestCase
{
public:
	TestLargeAngles() : TestCase("Large angle conversions") {}

	bool Run() override
	{
		// 720 degrees = 4π radians
		bool passed = (Math::Abs(Math::DegreesToRadians(720.0f) - 4.0f * Math::pi) < 0.001f);

		// 1080 degrees = 6π radians
		passed = passed && (Math::Abs(Math::DegreesToRadians(1080.0f) - 6.0f * Math::pi) < 0.001f);

		// 4π radians = 720 degrees
		passed = passed && (Math::Abs(Math::RadiansToDegrees(4.0f * Math::pi) - 720.0f) < 0.01f);

		mPassed = passed;
		return passed;
	}
};

// Test small angle values
class TestSmallAngles : public TestCase
{
public:
	TestSmallAngles() : TestCase("Small angle conversions") {}

	bool Run() override
	{
		// 1 degree = π/180 radians
		bool passed = (Math::Abs(Math::DegreesToRadians(1.0f) - Math::pi / 180.0f) < 0.00001f);

		// 0.5 degree = π/360 radians
		passed = passed && (Math::Abs(Math::DegreesToRadians(0.5f) - Math::pi / 360.0f) < 0.00001f);

		// Very small angle
		float smallRad = 0.001f;
		float smallDeg = Math::RadiansToDegrees(smallRad);
		float backToRad = Math::DegreesToRadians(smallDeg);
		passed = passed && (Math::Abs(backToRad - smallRad) < 0.00001f);

		mPassed = passed;
		return passed;
	}
};

// Test sqrt constants
class TestSqrtConstants : public TestCase
{
public:
	TestSqrtConstants() : TestCase("Sqrt constants accuracy") {}

	bool Run() override
	{
		// sqrtHalf should be √0.5 ≈ 0.7071
		bool passed = (Math::Abs(Math::sqrtHalf - Math::Sqrt(0.5f)) < 0.0001f);

		// sqrt2 should be √2 ≈ 1.4142
		passed = passed && (Math::Abs(Math::sqrt2 - Math::Sqrt(2.0f)) < 0.0001f);

		// sqrt3 should be √3 ≈ 1.7320
		passed = passed && (Math::Abs(Math::sqrt3 - Math::Sqrt(3.0f)) < 0.0001f);

		// halfSqrt2 should be √2/2 = sqrtHalf
		passed = passed && (Math::Abs(Math::halfSqrt2 - Math::sqrtHalf) < 0.0001f);

		// halfSqrt3 should be √3/2 ≈ 0.8660
		passed = passed && (Math::Abs(Math::halfSqrt3 - Math::sqrt3 / 2.0f) < 0.0001f);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathAngleConversionTest : public Test
{
public:
	MathAngleConversionTest() : Test("Core::Math Angle Conversion Tests") {}

	void Setup() override
	{
		AddTest(*new TestRadiansToDegrees());
		AddTest(*new TestDegreesToRadians());
		AddTest(*new TestAngleConversionRoundTrip());
		AddTest(*new TestNegativeAngles());
		AddTest(*new TestCommonAngles());
		AddTest(*new TestTrigConsistency());
		AddTest(*new TestPiConstant());
		AddTest(*new TestLargeAngles());
		AddTest(*new TestSmallAngles());
		AddTest(*new TestSqrtConstants());
	}
};

Test* GetMathAngleConversionTest()
{
	static MathAngleConversionTest test;
	return &test;
}
