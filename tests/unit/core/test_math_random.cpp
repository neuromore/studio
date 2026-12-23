/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math random function tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test rand returns non-negative
class TestMathRand : public TestCase
{
public:
	TestMathRand() : TestCase("Math rand") {}

	bool Run() override
	{
		bool passed = true;
		for (int i = 0; i < 100; i++)
		{
			int32 r = Math::Rand();
			if (r < 0) passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test RandF returns 0-1
class TestMathRandF : public TestCase
{
public:
	TestMathRandF() : TestCase("Math RandF") {}

	bool Run() override
	{
		bool passed = true;
		for (int i = 0; i < 100; i++)
		{
			float r = Math::RandF();
			if (r < 0.0f || r > 1.0f) passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test RandD returns 0-1
class TestMathRandD : public TestCase
{
public:
	TestMathRandD() : TestCase("Math RandD") {}

	bool Run() override
	{
		bool passed = true;
		for (int i = 0; i < 100; i++)
		{
			double r = Math::RandD();
			if (r < 0.0 || r > 1.0) passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test RandF with range
class TestMathRandFRange : public TestCase
{
public:
	TestMathRandFRange() : TestCase("Math RandF range") {}

	bool Run() override
	{
		bool passed = true;
		for (int i = 0; i < 100; i++)
		{
			float r = Math::RandF(5.0f, 10.0f);
			if (r < 5.0f || r > 10.0f) passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test RandD with range
class TestMathRandDRange : public TestCase
{
public:
	TestMathRandDRange() : TestCase("Math RandD range") {}

	bool Run() override
	{
		bool passed = true;
		for (int i = 0; i < 100; i++)
		{
			double r = Math::RandD(5.0, 10.0);
			if (r < 5.0 || r > 10.0) passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test RandIndex
class TestMathRandIndex : public TestCase
{
public:
	TestMathRandIndex() : TestCase("Math RandIndex") {}

	bool Run() override
	{
		bool passed = true;
		for (int i = 0; i < 100; i++)
		{
			uint32 r = Math::RandIndex(10);
			if (r >= 10) passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test RandIndex with zero returns invalid
class TestMathRandIndexZero : public TestCase
{
public:
	TestMathRandIndexZero() : TestCase("Math RandIndex zero") {}

	bool Run() override
	{
		uint32 r = Math::RandIndex(0);
		bool passed = (r == CORE_INVALIDINDEX32);
		mPassed = passed;
		return passed;
	}
};

// Test RandSmallRange
class TestMathRandSmallRange : public TestCase
{
public:
	TestMathRandSmallRange() : TestCase("Math RandSmallRange") {}

	bool Run() override
	{
		bool passed = true;
		for (int i = 0; i < 100; i++)
		{
			int32 r = Math::RandSmallRange(0, 5);
			if (r < 0 || r > 5) passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test random variance
class TestMathRandVariance : public TestCase
{
public:
	TestMathRandVariance() : TestCase("Math rand variance") {}

	bool Run() override
	{
		// Check that random values are not all the same
		double first = Math::RandD();
		bool allSame = true;
		for (int i = 0; i < 10; i++)
		{
			if (std::fabs(Math::RandD() - first) > 0.0001)
				allSame = false;
		}
		bool passed = !allSame;  // Should have some variance
		mPassed = passed;
		return passed;
	}
};

// Test RandF negative range
class TestMathRandFNegRange : public TestCase
{
public:
	TestMathRandFNegRange() : TestCase("Math RandF negative range") {}

	bool Run() override
	{
		bool passed = true;
		for (int i = 0; i < 100; i++)
		{
			float r = Math::RandF(-10.0f, -5.0f);
			if (r < -10.0f || r > -5.0f) passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test RandD negative range
class TestMathRandDNegRange : public TestCase
{
public:
	TestMathRandDNegRange() : TestCase("Math RandD negative range") {}

	bool Run() override
	{
		bool passed = true;
		for (int i = 0; i < 100; i++)
		{
			double r = Math::RandD(-10.0, -5.0);
			if (r < -10.0 || r > -5.0) passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test RandSmallRange with equal values
class TestMathRandSmallRangeEqual : public TestCase
{
public:
	TestMathRandSmallRangeEqual() : TestCase("Math RandSmallRange equal") {}

	bool Run() override
	{
		bool passed = true;
		for (int i = 0; i < 10; i++)
		{
			int32 r = Math::RandSmallRange(5, 5);
			if (r != 5) passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathRandomTest : public Test
{
public:
	MathRandomTest() : Test("Core::Math Random") {}

	void Setup() override
	{
		AddTest(*new TestMathRand());
		AddTest(*new TestMathRandF());
		AddTest(*new TestMathRandD());
		AddTest(*new TestMathRandFRange());
		AddTest(*new TestMathRandDRange());
		AddTest(*new TestMathRandIndex());
		AddTest(*new TestMathRandIndexZero());
		AddTest(*new TestMathRandSmallRange());
		AddTest(*new TestMathRandVariance());
		AddTest(*new TestMathRandFNegRange());
		AddTest(*new TestMathRandDNegRange());
		AddTest(*new TestMathRandSmallRangeEqual());
	}
};

Test* GetMathRandomTest()
{
	static MathRandomTest test;
	return &test;
}
