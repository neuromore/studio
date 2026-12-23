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
#include <Engine/Core/Color.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Color FromHSV
class TestColorFromHSV : public TestCase
{
public:
	TestColorFromHSV() : TestCase("Color FromHSV") {}

	bool Run() override
	{
		Color color;

		// Red: H=0 (0-1 range), S=1, V=1
		color.FromHSV(0.0f, 1.0f, 1.0f);
		bool passed = (Math::Abs(color.r - 1.0f) < 0.01f);
		passed = passed && (Math::Abs(color.g) < 0.01f);
		passed = passed && (Math::Abs(color.b) < 0.01f);

		// Green: H=0.333 (120 degrees / 360 = 0.333), S=1, V=1
		color.FromHSV(0.333f, 1.0f, 1.0f);
		passed = passed && (Math::Abs(color.g - 1.0f) < 0.1f);

		// Blue: H=0.666 (240 degrees / 360 = 0.666), S=1, V=1
		color.FromHSV(0.666f, 1.0f, 1.0f);
		passed = passed && (Math::Abs(color.b - 1.0f) < 0.1f);

		mPassed = passed;
		return passed;
	}
};

// Test Color HexString conversion
class TestColorHexString : public TestCase
{
public:
	TestColorHexString() : TestCase("Color HexString") {}

	bool Run() override
	{
		Color white(1.0f, 1.0f, 1.0f, 1.0f);
		String hexStr = white.ToHexString();

		bool passed = (hexStr.GetLength() > 0);

		// Test FromHexString (expects 7 chars including '#')
		Color color;
		color.FromHexString("#FF0000");  // Red
		passed = passed && (Math::Abs(color.r - 1.0f) < 0.01f);
		passed = passed && (Math::Abs(color.g) < 0.01f);
		passed = passed && (Math::Abs(color.b) < 0.01f);

		mPassed = passed;
		return passed;
	}
};

// Test Color subtraction
class TestColorSubtraction : public TestCase
{
public:
	TestColorSubtraction() : TestCase("Color subtraction") {}

	bool Run() override
	{
		Color color1(0.8f, 0.6f, 0.4f, 1.0f);
		Color color2(0.2f, 0.1f, 0.1f, 0.0f);

		color1 -= color2;

		bool passed = (Math::Abs(color1.r - 0.6f) < 0.001f);
		passed = passed && (Math::Abs(color1.g - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(color1.b - 0.3f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Color division
class TestColorDivision : public TestCase
{
public:
	TestColorDivision() : TestCase("Color division") {}

	bool Run() override
	{
		Color color(1.0f, 0.8f, 0.4f, 1.0f);

		color /= 2.0f;

		bool passed = (Math::Abs(color.r - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(color.g - 0.4f) < 0.001f);
		passed = passed && (Math::Abs(color.b - 0.2f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Color multiplication operator (Color * Color)
class TestColorMultiplicationOperator : public TestCase
{
public:
	TestColorMultiplicationOperator() : TestCase("Color multiplication operator") {}

	bool Run() override
	{
		Color color1(0.5f, 0.4f, 0.8f, 1.0f);
		Color color2(0.5f, 0.5f, 0.5f, 1.0f);

		Color result = color1 * color2;

		bool passed = (Math::Abs(result.r - 0.25f) < 0.001f);
		passed = passed && (Math::Abs(result.g - 0.2f) < 0.001f);
		passed = passed && (Math::Abs(result.b - 0.4f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Color addition operator
class TestColorAdditionOperator : public TestCase
{
public:
	TestColorAdditionOperator() : TestCase("Color addition operator") {}

	bool Run() override
	{
		Color color1(0.2f, 0.3f, 0.1f, 0.5f);
		Color color2(0.3f, 0.2f, 0.4f, 0.5f);

		Color result = color1 + color2;

		bool passed = (Math::Abs(result.r - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(result.g - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(result.b - 0.5f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Color subtraction operator
class TestColorSubtractionOperator : public TestCase
{
public:
	TestColorSubtractionOperator() : TestCase("Color subtraction operator") {}

	bool Run() override
	{
		Color color1(0.8f, 0.7f, 0.6f, 1.0f);
		Color color2(0.3f, 0.2f, 0.1f, 0.0f);

		Color result = color1 - color2;

		bool passed = (Math::Abs(result.r - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(result.g - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(result.b - 0.5f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Color ExtractRed/Green/Blue/Alpha
class TestColorExtract : public TestCase
{
public:
	TestColorExtract() : TestCase("Color ExtractRGB") {}

	bool Run() override
	{
		uint32 color = RGBA(255, 128, 64, 200);

		bool passed = (ExtractRed(color) == 255);
		passed = passed && (ExtractGreen(color) == 128);
		passed = passed && (ExtractBlue(color) == 64);
		passed = passed && (ExtractAlpha(color) == 200);

		mPassed = passed;
		return passed;
	}
};

// Test RGBA function
class TestColorRGBA : public TestCase
{
public:
	TestColorRGBA() : TestCase("Color RGBA") {}

	bool Run() override
	{
		uint32 color = RGBA(255, 255, 255, 255);

		bool passed = (color == 0xFFFFFFFF);

		color = RGBA(0, 0, 0, 255);
		passed = passed && (color == 0xFF000000);

		mPassed = passed;
		return passed;
	}
};

// Test Color copy constructor
class TestColorCopyConstructor : public TestCase
{
public:
	TestColorCopyConstructor() : TestCase("Color copy constructor") {}

	bool Run() override
	{
		Color original(0.1f, 0.2f, 0.3f, 0.4f);
		Color copy(original);

		bool passed = (Math::Abs(copy.r - 0.1f) < 0.001f);
		passed = passed && (Math::Abs(copy.g - 0.2f) < 0.001f);
		passed = passed && (Math::Abs(copy.b - 0.3f) < 0.001f);
		passed = passed && (Math::Abs(copy.a - 0.4f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Color from uint32
class TestColorFromUint32 : public TestCase
{
public:
	TestColorFromUint32() : TestCase("Color from uint32") {}

	bool Run() override
	{
		uint32 rgba = RGBA(255, 128, 0, 255);
		Color color(rgba);

		bool passed = (Math::Abs(color.r - 1.0f) < 0.01f);
		passed = passed && (Math::Abs(color.g - 0.5f) < 0.02f);
		passed = passed && (Math::Abs(color.b - 0.0f) < 0.01f);

		mPassed = passed;
		return passed;
	}
};

// Test Color single value constructor
class TestColorSingleValue : public TestCase
{
public:
	TestColorSingleValue() : TestCase("Color single value constructor") {}

	bool Run() override
	{
		Color color(0.5f);

		bool passed = (Math::Abs(color.r - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(color.g - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(color.b - 0.5f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Color SetUniqueColor
class TestColorSetUniqueColor : public TestCase
{
public:
	TestColorSetUniqueColor() : TestCase("Color SetUniqueColor") {}

	bool Run() override
	{
		Color color1, color2;

		color1.SetUniqueColor(0);
		color2.SetUniqueColor(1);

		// Different indices should produce different colors
		bool passed = (color1 != color2);

		mPassed = passed;
		return passed;
	}
};

// Test Color assignment operator
class TestColorAssignment : public TestCase
{
public:
	TestColorAssignment() : TestCase("Color assignment") {}

	bool Run() override
	{
		Color source(0.9f, 0.8f, 0.7f, 0.6f);
		Color dest;

		dest = source;

		bool passed = (Math::Abs(dest.r - 0.9f) < 0.001f);
		passed = passed && (Math::Abs(dest.g - 0.8f) < 0.001f);
		passed = passed && (Math::Abs(dest.b - 0.7f) < 0.001f);
		passed = passed && (Math::Abs(dest.a - 0.6f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Color scalar multiplication with float
class TestColorScalarMult : public TestCase
{
public:
	TestColorScalarMult() : TestCase("Color scalar multiplication") {}

	bool Run() override
	{
		Color color(0.5f, 0.4f, 0.3f, 1.0f);

		Color result = color * 2.0f;

		bool passed = (Math::Abs(result.r - 1.0f) < 0.001f);
		passed = passed && (Math::Abs(result.g - 0.8f) < 0.001f);
		passed = passed && (Math::Abs(result.b - 0.6f) < 0.001f);

		// Also test float * color
		result = 0.5f * color;
		passed = passed && (Math::Abs(result.r - 0.25f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Color scalar division
class TestColorScalarDiv : public TestCase
{
public:
	TestColorScalarDiv() : TestCase("Color scalar division") {}

	bool Run() override
	{
		Color color(1.0f, 0.8f, 0.6f, 1.0f);

		Color result = color / 2.0f;

		bool passed = (Math::Abs(result.r - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(result.g - 0.4f) < 0.001f);
		passed = passed && (Math::Abs(result.b - 0.3f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ColorExtendedTest : public Test
{
public:
	ColorExtendedTest() : Test("Core::Color Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestColorFromHSV());
		AddTest(*new TestColorHexString());
		AddTest(*new TestColorSubtraction());
		AddTest(*new TestColorDivision());
		AddTest(*new TestColorMultiplicationOperator());
		AddTest(*new TestColorAdditionOperator());
		AddTest(*new TestColorSubtractionOperator());
		AddTest(*new TestColorExtract());
		AddTest(*new TestColorRGBA());
		AddTest(*new TestColorCopyConstructor());
		AddTest(*new TestColorFromUint32());
		AddTest(*new TestColorSingleValue());
		AddTest(*new TestColorSetUniqueColor());
		AddTest(*new TestColorAssignment());
		AddTest(*new TestColorScalarMult());
		AddTest(*new TestColorScalarDiv());
	}
};

Test* GetColorExtendedTest()
{
	static ColorExtendedTest test;
	return &test;
}
