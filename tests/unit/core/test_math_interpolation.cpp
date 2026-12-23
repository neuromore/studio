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
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test LinearInterpolate at boundaries
class TestLinearInterpolateBoundaries : public TestCase
{
public:
	TestLinearInterpolateBoundaries() : TestCase("LinearInterpolate boundaries") {}

	bool Run() override
	{
		float source = 0.0f;
		float target = 100.0f;

		// At t=0, should return source
		float result = LinearInterpolate(source, target, 0.0f);
		bool passed = (Math::Abs(result - source) < 0.001f);

		// At t=1, should return target
		result = LinearInterpolate(source, target, 1.0f);
		passed = passed && (Math::Abs(result - target) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test LinearInterpolate midpoint
class TestLinearInterpolateMidpoint : public TestCase
{
public:
	TestLinearInterpolateMidpoint() : TestCase("LinearInterpolate midpoint") {}

	bool Run() override
	{
		float source = 0.0f;
		float target = 100.0f;

		// At t=0.5, should return midpoint
		float result = LinearInterpolate(source, target, 0.5f);
		bool passed = (Math::Abs(result - 50.0f) < 0.001f);

		// At t=0.25, should return 25
		result = LinearInterpolate(source, target, 0.25f);
		passed = passed && (Math::Abs(result - 25.0f) < 0.001f);

		// At t=0.75, should return 75
		result = LinearInterpolate(source, target, 0.75f);
		passed = passed && (Math::Abs(result - 75.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test LinearInterpolate with negative values
class TestLinearInterpolateNegative : public TestCase
{
public:
	TestLinearInterpolateNegative() : TestCase("LinearInterpolate negative values") {}

	bool Run() override
	{
		float source = -50.0f;
		float target = 50.0f;

		// At t=0.5, should return 0
		float result = LinearInterpolate(source, target, 0.5f);
		bool passed = (Math::Abs(result - 0.0f) < 0.001f);

		// At t=0, should return -50
		result = LinearInterpolate(source, target, 0.0f);
		passed = passed && (Math::Abs(result + 50.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test LinearInterpolate with doubles
class TestLinearInterpolateDouble : public TestCase
{
public:
	TestLinearInterpolateDouble() : TestCase("LinearInterpolate doubles") {}

	bool Run() override
	{
		double source = 0.0;
		double target = 1000.0;

		double result = LinearInterpolate(source, target, 0.5f);
		bool passed = (Math::AbsD(result - 500.0) < 0.001);

		result = LinearInterpolate(source, target, 0.1f);
		passed = passed && (Math::AbsD(result - 100.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test CosineInterpolate at boundaries
class TestCosineInterpolateBoundaries : public TestCase
{
public:
	TestCosineInterpolateBoundaries() : TestCase("CosineInterpolate boundaries") {}

	bool Run() override
	{
		float source = 0.0f;
		float target = 100.0f;

		// At t=0, should return source
		float result = CosineInterpolate(source, target, 0.0f);
		bool passed = (Math::Abs(result - source) < 0.001f);

		// At t=1, should return target
		result = CosineInterpolate(source, target, 1.0f);
		passed = passed && (Math::Abs(result - target) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test CosineInterpolate midpoint
class TestCosineInterpolateMidpoint : public TestCase
{
public:
	TestCosineInterpolateMidpoint() : TestCase("CosineInterpolate midpoint") {}

	bool Run() override
	{
		float source = 0.0f;
		float target = 100.0f;

		// At t=0.5, should return midpoint (same as linear)
		float result = CosineInterpolate(source, target, 0.5f);
		bool passed = (Math::Abs(result - 50.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test CosineInterpolate smoothness (derivative at boundaries should be 0)
class TestCosineInterpolateSmoothness : public TestCase
{
public:
	TestCosineInterpolateSmoothness() : TestCase("CosineInterpolate smoothness") {}

	bool Run() override
	{
		float source = 0.0f;
		float target = 100.0f;

		// Near t=0, the curve should start slowly
		float result_001 = CosineInterpolate(source, target, 0.01f);
		float linear_001 = LinearInterpolate(source, target, 0.01f);
		bool passed = (result_001 < linear_001);  // Cosine starts slower

		// Near t=1, the curve should end slowly
		float result_099 = CosineInterpolate(source, target, 0.99f);
		float linear_099 = LinearInterpolate(source, target, 0.99f);
		passed = passed && (result_099 > linear_099);  // Cosine ends slower

		mPassed = passed;
		return passed;
	}
};

// Test CalcCosineInterpolationWeight
class TestCalcCosineWeight : public TestCase
{
public:
	TestCalcCosineWeight() : TestCase("CalcCosineInterpolationWeight") {}

	bool Run() override
	{
		// At t=0, weight should be 0
		float weight = CalcCosineInterpolationWeight(0.0f);
		bool passed = (Math::Abs(weight - 0.0f) < 0.001f);

		// At t=1, weight should be 1
		weight = CalcCosineInterpolationWeight(1.0f);
		passed = passed && (Math::Abs(weight - 1.0f) < 0.001f);

		// At t=0.5, weight should be 0.5
		weight = CalcCosineInterpolationWeight(0.5f);
		passed = passed && (Math::Abs(weight - 0.5f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test EaseInOutInterpolate at boundaries
class TestEaseInOutBoundaries : public TestCase
{
public:
	TestEaseInOutBoundaries() : TestCase("EaseInOutInterpolate boundaries") {}

	bool Run() override
	{
		float source = 0.0f;
		float target = 100.0f;

		// At t=0, should return source
		float result = EaseInOutInterpolate(source, target, 0.0f);
		bool passed = (Math::Abs(result - source) < 0.001f);

		// At t=1, should return target
		result = EaseInOutInterpolate(source, target, 1.0f);
		passed = passed && (Math::Abs(result - target) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test EaseInOutInterpolate midpoint
class TestEaseInOutMidpoint : public TestCase
{
public:
	TestEaseInOutMidpoint() : TestCase("EaseInOutInterpolate midpoint") {}

	bool Run() override
	{
		float source = 0.0f;
		float target = 100.0f;

		// At t=0.5, should return midpoint
		float result = EaseInOutInterpolate(source, target, 0.5f);
		bool passed = (Math::Abs(result - 50.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test SampleEaseInOutCurve
class TestSampleEaseInOutCurve : public TestCase
{
public:
	TestSampleEaseInOutCurve() : TestCase("SampleEaseInOutCurve") {}

	bool Run() override
	{
		// At t=0, should return 0
		float result = SampleEaseInOutCurve(0.0f, 0.5f, 0.5f);
		bool passed = (Math::Abs(result - 0.0f) < 0.001f);

		// At t=1, should return 1
		result = SampleEaseInOutCurve(1.0f, 0.5f, 0.5f);
		passed = passed && (Math::Abs(result - 1.0f) < 0.001f);

		// At t=0.5, should return 0.5 (for default k1=k2=0.5)
		result = SampleEaseInOutCurve(0.5f, 0.5f, 0.5f);
		passed = passed && (Math::Abs(result - 0.5f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test interpolation monotonicity
class TestInterpolationMonotonicity : public TestCase
{
public:
	TestInterpolationMonotonicity() : TestCase("Interpolation monotonicity") {}

	bool Run() override
	{
		float source = 0.0f;
		float target = 100.0f;
		bool passed = true;

		// Linear interpolation should be monotonically increasing
		float prevLinear = LinearInterpolate(source, target, 0.0f);
		for (float t = 0.1f; t <= 1.0f; t += 0.1f)
		{
			float curr = LinearInterpolate(source, target, t);
			passed = passed && (curr >= prevLinear);
			prevLinear = curr;
		}

		// Cosine interpolation should be monotonically increasing
		float prevCosine = CosineInterpolate(source, target, 0.0f);
		for (float t = 0.1f; t <= 1.0f; t += 0.1f)
		{
			float curr = CosineInterpolate(source, target, t);
			passed = passed && (curr >= prevCosine);
			prevCosine = curr;
		}

		mPassed = passed;
		return passed;
	}
};

// Test RemapRange
class TestRemapRangeExtended : public TestCase
{
public:
	TestRemapRangeExtended() : TestCase("RemapRange extended") {}

	bool Run() override
	{
		// Remap from [0,1] to [0,100]
		double result = RemapRange(0.5, 0.0, 1.0, 0.0, 100.0);
		bool passed = (Math::AbsD(result - 50.0) < 0.001);

		// Remap from [-1,1] to [0,100]
		result = RemapRange(0.0, -1.0, 1.0, 0.0, 100.0);
		passed = passed && (Math::AbsD(result - 50.0) < 0.001);

		// Remap from [0,100] to [0,1]
		result = RemapRange(25.0, 0.0, 100.0, 0.0, 1.0);
		passed = passed && (Math::AbsD(result - 0.25) < 0.001);

		// Remap with inverted target range
		result = RemapRange(0.0, 0.0, 10.0, 100.0, 0.0);
		passed = passed && (Math::AbsD(result - 100.0) < 0.001);

		result = RemapRange(10.0, 0.0, 10.0, 100.0, 0.0);
		passed = passed && (Math::AbsD(result - 0.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ClampedRemapRange
class TestClampedRemapRange : public TestCase
{
public:
	TestClampedRemapRange() : TestCase("ClampedRemapRange") {}

	bool Run() override
	{
		// Value within range
		double result = ClampedRemapRange(5.0, 0.0, 10.0, 0.0, 100.0);
		bool passed = (Math::AbsD(result - 50.0) < 0.001);

		// Value below range - should clamp to toMin
		result = ClampedRemapRange(-5.0, 0.0, 10.0, 0.0, 100.0);
		passed = passed && (Math::AbsD(result - 0.0) < 0.001);

		// Value above range - should clamp to toMax
		result = ClampedRemapRange(15.0, 0.0, 10.0, 0.0, 100.0);
		passed = passed && (Math::AbsD(result - 100.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathInterpolationTest : public Test
{
public:
	MathInterpolationTest() : Test("Core::Math Interpolation Tests") {}

	void Setup() override
	{
		AddTest(*new TestLinearInterpolateBoundaries());
		AddTest(*new TestLinearInterpolateMidpoint());
		AddTest(*new TestLinearInterpolateNegative());
		AddTest(*new TestLinearInterpolateDouble());
		AddTest(*new TestCosineInterpolateBoundaries());
		AddTest(*new TestCosineInterpolateMidpoint());
		AddTest(*new TestCosineInterpolateSmoothness());
		AddTest(*new TestCalcCosineWeight());
		AddTest(*new TestEaseInOutBoundaries());
		AddTest(*new TestEaseInOutMidpoint());
		AddTest(*new TestSampleEaseInOutCurve());
		AddTest(*new TestInterpolationMonotonicity());
		AddTest(*new TestRemapRangeExtended());
		AddTest(*new TestClampedRemapRange());
	}
};

Test* GetMathInterpolationTest()
{
	static MathInterpolationTest test;
	return &test;
}
