/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Window function value tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/WindowFunction.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Hann window values
class TestHannWindowValues : public TestCase
{
public:
	TestHannWindowValues() : TestCase("Hann window values") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);

		bool passed = true;
		for (int i = 0; i < 64 && passed; i++)
		{
			double val = window.Evaluate(i, 64);
			if (!Math::IsValidNumberD(val) || val < 0.0 || val > 1.0)
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test Hamming window values
class TestHammingWindowValues : public TestCase
{
public:
	TestHammingWindowValues() : TestCase("Hamming window values") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HAMMING);

		bool passed = true;
		for (int i = 0; i < 64 && passed; i++)
		{
			double val = window.Evaluate(i, 64);
			if (!Math::IsValidNumberD(val))
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test Blackman window values
class TestBlackmanWindowValues : public TestCase
{
public:
	TestBlackmanWindowValues() : TestCase("Blackman window values") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_BLACKMAN);

		bool passed = true;
		for (int i = 0; i < 64 && passed; i++)
		{
			double val = window.Evaluate(i, 64);
			if (!Math::IsValidNumberD(val))
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test Rectangular window
class TestRectWindowValues : public TestCase
{
public:
	TestRectWindowValues() : TestCase("Rectangular window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_RECTANGULAR);

		bool passed = true;
		for (int i = 0; i < 64 && passed; i++)
		{
			double val = window.Evaluate(i, 64);
			if (std::fabs(val - 1.0) > 0.001)
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test window symmetry
class TestWindowSymmetry : public TestCase
{
public:
	TestWindowSymmetry() : TestCase("Window symmetry") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);

		bool passed = true;
		for (int i = 0; i < 32 && passed; i++)
		{
			double v1 = window.Evaluate(i, 64);
			double v2 = window.Evaluate(63 - i, 64);
			if (std::fabs(v1 - v2) > 0.01)
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test window peak
class TestWindowPeak : public TestCase
{
public:
	TestWindowPeak() : TestCase("Window peak at center") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);

		double center = window.Evaluate(32, 65);
		double edge = window.Evaluate(0, 65);

		bool passed = (center > edge);
		mPassed = passed;
		return passed;
	}
};

// Test window type change
class TestWindowTypeChange : public TestCase
{
public:
	TestWindowTypeChange() : TestCase("Window type change") {}

	bool Run() override
	{
		WindowFunction window;

		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);
		double v1 = window.Evaluate(0, 64);

		window.SetType(WindowFunction::WINDOWFUNCTION_RECTANGULAR);
		double v2 = window.Evaluate(0, 64);

		bool passed = (std::fabs(v1 - v2) > 0.001);  // Should be different
		mPassed = passed;
		return passed;
	}
};

// Test window Gaussian
class TestWindowGaussian : public TestCase
{
public:
	TestWindowGaussian() : TestCase("Gaussian window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_GAUSSIAN);

		bool passed = true;
		for (int i = 0; i < 64 && passed; i++)
		{
			double val = window.Evaluate(i, 64);
			if (!Math::IsValidNumberD(val))
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test window valid range
class TestWindowValidRange : public TestCase
{
public:
	TestWindowValidRange() : TestCase("Window valid range") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);

		bool passed = true;
		for (int i = 0; i < 100 && passed; i++)
		{
			double val = window.Evaluate(i, 100);
			if (val < 0.0)
				passed = false;
		}
		mPassed = passed;
		return passed;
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

		bool passed = true;
		for (int i = 0; i < 64 && passed; i++)
		{
			double val = window.Evaluate(i, 64);
			if (!Math::IsValidNumberD(val))
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test Welch window
class TestWelchWindow : public TestCase
{
public:
	TestWelchWindow() : TestCase("Welch window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_WELCH);

		bool passed = true;
		for (int i = 0; i < 64 && passed; i++)
		{
			double val = window.Evaluate(i, 64);
			if (!Math::IsValidNumberD(val))
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test window get type
class TestWindowGetType : public TestCase
{
public:
	TestWindowGetType() : TestCase("Window get type") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HAMMING);

		bool passed = (window.GetType() == WindowFunction::WINDOWFUNCTION_HAMMING);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class WindowValuesTest : public Test
{
public:
	WindowValuesTest() : Test("DSP::Window Values") {}

	void Setup() override
	{
		AddTest(*new TestHannWindowValues());
		AddTest(*new TestHammingWindowValues());
		AddTest(*new TestBlackmanWindowValues());
		AddTest(*new TestRectWindowValues());
		AddTest(*new TestWindowSymmetry());
		AddTest(*new TestWindowPeak());
		AddTest(*new TestWindowTypeChange());
		AddTest(*new TestWindowGaussian());
		AddTest(*new TestWindowValidRange());
		AddTest(*new TestTriangularWindow());
		AddTest(*new TestWelchWindow());
		AddTest(*new TestWindowGetType());
	}
};

Test* GetWindowValuesTest()
{
	static WindowValuesTest test;
	return &test;
}
