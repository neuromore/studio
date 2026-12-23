/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Vector operations tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Vector.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Vector2 creation
class TestVector2Create : public TestCase
{
public:
	TestVector2Create() : TestCase("Vector2 creation") {}

	bool Run() override
	{
		Vector2 v(3.0f, 4.0f);
		bool passed = (std::fabs(v.x - 3.0f) < 0.001f);
		passed = passed && (std::fabs(v.y - 4.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Vector2 length
class TestVector2Length : public TestCase
{
public:
	TestVector2Length() : TestCase("Vector2 length") {}

	bool Run() override
	{
		Vector2 v(3.0f, 4.0f);
		float len = v.Length();
		bool passed = (std::fabs(len - 5.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Vector2 addition
class TestVector2Addition : public TestCase
{
public:
	TestVector2Addition() : TestCase("Vector2 addition") {}

	bool Run() override
	{
		Vector2 v1(1.0f, 2.0f);
		Vector2 v2(3.0f, 4.0f);
		Vector2 result = v1 + v2;

		bool passed = (std::fabs(result.x - 4.0f) < 0.001f);
		passed = passed && (std::fabs(result.y - 6.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Vector2 subtraction
class TestVector2Subtraction : public TestCase
{
public:
	TestVector2Subtraction() : TestCase("Vector2 subtraction") {}

	bool Run() override
	{
		Vector2 v1(5.0f, 7.0f);
		Vector2 v2(2.0f, 3.0f);
		Vector2 result = v1 - v2;

		bool passed = (std::fabs(result.x - 3.0f) < 0.001f);
		passed = passed && (std::fabs(result.y - 4.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Vector2 scalar multiply
class TestVector2ScalarMul : public TestCase
{
public:
	TestVector2ScalarMul() : TestCase("Vector2 scalar multiply") {}

	bool Run() override
	{
		Vector2 v(2.0f, 3.0f);
		Vector2 result = v * 2.0f;

		bool passed = (std::fabs(result.x - 4.0f) < 0.001f);
		passed = passed && (std::fabs(result.y - 6.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Vector2 normalize
class TestVector2Normalize : public TestCase
{
public:
	TestVector2Normalize() : TestCase("Vector2 normalize") {}

	bool Run() override
	{
		Vector2 v(3.0f, 4.0f);
		Vector2 normalized = v.Normalized();

		float len = normalized.Length();
		bool passed = (std::fabs(len - 1.0f) < 0.01f);
		mPassed = passed;
		return passed;
	}
};

// Test Vector3 creation
class TestVector3Create : public TestCase
{
public:
	TestVector3Create() : TestCase("Vector3 creation") {}

	bool Run() override
	{
		Vector3 v(1.0f, 2.0f, 3.0f);
		bool passed = (std::fabs(v.x - 1.0f) < 0.001f);
		passed = passed && (std::fabs(v.y - 2.0f) < 0.001f);
		passed = passed && (std::fabs(v.z - 3.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Vector3 length
class TestVector3Length : public TestCase
{
public:
	TestVector3Length() : TestCase("Vector3 length") {}

	bool Run() override
	{
		Vector3 v(1.0f, 2.0f, 2.0f);
		float len = v.Length();
		bool passed = (std::fabs(len - 3.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Vector3 dot product
class TestVector3Dot : public TestCase
{
public:
	TestVector3Dot() : TestCase("Vector3 dot product") {}

	bool Run() override
	{
		Vector3 v1(1.0f, 0.0f, 0.0f);
		Vector3 v2(0.0f, 1.0f, 0.0f);

		float dot = v1.Dot(v2);
		bool passed = (std::fabs(dot) < 0.001f);  // Perpendicular = 0
		mPassed = passed;
		return passed;
	}
};

// Test Vector3 cross product
class TestVector3Cross : public TestCase
{
public:
	TestVector3Cross() : TestCase("Vector3 cross product") {}

	bool Run() override
	{
		Vector3 v1(1.0f, 0.0f, 0.0f);
		Vector3 v2(0.0f, 1.0f, 0.0f);

		Vector3 cross = v1.Cross(v2);
		bool passed = (std::fabs(cross.z - 1.0f) < 0.001f);
		mPassed = passed;
		return passed;
	}
};

// Test Vector3 normalize
class TestVector3Normalize : public TestCase
{
public:
	TestVector3Normalize() : TestCase("Vector3 normalize") {}

	bool Run() override
	{
		Vector3 v(1.0f, 2.0f, 2.0f);
		Vector3 normalized = v.Normalized();

		float len = normalized.Length();
		bool passed = (std::fabs(len - 1.0f) < 0.01f);
		mPassed = passed;
		return passed;
	}
};

// Test Vector3 zero
class TestVector3Zero : public TestCase
{
public:
	TestVector3Zero() : TestCase("Vector3 zero") {}

	bool Run() override
	{
		Vector3 v;
		v.Zero();

		bool passed = (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class VectorOperationsTest : public Test
{
public:
	VectorOperationsTest() : Test("Core::Vector Operations") {}

	void Setup() override
	{
		AddTest(*new TestVector2Create());
		AddTest(*new TestVector2Length());
		AddTest(*new TestVector2Addition());
		AddTest(*new TestVector2Subtraction());
		AddTest(*new TestVector2ScalarMul());
		AddTest(*new TestVector2Normalize());
		AddTest(*new TestVector3Create());
		AddTest(*new TestVector3Length());
		AddTest(*new TestVector3Dot());
		AddTest(*new TestVector3Cross());
		AddTest(*new TestVector3Normalize());
		AddTest(*new TestVector3Zero());
	}
};

Test* GetVectorOperationsTest()
{
	static VectorOperationsTest test;
	return &test;
}
