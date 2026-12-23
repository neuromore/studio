/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math FMod function tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test FMod basic
class TestMathFMod : public TestCase
{
public:
	TestMathFMod() : TestCase("Math FMod") {}

	bool Run() override
	{
		float result = Math::FMod(10.5f, 3.0f);
		bool passed = (std::fabs(result - 1.5f) < 0.0001f);
		mPassed = passed;
		return passed;
	}
};

// Test FModD basic
class TestMathFModD : public TestCase
{
public:
	TestMathFModD() : TestCase("Math FModD") {}

	bool Run() override
	{
		double result = Math::FModD(10.5, 3.0);
		bool passed = (std::fabs(result - 1.5) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test FMod with integer values
class TestMathFModInt : public TestCase
{
public:
	TestMathFModInt() : TestCase("Math FMod integer") {}

	bool Run() override
	{
		float result = Math::FMod(10.0f, 3.0f);
		bool passed = (std::fabs(result - 1.0f) < 0.0001f);
		mPassed = passed;
		return passed;
	}
};

// Test FMod when divisible
class TestMathFModDivisible : public TestCase
{
public:
	TestMathFModDivisible() : TestCase("Math FMod divisible") {}

	bool Run() override
	{
		float result = Math::FMod(9.0f, 3.0f);
		bool passed = (std::fabs(result) < 0.0001f);
		mPassed = passed;
		return passed;
	}
};

// Test FMod with small value
class TestMathFModSmall : public TestCase
{
public:
	TestMathFModSmall() : TestCase("Math FMod small") {}

	bool Run() override
	{
		float result = Math::FMod(0.5f, 3.0f);
		bool passed = (std::fabs(result - 0.5f) < 0.0001f);
		mPassed = passed;
		return passed;
	}
};

// Test FModD with large value
class TestMathFModDLarge : public TestCase
{
public:
	TestMathFModDLarge() : TestCase("Math FModD large") {}

	bool Run() override
	{
		double result = Math::FModD(1000.0, 7.0);
		double expected = fmod(1000.0, 7.0);
		bool passed = (std::fabs(result - expected) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test FMod negative dividend
class TestMathFModNegDiv : public TestCase
{
public:
	TestMathFModNegDiv() : TestCase("Math FMod negative dividend") {}

	bool Run() override
	{
		float result = Math::FMod(-10.5f, 3.0f);
		bool passed = (std::fabs(result - (-1.5f)) < 0.0001f);
		mPassed = passed;
		return passed;
	}
};

// Test FMod negative divisor
class TestMathFModNegDivisor : public TestCase
{
public:
	TestMathFModNegDivisor() : TestCase("Math FMod negative divisor") {}

	bool Run() override
	{
		float result = Math::FMod(10.5f, -3.0f);
		bool passed = (std::fabs(result - 1.5f) < 0.0001f);
		mPassed = passed;
		return passed;
	}
};

// Test FModD precision
class TestMathFModDPrecision : public TestCase
{
public:
	TestMathFModDPrecision() : TestCase("Math FModD precision") {}

	bool Run() override
	{
		double result = Math::FModD(Math::piD, 1.0);
		bool passed = (result > 0.0 && result < 1.0);
		mPassed = passed;
		return passed;
	}
};

// Test FMod with pi
class TestMathFModPi : public TestCase
{
public:
	TestMathFModPi() : TestCase("Math FMod pi") {}

	bool Run() override
	{
		float result = Math::FMod(Math::twoPi, Math::pi);
		bool passed = (std::fabs(result) < 0.0001f);  // 2*pi mod pi ≈ 0
		mPassed = passed;
		return passed;
	}
};

// Test FModD with half
class TestMathFModDHalf : public TestCase
{
public:
	TestMathFModDHalf() : TestCase("Math FModD half") {}

	bool Run() override
	{
		double result = Math::FModD(5.5, 0.5);
		bool passed = (std::fabs(result) < 0.0001);  // 5.5 mod 0.5 = 0
		mPassed = passed;
		return passed;
	}
};

// Test FMod small divisor
class TestMathFModSmallDivisor : public TestCase
{
public:
	TestMathFModSmallDivisor() : TestCase("Math FMod small divisor") {}

	bool Run() override
	{
		float result = Math::FMod(1.0f, 0.1f);
		bool passed = (result >= 0.0f && result < 0.1f);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathFModTest : public Test
{
public:
	MathFModTest() : Test("Core::Math FMod") {}

	void Setup() override
	{
		AddTest(*new TestMathFMod());
		AddTest(*new TestMathFModD());
		AddTest(*new TestMathFModInt());
		AddTest(*new TestMathFModDivisible());
		AddTest(*new TestMathFModSmall());
		AddTest(*new TestMathFModDLarge());
		AddTest(*new TestMathFModNegDiv());
		AddTest(*new TestMathFModNegDivisor());
		AddTest(*new TestMathFModDPrecision());
		AddTest(*new TestMathFModPi());
		AddTest(*new TestMathFModDHalf());
		AddTest(*new TestMathFModSmallDivisor());
	}
};

Test* GetMathFModTest()
{
	static MathFModTest test;
	return &test;
}
