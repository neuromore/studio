/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Window function operations tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/WindowFunction.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test window function creation
class TestWindowCreation : public TestCase
{
public:
	TestWindowCreation() : TestCase("Window creation") {}

	bool Run() override
	{
		WindowFunction window;
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test window set type rectangular
class TestWindowSetTypeRectangular : public TestCase
{
public:
	TestWindowSetTypeRectangular() : TestCase("Window set type rectangular") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_RECTANGULAR);
		bool passed = (window.GetType() == WindowFunction::WINDOWFUNCTION_RECTANGULAR);
		mPassed = passed;
		return passed;
	}
};

// Test window set type hann
class TestWindowSetTypeHann : public TestCase
{
public:
	TestWindowSetTypeHann() : TestCase("Window set type hann") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);
		bool passed = (window.GetType() == WindowFunction::WINDOWFUNCTION_HANN);
		mPassed = passed;
		return passed;
	}
};

// Test window set type hamming
class TestWindowSetTypeHamming : public TestCase
{
public:
	TestWindowSetTypeHamming() : TestCase("Window set type hamming") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HAMMING);
		bool passed = (window.GetType() == WindowFunction::WINDOWFUNCTION_HAMMING);
		mPassed = passed;
		return passed;
	}
};

// Test window set type blackman
class TestWindowSetTypeBlackman : public TestCase
{
public:
	TestWindowSetTypeBlackman() : TestCase("Window set type blackman") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_BLACKMAN);
		bool passed = (window.GetType() == WindowFunction::WINDOWFUNCTION_BLACKMAN);
		mPassed = passed;
		return passed;
	}
};

// Test rectangular window at center
class TestWindowRectangularCenter : public TestCase
{
public:
	TestWindowRectangularCenter() : TestCase("Window Rectangular center") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_RECTANGULAR);
		double value = window.Evaluate(50.0, 100.0);
		bool passed = (std::fabs(value - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test hann window at center
class TestWindowHannCenter : public TestCase
{
public:
	TestWindowHannCenter() : TestCase("Window Hann center") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);
		double value = window.Evaluate(50.0, 100.0);
		bool passed = (std::fabs(value - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test hann window at edge
class TestWindowHannEdge : public TestCase
{
public:
	TestWindowHannEdge() : TestCase("Window Hann edge") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HANN);
		double value = window.Evaluate(0.0, 100.0);
		bool passed = (std::fabs(value) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test hamming window at center
class TestWindowHammingCenter : public TestCase
{
public:
	TestWindowHammingCenter() : TestCase("Window Hamming center") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_HAMMING);
		double value = window.Evaluate(50.0, 100.0);
		bool passed = (std::fabs(value - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test blackman window at center
class TestWindowBlackmanCenter : public TestCase
{
public:
	TestWindowBlackmanCenter() : TestCase("Window Blackman center") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_BLACKMAN);
		double value = window.Evaluate(50.0, 100.0);
		bool passed = (std::fabs(value - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test window get name
class TestWindowGetName : public TestCase
{
public:
	TestWindowGetName() : TestCase("Window get name") {}

	bool Run() override
	{
		const char* name = WindowFunction::GetName(WindowFunction::WINDOWFUNCTION_HANN);
		bool passed = (name != nullptr);
		mPassed = passed;
		return passed;
	}
};

// Test window triangular
class TestWindowTriangular : public TestCase
{
public:
	TestWindowTriangular() : TestCase("Window triangular") {}

	bool Run() override
	{
		WindowFunction window;
		window.SetType(WindowFunction::WINDOWFUNCTION_TRIANGULAR);
		double value = window.Evaluate(50.0, 100.0);
		bool passed = (value > 0.9);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class WindowOperationsTest : public Test
{
public:
	WindowOperationsTest() : Test("DSP::Window Ops") {}

	void Setup() override
	{
		AddTest(*new TestWindowCreation());
		AddTest(*new TestWindowSetTypeRectangular());
		AddTest(*new TestWindowSetTypeHann());
		AddTest(*new TestWindowSetTypeHamming());
		AddTest(*new TestWindowSetTypeBlackman());
		AddTest(*new TestWindowRectangularCenter());
		AddTest(*new TestWindowHannCenter());
		AddTest(*new TestWindowHannEdge());
		AddTest(*new TestWindowHammingCenter());
		AddTest(*new TestWindowBlackmanCenter());
		AddTest(*new TestWindowGetName());
		AddTest(*new TestWindowTriangular());
	}
};

Test* GetWindowOperationsTest()
{
	static WindowOperationsTest test;
	return &test;
}
