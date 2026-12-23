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

// Test trigonometric functions
class TestTrigFunctions : public TestCase
{
public:
	TestTrigFunctions() : TestCase("Trigonometric functions") {}

	bool Run() override
	{
		// Test Sin/Cos at known angles
		if (std::fabs(Math::SinD(0.0) - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Math::CosD(0.0) - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Math::SinD(Math::piD / 2.0) - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Math::CosD(Math::piD / 2.0) - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test Tan
		if (std::fabs(Math::TanD(Math::piD / 4.0) - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test inverse trigonometric functions
class TestInverseTrigFunctions : public TestCase
{
public:
	TestInverseTrigFunctions() : TestCase("Inverse trig functions") {}

	bool Run() override
	{
		// ASin(0) = 0
		if (std::fabs(Math::ASinD(0.0) - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// ASin(1) = π/2
		if (std::fabs(Math::ASinD(1.0) - Math::piD / 2.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// ACos(1) = 0
		if (std::fabs(Math::ACosD(1.0) - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// ATan(1) = π/4
		if (std::fabs(Math::ATanD(1.0) - Math::piD / 4.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test ATan2
class TestATan2 : public TestCase
{
public:
	TestATan2() : TestCase("ATan2 function") {}

	bool Run() override
	{
		// ATan2(0, 1) = 0
		if (std::fabs(Math::ATan2D(0.0, 1.0) - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// ATan2(1, 0) = π/2
		if (std::fabs(Math::ATan2D(1.0, 0.0) - Math::piD / 2.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// ATan2(-1, 0) = -π/2
		if (std::fabs(Math::ATan2D(-1.0, 0.0) + Math::piD / 2.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test exponential and logarithmic functions
class TestExpLog : public TestCase
{
public:
	TestExpLog() : TestCase("Exp and Log functions") {}

	bool Run() override
	{
		// Exp(0) = 1
		if (std::fabs(Math::ExpD(0.0) - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Log(1) = 0
		if (std::fabs(Math::LogD(1.0) - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Log(e) = 1
		if (std::fabs(Math::LogD(Math::ExpD(1.0)) - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Log10(10) = 1
		if (std::fabs(Math::Log10D(10.0) - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Log10(100) = 2
		if (std::fabs(Math::Log10D(100.0) - 2.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Power function
class TestPow : public TestCase
{
public:
	TestPow() : TestCase("Pow function") {}

	bool Run() override
	{
		// 2^3 = 8
		if (std::fabs(Math::PowD(2.0, 3.0) - 8.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// 10^2 = 100
		if (std::fabs(Math::PowD(10.0, 2.0) - 100.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// x^0 = 1
		if (std::fabs(Math::PowD(5.5, 0.0) - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// x^1 = x
		if (std::fabs(Math::PowD(7.3, 1.0) - 7.3) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Sqrt functions
class TestSqrt : public TestCase
{
public:
	TestSqrt() : TestCase("Sqrt functions") {}

	bool Run() override
	{
		// Sqrt(4) = 2
		if (std::fabs(Math::SqrtD(4.0) - 2.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Sqrt(9) = 3
		if (std::fabs(Math::SqrtD(9.0) - 3.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Sqrt(0) = 0
		if (std::fabs(Math::SqrtD(0.0) - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Abs functions
class TestAbs : public TestCase
{
public:
	TestAbs() : TestCase("Abs functions") {}

	bool Run() override
	{
		if (Math::Abs(-5) != 5)
		{
			mPassed = false;
			return false;
		}

		if (Math::Abs(5) != 5)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Math::AbsD(-3.7) - 3.7) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Floor/Ceil functions
class TestFloorCeil : public TestCase
{
public:
	TestFloorCeil() : TestCase("Floor and Ceil") {}

	bool Run() override
	{
		if (std::fabs(Math::FloorD(3.7) - 3.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Math::CeilD(3.2) - 4.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Math::FloorD(-2.3) - (-3.0)) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(Math::CeilD(-2.3) - (-2.0)) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test FMod
class TestFMod : public TestCase
{
public:
	TestFMod() : TestCase("FMod function") {}

	bool Run() override
	{
		// 7.5 % 2.0 = 1.5
		if (std::fabs(Math::FModD(7.5, 2.0) - 1.5) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// 10.0 % 3.0 = 1.0
		if (std::fabs(Math::FModD(10.0, 3.0) - 1.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test NaN and Inf detection
class TestNaNInf : public TestCase
{
public:
	TestNaNInf() : TestCase("NaN and Inf detection") {}

	bool Run() override
	{
		// Test NaN detection
		double nan_val = 0.0 / 0.0;
		if (!Math::IsNaND(nan_val))
		{
			mPassed = false;
			return false;
		}

		// Test Inf detection
		double inf_val = 1.0 / 0.0;
		if (!Math::IsInfD(inf_val))
		{
			mPassed = false;
			return false;
		}

		// Test valid number
		if (!Math::IsValidNumberD(3.14159))
		{
			mPassed = false;
			return false;
		}

		// NaN should not be valid
		if (Math::IsValidNumberD(nan_val))
		{
			mPassed = false;
			return false;
		}

		// Inf should not be valid
		if (Math::IsValidNumberD(inf_val))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test RemapRange
class TestRemapRange : public TestCase
{
public:
	TestRemapRange() : TestCase("RemapRange function") {}

	bool Run() override
	{
		// Remap 5 from [0,10] to [0,100]
		double result = RemapRange(5.0, 0.0, 10.0, 0.0, 100.0);
		if (std::fabs(result - 50.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Remap 0 from [0,10] to [0,100]
		result = RemapRange(0.0, 0.0, 10.0, 0.0, 100.0);
		if (std::fabs(result - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Remap 10 from [0,10] to [0,100]
		result = RemapRange(10.0, 0.0, 10.0, 0.0, 100.0);
		if (std::fabs(result - 100.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test InRange
class TestInRange : public TestCase
{
public:
	TestInRange() : TestCase("InRange function") {}

	bool Run() override
	{
		if (!InRange(5.0, 0.0, 10.0))
		{
			mPassed = false;
			return false;
		}

		if (!InRange(0.0, 0.0, 10.0))
		{
			mPassed = false;
			return false;
		}

		if (!InRange(10.0, 0.0, 10.0))
		{
			mPassed = false;
			return false;
		}

		if (InRange(-1.0, 0.0, 10.0))
		{
			mPassed = false;
			return false;
		}

		if (InRange(11.0, 0.0, 10.0))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test NextPowerOfTwo
class TestNextPowerOfTwo : public TestCase
{
public:
	TestNextPowerOfTwo() : TestCase("NextPowerOfTwo") {}

	bool Run() override
	{
		if (Math::NextPowerOfTwo(1) != 1)
		{
			mPassed = false;
			return false;
		}

		if (Math::NextPowerOfTwo(3) != 4)
		{
			mPassed = false;
			return false;
		}

		if (Math::NextPowerOfTwo(5) != 8)
		{
			mPassed = false;
			return false;
		}

		if (Math::NextPowerOfTwo(16) != 16)
		{
			mPassed = false;
			return false;
		}

		if (Math::NextPowerOfTwo(17) != 32)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class MathExtendedTest : public Test
{
public:
	MathExtendedTest() : Test("Core::Math Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestTrigFunctions());
		AddTest(*new TestInverseTrigFunctions());
		AddTest(*new TestATan2());
		AddTest(*new TestExpLog());
		AddTest(*new TestPow());
		AddTest(*new TestSqrt());
		AddTest(*new TestAbs());
		AddTest(*new TestFloorCeil());
		AddTest(*new TestFMod());
		AddTest(*new TestNaNInf());
		AddTest(*new TestRemapRange());
		AddTest(*new TestInRange());
		AddTest(*new TestNextPowerOfTwo());
	}
};

// Global instance to register the test
static MathExtendedTest g_mathExtendedTest;

// Export function for test runner
Test* GetMathExtendedTest()
{
	return &g_mathExtendedTest;
}
