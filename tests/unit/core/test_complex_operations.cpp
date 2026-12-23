/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Complex number operations tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/ComplexMath.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test complex creation
class TestComplexCreation : public TestCase
{
public:
	TestComplexCreation() : TestCase("Complex creation") {}

	bool Run() override
	{
		Complex c(3.0, 4.0);
		bool passed = (std::fabs(c.mReal - 3.0) < 0.001);
		passed = passed && (std::fabs(c.mImag - 4.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex norm
class TestComplexNorm : public TestCase
{
public:
	TestComplexNorm() : TestCase("Complex norm") {}

	bool Run() override
	{
		Complex c(3.0, 4.0);
		double norm = c.Norm();
		bool passed = (std::fabs(norm - 5.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex squared norm
class TestComplexSquaredNorm : public TestCase
{
public:
	TestComplexSquaredNorm() : TestCase("Complex squared norm") {}

	bool Run() override
	{
		Complex c(3.0, 4.0);
		double sqNorm = c.SquaredNorm();
		bool passed = (std::fabs(sqNorm - 25.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex arg
class TestComplexArg : public TestCase
{
public:
	TestComplexArg() : TestCase("Complex arg") {}

	bool Run() override
	{
		Complex c(1.0, 1.0);
		double arg = c.Arg();
		bool passed = (std::fabs(arg - Math::pi / 4.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex addition
class TestComplexAddition : public TestCase
{
public:
	TestComplexAddition() : TestCase("Complex addition") {}

	bool Run() override
	{
		Complex c1(1.0, 2.0);
		Complex c2(3.0, 4.0);
		Complex result = c1 + c2;

		bool passed = (std::fabs(result.mReal - 4.0) < 0.001);
		passed = passed && (std::fabs(result.mImag - 6.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex subtraction
class TestComplexSubtraction : public TestCase
{
public:
	TestComplexSubtraction() : TestCase("Complex subtraction") {}

	bool Run() override
	{
		Complex c1(5.0, 7.0);
		Complex c2(2.0, 3.0);
		Complex result = c1 - c2;

		bool passed = (std::fabs(result.mReal - 3.0) < 0.001);
		passed = passed && (std::fabs(result.mImag - 4.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex multiplication
class TestComplexMultiplication : public TestCase
{
public:
	TestComplexMultiplication() : TestCase("Complex multiplication") {}

	bool Run() override
	{
		Complex c1(1.0, 2.0);
		Complex c2(3.0, 4.0);
		Complex result = c1 * c2;

		// (1+2i)(3+4i) = 3+4i+6i+8i^2 = 3-8+10i = -5+10i
		bool passed = (std::fabs(result.mReal - (-5.0)) < 0.001);
		passed = passed && (std::fabs(result.mImag - 10.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex conjugate
class TestComplexConjugate : public TestCase
{
public:
	TestComplexConjugate() : TestCase("Complex conjugate") {}

	bool Run() override
	{
		Complex c(3.0, 4.0);
		Complex conj = ComplexMath::Conjugate(c);

		bool passed = (std::fabs(conj.mReal - 3.0) < 0.001);
		passed = passed && (std::fabs(conj.mImag - (-4.0)) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex power
class TestComplexPower : public TestCase
{
public:
	TestComplexPower() : TestCase("Complex power") {}

	bool Run() override
	{
		Complex c(2.0, 0.0);
		Complex result = ComplexMath::Pow(c, 3);

		bool passed = (std::fabs(result.mReal - 8.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex sqrt
class TestComplexSqrt : public TestCase
{
public:
	TestComplexSqrt() : TestCase("Complex sqrt") {}

	bool Run() override
	{
		Complex c(4.0, 0.0);
		Complex result = ComplexMath::Sqrt(c);

		bool passed = (std::fabs(result.mReal - 2.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex exp
class TestComplexExp : public TestCase
{
public:
	TestComplexExp() : TestCase("Complex exp") {}

	bool Run() override
	{
		Complex c(0.0, 0.0);
		Complex result = ComplexMath::Exp(c);

		bool passed = (std::fabs(result.mReal - 1.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test complex scalar multiply
class TestComplexScalarMul : public TestCase
{
public:
	TestComplexScalarMul() : TestCase("Complex scalar multiply") {}

	bool Run() override
	{
		Complex c(2.0, 3.0);
		Complex result = c * 2.0;

		bool passed = (std::fabs(result.mReal - 4.0) < 0.001);
		passed = passed && (std::fabs(result.mImag - 6.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class ComplexOperationsTest : public Test
{
public:
	ComplexOperationsTest() : Test("Core::Complex Operations") {}

	void Setup() override
	{
		AddTest(*new TestComplexCreation());
		AddTest(*new TestComplexNorm());
		AddTest(*new TestComplexSquaredNorm());
		AddTest(*new TestComplexArg());
		AddTest(*new TestComplexAddition());
		AddTest(*new TestComplexSubtraction());
		AddTest(*new TestComplexMultiplication());
		AddTest(*new TestComplexConjugate());
		AddTest(*new TestComplexPower());
		AddTest(*new TestComplexSqrt());
		AddTest(*new TestComplexExp());
		AddTest(*new TestComplexScalarMul());
	}
};

Test* GetComplexOperationsTest()
{
	static ComplexOperationsTest test;
	return &test;
}
