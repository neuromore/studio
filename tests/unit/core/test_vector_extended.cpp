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
#include <Engine/Core/Vector.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Vector2 construction
class TestVector2Construction : public TestCase
{
public:
	TestVector2Construction() : TestCase("Vector2 construction") {}

	bool Run() override
	{
		Vector2 v1;
		Vector2 v2(1.0f, 2.0f);
		Vector2 v3(v2);

		bool passed = (v2.x == 1.0f && v2.y == 2.0f);
		passed = passed && (v3.x == 1.0f && v3.y == 2.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector2 Set
class TestVector2Set : public TestCase
{
public:
	TestVector2Set() : TestCase("Vector2 Set") {}

	bool Run() override
	{
		Vector2 v;
		v.Set(3.0f, 4.0f);

		bool passed = (v.x == 3.0f && v.y == 4.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector2 Zero
class TestVector2Zero : public TestCase
{
public:
	TestVector2Zero() : TestCase("Vector2 Zero") {}

	bool Run() override
	{
		Vector2 v(5.0f, 6.0f);
		v.Zero();

		bool passed = (v.x == 0.0f && v.y == 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector2 Length
class TestVector2Length : public TestCase
{
public:
	TestVector2Length() : TestCase("Vector2 Length") {}

	bool Run() override
	{
		Vector2 v(3.0f, 4.0f);
		float len = v.Length();

		bool passed = Math::Abs(len - 5.0f) < 0.0001f;

		mPassed = passed;
		return passed;
	}
};

// Test Vector2 SquareLength
class TestVector2SquareLength : public TestCase
{
public:
	TestVector2SquareLength() : TestCase("Vector2 SquareLength") {}

	bool Run() override
	{
		Vector2 v(3.0f, 4.0f);
		float sqLen = v.SquareLength();

		bool passed = Math::Abs(sqLen - 25.0f) < 0.0001f;

		mPassed = passed;
		return passed;
	}
};

// Test Vector2 Dot
class TestVector2Dot : public TestCase
{
public:
	TestVector2Dot() : TestCase("Vector2 Dot") {}

	bool Run() override
	{
		Vector2 v1(1.0f, 2.0f);
		Vector2 v2(3.0f, 4.0f);
		float dot = v1.Dot(v2);

		bool passed = Math::Abs(dot - 11.0f) < 0.0001f;  // 1*3 + 2*4

		mPassed = passed;
		return passed;
	}
};

// Test Vector2 Normalize
class TestVector2Normalize : public TestCase
{
public:
	TestVector2Normalize() : TestCase("Vector2 Normalize") {}

	bool Run() override
	{
		Vector2 v(3.0f, 4.0f);
		v.Normalize();

		bool passed = Math::Abs(v.Length() - 1.0f) < 0.0001f;

		mPassed = passed;
		return passed;
	}
};

// Test Vector2 Normalized
class TestVector2Normalized : public TestCase
{
public:
	TestVector2Normalized() : TestCase("Vector2 Normalized") {}

	bool Run() override
	{
		Vector2 v(3.0f, 4.0f);
		Vector2 normalized = v.Normalized();

		bool passed = Math::Abs(normalized.Length() - 1.0f) < 0.0001f;
		passed = passed && (v.x == 3.0f && v.y == 4.0f);  // Original unchanged

		mPassed = passed;
		return passed;
	}
};

// Test Vector2 operators
class TestVector2Operators : public TestCase
{
public:
	TestVector2Operators() : TestCase("Vector2 operators") {}

	bool Run() override
	{
		Vector2 v1(1.0f, 2.0f);
		Vector2 v2(3.0f, 4.0f);

		Vector2 sum = v1 + v2;
		Vector2 diff = v2 - v1;
		Vector2 prod = v1 * v2;
		Vector2 scaled = v1 * 2.0f;

		bool passed = (sum.x == 4.0f && sum.y == 6.0f);
		passed = passed && (diff.x == 2.0f && diff.y == 2.0f);
		passed = passed && (prod.x == 3.0f && prod.y == 8.0f);
		passed = passed && (scaled.x == 2.0f && scaled.y == 4.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector2 negation
class TestVector2Negation : public TestCase
{
public:
	TestVector2Negation() : TestCase("Vector2 negation") {}

	bool Run() override
	{
		Vector2 v(1.0f, 2.0f);
		Vector2 neg = -v;

		bool passed = (neg.x == -1.0f && neg.y == -2.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 construction
class TestVector3Construction : public TestCase
{
public:
	TestVector3Construction() : TestCase("Vector3 construction") {}

	bool Run() override
	{
		Vector3 v1;
		Vector3 v2(1.0f, 2.0f, 3.0f);
		Vector3 v3(v2);

		bool passed = (v2.x == 1.0f && v2.y == 2.0f && v2.z == 3.0f);
		passed = passed && (v3.x == 1.0f && v3.y == 2.0f && v3.z == 3.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 Set
class TestVector3Set : public TestCase
{
public:
	TestVector3Set() : TestCase("Vector3 Set") {}

	bool Run() override
	{
		Vector3 v;
		v.Set(3.0f, 4.0f, 5.0f);

		bool passed = (v.x == 3.0f && v.y == 4.0f && v.z == 5.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 Zero
class TestVector3Zero : public TestCase
{
public:
	TestVector3Zero() : TestCase("Vector3 Zero") {}

	bool Run() override
	{
		Vector3 v(5.0f, 6.0f, 7.0f);
		v.Zero();

		bool passed = (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 Length
class TestVector3Length : public TestCase
{
public:
	TestVector3Length() : TestCase("Vector3 Length") {}

	bool Run() override
	{
		Vector3 v(1.0f, 2.0f, 2.0f);
		float len = v.Length();

		bool passed = Math::Abs(len - 3.0f) < 0.0001f;

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 Dot
class TestVector3Dot : public TestCase
{
public:
	TestVector3Dot() : TestCase("Vector3 Dot") {}

	bool Run() override
	{
		Vector3 v1(1.0f, 2.0f, 3.0f);
		Vector3 v2(4.0f, 5.0f, 6.0f);
		float dot = v1.Dot(v2);

		bool passed = Math::Abs(dot - 32.0f) < 0.0001f;  // 1*4 + 2*5 + 3*6

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 Cross
class TestVector3Cross : public TestCase
{
public:
	TestVector3Cross() : TestCase("Vector3 Cross") {}

	bool Run() override
	{
		Vector3 v1(1.0f, 0.0f, 0.0f);
		Vector3 v2(0.0f, 1.0f, 0.0f);
		Vector3 cross = v1.Cross(v2);

		bool passed = (cross.x == 0.0f && cross.y == 0.0f && cross.z == 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 Normalize
class TestVector3Normalize : public TestCase
{
public:
	TestVector3Normalize() : TestCase("Vector3 Normalize") {}

	bool Run() override
	{
		Vector3 v(1.0f, 2.0f, 2.0f);
		v.Normalize();

		bool passed = Math::Abs(v.Length() - 1.0f) < 0.0001f;

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 SafeNormalize
class TestVector3SafeNormalize : public TestCase
{
public:
	TestVector3SafeNormalize() : TestCase("Vector3 SafeNormalize") {}

	bool Run() override
	{
		Vector3 v(1.0f, 2.0f, 2.0f);
		v.SafeNormalize();

		bool passed = Math::Abs(v.Length() - 1.0f) < 0.0001f;

		// Test with zero vector
		Vector3 zero(0.0f, 0.0f, 0.0f);
		zero.SafeNormalize();
		passed = passed && (zero.x == 0.0f && zero.y == 0.0f && zero.z == 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 operators
class TestVector3Operators : public TestCase
{
public:
	TestVector3Operators() : TestCase("Vector3 operators") {}

	bool Run() override
	{
		Vector3 v1(1.0f, 2.0f, 3.0f);
		Vector3 v2(4.0f, 5.0f, 6.0f);

		Vector3 sum = v1 + v2;
		Vector3 diff = v2 - v1;
		Vector3 prod = v1 * v2;
		Vector3 scaled = v1 * 2.0f;

		bool passed = (sum.x == 5.0f && sum.y == 7.0f && sum.z == 9.0f);
		passed = passed && (diff.x == 3.0f && diff.y == 3.0f && diff.z == 3.0f);
		passed = passed && (prod.x == 4.0f && prod.y == 10.0f && prod.z == 18.0f);
		passed = passed && (scaled.x == 2.0f && scaled.y == 4.0f && scaled.z == 6.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 negation
class TestVector3Negation : public TestCase
{
public:
	TestVector3Negation() : TestCase("Vector3 negation") {}

	bool Run() override
	{
		Vector3 v(1.0f, 2.0f, 3.0f);
		Vector3 neg = -v;

		bool passed = (neg.x == -1.0f && neg.y == -2.0f && neg.z == -3.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 construction
class TestVector4Construction : public TestCase
{
public:
	TestVector4Construction() : TestCase("Vector4 construction") {}

	bool Run() override
	{
		Vector4 v1;
		Vector4 v2(1.0f, 2.0f, 3.0f, 4.0f);
		Vector4 v3(v2);

		bool passed = (v2.x == 1.0f && v2.y == 2.0f && v2.z == 3.0f && v2.w == 4.0f);
		passed = passed && (v3.x == 1.0f && v3.y == 2.0f && v3.z == 3.0f && v3.w == 4.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 Set
class TestVector4Set : public TestCase
{
public:
	TestVector4Set() : TestCase("Vector4 Set") {}

	bool Run() override
	{
		Vector4 v;
		v.Set(3.0f, 4.0f, 5.0f, 6.0f);

		bool passed = (v.x == 3.0f && v.y == 4.0f && v.z == 5.0f && v.w == 6.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 Zero
class TestVector4Zero : public TestCase
{
public:
	TestVector4Zero() : TestCase("Vector4 Zero") {}

	bool Run() override
	{
		Vector4 v(5.0f, 6.0f, 7.0f, 8.0f);
		v.Zero();

		bool passed = (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f && v.w == 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 Length
class TestVector4Length : public TestCase
{
public:
	TestVector4Length() : TestCase("Vector4 Length") {}

	bool Run() override
	{
		Vector4 v(1.0f, 2.0f, 2.0f, 0.0f);
		float len = v.Length();

		bool passed = Math::Abs(len - 3.0f) < 0.0001f;

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 Dot
class TestVector4Dot : public TestCase
{
public:
	TestVector4Dot() : TestCase("Vector4 Dot") {}

	bool Run() override
	{
		Vector4 v1(1.0f, 2.0f, 3.0f, 4.0f);
		Vector4 v2(5.0f, 6.0f, 7.0f, 8.0f);
		float dot = v1.Dot(v2);

		bool passed = Math::Abs(dot - 70.0f) < 0.0001f;  // 1*5 + 2*6 + 3*7 + 4*8

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 Normalize
class TestVector4Normalize : public TestCase
{
public:
	TestVector4Normalize() : TestCase("Vector4 Normalize") {}

	bool Run() override
	{
		Vector4 v(1.0f, 2.0f, 2.0f, 0.0f);
		v.Normalize();

		bool passed = Math::Abs(v.Length() - 1.0f) < 0.0001f;

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 operators
class TestVector4Operators : public TestCase
{
public:
	TestVector4Operators() : TestCase("Vector4 operators") {}

	bool Run() override
	{
		Vector4 v1(1.0f, 2.0f, 3.0f, 4.0f);
		Vector4 v2(5.0f, 6.0f, 7.0f, 8.0f);

		Vector4 sum = v1 + v2;
		Vector4 diff = v2 - v1;
		Vector4 prod = v1 * v2;
		Vector4 scaled = v1 * 2.0f;

		bool passed = (sum.x == 6.0f && sum.y == 8.0f && sum.z == 10.0f && sum.w == 12.0f);
		passed = passed && (diff.x == 4.0f && diff.y == 4.0f && diff.z == 4.0f && diff.w == 4.0f);
		passed = passed && (prod.x == 5.0f && prod.y == 12.0f && prod.z == 21.0f && prod.w == 32.0f);
		passed = passed && (scaled.x == 2.0f && scaled.y == 4.0f && scaled.z == 6.0f && scaled.w == 8.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 negation
class TestVector4Negation : public TestCase
{
public:
	TestVector4Negation() : TestCase("Vector4 negation") {}

	bool Run() override
	{
		Vector4 v(1.0f, 2.0f, 3.0f, 4.0f);
		Vector4 neg = -v;

		bool passed = (neg.x == -1.0f && neg.y == -2.0f && neg.z == -3.0f && neg.w == -4.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 add Vector3
class TestVector4AddVector3 : public TestCase
{
public:
	TestVector4AddVector3() : TestCase("Vector4 += Vector3") {}

	bool Run() override
	{
		Vector4 v4(1.0f, 2.0f, 3.0f, 4.0f);
		Vector3 v3(1.0f, 1.0f, 1.0f);
		v4 += v3;

		bool passed = (v4.x == 2.0f && v4.y == 3.0f && v4.z == 4.0f && v4.w == 4.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 subtract Vector3
class TestVector4SubVector3 : public TestCase
{
public:
	TestVector4SubVector3() : TestCase("Vector4 -= Vector3") {}

	bool Run() override
	{
		Vector4 v4(2.0f, 3.0f, 4.0f, 5.0f);
		Vector3 v3(1.0f, 1.0f, 1.0f);
		v4 -= v3;

		bool passed = (v4.x == 1.0f && v4.y == 2.0f && v4.z == 3.0f && v4.w == 5.0f);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class VectorExtendedTest : public Test
{
public:
	VectorExtendedTest() : Test("Core::Vector Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestVector2Construction());
		AddTest(*new TestVector2Set());
		AddTest(*new TestVector2Zero());
		AddTest(*new TestVector2Length());
		AddTest(*new TestVector2SquareLength());
		AddTest(*new TestVector2Dot());
		AddTest(*new TestVector2Normalize());
		AddTest(*new TestVector2Normalized());
		AddTest(*new TestVector2Operators());
		AddTest(*new TestVector2Negation());
		AddTest(*new TestVector3Construction());
		AddTest(*new TestVector3Set());
		AddTest(*new TestVector3Zero());
		AddTest(*new TestVector3Length());
		AddTest(*new TestVector3Dot());
		AddTest(*new TestVector3Cross());
		AddTest(*new TestVector3Normalize());
		AddTest(*new TestVector3SafeNormalize());
		AddTest(*new TestVector3Operators());
		AddTest(*new TestVector3Negation());
		AddTest(*new TestVector4Construction());
		AddTest(*new TestVector4Set());
		AddTest(*new TestVector4Zero());
		AddTest(*new TestVector4Length());
		AddTest(*new TestVector4Dot());
		AddTest(*new TestVector4Normalize());
		AddTest(*new TestVector4Operators());
		AddTest(*new TestVector4Negation());
		AddTest(*new TestVector4AddVector3());
		AddTest(*new TestVector4SubVector3());
	}
};

Test* GetVectorExtendedTest()
{
	static VectorExtendedTest test;
	return &test;
}
