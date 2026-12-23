/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math abs ceil floor tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test AbsD positive
class TestMathAbsDPositive : public TestCase
{
public:
	TestMathAbsDPositive() : TestCase("Math AbsD positive") {}

	bool Run() override
	{
		double result = Math::AbsD(5.5);
		bool passed = (std::fabs(result - 5.5) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test AbsD negative
class TestMathAbsDNegative : public TestCase
{
public:
	TestMathAbsDNegative() : TestCase("Math AbsD negative") {}

	bool Run() override
	{
		double result = Math::AbsD(-5.5);
		bool passed = (std::fabs(result - 5.5) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test AbsD zero
class TestMathAbsDZero : public TestCase
{
public:
	TestMathAbsDZero() : TestCase("Math AbsD zero") {}

	bool Run() override
	{
		double result = Math::AbsD(0.0);
		bool passed = (std::fabs(result) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test CeilD positive
class TestMathCeilDPositive : public TestCase
{
public:
	TestMathCeilDPositive() : TestCase("Math CeilD positive") {}

	bool Run() override
	{
		double result = Math::CeilD(3.2);
		bool passed = (std::fabs(result - 4.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test CeilD negative
class TestMathCeilDNegative : public TestCase
{
public:
	TestMathCeilDNegative() : TestCase("Math CeilD negative") {}

	bool Run() override
	{
		double result = Math::CeilD(-3.2);
		bool passed = (std::fabs(result - (-3.0)) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test CeilD whole number
class TestMathCeilDWhole : public TestCase
{
public:
	TestMathCeilDWhole() : TestCase("Math CeilD whole") {}

	bool Run() override
	{
		double result = Math::CeilD(5.0);
		bool passed = (std::fabs(result - 5.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test FloorD positive
class TestMathFloorDPositive : public TestCase
{
public:
	TestMathFloorDPositive() : TestCase("Math FloorD positive") {}

	bool Run() override
	{
		double result = Math::FloorD(3.8);
		bool passed = (std::fabs(result - 3.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test FloorD negative
class TestMathFloorDNegative : public TestCase
{
public:
	TestMathFloorDNegative() : TestCase("Math FloorD negative") {}

	bool Run() override
	{
		double result = Math::FloorD(-3.2);
		bool passed = (std::fabs(result - (-4.0)) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test FloorD whole number
class TestMathFloorDWhole : public TestCase
{
public:
	TestMathFloorDWhole() : TestCase("Math FloorD whole") {}

	bool Run() override
	{
		double result = Math::FloorD(5.0);
		bool passed = (std::fabs(result - 5.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test AbsD small value
class TestMathAbsDSmall : public TestCase
{
public:
	TestMathAbsDSmall() : TestCase("Math AbsD small") {}

	bool Run() override
	{
		double result = Math::AbsD(-0.0001);
		bool passed = (std::fabs(result - 0.0001) < 0.00001);
		mPassed = passed;
		return passed;
	}
};

// Test CeilD small fraction
class TestMathCeilDSmall : public TestCase
{
public:
	TestMathCeilDSmall() : TestCase("Math CeilD small") {}

	bool Run() override
	{
		double result = Math::CeilD(0.001);
		bool passed = (std::fabs(result - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test FloorD small fraction
class TestMathFloorDSmall : public TestCase
{
public:
	TestMathFloorDSmall() : TestCase("Math FloorD small") {}

	bool Run() override
	{
		double result = Math::FloorD(0.999);
		bool passed = (std::fabs(result - 0.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathAbsCeilFloorTest : public Test
{
public:
	MathAbsCeilFloorTest() : Test("Core::Math AbsCeilFloor") {}

	void Setup() override
	{
		AddTest(*new TestMathAbsDPositive());
		AddTest(*new TestMathAbsDNegative());
		AddTest(*new TestMathAbsDZero());
		AddTest(*new TestMathCeilDPositive());
		AddTest(*new TestMathCeilDNegative());
		AddTest(*new TestMathCeilDWhole());
		AddTest(*new TestMathFloorDPositive());
		AddTest(*new TestMathFloorDNegative());
		AddTest(*new TestMathFloorDWhole());
		AddTest(*new TestMathAbsDSmall());
		AddTest(*new TestMathCeilDSmall());
		AddTest(*new TestMathFloorDSmall());
	}
};

Test* GetMathAbsCeilFloorTest()
{
	static MathAbsCeilFloorTest test;
	return &test;
}
