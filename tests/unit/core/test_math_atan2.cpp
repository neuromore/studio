/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math atan2 tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test ATan2D quadrant 1
class TestMathATan2DQ1 : public TestCase
{
public:
	TestMathATan2DQ1() : TestCase("Math ATan2D Q1") {}

	bool Run() override
	{
		double result = Math::ATan2D(1.0, 1.0);
		bool passed = (std::fabs(result - 0.7854) < 0.01);  // pi/4
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D quadrant 2
class TestMathATan2DQ2 : public TestCase
{
public:
	TestMathATan2DQ2() : TestCase("Math ATan2D Q2") {}

	bool Run() override
	{
		double result = Math::ATan2D(1.0, -1.0);
		bool passed = (std::fabs(result - 2.356) < 0.01);  // 3*pi/4
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D quadrant 3
class TestMathATan2DQ3 : public TestCase
{
public:
	TestMathATan2DQ3() : TestCase("Math ATan2D Q3") {}

	bool Run() override
	{
		double result = Math::ATan2D(-1.0, -1.0);
		bool passed = (std::fabs(result - (-2.356)) < 0.01);  // -3*pi/4
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D quadrant 4
class TestMathATan2DQ4 : public TestCase
{
public:
	TestMathATan2DQ4() : TestCase("Math ATan2D Q4") {}

	bool Run() override
	{
		double result = Math::ATan2D(-1.0, 1.0);
		bool passed = (std::fabs(result - (-0.7854)) < 0.01);  // -pi/4
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D on positive x axis
class TestMathATan2DPosX : public TestCase
{
public:
	TestMathATan2DPosX() : TestCase("Math ATan2D posX") {}

	bool Run() override
	{
		double result = Math::ATan2D(0.0, 1.0);
		bool passed = (std::fabs(result - 0.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D on negative x axis
class TestMathATan2DNegX : public TestCase
{
public:
	TestMathATan2DNegX() : TestCase("Math ATan2D negX") {}

	bool Run() override
	{
		double result = Math::ATan2D(0.0, -1.0);
		bool passed = (std::fabs(std::fabs(result) - 3.14159) < 0.01);  // pi or -pi
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D on positive y axis
class TestMathATan2DPosY : public TestCase
{
public:
	TestMathATan2DPosY() : TestCase("Math ATan2D posY") {}

	bool Run() override
	{
		double result = Math::ATan2D(1.0, 0.0);
		bool passed = (std::fabs(result - 1.5708) < 0.01);  // pi/2
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D on negative y axis
class TestMathATan2DNegY : public TestCase
{
public:
	TestMathATan2DNegY() : TestCase("Math ATan2D negY") {}

	bool Run() override
	{
		double result = Math::ATan2D(-1.0, 0.0);
		bool passed = (std::fabs(result - (-1.5708)) < 0.01);  // -pi/2
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D with large values
class TestMathATan2DLarge : public TestCase
{
public:
	TestMathATan2DLarge() : TestCase("Math ATan2D large") {}

	bool Run() override
	{
		double result = Math::ATan2D(100.0, 100.0);
		bool passed = (std::fabs(result - 0.7854) < 0.01);  // pi/4
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D with small values
class TestMathATan2DSmall : public TestCase
{
public:
	TestMathATan2DSmall() : TestCase("Math ATan2D small") {}

	bool Run() override
	{
		double result = Math::ATan2D(0.001, 0.001);
		bool passed = (std::fabs(result - 0.7854) < 0.01);  // pi/4
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D asymmetric
class TestMathATan2DAsymmetric : public TestCase
{
public:
	TestMathATan2DAsymmetric() : TestCase("Math ATan2D asymmetric") {}

	bool Run() override
	{
		double result = Math::ATan2D(1.0, 2.0);
		bool passed = (std::fabs(result - 0.4636) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test ATan2D reverse asymmetric
class TestMathATan2DReverseAsymmetric : public TestCase
{
public:
	TestMathATan2DReverseAsymmetric() : TestCase("Math ATan2D reverse") {}

	bool Run() override
	{
		double result = Math::ATan2D(2.0, 1.0);
		bool passed = (std::fabs(result - 1.1071) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathATan2Test : public Test
{
public:
	MathATan2Test() : Test("Core::Math ATan2") {}

	void Setup() override
	{
		AddTest(*new TestMathATan2DQ1());
		AddTest(*new TestMathATan2DQ2());
		AddTest(*new TestMathATan2DQ3());
		AddTest(*new TestMathATan2DQ4());
		AddTest(*new TestMathATan2DPosX());
		AddTest(*new TestMathATan2DNegX());
		AddTest(*new TestMathATan2DPosY());
		AddTest(*new TestMathATan2DNegY());
		AddTest(*new TestMathATan2DLarge());
		AddTest(*new TestMathATan2DSmall());
		AddTest(*new TestMathATan2DAsymmetric());
		AddTest(*new TestMathATan2DReverseAsymmetric());
	}
};

Test* GetMathATan2Test()
{
	static MathATan2Test test;
	return &test;
}
