/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math misc tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Sin
class TestMathSin : public TestCase
{
public:
	TestMathSin() : TestCase("Math Sin") {}

	bool Run() override
	{
		float result = Math::Sin(0.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Cos
class TestMathCos : public TestCase
{
public:
	TestMathCos() : TestCase("Math Cos") {}

	bool Run() override
	{
		float result = Math::Cos(0.0f);
		bool passed = (std::fabs(result - 1.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Tan
class TestMathTan : public TestCase
{
public:
	TestMathTan() : TestCase("Math Tan") {}

	bool Run() override
	{
		float result = Math::Tan(0.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test ASin
class TestMathASin : public TestCase
{
public:
	TestMathASin() : TestCase("Math ASin") {}

	bool Run() override
	{
		float result = Math::ASin(0.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test ACos
class TestMathACos : public TestCase
{
public:
	TestMathACos() : TestCase("Math ACos") {}

	bool Run() override
	{
		float result = Math::ACos(1.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test ATan
class TestMathATan : public TestCase
{
public:
	TestMathATan() : TestCase("Math ATan") {}

	bool Run() override
	{
		float result = Math::ATan(0.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Log
class TestMathLog : public TestCase
{
public:
	TestMathLog() : TestCase("Math Log") {}

	bool Run() override
	{
		float result = Math::Log(1.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Log10
class TestMathLog10 : public TestCase
{
public:
	TestMathLog10() : TestCase("Math Log10") {}

	bool Run() override
	{
		float result = Math::Log10(10.0f);
		bool passed = (std::fabs(result - 1.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test FMod
class TestMathFMod : public TestCase
{
public:
	TestMathFMod() : TestCase("Math FMod") {}

	bool Run() override
	{
		float result = Math::FMod(5.0f, 3.0f);
		bool passed = (std::fabs(result - 2.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Sinh
class TestMathSinh : public TestCase
{
public:
	TestMathSinh() : TestCase("Math Sinh") {}

	bool Run() override
	{
		float result = Math::Sinh(0.0f);
		bool passed = (std::fabs(result) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Cosh
class TestMathCosh : public TestCase
{
public:
	TestMathCosh() : TestCase("Math Cosh") {}

	bool Run() override
	{
		float result = Math::Cosh(0.0f);
		bool passed = (std::fabs(result - 1.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test pi constant
class TestMathPi : public TestCase
{
public:
	TestMathPi() : TestCase("Math pi") {}

	bool Run() override
	{
		bool passed = (std::fabs(Math::pi - 3.14159f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathMiscTest : public Test
{
public:
	MathMiscTest() : Test("Core::Math Misc") {}

	void Setup() override
	{
		AddTest(*new TestMathSin());
		AddTest(*new TestMathCos());
		AddTest(*new TestMathTan());
		AddTest(*new TestMathASin());
		AddTest(*new TestMathACos());
		AddTest(*new TestMathATan());
		AddTest(*new TestMathLog());
		AddTest(*new TestMathLog10());
		AddTest(*new TestMathFMod());
		AddTest(*new TestMathSinh());
		AddTest(*new TestMathCosh());
		AddTest(*new TestMathPi());
	}
};

Test* GetMathMiscTest()
{
	static MathMiscTest test;
	return &test;
}
