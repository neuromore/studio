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
#include <Engine/Graph/MultiParameterNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test MultiParameterNode construction
class TestMultiParameterNodeConstruction : public TestCase
{
public:
	TestMultiParameterNodeConstruction() : TestCase("MultiParameterNode construction") {}

	bool Run() override
	{
		MultiParameterNode* node = new MultiParameterNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode GetType
class TestMultiParameterNodeGetType : public TestCase
{
public:
	TestMultiParameterNodeGetType() : TestCase("MultiParameterNode GetType") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		bool passed = (node.GetType() == MultiParameterNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0049);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode GetReadableType
class TestMultiParameterNodeGetReadableType : public TestCase
{
public:
	TestMultiParameterNodeGetReadableType() : TestCase("MultiParameterNode GetReadableType") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Multi Parameter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode GetTypeUuid
class TestMultiParameterNodeGetTypeUuid : public TestCase
{
public:
	TestMultiParameterNodeGetTypeUuid() : TestCase("MultiParameterNode GetTypeUuid") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, MultiParameterNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode GetRuleName
class TestMultiParameterNodeGetRuleName : public TestCase
{
public:
	TestMultiParameterNodeGetRuleName() : TestCase("MultiParameterNode GetRuleName") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_MultiParameter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode GetColor
class TestMultiParameterNodeGetColor : public TestCase
{
public:
	TestMultiParameterNodeGetColor() : TestCase("MultiParameterNode GetColor") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode Clone
class TestMultiParameterNodeClone : public TestCase
{
public:
	TestMultiParameterNodeClone() : TestCase("MultiParameterNode Clone") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == MultiParameterNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode attribute constants
class TestMultiParameterNodeAttributeConstants : public TestCase
{
public:
	TestMultiParameterNodeAttributeConstants() : TestCase("MultiParameterNode attribute constants") {}

	bool Run() override
	{
		// ATTRIB_SAMPLERATE and ATTRIB_VALUES are offset from NUM_INPUTNODEATTRIBUTES
		bool passed = (MultiParameterNode::ATTRIB_VALUES > 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode port constants
class TestMultiParameterNodePortConstants : public TestCase
{
public:
	TestMultiParameterNodePortConstants() : TestCase("MultiParameterNode port constants") {}

	bool Run() override
	{
		bool passed = (MultiParameterNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode GetPaletteCategory
class TestMultiParameterNodeGetPaletteCategory : public TestCase
{
public:
	TestMultiParameterNodeGetPaletteCategory() : TestCase("MultiParameterNode GetPaletteCategory") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MultiParameterNodeTest : public Test
{
public:
	MultiParameterNodeTest() : Test("Graph::MultiParameterNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestMultiParameterNodeConstruction());
		AddTest(*new TestMultiParameterNodeGetType());
		AddTest(*new TestMultiParameterNodeGetReadableType());
		AddTest(*new TestMultiParameterNodeGetTypeUuid());
		AddTest(*new TestMultiParameterNodeGetRuleName());
		AddTest(*new TestMultiParameterNodeGetColor());
		AddTest(*new TestMultiParameterNodeClone());
		AddTest(*new TestMultiParameterNodeAttributeConstants());
		AddTest(*new TestMultiParameterNodePortConstants());
		AddTest(*new TestMultiParameterNodeGetPaletteCategory());
	}
};

Test* GetMultiParameterNodeTest()
{
	static MultiParameterNodeTest test;
	return &test;
}
