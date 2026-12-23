/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Color operations and edge case tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Color.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test color creation
class TestColorCreation : public TestCase
{
public:
	TestColorCreation() : TestCase("Color creation") {}

	bool Run() override
	{
		Color c(1.0f, 0.5f, 0.25f, 1.0f);

		bool passed = (std::fabs(c.r - 1.0f) < 0.001f);
		passed = passed && (std::fabs(c.g - 0.5f) < 0.001f);
		passed = passed && (std::fabs(c.b - 0.25f) < 0.001f);
		passed = passed && (std::fabs(c.a - 1.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test color default
class TestColorDefault : public TestCase
{
public:
	TestColorDefault() : TestCase("Color default") {}

	bool Run() override
	{
		Color c;

		// Default constructor sets r=g=b=0, a=1
		bool passed = (c.r == 0.0f && c.g == 0.0f && c.b == 0.0f && c.a == 1.0f);
		mPassed = passed;
		return passed;
	}
};

// Test color from uint32
class TestColorFromUint32 : public TestCase
{
public:
	TestColorFromUint32() : TestCase("Color from uint32") {}

	bool Run() override
	{
		Color c;
		c.Set(0xFFFF0000);  // Red (ARGB format)

		// Check that we got something
		bool passed = (c.r > 0.0f || c.g > 0.0f || c.b > 0.0f || c.a > 0.0f);
		mPassed = passed;
		return passed;
	}
};

// Test color to DWORD
class TestColorToDWORD : public TestCase
{
public:
	TestColorToDWORD() : TestCase("Color to DWORD") {}

	bool Run() override
	{
		Color c(1.0f, 0.0f, 0.0f, 1.0f);  // Red
		uint32 val = c.ToDWORD();

		// Just check that we get a non-zero result
		bool passed = (val != 0);
		mPassed = passed;
		return passed;
	}
};

// Test color equality
class TestColorEquality : public TestCase
{
public:
	TestColorEquality() : TestCase("Color equality") {}

	bool Run() override
	{
		Color c1(0.5f, 0.5f, 0.5f, 1.0f);
		Color c2(0.5f, 0.5f, 0.5f, 1.0f);
		Color c3(0.6f, 0.5f, 0.5f, 1.0f);

		bool passed = (c1 == c2);
		passed = passed && !(c1 == c3);

		mPassed = passed;
		return passed;
	}
};

// Test color addition
class TestColorAddition : public TestCase
{
public:
	TestColorAddition() : TestCase("Color addition") {}

	bool Run() override
	{
		Color c1(0.3f, 0.3f, 0.3f, 1.0f);
		Color c2(0.2f, 0.2f, 0.2f, 0.0f);
		Color result = c1 + c2;

		bool passed = (std::fabs(result.r - 0.5f) < 0.01f);
		passed = passed && (std::fabs(result.g - 0.5f) < 0.01f);
		passed = passed && (std::fabs(result.b - 0.5f) < 0.01f);

		mPassed = passed;
		return passed;
	}
};

// Test color scalar multiplication
class TestColorScalarMul : public TestCase
{
public:
	TestColorScalarMul() : TestCase("Color scalar multiplication") {}

	bool Run() override
	{
		Color c(0.4f, 0.4f, 0.4f, 1.0f);
		Color result = c * 2.0f;

		bool passed = (std::fabs(result.r - 0.8f) < 0.01f);
		passed = passed && (std::fabs(result.g - 0.8f) < 0.01f);
		passed = passed && (std::fabs(result.b - 0.8f) < 0.01f);

		mPassed = passed;
		return passed;
	}
};

// Test color subtraction
class TestColorSubtraction : public TestCase
{
public:
	TestColorSubtraction() : TestCase("Color subtraction") {}

	bool Run() override
	{
		Color c1(0.8f, 0.8f, 0.8f, 1.0f);
		Color c2(0.3f, 0.3f, 0.3f, 0.0f);
		Color result = c1 - c2;

		bool passed = (std::fabs(result.r - 0.5f) < 0.01f);
		passed = passed && (std::fabs(result.g - 0.5f) < 0.01f);
		passed = passed && (std::fabs(result.b - 0.5f) < 0.01f);

		mPassed = passed;
		return passed;
	}
};

// Test color clamp
class TestColorClamp : public TestCase
{
public:
	TestColorClamp() : TestCase("Color clamp") {}

	bool Run() override
	{
		Color c(1.5f, -0.5f, 0.5f, 2.0f);
		c.Clamp();

		bool passed = (c.r == 1.0f && c.g == 0.0f && c.a == 1.0f);
		passed = passed && (std::fabs(c.b - 0.5f) < 0.01f);

		mPassed = passed;
		return passed;
	}
};

// Test color set
class TestColorSet : public TestCase
{
public:
	TestColorSet() : TestCase("Color set") {}

	bool Run() override
	{
		Color c;
		c.Set(0.1f, 0.2f, 0.3f, 0.4f);

		bool passed = (std::fabs(c.r - 0.1f) < 0.001f);
		passed = passed && (std::fabs(c.g - 0.2f) < 0.001f);
		passed = passed && (std::fabs(c.b - 0.3f) < 0.001f);
		passed = passed && (std::fabs(c.a - 0.4f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test color zero
class TestColorZero : public TestCase
{
public:
	TestColorZero() : TestCase("Color zero") {}

	bool Run() override
	{
		Color c(1.0f, 1.0f, 1.0f, 1.0f);
		c.Zero();

		bool passed = (c.r == 0.0f && c.g == 0.0f && c.b == 0.0f && c.a == 0.0f);
		mPassed = passed;
		return passed;
	}
};

// Test color copy
class TestColorCopy : public TestCase
{
public:
	TestColorCopy() : TestCase("Color copy") {}

	bool Run() override
	{
		Color c1(0.25f, 0.5f, 0.75f, 1.0f);
		Color c2(c1);

		bool passed = (c2 == c1);
		passed = passed && (std::fabs(c2.r - 0.25f) < 0.001f);
		passed = passed && (std::fabs(c2.g - 0.5f) < 0.001f);
		passed = passed && (std::fabs(c2.b - 0.75f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ColorOperationsTest : public Test
{
public:
	ColorOperationsTest() : Test("Core::Color Operations") {}

	void Setup() override
	{
		AddTest(*new TestColorCreation());
		AddTest(*new TestColorDefault());
		AddTest(*new TestColorFromUint32());
		AddTest(*new TestColorToDWORD());
		AddTest(*new TestColorEquality());
		AddTest(*new TestColorAddition());
		AddTest(*new TestColorScalarMul());
		AddTest(*new TestColorSubtraction());
		AddTest(*new TestColorClamp());
		AddTest(*new TestColorSet());
		AddTest(*new TestColorZero());
		AddTest(*new TestColorCopy());
	}
};

Test* GetColorOperationsTest()
{
	static ColorOperationsTest test;
	return &test;
}
