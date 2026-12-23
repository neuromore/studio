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
#include <Engine/DSP/WindowFunction.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Hann window
class TestHannWindow : public TestCase
{
public:
	TestHannWindow() : TestCase("Hann window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);

		// Edge should be near 0
		double edge = window.Evaluate(0, 100);
		if (std::fabs(edge - 0.0) > 0.01)
		{
			mPassed = false;
			return false;
		}

		// Center should be near 1
		double center = window.Evaluate(50, 100);
		if (std::fabs(center - 1.0) > 0.01)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Hamming window
class TestHammingWindow : public TestCase
{
public:
	TestHammingWindow() : TestCase("Hamming window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HAMMING);

		double val0 = window.Evaluate(0, 100);
		double val50 = window.Evaluate(50, 100);

		// All values should be valid
		if (!Math::IsValidNumberD(val0) || !Math::IsValidNumberD(val50))
		{
			mPassed = false;
			return false;
		}

		// Center should be greater than edge
		if (val50 <= val0)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Blackman window
class TestBlackmanWindow : public TestCase
{
public:
	TestBlackmanWindow() : TestCase("Blackman window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_BLACKMAN);

		double val0 = window.Evaluate(0, 100);
		double val50 = window.Evaluate(50, 100);

		if (!Math::IsValidNumberD(val0) || !Math::IsValidNumberD(val50))
		{
			mPassed = false;
			return false;
		}

		// Edge should be near 0
		if (val0 > 0.01)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Rectangular window
class TestRectangularWindow : public TestCase
{
public:
	TestRectangularWindow() : TestCase("Rectangular window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_RECTANGULAR);

		// Rectangular window should be 1.0 everywhere
		double val0 = window.Evaluate(0, 100);
		double val50 = window.Evaluate(50, 100);
		double val99 = window.Evaluate(99, 100);

		if (std::fabs(val0 - 1.0) > 0.01 || std::fabs(val50 - 1.0) > 0.01 || std::fabs(val99 - 1.0) > 0.01)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Triangular window
class TestTriangularWindow : public TestCase
{
public:
	TestTriangularWindow() : TestCase("Triangular window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_TRIANGULAR);

		double val0 = window.Evaluate(0, 100);
		double val50 = window.Evaluate(50, 100);

		if (!Math::IsValidNumberD(val0) || !Math::IsValidNumberD(val50))
		{
			mPassed = false;
			return false;
		}

		// Center should be maximum (1.0)
		if (val50 < val0)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test window type switching
class TestWindowTypeSwitching : public TestCase
{
public:
	TestWindowTypeSwitching() : TestCase("Window type switching") {}

	bool Run() override
	{
		WindowFunction window;

		// Test switching between different window types
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);
		double hann = window.Evaluate(50, 100);

		window.SetType(WindowFunction::WINDOWFUNCTION_HAMMING);
		double hamming = window.Evaluate(50, 100);

		window.SetType(WindowFunction::WINDOWFUNCTION_BLACKMAN);
		double blackman = window.Evaluate(50, 100);

		// All should produce valid values
		if (!Math::IsValidNumberD(hann) || !Math::IsValidNumberD(hamming) || !Math::IsValidNumberD(blackman))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class WindowFunctionTest : public Test
{
public:
	WindowFunctionTest() : Test("DSP::WindowFunction Tests") {}

	void Setup() override
	{
		AddTest(*new TestHannWindow());
		AddTest(*new TestHammingWindow());
		AddTest(*new TestBlackmanWindow());
		AddTest(*new TestRectangularWindow());
		AddTest(*new TestTriangularWindow());
		AddTest(*new TestWindowTypeSwitching());
	}
};

// Export function for test runner
Test* GetWindowFunctionTest()
{
	static WindowFunctionTest* test = nullptr;
	if (test == nullptr)
	{
		test = new WindowFunctionTest();
	}
	return test;
}
