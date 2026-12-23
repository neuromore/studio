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

// Test AABB with negative coordinates
class TestAABBNegativeCoordinates : public TestCase
{
public:
	TestAABBNegativeCoordinates() : TestCase("AABB negative coordinates") {}

	bool Run() override
	{
		Vector3 min(-10.0f, -20.0f, -30.0f);
		Vector3 max(-1.0f, -2.0f, -3.0f);

		AABB aabb(min, max);

		bool passed = (aabb.GetMin().x == -10.0f && aabb.GetMin().y == -20.0f && aabb.GetMin().z == -30.0f);
		passed = passed && (aabb.GetMax().x == -1.0f && aabb.GetMax().y == -2.0f && aabb.GetMax().z == -3.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB center with negative coordinates
class TestAABBCenterNegative : public TestCase
{
public:
	TestAABBCenterNegative() : TestCase("AABB center negative") {}

	bool Run() override
	{
		Vector3 min(-10.0f, -10.0f, -10.0f);
		Vector3 max(10.0f, 10.0f, 10.0f);

		AABB aabb(min, max);
		Vector3 center = aabb.GetCenter();

		bool passed = (Math::Abs(center.x - 0.0f) < 0.001f);
		passed = passed && (Math::Abs(center.y - 0.0f) < 0.001f);
		passed = passed && (Math::Abs(center.z - 0.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB with very small dimensions
class TestAABBVerySmall : public TestCase
{
public:
	TestAABBVerySmall() : TestCase("AABB very small dimensions") {}

	bool Run() override
	{
		Vector3 min(0.0f, 0.0f, 0.0f);
		Vector3 max(0.001f, 0.001f, 0.001f);

		AABB aabb(min, max);

		bool passed = (Math::Abs(aabb.GetWidth() - 0.001f) < 0.0001f);
		passed = passed && (Math::Abs(aabb.GetHeight() - 0.001f) < 0.0001f);
		passed = passed && (Math::Abs(aabb.GetDepth() - 0.001f) < 0.0001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB with very large dimensions
class TestAABBVeryLarge : public TestCase
{
public:
	TestAABBVeryLarge() : TestCase("AABB very large dimensions") {}

	bool Run() override
	{
		Vector3 min(-1000000.0f, -1000000.0f, -1000000.0f);
		Vector3 max(1000000.0f, 1000000.0f, 1000000.0f);

		AABB aabb(min, max);

		bool passed = (Math::Abs(aabb.GetWidth() - 2000000.0f) < 1.0f);
		passed = passed && (Math::Abs(aabb.GetHeight() - 2000000.0f) < 1.0f);
		passed = passed && (Math::Abs(aabb.GetDepth() - 2000000.0f) < 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB Add multiple points
class TestAABBAddMultiplePoints : public TestCase
{
public:
	TestAABBAddMultiplePoints() : TestCase("AABB Add multiple points") {}

	bool Run() override
	{
		AABB aabb;
		aabb.Init();

		aabb.Add(Vector3(0.0f, 0.0f, 0.0f));
		aabb.Add(Vector3(5.0f, 5.0f, 5.0f));
		aabb.Add(Vector3(-5.0f, 10.0f, 2.0f));
		aabb.Add(Vector3(3.0f, -10.0f, 15.0f));

		bool passed = (aabb.GetMin().x == -5.0f && aabb.GetMin().y == -10.0f && aabb.GetMin().z == 0.0f);
		passed = passed && (aabb.GetMax().x == 5.0f && aabb.GetMax().y == 10.0f && aabb.GetMax().z == 15.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB single point
class TestAABBSinglePoint : public TestCase
{
public:
	TestAABBSinglePoint() : TestCase("AABB single point") {}

	bool Run() override
	{
		AABB aabb;
		aabb.Init();
		aabb.Add(Vector3(5.0f, 5.0f, 5.0f));

		bool passed = (aabb.GetMin().x == 5.0f && aabb.GetMin().y == 5.0f && aabb.GetMin().z == 5.0f);
		passed = passed && (aabb.GetMax().x == 5.0f && aabb.GetMax().y == 5.0f && aabb.GetMax().z == 5.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB GetCenter single point
class TestAABBCenterSinglePoint : public TestCase
{
public:
	TestAABBCenterSinglePoint() : TestCase("AABB center single point") {}

	bool Run() override
	{
		AABB aabb;
		aabb.Init();
		aabb.Add(Vector3(5.0f, 5.0f, 5.0f));

		Vector3 center = aabb.GetCenter();

		bool passed = (Math::Abs(center.x - 5.0f) < 0.001f);
		passed = passed && (Math::Abs(center.y - 5.0f) < 0.001f);
		passed = passed && (Math::Abs(center.z - 5.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB GetExtents zero dimensions
class TestAABBExtentsZero : public TestCase
{
public:
	TestAABBExtentsZero() : TestCase("AABB extents zero dimensions") {}

	bool Run() override
	{
		AABB aabb;
		aabb.Init();
		aabb.Add(Vector3(5.0f, 5.0f, 5.0f));

		Vector3 extents = aabb.GetExtents();

		bool passed = (Math::Abs(extents.x - 0.0f) < 0.001f);
		passed = passed && (Math::Abs(extents.y - 0.0f) < 0.001f);
		passed = passed && (Math::Abs(extents.z - 0.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB asymmetric dimensions
class TestAABBAsymmetricDimensions : public TestCase
{
public:
	TestAABBAsymmetricDimensions() : TestCase("AABB asymmetric dimensions") {}

	bool Run() override
	{
		Vector3 min(0.0f, 0.0f, 0.0f);
		Vector3 max(1.0f, 10.0f, 100.0f);

		AABB aabb(min, max);

		bool passed = (Math::Abs(aabb.GetWidth() - 1.0f) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetHeight() - 10.0f) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetDepth() - 100.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB SetMin then verify
class TestAABBSetMinVerify : public TestCase
{
public:
	TestAABBSetMinVerify() : TestCase("AABB SetMin verify") {}

	bool Run() override
	{
		AABB aabb;
		aabb.SetMin(Vector3(1.0f, 2.0f, 3.0f));
		aabb.SetMax(Vector3(10.0f, 20.0f, 30.0f));

		aabb.SetMin(Vector3(-1.0f, -2.0f, -3.0f));

		bool passed = (aabb.GetMin().x == -1.0f && aabb.GetMin().y == -2.0f && aabb.GetMin().z == -3.0f);
		passed = passed && (aabb.GetMax().x == 10.0f && aabb.GetMax().y == 20.0f && aabb.GetMax().z == 30.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB SetMax then verify
class TestAABBSetMaxVerify : public TestCase
{
public:
	TestAABBSetMaxVerify() : TestCase("AABB SetMax verify") {}

	bool Run() override
	{
		AABB aabb;
		aabb.SetMin(Vector3(1.0f, 2.0f, 3.0f));
		aabb.SetMax(Vector3(10.0f, 20.0f, 30.0f));

		aabb.SetMax(Vector3(100.0f, 200.0f, 300.0f));

		bool passed = (aabb.GetMin().x == 1.0f && aabb.GetMin().y == 2.0f && aabb.GetMin().z == 3.0f);
		passed = passed && (aabb.GetMax().x == 100.0f && aabb.GetMax().y == 200.0f && aabb.GetMax().z == 300.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB Init resets validity
class TestAABBInitResetsValidity : public TestCase
{
public:
	TestAABBInitResetsValidity() : TestCase("AABB Init resets validity") {}

	bool Run() override
	{
		AABB aabb;
		aabb.Init();
		aabb.Add(Vector3(1.0f, 2.0f, 3.0f));

		bool wasValid = aabb.IsValid();

		aabb.Init();
		bool isNowValid = aabb.IsValid();

		bool passed = (wasValid == true && isNowValid == false);

		mPassed = passed;
		return passed;
	}
};

// Test AABB with fractional coordinates
class TestAABBFractionalCoordinates : public TestCase
{
public:
	TestAABBFractionalCoordinates() : TestCase("AABB fractional coordinates") {}

	bool Run() override
	{
		Vector3 min(0.1f, 0.2f, 0.3f);
		Vector3 max(0.5f, 0.7f, 0.9f);

		AABB aabb(min, max);
		Vector3 center = aabb.GetCenter();

		bool passed = (Math::Abs(center.x - 0.3f) < 0.001f);
		passed = passed && (Math::Abs(center.y - 0.45f) < 0.001f);
		passed = passed && (Math::Abs(center.z - 0.6f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB unit cube
class TestAABBUnitCube : public TestCase
{
public:
	TestAABBUnitCube() : TestCase("AABB unit cube") {}

	bool Run() override
	{
		Vector3 min(0.0f, 0.0f, 0.0f);
		Vector3 max(1.0f, 1.0f, 1.0f);

		AABB aabb(min, max);

		bool passed = (Math::Abs(aabb.GetWidth() - 1.0f) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetHeight() - 1.0f) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetDepth() - 1.0f) < 0.001f);

		Vector3 center = aabb.GetCenter();
		passed = passed && (Math::Abs(center.x - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(center.y - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(center.z - 0.5f) < 0.001f);

		Vector3 extents = aabb.GetExtents();
		passed = passed && (Math::Abs(extents.x - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(extents.y - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(extents.z - 0.5f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB centered at origin
class TestAABBCenteredAtOrigin : public TestCase
{
public:
	TestAABBCenteredAtOrigin() : TestCase("AABB centered at origin") {}

	bool Run() override
	{
		Vector3 min(-5.0f, -5.0f, -5.0f);
		Vector3 max(5.0f, 5.0f, 5.0f);

		AABB aabb(min, max);
		Vector3 center = aabb.GetCenter();

		bool passed = (Math::Abs(center.x) < 0.001f);
		passed = passed && (Math::Abs(center.y) < 0.001f);
		passed = passed && (Math::Abs(center.z) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB collinear points
class TestAABBCollinearPoints : public TestCase
{
public:
	TestAABBCollinearPoints() : TestCase("AABB collinear points") {}

	bool Run() override
	{
		AABB aabb;
		aabb.Init();
		aabb.Add(Vector3(0.0f, 0.0f, 0.0f));
		aabb.Add(Vector3(5.0f, 0.0f, 0.0f));
		aabb.Add(Vector3(10.0f, 0.0f, 0.0f));

		bool passed = (aabb.GetMin().y == 0.0f && aabb.GetMax().y == 0.0f);
		passed = passed && (aabb.GetMin().z == 0.0f && aabb.GetMax().z == 0.0f);
		passed = passed && (Math::Abs(aabb.GetWidth() - 10.0f) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetHeight()) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetDepth()) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB coplanar points
class TestAABBCoplanarPoints : public TestCase
{
public:
	TestAABBCoplanarPoints() : TestCase("AABB coplanar points") {}

	bool Run() override
	{
		AABB aabb;
		aabb.Init();
		aabb.Add(Vector3(0.0f, 0.0f, 0.0f));
		aabb.Add(Vector3(5.0f, 0.0f, 0.0f));
		aabb.Add(Vector3(0.0f, 5.0f, 0.0f));
		aabb.Add(Vector3(5.0f, 5.0f, 0.0f));

		bool passed = (aabb.GetMin().z == 0.0f && aabb.GetMax().z == 0.0f);
		passed = passed && (Math::Abs(aabb.GetWidth() - 5.0f) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetHeight() - 5.0f) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetDepth()) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB at origin
class TestAABBAtOrigin : public TestCase
{
public:
	TestAABBAtOrigin() : TestCase("AABB at origin") {}

	bool Run() override
	{
		AABB aabb;
		aabb.Init();
		aabb.Add(Vector3(0.0f, 0.0f, 0.0f));

		bool passed = aabb.IsValid();
		passed = passed && (Math::Abs(aabb.GetCenter().x) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetCenter().y) < 0.001f);
		passed = passed && (Math::Abs(aabb.GetCenter().z) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB extents for asymmetric box
class TestAABBExtentsAsymmetric : public TestCase
{
public:
	TestAABBExtentsAsymmetric() : TestCase("AABB extents asymmetric") {}

	bool Run() override
	{
		Vector3 min(0.0f, 0.0f, 0.0f);
		Vector3 max(2.0f, 4.0f, 8.0f);

		AABB aabb(min, max);
		Vector3 extents = aabb.GetExtents();

		bool passed = (Math::Abs(extents.x - 1.0f) < 0.001f);
		passed = passed && (Math::Abs(extents.y - 2.0f) < 0.001f);
		passed = passed && (Math::Abs(extents.z - 4.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test AABB multiple init calls
class TestAABBMultipleInit : public TestCase
{
public:
	TestAABBMultipleInit() : TestCase("AABB multiple init calls") {}

	bool Run() override
	{
		AABB aabb;

		bool passed = true;
		for (int i = 0; i < 10; i++)
		{
			aabb.Init();
			aabb.Add(Vector3((float)i, (float)i, (float)i));
			passed = passed && aabb.IsValid();
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AABBExtendedTest : public Test
{
public:
	AABBExtendedTest() : Test("Core::AABB Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestAABBNegativeCoordinates());
		AddTest(*new TestAABBCenterNegative());
		AddTest(*new TestAABBVerySmall());
		AddTest(*new TestAABBVeryLarge());
		AddTest(*new TestAABBAddMultiplePoints());
		AddTest(*new TestAABBSinglePoint());
		AddTest(*new TestAABBCenterSinglePoint());
		AddTest(*new TestAABBExtentsZero());
		AddTest(*new TestAABBAsymmetricDimensions());
		AddTest(*new TestAABBSetMinVerify());
		AddTest(*new TestAABBSetMaxVerify());
		AddTest(*new TestAABBInitResetsValidity());
		AddTest(*new TestAABBFractionalCoordinates());
		AddTest(*new TestAABBUnitCube());
		AddTest(*new TestAABBCenteredAtOrigin());
		AddTest(*new TestAABBCollinearPoints());
		AddTest(*new TestAABBCoplanarPoints());
		AddTest(*new TestAABBAtOrigin());
		AddTest(*new TestAABBExtentsAsymmetric());
		AddTest(*new TestAABBMultipleInit());
	}
};

Test* GetAABBExtendedTest()
{
	static AABBExtendedTest test;
	return &test;
}
