/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Swap template tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Swap integers
class TestSwapInt : public TestCase
{
public:
	TestSwapInt() : TestCase("Swap int") {}

	bool Run() override
	{
		int a = 5, b = 10;
		Swap(a, b);
		bool passed = (a == 10 && b == 5);
		mPassed = passed;
		return passed;
	}
};

// Test Swap floats
class TestSwapFloat : public TestCase
{
public:
	TestSwapFloat() : TestCase("Swap float") {}

	bool Run() override
	{
		float a = 1.5f, b = 2.5f;
		Swap(a, b);
		bool passed = (std::fabs(a - 2.5f) < 0.001f && std::fabs(b - 1.5f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Swap doubles
class TestSwapDouble : public TestCase
{
public:
	TestSwapDouble() : TestCase("Swap double") {}

	bool Run() override
	{
		double a = 3.14, b = 2.71;
		Swap(a, b);
		bool passed = (std::fabs(a - 2.71) < 0.001 && std::fabs(b - 3.14) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test Swap same values
class TestSwapSame : public TestCase
{
public:
	TestSwapSame() : TestCase("Swap same values") {}

	bool Run() override
	{
		int a = 7, b = 7;
		Swap(a, b);
		bool passed = (a == 7 && b == 7);
		mPassed = passed;
		return passed;
	}
};

// Test Swap negative values
class TestSwapNegative : public TestCase
{
public:
	TestSwapNegative() : TestCase("Swap negative") {}

	bool Run() override
	{
		int a = -5, b = 10;
		Swap(a, b);
		bool passed = (a == 10 && b == -5);
		mPassed = passed;
		return passed;
	}
};

// Test Swap zero
class TestSwapZero : public TestCase
{
public:
	TestSwapZero() : TestCase("Swap zero") {}

	bool Run() override
	{
		int a = 0, b = 100;
		Swap(a, b);
		bool passed = (a == 100 && b == 0);
		mPassed = passed;
		return passed;
	}
};

// Test Swap uint32
class TestSwapUint32 : public TestCase
{
public:
	TestSwapUint32() : TestCase("Swap uint32") {}

	bool Run() override
	{
		uint32 a = 42, b = 99;
		Swap(a, b);
		bool passed = (a == 99 && b == 42);
		mPassed = passed;
		return passed;
	}
};

// Test Swap pointers
class TestSwapPointers : public TestCase
{
public:
	TestSwapPointers() : TestCase("Swap pointers") {}

	bool Run() override
	{
		int x = 1, y = 2;
		int* a = &x;
		int* b = &y;
		Swap(a, b);
		bool passed = (*a == 2 && *b == 1);
		mPassed = passed;
		return passed;
	}
};

// Test Swap self (same variable)
class TestSwapSelf : public TestCase
{
public:
	TestSwapSelf() : TestCase("Swap self") {}

	bool Run() override
	{
		int a = 42;
		Swap(a, a);  // Should not crash
		bool passed = (a == 42);
		mPassed = passed;
		return passed;
	}
};

// Test Swap large values
class TestSwapLarge : public TestCase
{
public:
	TestSwapLarge() : TestCase("Swap large") {}

	bool Run() override
	{
		int64 a = 1234567890123LL;
		int64 b = 9876543210987LL;
		Swap(a, b);
		bool passed = (a == 9876543210987LL && b == 1234567890123LL);
		mPassed = passed;
		return passed;
	}
};

// Test Min template
class TestMinTemplate : public TestCase
{
public:
	TestMinTemplate() : TestCase("Min template") {}

	bool Run() override
	{
		int result = Min(5, 10);
		bool passed = (result == 5);
		mPassed = passed;
		return passed;
	}
};

// Test Max template
class TestMaxTemplate : public TestCase
{
public:
	TestMaxTemplate() : TestCase("Max template") {}

	bool Run() override
	{
		int result = Max(5, 10);
		bool passed = (result == 10);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class SwapTest : public Test
{
public:
	SwapTest() : Test("Core::Swap") {}

	void Setup() override
	{
		AddTest(*new TestSwapInt());
		AddTest(*new TestSwapFloat());
		AddTest(*new TestSwapDouble());
		AddTest(*new TestSwapSame());
		AddTest(*new TestSwapNegative());
		AddTest(*new TestSwapZero());
		AddTest(*new TestSwapUint32());
		AddTest(*new TestSwapPointers());
		AddTest(*new TestSwapSelf());
		AddTest(*new TestSwapLarge());
		AddTest(*new TestMinTemplate());
		AddTest(*new TestMaxTemplate());
	}
};

Test* GetSwapTest()
{
	static SwapTest test;
	return &test;
}
