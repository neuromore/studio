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
#include <Engine/Graph/Math2Node.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Math2Node construction
class TestMath2NodeConstruction : public TestCase
{
public:
	TestMath2NodeConstruction() : TestCase("Math2Node construction") {}

	bool Run() override
	{
		Math2Node* node = new Math2Node(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node GetType
class TestMath2NodeGetType : public TestCase
{
public:
	TestMath2NodeGetType() : TestCase("Math2Node GetType") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		bool passed = (node.GetType() == Math2Node::TYPE_ID);
		passed = passed && (node.GetType() == 0x0024);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node GetReadableType
class TestMath2NodeGetReadableType : public TestCase
{
public:
	TestMath2NodeGetReadableType() : TestCase("Math2Node GetReadableType") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Operation") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node GetTypeUuid
class TestMath2NodeGetTypeUuid : public TestCase
{
public:
	TestMath2NodeGetTypeUuid() : TestCase("Math2Node GetTypeUuid") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		// UUID should match static UUID
		passed = passed && (strcmp(uuid, Math2Node::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node GetRuleName
class TestMath2NodeGetRuleName : public TestCase
{
public:
	TestMath2NodeGetRuleName() : TestCase("Math2Node GetRuleName") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Math2") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node GetColor
class TestMath2NodeGetColor : public TestCase
{
public:
	TestMath2NodeGetColor() : TestCase("Math2Node GetColor") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		Color color = node.GetColor();
		// Should have some valid color
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node Clone
class TestMath2NodeClone : public TestCase
{
public:
	TestMath2NodeClone() : TestCase("Math2Node Clone") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == Math2Node::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node GetPaletteCategory
class TestMath2NodeGetPaletteCategory : public TestCase
{
public:
	TestMath2NodeGetPaletteCategory() : TestCase("Math2Node GetPaletteCategory") {}

	bool Run() override
	{
		Math2Node node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node static Uuid
class TestMath2NodeStaticUuid : public TestCase
{
public:
	TestMath2NodeStaticUuid() : TestCase("Math2Node static Uuid") {}

	bool Run() override
	{
		const char* uuid = Math2Node::Uuid();

		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test Math2Node input port constants
class TestMath2NodeInputPortConstants : public TestCase
{
public:
	TestMath2NodeInputPortConstants() : TestCase("Math2Node input port constants") {}

	bool Run() override
	{
		// Verify the input port constants are defined correctly
		bool passed = (Math2Node::INPUTPORT_X == 0);
		passed = passed && (Math2Node::INPUTPORT_Y == 1);
		passed = passed && (Math2Node::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class Math2NodeTest : public Test
{
public:
	Math2NodeTest() : Test("Graph::Math2Node Tests") {}

	void Setup() override
	{
		AddTest(*new TestMath2NodeConstruction());
		AddTest(*new TestMath2NodeGetType());
		AddTest(*new TestMath2NodeGetReadableType());
		AddTest(*new TestMath2NodeGetTypeUuid());
		AddTest(*new TestMath2NodeGetRuleName());
		AddTest(*new TestMath2NodeGetColor());
		AddTest(*new TestMath2NodeClone());
		AddTest(*new TestMath2NodeGetPaletteCategory());
		AddTest(*new TestMath2NodeStaticUuid());
		AddTest(*new TestMath2NodeInputPortConstants());
	}
};

Test* GetMath2NodeTest()
{
	static Math2NodeTest test;
	return &test;
}
