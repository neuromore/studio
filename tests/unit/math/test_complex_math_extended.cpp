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
#include <Engine/Core/ComplexMath.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Complex default constructor
class TestComplexDefaultConstructor : public TestCase
{
public:
	TestComplexDefaultConstructor() : TestCase("Complex default constructor") {}

	bool Run() override
	{
		Complex z;

		bool passed = (Math::AbsD(z.mReal - 0.0) < 0.0001);
		passed = passed && (Math::AbsD(z.mImag - 0.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Complex real-only constructor
class TestComplexRealConstructor : public TestCase
{
public:
	TestComplexRealConstructor() : TestCase("Complex real-only constructor") {}

	bool Run() override
	{
		Complex z(5.0);

		bool passed = (Math::AbsD(z.mReal - 5.0) < 0.0001);
		passed = passed && (Math::AbsD(z.mImag - 0.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Complex full constructor
class TestComplexFullConstructor : public TestCase
{
public:
	TestComplexFullConstructor() : TestCase("Complex full constructor") {}

	bool Run() override
	{
		Complex z(3.0, 4.0);

		bool passed = (Math::AbsD(z.mReal - 3.0) < 0.0001);
		passed = passed && (Math::AbsD(z.mImag - 4.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Complex assignment from double
class TestComplexAssignFromDouble : public TestCase
{
public:
	TestComplexAssignFromDouble() : TestCase("Complex assignment from double") {}

	bool Run() override
	{
		Complex z(1.0, 2.0);
		z = 5.0;

		bool passed = (Math::AbsD(z.mReal - 5.0) < 0.0001);
		passed = passed && (Math::AbsD(z.mImag - 0.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Complex copy assignment
class TestComplexCopyAssignment : public TestCase
{
public:
	TestComplexCopyAssignment() : TestCase("Complex copy assignment") {}

	bool Run() override
	{
		Complex a(3.0, 4.0);
		Complex b;
		b = a;

		bool passed = (Math::AbsD(b.mReal - 3.0) < 0.0001);
		passed = passed && (Math::AbsD(b.mImag - 4.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Complex Arg (argument/phase)
class TestComplexArg : public TestCase
{
public:
	TestComplexArg() : TestCase("Complex Arg (phase)") {}

	bool Run() override
	{
		// (1, 1) has arg = pi/4
		Complex a(1.0, 1.0);
		double arg = a.Arg();
		bool passed = (Math::AbsD(arg - Math::pi / 4.0) < 0.0001);

		// (0, 1) has arg = pi/2
		Complex b(0.0, 1.0);
		arg = b.Arg();
		passed = passed && (Math::AbsD(arg - Math::pi / 2.0) < 0.0001);

		// (1, 0) has arg = 0
		Complex c(1.0, 0.0);
		arg = c.Arg();
		passed = passed && (Math::AbsD(arg) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Complex increment operators
class TestComplexIncrement : public TestCase
{
public:
	TestComplexIncrement() : TestCase("Complex increment operators") {}

	bool Run() override
	{
		Complex a(3.0, 4.0);
		++a;

		bool passed = (Math::AbsD(a.mReal - 4.0) < 0.0001);
		passed = passed && (Math::AbsD(a.mImag - 4.0) < 0.0001);

		Complex b(5.0, 6.0);
		Complex c = b++;
		passed = passed && (Math::AbsD(b.mReal - 6.0) < 0.0001);
		passed = passed && (Math::AbsD(c.mReal - 5.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Complex decrement operators
class TestComplexDecrement : public TestCase
{
public:
	TestComplexDecrement() : TestCase("Complex decrement operators") {}

	bool Run() override
	{
		Complex a(3.0, 4.0);
		--a;

		bool passed = (Math::AbsD(a.mReal - 2.0) < 0.0001);
		passed = passed && (Math::AbsD(a.mImag - 4.0) < 0.0001);

		Complex b(5.0, 6.0);
		Complex c = b--;
		passed = passed && (Math::AbsD(b.mReal - 4.0) < 0.0001);
		passed = passed && (Math::AbsD(c.mReal - 5.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Complex compound assignment operators
class TestComplexCompoundAssignment : public TestCase
{
public:
	TestComplexCompoundAssignment() : TestCase("Complex compound assignment") {}

	bool Run() override
	{
		Complex a(2.0, 3.0);
		a += Complex(1.0, 1.0);
		bool passed = (Math::AbsD(a.mReal - 3.0) < 0.0001);
		passed = passed && (Math::AbsD(a.mImag - 4.0) < 0.0001);

		Complex b(5.0, 7.0);
		b -= Complex(2.0, 3.0);
		passed = passed && (Math::AbsD(b.mReal - 3.0) < 0.0001);
		passed = passed && (Math::AbsD(b.mImag - 4.0) < 0.0001);

		Complex c(2.0, 3.0);
		c *= Complex(1.0, 1.0);
		passed = passed && (Math::AbsD(c.mReal - (-1.0)) < 0.0001);
		passed = passed && (Math::AbsD(c.mImag - 5.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Complex scalar compound assignment
class TestComplexScalarCompoundAssignment : public TestCase
{
public:
	TestComplexScalarCompoundAssignment() : TestCase("Complex scalar compound assignment") {}

	bool Run() override
	{
		Complex a(2.0, 3.0);
		a += 1.0;
		bool passed = (Math::AbsD(a.mReal - 3.0) < 0.0001);
		passed = passed && (Math::AbsD(a.mImag - 3.0) < 0.0001);

		Complex b(5.0, 3.0);
		b -= 2.0;
		passed = passed && (Math::AbsD(b.mReal - 3.0) < 0.0001);

		Complex c(2.0, 3.0);
		c *= 2.0;
		passed = passed && (Math::AbsD(c.mReal - 4.0) < 0.0001);
		passed = passed && (Math::AbsD(c.mImag - 6.0) < 0.0001);

		Complex d(6.0, 8.0);
		d /= 2.0;
		passed = passed && (Math::AbsD(d.mReal - 3.0) < 0.0001);
		passed = passed && (Math::AbsD(d.mImag - 4.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::Pow with integer exponent
class TestComplexMathPowInt : public TestCase
{
public:
	TestComplexMathPowInt() : TestCase("ComplexMath::Pow with integer exponent") {}

	bool Run() override
	{
		Complex z(1.0, 1.0);

		// z^0 = 1
		Complex r0 = ComplexMath::Pow(z, 0);
		bool passed = (Math::AbsD(r0.mReal - 1.0) < 0.0001);
		passed = passed && (Math::AbsD(r0.mImag - 0.0) < 0.0001);

		// z^1 = z
		Complex r1 = ComplexMath::Pow(z, 1);
		passed = passed && (Math::AbsD(r1.mReal - 1.0) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag - 1.0) < 0.0001);

		// z^2 = (1+i)^2 = 1 + 2i - 1 = 2i
		Complex r2 = ComplexMath::Pow(z, 2);
		passed = passed && (Math::AbsD(r2.mReal - 0.0) < 0.0001);
		passed = passed && (Math::AbsD(r2.mImag - 2.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::Pow with complex exponent
class TestComplexMathPowComplex : public TestCase
{
public:
	TestComplexMathPowComplex() : TestCase("ComplexMath::Pow with complex exponent") {}

	bool Run() override
	{
		Complex base(2.0, 0.0);
		Complex exp(2.0, 0.0);

		// 2^2 = 4
		Complex result = ComplexMath::Pow(base, exp);
		bool passed = (Math::AbsD(result.mReal - 4.0) < 0.001);
		passed = passed && (Math::AbsD(result.mImag) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::Sqrt
class TestComplexMathSqrt : public TestCase
{
public:
	TestComplexMathSqrt() : TestCase("ComplexMath::Sqrt") {}

	bool Run() override
	{
		// sqrt(4) = 2
		Complex a(4.0, 0.0);
		Complex r1 = ComplexMath::Sqrt(a);
		bool passed = (Math::AbsD(r1.mReal - 2.0) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// sqrt(-1) = i
		Complex b(-1.0, 0.0);
		Complex r2 = ComplexMath::Sqrt(b);
		passed = passed && (Math::AbsD(r2.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r2.mImag - 1.0) < 0.0001);

		// sqrt(i) = (1+i)/sqrt(2)
		Complex c(0.0, 1.0);
		Complex r3 = ComplexMath::Sqrt(c);
		double expected = 1.0 / Math::SqrtD(2.0);
		passed = passed && (Math::AbsD(r3.mReal - expected) < 0.0001);
		passed = passed && (Math::AbsD(r3.mImag - expected) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::Exp
class TestComplexMathExp : public TestCase
{
public:
	TestComplexMathExp() : TestCase("ComplexMath::Exp") {}

	bool Run() override
	{
		// exp(0) = 1
		Complex a(0.0, 0.0);
		Complex r1 = ComplexMath::Exp(a);
		bool passed = (Math::AbsD(r1.mReal - 1.0) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// exp(1) = e ≈ 2.71828
		Complex b(1.0, 0.0);
		Complex r2 = ComplexMath::Exp(b);
		passed = passed && (Math::AbsD(r2.mReal - 2.71828) < 0.001);
		passed = passed && (Math::AbsD(r2.mImag) < 0.0001);

		// exp(i*pi) = -1 (Euler's identity)
		Complex c(0.0, Math::pi);
		Complex r3 = ComplexMath::Exp(c);
		passed = passed && (Math::AbsD(r3.mReal - (-1.0)) < 0.0001);
		passed = passed && (Math::AbsD(r3.mImag) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::ExpJ
class TestComplexMathExpJ : public TestCase
{
public:
	TestComplexMathExpJ() : TestCase("ComplexMath::ExpJ") {}

	bool Run() override
	{
		// e^(i*0) = 1
		Complex r1 = ComplexMath::ExpJ(0.0);
		bool passed = (Math::AbsD(r1.mReal - 1.0) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// e^(i*pi/2) = i
		Complex r2 = ComplexMath::ExpJ(Math::pi / 2.0);
		passed = passed && (Math::AbsD(r2.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r2.mImag - 1.0) < 0.0001);

		// e^(i*pi) = -1
		Complex r3 = ComplexMath::ExpJ(Math::pi);
		passed = passed && (Math::AbsD(r3.mReal - (-1.0)) < 0.0001);
		passed = passed && (Math::AbsD(r3.mImag) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::Sin
class TestComplexMathSin : public TestCase
{
public:
	TestComplexMathSin() : TestCase("ComplexMath::Sin") {}

	bool Run() override
	{
		// sin(0) = 0
		Complex a(0.0, 0.0);
		Complex r1 = ComplexMath::Sin(a);
		bool passed = (Math::AbsD(r1.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// sin(pi/2) = 1
		Complex b(Math::pi / 2.0, 0.0);
		Complex r2 = ComplexMath::Sin(b);
		passed = passed && (Math::AbsD(r2.mReal - 1.0) < 0.0001);
		passed = passed && (Math::AbsD(r2.mImag) < 0.0001);

		// sin(pi) = 0
		Complex c(Math::pi, 0.0);
		Complex r3 = ComplexMath::Sin(c);
		passed = passed && (Math::AbsD(r3.mReal) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::Cos
class TestComplexMathCos : public TestCase
{
public:
	TestComplexMathCos() : TestCase("ComplexMath::Cos") {}

	bool Run() override
	{
		// cos(0) = 1
		Complex a(0.0, 0.0);
		Complex r1 = ComplexMath::Cos(a);
		bool passed = (Math::AbsD(r1.mReal - 1.0) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// cos(pi/2) = 0
		Complex b(Math::pi / 2.0, 0.0);
		Complex r2 = ComplexMath::Cos(b);
		passed = passed && (Math::AbsD(r2.mReal) < 0.0001);

		// cos(pi) = -1
		Complex c(Math::pi, 0.0);
		Complex r3 = ComplexMath::Cos(c);
		passed = passed && (Math::AbsD(r3.mReal - (-1.0)) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::Tan
class TestComplexMathTan : public TestCase
{
public:
	TestComplexMathTan() : TestCase("ComplexMath::Tan") {}

	bool Run() override
	{
		// tan(0) = 0
		Complex a(0.0, 0.0);
		Complex r1 = ComplexMath::Tan(a);
		bool passed = (Math::AbsD(r1.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// tan(pi/4) = 1
		Complex b(Math::pi / 4.0, 0.0);
		Complex r2 = ComplexMath::Tan(b);
		passed = passed && (Math::AbsD(r2.mReal - 1.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::ASin
class TestComplexMathASin : public TestCase
{
public:
	TestComplexMathASin() : TestCase("ComplexMath::ASin") {}

	bool Run() override
	{
		// asin(0) = 0
		Complex a(0.0, 0.0);
		Complex r1 = ComplexMath::ASin(a);
		bool passed = (Math::AbsD(r1.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// asin(1) = pi/2
		Complex b(1.0, 0.0);
		Complex r2 = ComplexMath::ASin(b);
		passed = passed && (Math::AbsD(r2.mReal - Math::pi / 2.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::ACos
class TestComplexMathACos : public TestCase
{
public:
	TestComplexMathACos() : TestCase("ComplexMath::ACos") {}

	bool Run() override
	{
		// acos(1) = 0
		Complex a(1.0, 0.0);
		Complex r1 = ComplexMath::ACos(a);
		bool passed = (Math::AbsD(r1.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// acos(0) = pi/2
		Complex b(0.0, 0.0);
		Complex r2 = ComplexMath::ACos(b);
		passed = passed && (Math::AbsD(r2.mReal - Math::pi / 2.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::Sinh
class TestComplexMathSinh : public TestCase
{
public:
	TestComplexMathSinh() : TestCase("ComplexMath::Sinh") {}

	bool Run() override
	{
		// sinh(0) = 0
		Complex a(0.0, 0.0);
		Complex r1 = ComplexMath::Sinh(a);
		bool passed = (Math::AbsD(r1.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// sinh(1) ≈ 1.1752
		Complex b(1.0, 0.0);
		Complex r2 = ComplexMath::Sinh(b);
		passed = passed && (Math::AbsD(r2.mReal - 1.1752) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::Cosh
class TestComplexMathCosh : public TestCase
{
public:
	TestComplexMathCosh() : TestCase("ComplexMath::Cosh") {}

	bool Run() override
	{
		// cosh(0) = 1
		Complex a(0.0, 0.0);
		Complex r1 = ComplexMath::Cosh(a);
		bool passed = (Math::AbsD(r1.mReal - 1.0) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// cosh(1) ≈ 1.5431
		Complex b(1.0, 0.0);
		Complex r2 = ComplexMath::Cosh(b);
		passed = passed && (Math::AbsD(r2.mReal - 1.5431) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::ASinh
class TestComplexMathASinh : public TestCase
{
public:
	TestComplexMathASinh() : TestCase("ComplexMath::ASinh") {}

	bool Run() override
	{
		// asinh(0) = 0
		Complex a(0.0, 0.0);
		Complex r1 = ComplexMath::ASinh(a);
		bool passed = (Math::AbsD(r1.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// asinh(sinh(1)) = 1
		Complex b = ComplexMath::Sinh(Complex(1.0, 0.0));
		Complex r2 = ComplexMath::ASinh(b);
		passed = passed && (Math::AbsD(r2.mReal - 1.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::ACosh
class TestComplexMathACosh : public TestCase
{
public:
	TestComplexMathACosh() : TestCase("ComplexMath::ACosh") {}

	bool Run() override
	{
		// acosh(1) = 0
		Complex a(1.0, 0.0);
		Complex r1 = ComplexMath::ACosh(a);
		bool passed = (Math::AbsD(r1.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// acosh(cosh(2)) = 2
		Complex b = ComplexMath::Cosh(Complex(2.0, 0.0));
		Complex r2 = ComplexMath::ACosh(b);
		passed = passed && (Math::AbsD(r2.mReal - 2.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::Log
class TestComplexMathLog : public TestCase
{
public:
	TestComplexMathLog() : TestCase("ComplexMath::Log") {}

	bool Run() override
	{
		// log(1) = 0
		Complex a(1.0, 0.0);
		Complex r1 = ComplexMath::Log(a);
		bool passed = (Math::AbsD(r1.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag) < 0.0001);

		// log(e) = 1 (using e ≈ 2.71828)
		Complex b(2.71828, 0.0);
		Complex r2 = ComplexMath::Log(b);
		passed = passed && (Math::AbsD(r2.mReal - 1.0) < 0.001);

		// log(-1) = i*pi
		Complex c(-1.0, 0.0);
		Complex r3 = ComplexMath::Log(c);
		passed = passed && (Math::AbsD(r3.mReal) < 0.0001);
		passed = passed && (Math::AbsD(r3.mImag - Math::pi) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::IsInf
class TestComplexMathIsInf : public TestCase
{
public:
	TestComplexMathIsInf() : TestCase("ComplexMath::IsInf") {}

	bool Run() override
	{
		Complex a(1.0, 2.0);
		bool passed = !ComplexMath::IsInf(a);

		Complex b(std::numeric_limits<double>::infinity(), 0.0);
		passed = passed && ComplexMath::IsInf(b);

		Complex c(0.0, std::numeric_limits<double>::infinity());
		passed = passed && ComplexMath::IsInf(c);

		mPassed = passed;
		return passed;
	}
};

// Test ComplexMath::IsNaN
class TestComplexMathIsNaN : public TestCase
{
public:
	TestComplexMathIsNaN() : TestCase("ComplexMath::IsNaN") {}

	bool Run() override
	{
		Complex a(1.0, 2.0);
		bool passed = !ComplexMath::IsNaN(a);

		Complex b(std::nan(""), 0.0);
		passed = passed && ComplexMath::IsNaN(b);

		Complex c(0.0, std::nan(""));
		passed = passed && ComplexMath::IsNaN(c);

		mPassed = passed;
		return passed;
	}
};

// Test Complex subtraction with scalar
class TestComplexScalarSubtraction : public TestCase
{
public:
	TestComplexScalarSubtraction() : TestCase("Complex scalar subtraction") {}

	bool Run() override
	{
		Complex a(5.0, 3.0);
		Complex r1 = a - 2.0;
		bool passed = (Math::AbsD(r1.mReal - 3.0) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag - 3.0) < 0.0001);

		// Test double - Complex
		Complex r2 = 10.0 - a;
		passed = passed && (Math::AbsD(r2.mReal - 5.0) < 0.0001);
		passed = passed && (Math::AbsD(r2.mImag - (-3.0)) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Complex addition with scalar
class TestComplexScalarAddition : public TestCase
{
public:
	TestComplexScalarAddition() : TestCase("Complex scalar addition") {}

	bool Run() override
	{
		Complex a(5.0, 3.0);
		Complex r1 = a + 2.0;
		bool passed = (Math::AbsD(r1.mReal - 7.0) < 0.0001);
		passed = passed && (Math::AbsD(r1.mImag - 3.0) < 0.0001);

		// Test double + Complex
		Complex r2 = 10.0 + a;
		passed = passed && (Math::AbsD(r2.mReal - 15.0) < 0.0001);
		passed = passed && (Math::AbsD(r2.mImag - 3.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ComplexMathExtendedTest : public Test
{
public:
	ComplexMathExtendedTest() : Test("ComplexMath Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestComplexDefaultConstructor());
		AddTest(*new TestComplexRealConstructor());
		AddTest(*new TestComplexFullConstructor());
		AddTest(*new TestComplexAssignFromDouble());
		AddTest(*new TestComplexCopyAssignment());
		AddTest(*new TestComplexArg());
		AddTest(*new TestComplexIncrement());
		AddTest(*new TestComplexDecrement());
		AddTest(*new TestComplexCompoundAssignment());
		AddTest(*new TestComplexScalarCompoundAssignment());
		AddTest(*new TestComplexMathPowInt());
		AddTest(*new TestComplexMathPowComplex());
		AddTest(*new TestComplexMathSqrt());
		AddTest(*new TestComplexMathExp());
		AddTest(*new TestComplexMathExpJ());
		AddTest(*new TestComplexMathSin());
		AddTest(*new TestComplexMathCos());
		AddTest(*new TestComplexMathTan());
		AddTest(*new TestComplexMathASin());
		AddTest(*new TestComplexMathACos());
		AddTest(*new TestComplexMathSinh());
		AddTest(*new TestComplexMathCosh());
		AddTest(*new TestComplexMathASinh());
		AddTest(*new TestComplexMathACosh());
		AddTest(*new TestComplexMathLog());
		AddTest(*new TestComplexMathIsInf());
		AddTest(*new TestComplexMathIsNaN());
		AddTest(*new TestComplexScalarSubtraction());
		AddTest(*new TestComplexScalarAddition());
	}
};

Test* GetComplexMathExtendedTest()
{
	static ComplexMathExtendedTest test;
	return &test;
}
