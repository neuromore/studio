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
#include <Engine/Graph/ChannelSelectorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelSelectorNode construction
class TestChannelSelectorNodeConstruction : public TestCase
{
public:
	TestChannelSelectorNodeConstruction() : TestCase("ChannelSelectorNode construction") {}

	bool Run() override
	{
		ChannelSelectorNode* node = new ChannelSelectorNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode GetType
class TestChannelSelectorNodeGetType : public TestCase
{
public:
	TestChannelSelectorNodeGetType() : TestCase("ChannelSelectorNode GetType") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		bool passed = (node.GetType() == ChannelSelectorNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0031);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode GetReadableType
class TestChannelSelectorNodeGetReadableType : public TestCase
{
public:
	TestChannelSelectorNodeGetReadableType() : TestCase("ChannelSelectorNode GetReadableType") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Select Channels") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode GetTypeUuid
class TestChannelSelectorNodeGetTypeUuid : public TestCase
{
public:
	TestChannelSelectorNodeGetTypeUuid() : TestCase("ChannelSelectorNode GetTypeUuid") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ChannelSelectorNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode GetRuleName
class TestChannelSelectorNodeGetRuleName : public TestCase
{
public:
	TestChannelSelectorNodeGetRuleName() : TestCase("ChannelSelectorNode GetRuleName") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_ChannelSelector") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode GetColor
class TestChannelSelectorNodeGetColor : public TestCase
{
public:
	TestChannelSelectorNodeGetColor() : TestCase("ChannelSelectorNode GetColor") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode Clone
class TestChannelSelectorNodeClone : public TestCase
{
public:
	TestChannelSelectorNodeClone() : TestCase("ChannelSelectorNode Clone") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ChannelSelectorNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode attribute constants
class TestChannelSelectorNodeAttributeConstants : public TestCase
{
public:
	TestChannelSelectorNodeAttributeConstants() : TestCase("ChannelSelectorNode attribute constants") {}

	bool Run() override
	{
		bool passed = (ChannelSelectorNode::ATTRIB_NUMOUTPUTPORTS == 0);
		passed = passed && (ChannelSelectorNode::ATTRIB_CHANNELNAMES == 1);
		passed = passed && (ChannelSelectorNode::ATTRIB_SINGLE_OUTPUT == 2);
		passed = passed && (ChannelSelectorNode::ATTRIB_QUICK_CONFIG == 3);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode default ports
class TestChannelSelectorNodeDefaultPorts : public TestCase
{
public:
	TestChannelSelectorNodeDefaultPorts() : TestCase("ChannelSelectorNode default ports") {}

	bool Run() override
	{
		bool passed = (ChannelSelectorNode::NUMPORTSDEFAULT == 64);
		passed = passed && (ChannelSelectorNode::INPUTPORT_SET == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode GetPaletteCategory
class TestChannelSelectorNodeGetPaletteCategory : public TestCase
{
public:
	TestChannelSelectorNodeGetPaletteCategory() : TestCase("ChannelSelectorNode GetPaletteCategory") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelSelectorNodeTest : public Test
{
public:
	ChannelSelectorNodeTest() : Test("Graph::ChannelSelectorNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelSelectorNodeConstruction());
		AddTest(*new TestChannelSelectorNodeGetType());
		AddTest(*new TestChannelSelectorNodeGetReadableType());
		AddTest(*new TestChannelSelectorNodeGetTypeUuid());
		AddTest(*new TestChannelSelectorNodeGetRuleName());
		AddTest(*new TestChannelSelectorNodeGetColor());
		AddTest(*new TestChannelSelectorNodeClone());
		AddTest(*new TestChannelSelectorNodeAttributeConstants());
		AddTest(*new TestChannelSelectorNodeDefaultPorts());
		AddTest(*new TestChannelSelectorNodeGetPaletteCategory());
	}
};

Test* GetChannelSelectorNodeTest()
{
	static ChannelSelectorNodeTest test;
	return &test;
}
