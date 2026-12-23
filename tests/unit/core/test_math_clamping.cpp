/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math clamping and range tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test clamp
class TestMathClamp : public TestCase
{
public:
	TestMathClamp() : TestCase("Math clamp") {}

	bool Run() override
	{
		double result = Clamp<double>(5.0, 0.0, 10.0);
		bool passed = (std::fabs(result - 5.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test clamp above max
class TestMathClampMax : public TestCase
{
public:
	TestMathClampMax() : TestCase("Math clamp above max") {}

	bool Run() override
	{
		double result = Clamp<double>(15.0, 0.0, 10.0);
		bool passed = (std::fabs(result - 10.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test clamp below min
class TestMathClampMin : public TestCase
{
public:
	TestMathClampMin() : TestCase("Math clamp below min") {}

	bool Run() override
	{
		double result = Clamp<double>(-5.0, 0.0, 10.0);
		bool passed = (std::fabs(result) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test min
class TestMathMin : public TestCase
{
public:
	TestMathMin() : TestCase("Math min") {}

	bool Run() override
	{
		double result = Min<double>(3.0, 7.0);
		bool passed = (std::fabs(result - 3.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test max
class TestMathMax : public TestCase
{
public:
	TestMathMax() : TestCase("Math max") {}

	bool Run() override
	{
		double result = Max<double>(3.0, 7.0);
		bool passed = (std::fabs(result - 7.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test abs
class TestMathAbs : public TestCase
{
public:
	TestMathAbs() : TestCase("Math abs") {}

	bool Run() override
	{
		double result = Math::AbsD(-5.0);
		bool passed = (std::fabs(result - 5.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test abs positive
class TestMathAbsPositive : public TestCase
{
public:
	TestMathAbsPositive() : TestCase("Math abs positive") {}

	bool Run() override
	{
		double result = Math::AbsD(5.0);
		bool passed = (std::fabs(result - 5.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test abs zero
class TestMathAbsZero : public TestCase
{
public:
	TestMathAbsZero() : TestCase("Math abs zero") {}

	bool Run() override
	{
		double result = Math::AbsD(0.0);
		bool passed = (std::fabs(result) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test is in range
class TestMathIsInRange : public TestCase
{
public:
	TestMathIsInRange() : TestCase("Math is in range") {}

	bool Run() override
	{
		bool inRange = InRange<double>(5.0, 0.0, 10.0);
		bool outOfRange = !InRange<double>(15.0, 0.0, 10.0);

		bool passed = inRange && outOfRange;
		mPassed = passed;
		return passed;
	}
};

// Test is in range at boundary
class TestMathIsInRangeBoundary : public TestCase
{
public:
	TestMathIsInRangeBoundary() : TestCase("Math is in range boundary") {}

	bool Run() override
	{
		bool atMin = InRange<double>(0.0, 0.0, 10.0);
		bool atMax = InRange<double>(10.0, 0.0, 10.0);

		bool passed = atMin && atMax;
		mPassed = passed;
		return passed;
	}
};

// Test floor
class TestMathFloor : public TestCase
{
public:
	TestMathFloor() : TestCase("Math floor") {}

	bool Run() override
	{
		double result = Math::FloorD(3.7);
		bool passed = (std::fabs(result - 3.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Test ceil
class TestMathCeil : public TestCase
{
public:
	TestMathCeil() : TestCase("Math ceil") {}

	bool Run() override
	{
		double result = Math::CeilD(3.2);
		bool passed = (std::fabs(result - 4.0) < 0.0001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathClampingTest : public Test
{
public:
	MathClampingTest() : Test("Core::Math Clamping") {}

	void Setup() override
	{
		AddTest(*new TestMathClamp());
		AddTest(*new TestMathClampMax());
		AddTest(*new TestMathClampMin());
		AddTest(*new TestMathMin());
		AddTest(*new TestMathMax());
		AddTest(*new TestMathAbs());
		AddTest(*new TestMathAbsPositive());
		AddTest(*new TestMathAbsZero());
		AddTest(*new TestMathIsInRange());
		AddTest(*new TestMathIsInRangeBoundary());
		AddTest(*new TestMathFloor());
		AddTest(*new TestMathCeil());
	}
};

Test* GetMathClampingTest()
{
	static MathClampingTest test;
	return &test;
}
