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
#include <Engine/Graph/ChannelMathNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelMathNode construction
class TestChannelMathNodeConstruction : public TestCase
{
public:
	TestChannelMathNodeConstruction() : TestCase("ChannelMathNode construction") {}

	bool Run() override
	{
		ChannelMathNode* node = new ChannelMathNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode GetType
class TestChannelMathNodeGetType : public TestCase
{
public:
	TestChannelMathNodeGetType() : TestCase("ChannelMathNode GetType") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		bool passed = (node.GetType() == ChannelMathNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0026);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode GetReadableType
class TestChannelMathNodeGetReadableType : public TestCase
{
public:
	TestChannelMathNodeGetReadableType() : TestCase("ChannelMathNode GetReadableType") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Channel Math") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode GetTypeUuid
class TestChannelMathNodeGetTypeUuid : public TestCase
{
public:
	TestChannelMathNodeGetTypeUuid() : TestCase("ChannelMathNode GetTypeUuid") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ChannelMathNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode GetRuleName
class TestChannelMathNodeGetRuleName : public TestCase
{
public:
	TestChannelMathNodeGetRuleName() : TestCase("ChannelMathNode GetRuleName") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_ChannelMath") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode GetColor
class TestChannelMathNodeGetColor : public TestCase
{
public:
	TestChannelMathNodeGetColor() : TestCase("ChannelMathNode GetColor") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode Clone
class TestChannelMathNodeClone : public TestCase
{
public:
	TestChannelMathNodeClone() : TestCase("ChannelMathNode Clone") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ChannelMathNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode output port constant
class TestChannelMathNodeOutputPort : public TestCase
{
public:
	TestChannelMathNodeOutputPort() : TestCase("ChannelMathNode output port constant") {}

	bool Run() override
	{
		bool passed = (ChannelMathNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode attribute constants
class TestChannelMathNodeAttributeConstants : public TestCase
{
public:
	TestChannelMathNodeAttributeConstants() : TestCase("ChannelMathNode attribute constants") {}

	bool Run() override
	{
		bool passed = (ChannelMathNode::ATTRIB_NUMINPUTPORTS == 0);
		passed = passed && (ChannelMathNode::ATTRIB_FUNCTION == 1);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode GetPaletteCategory
class TestChannelMathNodeGetPaletteCategory : public TestCase
{
public:
	TestChannelMathNodeGetPaletteCategory() : TestCase("ChannelMathNode GetPaletteCategory") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelMathNodeTest : public Test
{
public:
	ChannelMathNodeTest() : Test("Graph::ChannelMathNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelMathNodeConstruction());
		AddTest(*new TestChannelMathNodeGetType());
		AddTest(*new TestChannelMathNodeGetReadableType());
		AddTest(*new TestChannelMathNodeGetTypeUuid());
		AddTest(*new TestChannelMathNodeGetRuleName());
		AddTest(*new TestChannelMathNodeGetColor());
		AddTest(*new TestChannelMathNodeClone());
		AddTest(*new TestChannelMathNodeOutputPort());
		AddTest(*new TestChannelMathNodeAttributeConstants());
		AddTest(*new TestChannelMathNodeGetPaletteCategory());
	}
};

Test* GetChannelMathNodeTest()
{
	static ChannelMathNodeTest test;
	return &test;
}
