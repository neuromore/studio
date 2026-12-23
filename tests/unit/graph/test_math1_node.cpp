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
#include <Engine/Graph/Math1Node.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Math1Node construction
class TestMath1NodeConstruction : public TestCase
{
public:
	TestMath1NodeConstruction() : TestCase("Math1Node construction") {}

	bool Run() override
	{
		Math1Node* node = new Math1Node(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node GetType
class TestMath1NodeGetType : public TestCase
{
public:
	TestMath1NodeGetType() : TestCase("Math1Node GetType") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		bool passed = (node.GetType() == Math1Node::TYPE_ID);
		passed = passed && (node.GetType() == 0x0006);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node GetReadableType
class TestMath1NodeGetReadableType : public TestCase
{
public:
	TestMath1NodeGetReadableType() : TestCase("Math1Node GetReadableType") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Function") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node GetTypeUuid
class TestMath1NodeGetTypeUuid : public TestCase
{
public:
	TestMath1NodeGetTypeUuid() : TestCase("Math1Node GetTypeUuid") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		// UUID should match static UUID
		passed = passed && (strcmp(uuid, Math1Node::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node GetRuleName
class TestMath1NodeGetRuleName : public TestCase
{
public:
	TestMath1NodeGetRuleName() : TestCase("Math1Node GetRuleName") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Math1") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node GetColor
class TestMath1NodeGetColor : public TestCase
{
public:
	TestMath1NodeGetColor() : TestCase("Math1Node GetColor") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		Color color = node.GetColor();
		// Should have some valid color (not pure black)
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node Clone
class TestMath1NodeClone : public TestCase
{
public:
	TestMath1NodeClone() : TestCase("Math1Node Clone") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == Math1Node::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node GetPaletteCategory
class TestMath1NodeGetPaletteCategory : public TestCase
{
public:
	TestMath1NodeGetPaletteCategory() : TestCase("Math1Node GetPaletteCategory") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		uint32 category = node.GetPaletteCategory();
		// Should be in CATEGORY_MATH (which should be a valid category, not CORE_INVALIDINDEX32)
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node static Uuid
class TestMath1NodeStaticUuid : public TestCase
{
public:
	TestMath1NodeStaticUuid() : TestCase("Math1Node static Uuid") {}

	bool Run() override
	{
		const char* uuid = Math1Node::Uuid();

		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node GetBaseType
class TestMath1NodeGetBaseType : public TestCase
{
public:
	TestMath1NodeGetBaseType() : TestCase("Math1Node GetBaseType") {}

	bool Run() override
	{
		Math1Node node(nullptr);

		// ProcessorNode should have NODE_TYPE as base type - inherits from Node with BASE_TYPE
		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class Math1NodeTest : public Test
{
public:
	Math1NodeTest() : Test("Graph::Math1Node Tests") {}

	void Setup() override
	{
		AddTest(*new TestMath1NodeConstruction());
		AddTest(*new TestMath1NodeGetType());
		AddTest(*new TestMath1NodeGetReadableType());
		AddTest(*new TestMath1NodeGetTypeUuid());
		AddTest(*new TestMath1NodeGetRuleName());
		AddTest(*new TestMath1NodeGetColor());
		AddTest(*new TestMath1NodeClone());
		AddTest(*new TestMath1NodeGetPaletteCategory());
		AddTest(*new TestMath1NodeStaticUuid());
		AddTest(*new TestMath1NodeGetBaseType());
	}
};

Test* GetMath1NodeTest()
{
	static Math1NodeTest test;
	return &test;
}
