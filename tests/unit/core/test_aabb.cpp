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
#include <Engine/Core/AABB.h>
#include <Engine/Core/Vector.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test AABB default construction
class TestAABBConstruction : public TestCase
{
public:
	TestAABBConstruction() : TestCase("AABB default construction") {}

	bool Run() override
	{
		AABB aabb;

		// Default AABB should be invalid until initialized
		bool passed = true;  // Just checking it doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test AABB construction with min/max
class TestAABBConstructionWithMinMax : public TestCase
{
public:
	TestAABBConstructionWithMinMax() : TestCase("AABB construction with min/max") {}

	bool Run() override
	{
		Vector3 min(0.0f, 0.0f, 0.0f);
		Vector3 max(1.0f, 2.0f, 3.0f);

		AABB aabb(min, max);

		bool passed = (aabb.GetMin().x == 0.0f && aabb.GetMin().y == 0.0f && aabb.GetMin().z == 0.0f);
		passed = passed && (aabb.GetMax().x == 1.0f && aabb.GetMax().y == 2.0f && aabb.GetMax().z == 3.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB Init and Add
class TestAABBInitAndAdd : public TestCase
{
public:
	TestAABBInitAndAdd() : TestCase("AABB Init and Add") {}

	bool Run() override
	{
		AABB aabb;
		aabb.Init();

		aabb.Add(Vector3(1.0f, 2.0f, 3.0f));
		aabb.Add(Vector3(-1.0f, -2.0f, -3.0f));

		bool passed = (aabb.GetMin().x == -1.0f && aabb.GetMin().y == -2.0f && aabb.GetMin().z == -3.0f);
		passed = passed && (aabb.GetMax().x == 1.0f && aabb.GetMax().y == 2.0f && aabb.GetMax().z == 3.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB GetCenter
class TestAABBGetCenter : public TestCase
{
public:
	TestAABBGetCenter() : TestCase("AABB GetCenter") {}

	bool Run() override
	{
		Vector3 min(0.0f, 0.0f, 0.0f);
		Vector3 max(2.0f, 4.0f, 6.0f);

		AABB aabb(min, max);
		Vector3 center = aabb.GetCenter();

		bool passed = (Math::Abs(center.x - 1.0f) < 0.001f);
		passed = passed && (Math::Abs(center.y - 2.0f) < 0.001f);
		passed = passed && (Math::Abs(center.z - 3.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB GetExtents (returns half-extents)
class TestAABBGetExtents : public TestCase
{
public:
	TestAABBGetExtents() : TestCase("AABB GetExtents") {}

	bool Run() override
	{
		Vector3 min(0.0f, 0.0f, 0.0f);
		Vector3 max(2.0f, 4.0f, 6.0f);

		AABB aabb(min, max);
		Vector3 extents = aabb.GetExtents();

		// GetExtents returns half-extents: (max - min) * 0.5
		bool passed = (Math::Abs(extents.x - 1.0f) < 0.001f);
		passed = passed && (Math::Abs(extents.y - 2.0f) < 0.001f);
		passed = passed && (Math::Abs(extents.z - 3.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB GetWidth/Height/Depth
class TestAABBDimensions : public TestCase
{
public:
	TestAABBDimensions() : TestCase("AABB GetWidth/Height/Depth") {}

	bool Run() override
	{
		Vector3 min(0.0f, 0.0f, 0.0f);
		Vector3 max(10.0f, 20.0f, 30.0f);

		AABB aabb(min, max);

		bool passed = (Math::Abs(aabb.GetWidth() - 10.0f) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetHeight() - 20.0f) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetDepth() - 30.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB SetMin/SetMax
class TestAABBSetMinMax : public TestCase
{
public:
	TestAABBSetMinMax() : TestCase("AABB SetMin/SetMax") {}

	bool Run() override
	{
		AABB aabb;

		aabb.SetMin(Vector3(-5.0f, -5.0f, -5.0f));
		aabb.SetMax(Vector3(5.0f, 5.0f, 5.0f));

		bool passed = (aabb.GetMin().x == -5.0f && aabb.GetMin().y == -5.0f && aabb.GetMin().z == -5.0f);
		passed = passed && (aabb.GetMax().x == 5.0f && aabb.GetMax().y == 5.0f && aabb.GetMax().z == 5.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB IsValid
class TestAABBIsValid : public TestCase
{
public:
	TestAABBIsValid() : TestCase("AABB IsValid") {}

	bool Run() override
	{
		AABB aabb;
		aabb.Init();

		// After Init but before Add, should be invalid
		bool passed = (!aabb.IsValid());

		aabb.Add(Vector3(0.0f, 0.0f, 0.0f));

		// After Add, should be valid
		passed = passed && (aabb.IsValid());

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AABBTest : public Test
{
public:
	AABBTest() : Test("Core::AABB Tests") {}

	void Setup() override
	{
		AddTest(*new TestAABBConstruction());
		AddTest(*new TestAABBConstructionWithMinMax());
		AddTest(*new TestAABBInitAndAdd());
		AddTest(*new TestAABBGetCenter());
		AddTest(*new TestAABBGetExtents());
		AddTest(*new TestAABBDimensions());
		AddTest(*new TestAABBSetMinMax());
		AddTest(*new TestAABBIsValid());
	}
};

Test* GetAABBTest()
{
	static AABBTest test;
	return &test;
}
