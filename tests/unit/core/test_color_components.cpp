/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Color component tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Color.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test color creation default
class TestColorCreationDefault : public TestCase
{
public:
	TestColorCreationDefault() : TestCase("Color creation default") {}

	bool Run() override
	{
		Color color;
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test color creation RGB
class TestColorCreationRGB : public TestCase
{
public:
	TestColorCreationRGB() : TestCase("Color creation RGB") {}

	bool Run() override
	{
		Color color(1.0f, 0.5f, 0.25f);
		bool passed = (std::fabs(color.r - 1.0f) < 0.01f &&
		               std::fabs(color.g - 0.5f) < 0.01f &&
		               std::fabs(color.b - 0.25f) < 0.01f);
		mPassed = passed;
		return passed;
	}
};

// Test color creation RGBA
class TestColorCreationRGBA : public TestCase
{
public:
	TestColorCreationRGBA() : TestCase("Color creation RGBA") {}

	bool Run() override
	{
		Color color(1.0f, 0.5f, 0.25f, 0.75f);
		bool passed = (std::fabs(color.a - 0.75f) < 0.01f);
		mPassed = passed;
		return passed;
	}
};

// Test color set red
class TestColorSetRed : public TestCase
{
public:
	TestColorSetRed() : TestCase("Color set red") {}

	bool Run() override
	{
		Color color;
		color.r = 0.8f;
		bool passed = (std::fabs(color.r - 0.8f) < 0.01f);
		mPassed = passed;
		return passed;
	}
};

// Test color set green
class TestColorSetGreen : public TestCase
{
public:
	TestColorSetGreen() : TestCase("Color set green") {}

	bool Run() override
	{
		Color color;
		color.g = 0.6f;
		bool passed = (std::fabs(color.g - 0.6f) < 0.01f);
		mPassed = passed;
		return passed;
	}
};

// Test color set blue
class TestColorSetBlue : public TestCase
{
public:
	TestColorSetBlue() : TestCase("Color set blue") {}

	bool Run() override
	{
		Color color;
		color.b = 0.4f;
		bool passed = (std::fabs(color.b - 0.4f) < 0.01f);
		mPassed = passed;
		return passed;
	}
};

// Test color set alpha
class TestColorSetAlpha : public TestCase
{
public:
	TestColorSetAlpha() : TestCase("Color set alpha") {}

	bool Run() override
	{
		Color color;
		color.a = 0.2f;
		bool passed = (std::fabs(color.a - 0.2f) < 0.01f);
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
		Color color1(1.0f, 0.5f, 0.25f);
		Color color2(1.0f, 0.5f, 0.25f);
		bool passed = (color1 == color2);
		mPassed = passed;
		return passed;
	}
};

// Test color inequality
class TestColorInequality : public TestCase
{
public:
	TestColorInequality() : TestCase("Color inequality") {}

	bool Run() override
	{
		Color color1(1.0f, 0.5f, 0.25f);
		Color color2(0.0f, 0.5f, 0.25f);
		bool passed = (color1 != color2);
		mPassed = passed;
		return passed;
	}
};

// Test color black
class TestColorBlack : public TestCase
{
public:
	TestColorBlack() : TestCase("Color black") {}

	bool Run() override
	{
		Color color(0.0f, 0.0f, 0.0f);
		bool passed = (std::fabs(color.r) < 0.01f &&
		               std::fabs(color.g) < 0.01f &&
		               std::fabs(color.b) < 0.01f);
		mPassed = passed;
		return passed;
	}
};

// Test color white
class TestColorWhite : public TestCase
{
public:
	TestColorWhite() : TestCase("Color white") {}

	bool Run() override
	{
		Color color(1.0f, 1.0f, 1.0f);
		bool passed = (std::fabs(color.r - 1.0f) < 0.01f &&
		               std::fabs(color.g - 1.0f) < 0.01f &&
		               std::fabs(color.b - 1.0f) < 0.01f);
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
		Color color1(0.5f, 0.6f, 0.7f, 0.8f);
		Color color2(color1);
		bool passed = (color1 == color2);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class ColorComponentsTest : public Test
{
public:
	ColorComponentsTest() : Test("Core::Color Components") {}

	void Setup() override
	{
		AddTest(*new TestColorCreationDefault());
		AddTest(*new TestColorCreationRGB());
		AddTest(*new TestColorCreationRGBA());
		AddTest(*new TestColorSetRed());
		AddTest(*new TestColorSetGreen());
		AddTest(*new TestColorSetBlue());
		AddTest(*new TestColorSetAlpha());
		AddTest(*new TestColorEquality());
		AddTest(*new TestColorInequality());
		AddTest(*new TestColorBlack());
		AddTest(*new TestColorWhite());
		AddTest(*new TestColorCopy());
	}
};

Test* GetColorComponentsTest()
{
	static ColorComponentsTest test;
	return &test;
}
