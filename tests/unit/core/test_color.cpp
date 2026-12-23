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

// include required headers
#include <Engine/Core/Test.h>
#include <Engine/Core/Color.h>
#include <cmath>

using namespace Core;

// Test Color construction
class TestColorConstruction : public TestCase
{
public:
	TestColorConstruction() : TestCase("Color construction") {}

	bool Run() override
	{
		Color color1(1.0f, 0.5f, 0.25f, 1.0f);

		if (std::fabs(color1.r - 1.0f) > 0.001f)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(color1.g - 0.5f) > 0.001f)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(color1.b - 0.25f) > 0.001f)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(color1.a - 1.0f) > 0.001f)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Color Set
class TestColorSet : public TestCase
{
public:
	TestColorSet() : TestCase("Color Set") {}

	bool Run() override
	{
		Color color;
		color.Set(0.1f, 0.2f, 0.3f, 0.4f);

		if (std::fabs(color.r - 0.1f) > 0.001f ||
		    std::fabs(color.g - 0.2f) > 0.001f ||
		    std::fabs(color.b - 0.3f) > 0.001f ||
		    std::fabs(color.a - 0.4f) > 0.001f)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Color equality
class TestColorEquality : public TestCase
{
public:
	TestColorEquality() : TestCase("Color equality") {}

	bool Run() override
	{
		Color color1(1.0f, 0.5f, 0.25f, 1.0f);
		Color color2(1.0f, 0.5f, 0.25f, 1.0f);
		Color color3(0.0f, 0.0f, 0.0f, 1.0f);

		if (!(color1 == color2))
		{
			mPassed = false;
			return false;
		}

		if (color1 == color3)
		{
			mPassed = false;
			return false;
		}

		if (!(color1 != color3))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Color addition
class TestColorAddition : public TestCase
{
public:
	TestColorAddition() : TestCase("Color addition") {}

	bool Run() override
	{
		Color color1(0.1f, 0.2f, 0.3f, 0.5f);
		Color color2(0.4f, 0.3f, 0.2f, 0.5f);

		color1 += color2;

		if (std::fabs(color1.r - 0.5f) > 0.001f ||
		    std::fabs(color1.g - 0.5f) > 0.001f ||
		    std::fabs(color1.b - 0.5f) > 0.001f ||
		    std::fabs(color1.a - 1.0f) > 0.001f)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Color multiplication
class TestColorMultiplication : public TestCase
{
public:
	TestColorMultiplication() : TestCase("Color multiplication") {}

	bool Run() override
	{
		Color color(0.5f, 0.4f, 0.2f, 1.0f);

		color *= 2.0f;

		if (std::fabs(color.r - 1.0f) > 0.001f ||
		    std::fabs(color.g - 0.8f) > 0.001f ||
		    std::fabs(color.b - 0.4f) > 0.001f)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Color Clamp
class TestColorClamp : public TestCase
{
public:
	TestColorClamp() : TestCase("Color Clamp") {}

	bool Run() override
	{
		Color color(1.5f, -0.2f, 0.5f, 1.2f);

		color.Clamp();

		// Should clamp to [0, 1] range
		if (std::fabs(color.r - 1.0f) > 0.001f ||
		    std::fabs(color.g - 0.0f) > 0.001f ||
		    std::fabs(color.b - 0.5f) > 0.001f ||
		    std::fabs(color.a - 1.0f) > 0.001f)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Color Zero
class TestColorZero : public TestCase
{
public:
	TestColorZero() : TestCase("Color Zero") {}

	bool Run() override
	{
		Color color(0.5f, 0.5f, 0.5f, 0.5f);

		color.Zero();

		if (std::fabs(color.r) > 0.001f ||
		    std::fabs(color.g) > 0.001f ||
		    std::fabs(color.b) > 0.001f ||
		    std::fabs(color.a) > 0.001f)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Color ToDWORD
class TestColorToDWORD : public TestCase
{
public:
	TestColorToDWORD() : TestCase("Color ToDWORD") {}

	bool Run() override
	{
		Color color(1.0f, 1.0f, 1.0f, 1.0f);

		uint32 dword = color.ToDWORD();

		// White color should be 0xFFFFFFFF
		if (dword != 0xFFFFFFFF)
		{
			mPassed = false;
			return false;
		}

		Color black(0.0f, 0.0f, 0.0f, 1.0f);
		dword = black.ToDWORD();

		// Black color should be 0xFF000000
		if (dword != 0xFF000000)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class ColorTest : public Test
{
public:
	ColorTest() : Test("Core::Color Tests") {}

	void Setup() override
	{
		AddTest(*new TestColorConstruction());
		AddTest(*new TestColorSet());
		AddTest(*new TestColorEquality());
		AddTest(*new TestColorAddition());
		AddTest(*new TestColorMultiplication());
		AddTest(*new TestColorClamp());
		AddTest(*new TestColorZero());
		AddTest(*new TestColorToDWORD());
	}
};

// Global instance to register the test
static ColorTest g_colorTest;

// Export function for test runner
Test* GetColorTest()
{
	return &g_colorTest;
}
