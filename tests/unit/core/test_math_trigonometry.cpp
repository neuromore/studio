/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math trigonometry tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test sin function
class TestMathSin : public TestCase
{
public:
	TestMathSin() : TestCase("Math sin") {}

	bool Run() override
	{
		double result = Math::Sin(0.0);
		bool passed = (std::fabs(result) < 0.0001);

		result = Math::Sin(Math::halfPi);
		passed = passed && (std::fabs(result - 1.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test cos function
class TestMathCos : public TestCase
{
public:
	TestMathCos() : TestCase("Math cos") {}

	bool Run() override
	{
		double result = Math::Cos(0.0);
		bool passed = (std::fabs(result - 1.0) < 0.0001);

		result = Math::Cos(Math::halfPi);
		passed = passed && (std::fabs(result) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test tan function
class TestMathTan : public TestCase
{
public:
	TestMathTan() : TestCase("Math tan") {}

	bool Run() override
	{
		double result = Math::Tan(0.0);
		bool passed = (std::fabs(result) < 0.0001);

		result = Math::Tan(Math::pi / 4.0);
		passed = passed && (std::fabs(result - 1.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test asin function
class TestMathAsin : public TestCase
{
public:
	TestMathAsin() : TestCase("Math asin") {}

	bool Run() override
	{
		double result = Math::ASin(0.0);
		bool passed = (std::fabs(result) < 0.0001);

		result = Math::ASin(1.0);
		passed = passed && (std::fabs(result - Math::halfPi) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test acos function
class TestMathAcos : public TestCase
{
public:
	TestMathAcos() : TestCase("Math acos") {}

	bool Run() override
	{
		double result = Math::ACos(1.0);
		bool passed = (std::fabs(result) < 0.0001);

		result = Math::ACos(0.0);
		passed = passed && (std::fabs(result - Math::halfPi) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test atan function
class TestMathAtan : public TestCase
{
public:
	TestMathAtan() : TestCase("Math atan") {}

	bool Run() override
	{
		double result = Math::ATan(0.0);
		bool passed = (std::fabs(result) < 0.0001);

		result = Math::ATan(1.0);
		passed = passed && (std::fabs(result - Math::pi / 4.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test atan2 function
class TestMathAtan2 : public TestCase
{
public:
	TestMathAtan2() : TestCase("Math atan2") {}

	bool Run() override
	{
		double result = Math::ATan2(0.0, 1.0);
		bool passed = (std::fabs(result) < 0.0001);

		result = Math::ATan2(1.0, 1.0);
		passed = passed && (std::fabs(result - Math::pi / 4.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test sin cos identity
class TestMathSinCosIdentity : public TestCase
{
public:
	TestMathSinCosIdentity() : TestCase("Math sin cos identity") {}

	bool Run() override
	{
		bool passed = true;
		for (double angle = 0.0; angle < Math::twoPi && passed; angle += 0.1)
		{
			double s = Math::Sin(angle);
			double c = Math::Cos(angle);
			double sum = s * s + c * c;
			if (std::fabs(sum - 1.0) > 0.0001)
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test radians to degrees
class TestMathRadToDeg : public TestCase
{
public:
	TestMathRadToDeg() : TestCase("Math rad to deg") {}

	bool Run() override
	{
		double deg = Math::RadiansToDegrees(Math::pi);
		bool passed = (std::fabs(deg - 180.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test degrees to radians
class TestMathDegToRad : public TestCase
{
public:
	TestMathDegToRad() : TestCase("Math deg to rad") {}

	bool Run() override
	{
		double rad = Math::DegreesToRadians(180.0);
		bool passed = (std::fabs(rad - Math::pi) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test angle wrap
class TestMathAngleWrap : public TestCase
{
public:
	TestMathAngleWrap() : TestCase("Math angle wrap") {}

	bool Run() override
	{
		// Test that angles > 360 wrap correctly
		double angle = 450.0;
		double wrapped = std::fmod(angle, 360.0);
		bool passed = (std::fabs(wrapped - 90.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test trigonometric periodicity
class TestMathTrigPeriodicity : public TestCase
{
public:
	TestMathTrigPeriodicity() : TestCase("Math trig periodicity") {}

	bool Run() override
	{
		double angle = 0.5;
		double s1 = Math::Sin(angle);
		double s2 = Math::Sin(angle + Math::twoPi);

		bool passed = (std::fabs(s1 - s2) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathTrigonometryTest : public Test
{
public:
	MathTrigonometryTest() : Test("Core::Math Trigonometry") {}

	void Setup() override
	{
		AddTest(*new TestMathSin());
		AddTest(*new TestMathCos());
		AddTest(*new TestMathTan());
		AddTest(*new TestMathAsin());
		AddTest(*new TestMathAcos());
		AddTest(*new TestMathAtan());
		AddTest(*new TestMathAtan2());
		AddTest(*new TestMathSinCosIdentity());
		AddTest(*new TestMathRadToDeg());
		AddTest(*new TestMathDegToRad());
		AddTest(*new TestMathAngleWrap());
		AddTest(*new TestMathTrigPeriodicity());
	}
};

Test* GetMathTrigonometryTest()
{
	static MathTrigonometryTest test;
	return &test;
}
