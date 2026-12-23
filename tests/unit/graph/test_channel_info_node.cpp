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
#include <Engine/Graph/ChannelInfoNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelInfoNode construction
class TestChannelInfoNodeConstruction : public TestCase
{
public:
	TestChannelInfoNodeConstruction() : TestCase("ChannelInfoNode construction") {}

	bool Run() override
	{
		ChannelInfoNode* node = new ChannelInfoNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode GetType
class TestChannelInfoNodeGetType : public TestCase
{
public:
	TestChannelInfoNodeGetType() : TestCase("ChannelInfoNode GetType") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		bool passed = (node.GetType() == ChannelInfoNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0044);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode GetReadableType
class TestChannelInfoNodeGetReadableType : public TestCase
{
public:
	TestChannelInfoNodeGetReadableType() : TestCase("ChannelInfoNode GetReadableType") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Channel Info") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode GetTypeUuid
class TestChannelInfoNodeGetTypeUuid : public TestCase
{
public:
	TestChannelInfoNodeGetTypeUuid() : TestCase("ChannelInfoNode GetTypeUuid") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ChannelInfoNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode GetRuleName
class TestChannelInfoNodeGetRuleName : public TestCase
{
public:
	TestChannelInfoNodeGetRuleName() : TestCase("ChannelInfoNode GetRuleName") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_ChannelInfo") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode GetColor
class TestChannelInfoNodeGetColor : public TestCase
{
public:
	TestChannelInfoNodeGetColor() : TestCase("ChannelInfoNode GetColor") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode Clone
class TestChannelInfoNodeClone : public TestCase
{
public:
	TestChannelInfoNodeClone() : TestCase("ChannelInfoNode Clone") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ChannelInfoNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode port constants
class TestChannelInfoNodePortConstants : public TestCase
{
public:
	TestChannelInfoNodePortConstants() : TestCase("ChannelInfoNode port constants") {}

	bool Run() override
	{
		bool passed = (ChannelInfoNode::INPUTPORT_DOUBLE == 0);
		passed = passed && (ChannelInfoNode::INPUTPORT_SPECTRUM == 1);
		passed = passed && (ChannelInfoNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode attribute constant
class TestChannelInfoNodeAttributeConstant : public TestCase
{
public:
	TestChannelInfoNodeAttributeConstant() : TestCase("ChannelInfoNode attribute constant") {}

	bool Run() override
	{
		bool passed = (ChannelInfoNode::ATTRIB_INFOTYPE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode GetPaletteCategory
class TestChannelInfoNodeGetPaletteCategory : public TestCase
{
public:
	TestChannelInfoNodeGetPaletteCategory() : TestCase("ChannelInfoNode GetPaletteCategory") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelInfoNodeTest : public Test
{
public:
	ChannelInfoNodeTest() : Test("Graph::ChannelInfoNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelInfoNodeConstruction());
		AddTest(*new TestChannelInfoNodeGetType());
		AddTest(*new TestChannelInfoNodeGetReadableType());
		AddTest(*new TestChannelInfoNodeGetTypeUuid());
		AddTest(*new TestChannelInfoNodeGetRuleName());
		AddTest(*new TestChannelInfoNodeGetColor());
		AddTest(*new TestChannelInfoNodeClone());
		AddTest(*new TestChannelInfoNodePortConstants());
		AddTest(*new TestChannelInfoNodeAttributeConstant());
		AddTest(*new TestChannelInfoNodeGetPaletteCategory());
	}
};

Test* GetChannelInfoNodeTest()
{
	static ChannelInfoNodeTest test;
	return &test;
}
