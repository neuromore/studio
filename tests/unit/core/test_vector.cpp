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
		Vector2 v1;  // Default
		Vector2 v2(1.0f, 2.0f);
		Vector2 v3(v2);  // Copy

		bool passed = (v2.x == 1.0f && v2.y == 2.0f);
		passed = passed && (v3.x == 1.0f && v3.y == 2.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector2 operations
class TestVector2Operations : public TestCase
{
public:
	TestVector2Operations() : TestCase("Vector2 operations") {}

	bool Run() override
	{
		Vector2 v1(3.0f, 4.0f);

		bool passed = (Math::Abs(v1.Length() - 5.0f) < 0.001f);
		passed = passed && (Math::Abs(v1.SquareLength() - 25.0f) < 0.001f);

		Vector2 v2(1.0f, 0.0f);
		passed = passed && (Math::Abs(v1.Dot(v2) - 3.0f) < 0.001f);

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
		bool passed = (sum.x == 4.0f && sum.y == 6.0f);

		Vector2 diff = v2 - v1;
		passed = passed && (diff.x == 2.0f && diff.y == 2.0f);

		Vector2 scaled = v1 * 2.0f;
		passed = passed && (scaled.x == 2.0f && scaled.y == 4.0f);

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
		Vector3 v1;  // Default
		Vector3 v2(1.0f, 2.0f, 3.0f);
		Vector3 v3(v2);  // Copy

		bool passed = (v2.x == 1.0f && v2.y == 2.0f && v2.z == 3.0f);
		passed = passed && (v3.x == 1.0f && v3.y == 2.0f && v3.z == 3.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 operations
class TestVector3Operations : public TestCase
{
public:
	TestVector3Operations() : TestCase("Vector3 operations") {}

	bool Run() override
	{
		Vector3 v1(1.0f, 2.0f, 2.0f);

		bool passed = (Math::Abs(v1.Length() - 3.0f) < 0.001f);
		passed = passed && (Math::Abs(v1.SquareLength() - 9.0f) < 0.001f);

		Vector3 v2(1.0f, 0.0f, 0.0f);
		passed = passed && (Math::Abs(v1.Dot(v2) - 1.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 cross product
class TestVector3CrossProduct : public TestCase
{
public:
	TestVector3CrossProduct() : TestCase("Vector3 cross product") {}

	bool Run() override
	{
		Vector3 v1(1.0f, 0.0f, 0.0f);
		Vector3 v2(0.0f, 1.0f, 0.0f);

		Vector3 cross = v1.Cross(v2);

		bool passed = (Math::Abs(cross.x - 0.0f) < 0.001f);
		passed = passed && (Math::Abs(cross.y - 0.0f) < 0.001f);
		passed = passed && (Math::Abs(cross.z - 1.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector3 normalization
class TestVector3Normalize : public TestCase
{
public:
	TestVector3Normalize() : TestCase("Vector3 normalization") {}

	bool Run() override
	{
		Vector3 v(3.0f, 0.0f, 4.0f);
		Vector3 normalized = v.Normalized();

		bool passed = (Math::Abs(normalized.Length() - 1.0f) < 0.001f);
		passed = passed && (Math::Abs(normalized.x - 0.6f) < 0.001f);
		passed = passed && (Math::Abs(normalized.z - 0.8f) < 0.001f);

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
		Vector4 v1;  // Default
		Vector4 v2(1.0f, 2.0f, 3.0f, 4.0f);
		Vector4 v3(v2);  // Copy

		bool passed = (v2.x == 1.0f && v2.y == 2.0f && v2.z == 3.0f && v2.w == 4.0f);
		passed = passed && (v3.x == 1.0f && v3.y == 2.0f && v3.z == 3.0f && v3.w == 4.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Vector4 operations
class TestVector4Operations : public TestCase
{
public:
	TestVector4Operations() : TestCase("Vector4 operations") {}

	bool Run() override
	{
		Vector4 v1(1.0f, 2.0f, 2.0f, 0.0f);

		bool passed = (Math::Abs(v1.Length() - 3.0f) < 0.001f);
		passed = passed && (Math::Abs(v1.SquareLength() - 9.0f) < 0.001f);

		Vector4 v2(1.0f, 0.0f, 0.0f, 0.0f);
		passed = passed && (Math::Abs(v1.Dot(v2) - 1.0f) < 0.001f);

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
		Vector2 v(5.0f, 10.0f);
		v.Zero();

		bool passed = (v.x == 0.0f && v.y == 0.0f);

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
		Vector3 v(5.0f, 10.0f, 15.0f);
		v.Zero();

		bool passed = (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class VectorTest : public Test
{
public:
	VectorTest() : Test("Core::Vector Tests") {}

	void Setup() override
	{
		AddTest(*new TestVector2Construction());
		AddTest(*new TestVector2Operations());
		AddTest(*new TestVector2Operators());
		AddTest(*new TestVector3Construction());
		AddTest(*new TestVector3Operations());
		AddTest(*new TestVector3CrossProduct());
		AddTest(*new TestVector3Normalize());
		AddTest(*new TestVector4Construction());
		AddTest(*new TestVector4Operations());
		AddTest(*new TestVector2Zero());
		AddTest(*new TestVector3Zero());
	}
};

Test* GetVectorTest()
{
	static VectorTest test;
	return &test;
}
