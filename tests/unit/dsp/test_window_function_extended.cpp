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
#include <Engine/DSP/WindowFunction.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Welch window
class TestWelchWindow : public TestCase
{
public:
	TestWelchWindow() : TestCase("Welch window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_WELCH);

		double edge = window.Evaluate(0, 100);
		double center = window.Evaluate(50, 100);

		bool passed = Math::IsValidNumberD(edge);
		passed = passed && Math::IsValidNumberD(center);
		// Welch window: center should be greater than edge
		passed = passed && (center > edge);

		mPassed = passed;
		return passed;
	}
};

// Test Nuttall window
class TestNuttallWindow : public TestCase
{
public:
	TestNuttallWindow() : TestCase("Nuttall window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_NUTTALL);

		double edge = window.Evaluate(0, 100);
		double center = window.Evaluate(50, 100);

		bool passed = Math::IsValidNumberD(edge);
		passed = passed && Math::IsValidNumberD(center);
		passed = passed && (center > edge);

		mPassed = passed;
		return passed;
	}
};

// Test Blackman-Nuttall window
class TestBlackmanNuttallWindow : public TestCase
{
public:
	TestBlackmanNuttallWindow() : TestCase("Blackman-Nuttall window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_BLACKMANNUTTALL);

		double edge = window.Evaluate(0, 100);
		double center = window.Evaluate(50, 100);

		bool passed = Math::IsValidNumberD(edge);
		passed = passed && Math::IsValidNumberD(center);
		passed = passed && (center > edge);

		mPassed = passed;
		return passed;
	}
};

// Test Blackman-Harris window
class TestBlackmanHarrisWindow : public TestCase
{
public:
	TestBlackmanHarrisWindow() : TestCase("Blackman-Harris window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_BLACKMANHARRIS);

		double edge = window.Evaluate(0, 100);
		double center = window.Evaluate(50, 100);

		bool passed = Math::IsValidNumberD(edge);
		passed = passed && Math::IsValidNumberD(center);
		passed = passed && (center > edge);

		mPassed = passed;
		return passed;
	}
};

// Test FlatTop window
class TestFlatTopWindow : public TestCase
{
public:
	TestFlatTopWindow() : TestCase("FlatTop window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_FLATTOP);

		double edge = window.Evaluate(0, 100);
		double center = window.Evaluate(50, 100);

		bool passed = Math::IsValidNumberD(edge);
		passed = passed && Math::IsValidNumberD(center);

		mPassed = passed;
		return passed;
	}
};

// Test Cosine window
class TestCosineWindow : public TestCase
{
public:
	TestCosineWindow() : TestCase("Cosine window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_COSINE);

		double edge = window.Evaluate(0, 100);
		double center = window.Evaluate(50, 100);

		bool passed = Math::IsValidNumberD(edge);
		passed = passed && Math::IsValidNumberD(center);
		// Cosine window: edge = 0, center = 1
		passed = passed && (Math::AbsD(edge) < 0.01);
		passed = passed && (Math::AbsD(center - 1.0) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test Gaussian window
class TestGaussianWindow : public TestCase
{
public:
	TestGaussianWindow() : TestCase("Gaussian window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_GAUSSIAN);

		double edge = window.Evaluate(0, 100);
		double center = window.Evaluate(50, 100);

		bool passed = Math::IsValidNumberD(edge);
		passed = passed && Math::IsValidNumberD(center);
		// Gaussian: center should be maximum
		passed = passed && (center > edge);

		mPassed = passed;
		return passed;
	}
};

// Test Bartlett-Hann window
class TestBartlettHannWindow : public TestCase
{
public:
	TestBartlettHannWindow() : TestCase("Bartlett-Hann window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_BARTLETTHANN);

		double edge = window.Evaluate(0, 100);
		double center = window.Evaluate(50, 100);

		bool passed = Math::IsValidNumberD(edge);
		passed = passed && Math::IsValidNumberD(center);
		passed = passed && (center > edge);

		mPassed = passed;
		return passed;
	}
};

// Test Hann-Poisson window
class TestHannPoissonWindow : public TestCase
{
public:
	TestHannPoissonWindow() : TestCase("Hann-Poisson window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANNPOISSON);

		double edge = window.Evaluate(0, 100);
		double center = window.Evaluate(50, 100);

		bool passed = Math::IsValidNumberD(edge);
		passed = passed && Math::IsValidNumberD(center);
		passed = passed && (center > edge);

		mPassed = passed;
		return passed;
	}
};

// Test Lanczos window
class TestLanczosWindow : public TestCase
{
public:
	TestLanczosWindow() : TestCase("Lanczos window") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_LANCZOS);

		double edge = window.Evaluate(0, 100);
		double center = window.Evaluate(50, 100);

		bool passed = Math::IsValidNumberD(edge);
		passed = passed && Math::IsValidNumberD(center);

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
		int numSamples = 100;

		// Test symmetry: w[i] should equal w[N-1-i]
		for (int i = 0; i < numSamples / 2; i++)
		{
			double left = window.Evaluate(i, numSamples);
			double right = window.Evaluate(numSamples - 1 - i, numSamples);
			passed = passed && (Math::AbsD(left - right) < 0.0001);
		}

		mPassed = passed;
		return passed;
	}
};

// Test window monotonicity (increasing from edge to center)
class TestWindowMonotonicity : public TestCase
{
public:
	TestWindowMonotonicity() : TestCase("Window monotonicity") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);

		bool passed = true;
		int numSamples = 100;

		// From edge to center, values should be increasing (or equal)
		double prev = window.Evaluate(0, numSamples);
		for (int i = 1; i <= numSamples / 2; i++)
		{
			double curr = window.Evaluate(i, numSamples);
			passed = passed && (curr >= prev - 0.0001);
			prev = curr;
		}

		mPassed = passed;
		return passed;
	}
};

// Test window GetName function
class TestWindowGetName : public TestCase
{
public:
	TestWindowGetName() : TestCase("Window GetName") {}

	bool Run() override
	{
		bool passed = true;

		// Test that all window types have valid names
		const char* name = WindowFunction::GetName(WindowFunction::WINDOWFUNCTION_HANN);
		passed = passed && (name != nullptr);

		name = WindowFunction::GetName(WindowFunction::WINDOWFUNCTION_HAMMING);
		passed = passed && (name != nullptr);

		name = WindowFunction::GetName(WindowFunction::WINDOWFUNCTION_RECTANGULAR);
		passed = passed && (name != nullptr);

		name = WindowFunction::GetName(WindowFunction::WINDOWFUNCTION_GAUSSIAN);
		passed = passed && (name != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test window GetType function
class TestWindowGetType : public TestCase
{
public:
	TestWindowGetType() : TestCase("Window GetType") {}

	bool Run() override
	{
		WindowFunction window;

		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);
		bool passed = (window.GetType() == WindowFunction::WINDOWFUNCTION_HANN);

		window.SetType(WindowFunction::WINDOWFUNCTION_HAMMING);
		passed = passed && (window.GetType() == WindowFunction::WINDOWFUNCTION_HAMMING);

		window.SetType(WindowFunction::WINDOWFUNCTION_BLACKMAN);
		passed = passed && (window.GetType() == WindowFunction::WINDOWFUNCTION_BLACKMAN);

		mPassed = passed;
		return passed;
	}
};

// Test window with different sample sizes
class TestWindowDifferentSizes : public TestCase
{
public:
	TestWindowDifferentSizes() : TestCase("Window different sizes") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);

		bool passed = true;

		// Test with various window sizes
		int sizes[] = {8, 16, 32, 64, 128, 256, 512, 1024};
		for (int size : sizes)
		{
			double center = window.Evaluate(size / 2, size);
			passed = passed && Math::IsValidNumberD(center);
			passed = passed && (center > 0.9);  // Center should be near 1
		}

		mPassed = passed;
		return passed;
	}
};

// Test all window functions produce valid output
class TestAllWindowsValid : public TestCase
{
public:
	TestAllWindowsValid() : TestCase("All windows produce valid output") {}

	bool Run() override
	{
		WindowFunction window;
		bool passed = true;

		for (int type = 0; type < WindowFunction::WINDOWFUNCTION_NUMFUNCTIONS; type++)
		{
			window.SetType((WindowFunction::EWindowFunction)type);

			for (int i = 0; i < 100; i++)
			{
				double val = window.Evaluate(i, 100);
				passed = passed && Math::IsValidNumberD(val);
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class WindowFunctionExtendedTest : public Test
{
public:
	WindowFunctionExtendedTest() : Test("DSP::WindowFunction Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestWelchWindow());
		AddTest(*new TestNuttallWindow());
		AddTest(*new TestBlackmanNuttallWindow());
		AddTest(*new TestBlackmanHarrisWindow());
		AddTest(*new TestFlatTopWindow());
		AddTest(*new TestCosineWindow());
		AddTest(*new TestGaussianWindow());
		AddTest(*new TestBartlettHannWindow());
		AddTest(*new TestHannPoissonWindow());
		AddTest(*new TestLanczosWindow());
		AddTest(*new TestWindowSymmetry());
		AddTest(*new TestWindowMonotonicity());
		AddTest(*new TestWindowGetName());
		AddTest(*new TestWindowGetType());
		AddTest(*new TestWindowDifferentSizes());
		AddTest(*new TestAllWindowsValid());
	}
};

Test* GetWindowFunctionExtendedTest()
{
	static WindowFunctionExtendedTest test;
	return &test;
}
