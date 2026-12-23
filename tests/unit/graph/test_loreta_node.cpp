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
#include <Engine/Graph/LoretaNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test LoretaNode construction
class TestLoretaNodeConstruction : public TestCase
{
public:
	TestLoretaNodeConstruction() : TestCase("LoretaNode construction") {}

	bool Run() override
	{
		LoretaNode* node = new LoretaNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode GetType
class TestLoretaNodeGetType : public TestCase
{
public:
	TestLoretaNodeGetType() : TestCase("LoretaNode GetType") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		bool passed = (node.GetType() == LoretaNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0034);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode GetReadableType
class TestLoretaNodeGetReadableType : public TestCase
{
public:
	TestLoretaNodeGetReadableType() : TestCase("LoretaNode GetReadableType") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "sLORETA") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode GetTypeUuid
class TestLoretaNodeGetTypeUuid : public TestCase
{
public:
	TestLoretaNodeGetTypeUuid() : TestCase("LoretaNode GetTypeUuid") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, LoretaNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode GetRuleName
class TestLoretaNodeGetRuleName : public TestCase
{
public:
	TestLoretaNodeGetRuleName() : TestCase("LoretaNode GetRuleName") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Loreta") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode GetColor
class TestLoretaNodeGetColor : public TestCase
{
public:
	TestLoretaNodeGetColor() : TestCase("LoretaNode GetColor") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode Clone
class TestLoretaNodeClone : public TestCase
{
public:
	TestLoretaNodeClone() : TestCase("LoretaNode Clone") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == LoretaNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode port constants
class TestLoretaNodePortConstants : public TestCase
{
public:
	TestLoretaNodePortConstants() : TestCase("LoretaNode port constants") {}

	bool Run() override
	{
		bool passed = (LoretaNode::INPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode GetPaletteCategory
class TestLoretaNodeGetPaletteCategory : public TestCase
{
public:
	TestLoretaNodeGetPaletteCategory() : TestCase("LoretaNode GetPaletteCategory") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class LoretaNodeTest : public Test
{
public:
	LoretaNodeTest() : Test("Graph::LoretaNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestLoretaNodeConstruction());
		AddTest(*new TestLoretaNodeGetType());
		AddTest(*new TestLoretaNodeGetReadableType());
		AddTest(*new TestLoretaNodeGetTypeUuid());
		AddTest(*new TestLoretaNodeGetRuleName());
		AddTest(*new TestLoretaNodeGetColor());
		AddTest(*new TestLoretaNodeClone());
		AddTest(*new TestLoretaNodePortConstants());
		AddTest(*new TestLoretaNodeGetPaletteCategory());
	}
};

Test* GetLoretaNodeTest()
{
	static LoretaNodeTest test;
	return &test;
}
