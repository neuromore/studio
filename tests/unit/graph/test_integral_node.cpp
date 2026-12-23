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
#include <Engine/Graph/IntegralNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test IntegralNode construction
class TestIntegralNodeConstruction : public TestCase
{
public:
	TestIntegralNodeConstruction() : TestCase("IntegralNode construction") {}

	bool Run() override
	{
		IntegralNode* node = new IntegralNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode GetType
class TestIntegralNodeGetType : public TestCase
{
public:
	TestIntegralNodeGetType() : TestCase("IntegralNode GetType") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		bool passed = (node.GetType() == IntegralNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0053);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode GetReadableType
class TestIntegralNodeGetReadableType : public TestCase
{
public:
	TestIntegralNodeGetReadableType() : TestCase("IntegralNode GetReadableType") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Integral") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode GetTypeUuid
class TestIntegralNodeGetTypeUuid : public TestCase
{
public:
	TestIntegralNodeGetTypeUuid() : TestCase("IntegralNode GetTypeUuid") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, IntegralNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode GetRuleName
class TestIntegralNodeGetRuleName : public TestCase
{
public:
	TestIntegralNodeGetRuleName() : TestCase("IntegralNode GetRuleName") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Integral") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode GetColor
class TestIntegralNodeGetColor : public TestCase
{
public:
	TestIntegralNodeGetColor() : TestCase("IntegralNode GetColor") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode Clone
class TestIntegralNodeClone : public TestCase
{
public:
	TestIntegralNodeClone() : TestCase("IntegralNode Clone") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == IntegralNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode port constants
class TestIntegralNodePortConstants : public TestCase
{
public:
	TestIntegralNodePortConstants() : TestCase("IntegralNode port constants") {}

	bool Run() override
	{
		bool passed = (IntegralNode::INPUTPORT_VALUE == 0);
		passed = passed && (IntegralNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode GetPaletteCategory
class TestIntegralNodeGetPaletteCategory : public TestCase
{
public:
	TestIntegralNodeGetPaletteCategory() : TestCase("IntegralNode GetPaletteCategory") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode static Uuid
class TestIntegralNodeStaticUuid : public TestCase
{
public:
	TestIntegralNodeStaticUuid() : TestCase("IntegralNode static Uuid") {}

	bool Run() override
	{
		const char* uuid = IntegralNode::Uuid();

		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class IntegralNodeTest : public Test
{
public:
	IntegralNodeTest() : Test("Graph::IntegralNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestIntegralNodeConstruction());
		AddTest(*new TestIntegralNodeGetType());
		AddTest(*new TestIntegralNodeGetReadableType());
		AddTest(*new TestIntegralNodeGetTypeUuid());
		AddTest(*new TestIntegralNodeGetRuleName());
		AddTest(*new TestIntegralNodeGetColor());
		AddTest(*new TestIntegralNodeClone());
		AddTest(*new TestIntegralNodePortConstants());
		AddTest(*new TestIntegralNodeGetPaletteCategory());
		AddTest(*new TestIntegralNodeStaticUuid());
	}
};

Test* GetIntegralNodeTest()
{
	static IntegralNodeTest test;
	return &test;
}
