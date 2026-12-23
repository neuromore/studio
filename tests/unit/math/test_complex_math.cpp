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
#include <Engine/Core/ComplexMath.h>
#include <cmath>

using namespace Core;

// Test case for Complex division by zero protection
class TestComplexDivisionByZero : public TestCase
{
public:
	TestComplexDivisionByZero() : TestCase("Complex division by zero protection") {}

	bool Run() override
	{
		// Test Complex / Complex with zero divisor
		Complex a(5.0, 3.0);
		Complex zero(0.0, 0.0);
		Complex result = a / zero;

		// Should return (0.0, 0.0) instead of crashing
		if (std::fabs(result.mReal - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(result.mImag - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test Complex /= Complex with zero divisor
		Complex b(5.0, 3.0);
		b /= zero;

		if (std::fabs(b.mReal - 0.0) > 0.0001 || std::fabs(b.mImag - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test Complex / double with zero divisor
		Complex c(5.0, 3.0);
		result = c / 0.0;

		if (std::fabs(result.mReal - 0.0) > 0.0001 || std::fabs(result.mImag - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test Complex /= double with zero divisor
		Complex d(5.0, 3.0);
		d /= 0.0;

		if (std::fabs(d.mReal - 0.0) > 0.0001 || std::fabs(d.mImag - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test double / Complex with zero divisor
		result = 5.0 / zero;

		if (std::fabs(result.mReal - 0.0) > 0.0001 || std::fabs(result.mImag - 0.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test case for valid Complex division
class TestComplexDivisionValid : public TestCase
{
public:
	TestComplexDivisionValid() : TestCase("Complex division valid operations") {}

	bool Run() override
	{
		// Test (4 + 2i) / (1 + 1i) = (3 - 1i)
		Complex a(4.0, 2.0);
		Complex b(1.0, 1.0);
		Complex result = a / b;

		if (std::fabs(result.mReal - 3.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(result.mImag - (-1.0)) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test (6 + 8i) / 2 = (3 + 4i)
		Complex c(6.0, 8.0);
		result = c / 2.0;

		if (std::fabs(result.mReal - 3.0) > 0.0001 || std::fabs(result.mImag - 4.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test 10 / (1 + 1i) = (5 - 5i)
		Complex d(1.0, 1.0);
		result = 10.0 / d;

		if (std::fabs(result.mReal - 5.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(result.mImag - (-5.0)) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test case for Complex conjugate and norm
class TestComplexConjugateNorm : public TestCase
{
public:
	TestComplexConjugateNorm() : TestCase("Complex conjugate and norm") {}

	bool Run() override
	{
		// Test conjugate of (3 + 4i) = (3 - 4i)
		Complex a(3.0, 4.0);
		Complex conj = ComplexMath::Conjugate(a);

		if (std::fabs(conj.mReal - 3.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(conj.mImag - (-4.0)) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test norm of (3 + 4i) = 5.0
		double norm = a.Norm();
		if (std::fabs(norm - 5.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test squared norm of (3 + 4i) = 25.0
		double sqNorm = a.SquaredNorm();
		if (std::fabs(sqNorm - 25.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Complex addition
class TestComplexAddition : public TestCase
{
public:
	TestComplexAddition() : TestCase("Complex addition") {}

	bool Run() override
	{
		Complex a(3.0, 4.0);
		Complex b(1.0, 2.0);
		Complex result = a + b;

		if (std::fabs(result.mReal - 4.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(result.mImag - 6.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Complex subtraction
class TestComplexSubtraction : public TestCase
{
public:
	TestComplexSubtraction() : TestCase("Complex subtraction") {}

	bool Run() override
	{
		Complex a(5.0, 7.0);
		Complex b(2.0, 3.0);
		Complex result = a - b;

		if (std::fabs(result.mReal - 3.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(result.mImag - 4.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Complex multiplication
class TestComplexMultiplication : public TestCase
{
public:
	TestComplexMultiplication() : TestCase("Complex multiplication") {}

	bool Run() override
	{
		// (1 + 2i) * (3 + 4i) = (3 + 4i + 6i + 8i^2) = (3 + 10i - 8) = (-5 + 10i)
		Complex a(1.0, 2.0);
		Complex b(3.0, 4.0);
		Complex result = a * b;

		if (std::fabs(result.mReal - (-5.0)) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(result.mImag - 10.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Complex * double
class TestComplexScalarMultiplication : public TestCase
{
public:
	TestComplexScalarMultiplication() : TestCase("Complex scalar multiplication") {}

	bool Run() override
	{
		Complex a(2.0, 3.0);
		Complex result = a * 2.0;

		if (std::fabs(result.mReal - 4.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(result.mImag - 6.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		// Test double * Complex
		Complex result2 = 3.0 * a;
		if (std::fabs(result2.mReal - 6.0) > 0.0001 || std::fabs(result2.mImag - 9.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Complex squared norm
class TestComplexSquaredNorm : public TestCase
{
public:
	TestComplexSquaredNorm() : TestCase("Complex squared norm") {}

	bool Run() override
	{
		Complex a(3.0, 4.0);

		// 3^2 + 4^2 = 9 + 16 = 25
		double sqNorm = a.SquaredNorm();
		if (std::fabs(sqNorm - 25.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class ComplexMathTest : public Test
{
public:
	ComplexMathTest() : Test("ComplexMath Tests") {}

	void Setup() override
	{
		AddTest(*new TestComplexDivisionByZero());
		AddTest(*new TestComplexDivisionValid());
		AddTest(*new TestComplexConjugateNorm());
		AddTest(*new TestComplexAddition());
		AddTest(*new TestComplexSubtraction());
		AddTest(*new TestComplexMultiplication());
		AddTest(*new TestComplexScalarMultiplication());
		AddTest(*new TestComplexSquaredNorm());
	}
};

// Global instance to register the test
static ComplexMathTest g_complexMathTest;

// Export function for test runner
Test* GetComplexMathTest()
{
	return &g_complexMathTest;
}
