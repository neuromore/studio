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
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test case for SafeSqrtD type fix
class TestSafeSqrtDType : public TestCase
{
public:
	TestSafeSqrtDType() : TestCase("SafeSqrtD returns double not float") {}

	bool Run() override
	{
		// Test that SafeSqrtD returns proper double value
		double result = Math::SafeSqrtD(4.0);

		// Verify it returns 2.0
		if (!Test::IsValid(result))
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(result - 2.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test epsilon case returns 0.0 (not 0.0f)
		result = Math::SafeSqrtD(0.0);
		if (std::fabs(result - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test case for RemapRange division by zero protection
class TestRemapRangeDivisionByZero : public TestCase
{
public:
	TestRemapRangeDivisionByZero() : TestCase("RemapRange handles zero range") {}

	bool Run() override
	{
		// Test that RemapRange doesn't crash with zero range
		double result = RemapRange(5.0, 10.0, 10.0, 0.0, 100.0);

		// Should return toMin when range is zero
		if (std::fabs(result - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test case for IsValidNumberD
class TestIsValidNumberD : public TestCase
{
public:
	TestIsValidNumberD() : TestCase("IsValidNumberD catches NaN and Inf") {}

	bool Run() override
	{
		// Test normal number
		if (!Math::IsValidNumberD(1.0))
		{
			mPassed = false;
			return false;
		}

		// Test zero
		if (!Math::IsValidNumberD(0.0))
		{
			mPassed = false;
			return false;
		}

		// Test negative
		if (!Math::IsValidNumberD(-5.5))
		{
			mPassed = false;
			return false;
		}

		// Test NaN detection (create NaN by 0.0/0.0)
		double nan_value = 0.0 / 0.0;
		if (Math::IsValidNumberD(nan_value))
		{
			mPassed = false;
			return false;
		}

		// Test Infinity detection
		double inf_value = 1.0 / 0.0;
		if (Math::IsValidNumberD(inf_value))
		{
			mPassed = false;
			return false;
		}

		double neg_inf_value = -1.0 / 0.0;
		if (Math::IsValidNumberD(neg_inf_value))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test AbsD function
class TestAbsD : public TestCase
{
public:
	TestAbsD() : TestCase("AbsD absolute value") {}

	bool Run() override
	{
		if (std::fabs(Math::AbsD(-5.5) - 5.5) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Math::AbsD(5.5) - 5.5) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Math::AbsD(0.0) - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Min/Max functions
class TestMinMax : public TestCase
{
public:
	TestMinMax() : TestCase("Min and Max functions") {}

	bool Run() override
	{
		const double eps = 0.0001;

		// Basic min/max
		if (std::fabs(Core::Min(5.0, 3.0) - 3.0) > eps)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Core::Max(5.0, 3.0) - 5.0) > eps)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Core::Min(-1.0, -2.0) - (-2.0)) > eps)
		{
			mPassed = false;
			return false;
		}

		// Equal values
		if (std::fabs(Core::Min(5.0, 5.0) - 5.0) > eps)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Core::Max(5.0, 5.0) - 5.0) > eps)
		{
			mPassed = false;
			return false;
		}

		// Zero handling
		if (std::fabs(Core::Min(0.0, -0.0) - 0.0) > eps)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Clamp function
class TestClamp : public TestCase
{
public:
	TestClamp() : TestCase("Clamp function") {}

	bool Run() override
	{
		const double eps = 0.0001;

		// Test clamping above max
		if (std::fabs(Core::Clamp(15.0, 0.0, 10.0) - 10.0) > eps)
		{
			mPassed = false;
			return false;
		}

		// Test clamping below min
		if (std::fabs(Core::Clamp(-5.0, 0.0, 10.0) - 0.0) > eps)
		{
			mPassed = false;
			return false;
		}

		// Test value within range
		if (std::fabs(Core::Clamp(5.0, 0.0, 10.0) - 5.0) > eps)
		{
			mPassed = false;
			return false;
		}

		// Test value exactly at min boundary
		if (std::fabs(Core::Clamp(0.0, 0.0, 10.0) - 0.0) > eps)
		{
			mPassed = false;
			return false;
		}

		// Test value exactly at max boundary
		if (std::fabs(Core::Clamp(10.0, 0.0, 10.0) - 10.0) > eps)
		{
			mPassed = false;
			return false;
		}

		// Test negative range
		if (std::fabs(Core::Clamp(-5.0, -10.0, -1.0) - (-5.0)) > eps)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class MathBasicTest : public Test
{
public:
	MathBasicTest() : Test("Core::Math Basic Tests") {}

	void Setup() override
	{
		AddTest(*new TestSafeSqrtDType());
		AddTest(*new TestRemapRangeDivisionByZero());
		AddTest(*new TestIsValidNumberD());
		AddTest(*new TestAbsD());
		AddTest(*new TestMinMax());
		AddTest(*new TestClamp());
	}
};

// Global instance to register the test
static MathBasicTest g_mathBasicTest;

// Export function for test runner
Test* GetMathBasicTest()
{
	return &g_mathBasicTest;
}
