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
#include <Engine/Graph/CompareNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test CompareNode construction
class TestCompareNodeConstruction : public TestCase
{
public:
	TestCompareNodeConstruction() : TestCase("CompareNode construction") {}

	bool Run() override
	{
		CompareNode* node = new CompareNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode GetType
class TestCompareNodeGetType : public TestCase
{
public:
	TestCompareNodeGetType() : TestCase("CompareNode GetType") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		bool passed = (node.GetType() == CompareNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0005);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode GetReadableType
class TestCompareNodeGetReadableType : public TestCase
{
public:
	TestCompareNodeGetReadableType() : TestCase("CompareNode GetReadableType") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Compare") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode GetTypeUuid
class TestCompareNodeGetTypeUuid : public TestCase
{
public:
	TestCompareNodeGetTypeUuid() : TestCase("CompareNode GetTypeUuid") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, CompareNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode GetRuleName
class TestCompareNodeGetRuleName : public TestCase
{
public:
	TestCompareNodeGetRuleName() : TestCase("CompareNode GetRuleName") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Compare") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode GetColor
class TestCompareNodeGetColor : public TestCase
{
public:
	TestCompareNodeGetColor() : TestCase("CompareNode GetColor") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode Clone
class TestCompareNodeClone : public TestCase
{
public:
	TestCompareNodeClone() : TestCase("CompareNode Clone") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == CompareNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode input port constants
class TestCompareNodeInputPorts : public TestCase
{
public:
	TestCompareNodeInputPorts() : TestCase("CompareNode input port constants") {}

	bool Run() override
	{
		bool passed = (CompareNode::INPUTPORT_X == 0);
		passed = passed && (CompareNode::INPUTPORT_Y == 1);
		passed = passed && (CompareNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode static Uuid
class TestCompareNodeStaticUuid : public TestCase
{
public:
	TestCompareNodeStaticUuid() : TestCase("CompareNode static Uuid") {}

	bool Run() override
	{
		const char* uuid = CompareNode::Uuid();

		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode GetPaletteCategory
class TestCompareNodeGetPaletteCategory : public TestCase
{
public:
	TestCompareNodeGetPaletteCategory() : TestCase("CompareNode GetPaletteCategory") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CompareNodeTest : public Test
{
public:
	CompareNodeTest() : Test("Graph::CompareNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestCompareNodeConstruction());
		AddTest(*new TestCompareNodeGetType());
		AddTest(*new TestCompareNodeGetReadableType());
		AddTest(*new TestCompareNodeGetTypeUuid());
		AddTest(*new TestCompareNodeGetRuleName());
		AddTest(*new TestCompareNodeGetColor());
		AddTest(*new TestCompareNodeClone());
		AddTest(*new TestCompareNodeInputPorts());
		AddTest(*new TestCompareNodeStaticUuid());
		AddTest(*new TestCompareNodeGetPaletteCategory());
	}
};

Test* GetCompareNodeTest()
{
	static CompareNodeTest test;
	return &test;
}
