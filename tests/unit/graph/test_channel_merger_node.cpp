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
#include <Engine/Graph/ChannelMergerNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelMergerNode construction
class TestChannelMergerNodeConstruction : public TestCase
{
public:
	TestChannelMergerNodeConstruction() : TestCase("ChannelMergerNode construction") {}

	bool Run() override
	{
		ChannelMergerNode* node = new ChannelMergerNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode GetType
class TestChannelMergerNodeGetType : public TestCase
{
public:
	TestChannelMergerNodeGetType() : TestCase("ChannelMergerNode GetType") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		bool passed = (node.GetType() == ChannelMergerNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0032);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode GetReadableType
class TestChannelMergerNodeGetReadableType : public TestCase
{
public:
	TestChannelMergerNodeGetReadableType() : TestCase("ChannelMergerNode GetReadableType") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Merge Channels") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode GetTypeUuid
class TestChannelMergerNodeGetTypeUuid : public TestCase
{
public:
	TestChannelMergerNodeGetTypeUuid() : TestCase("ChannelMergerNode GetTypeUuid") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ChannelMergerNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode GetRuleName
class TestChannelMergerNodeGetRuleName : public TestCase
{
public:
	TestChannelMergerNodeGetRuleName() : TestCase("ChannelMergerNode GetRuleName") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_ChannelMerger") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode GetColor
class TestChannelMergerNodeGetColor : public TestCase
{
public:
	TestChannelMergerNodeGetColor() : TestCase("ChannelMergerNode GetColor") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode Clone
class TestChannelMergerNodeClone : public TestCase
{
public:
	TestChannelMergerNodeClone() : TestCase("ChannelMergerNode Clone") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ChannelMergerNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode port constant
class TestChannelMergerNodeOutputPort : public TestCase
{
public:
	TestChannelMergerNodeOutputPort() : TestCase("ChannelMergerNode output port constant") {}

	bool Run() override
	{
		bool passed = (ChannelMergerNode::OUTPUTPORT_MERGED == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode attribute constant
class TestChannelMergerNodeAttributeConstant : public TestCase
{
public:
	TestChannelMergerNodeAttributeConstant() : TestCase("ChannelMergerNode attribute constant") {}

	bool Run() override
	{
		bool passed = (ChannelMergerNode::ATTRIB_NUMINPUTPORTS == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode GetPaletteCategory
class TestChannelMergerNodeGetPaletteCategory : public TestCase
{
public:
	TestChannelMergerNodeGetPaletteCategory() : TestCase("ChannelMergerNode GetPaletteCategory") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelMergerNodeTest : public Test
{
public:
	ChannelMergerNodeTest() : Test("Graph::ChannelMergerNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelMergerNodeConstruction());
		AddTest(*new TestChannelMergerNodeGetType());
		AddTest(*new TestChannelMergerNodeGetReadableType());
		AddTest(*new TestChannelMergerNodeGetTypeUuid());
		AddTest(*new TestChannelMergerNodeGetRuleName());
		AddTest(*new TestChannelMergerNodeGetColor());
		AddTest(*new TestChannelMergerNodeClone());
		AddTest(*new TestChannelMergerNodeOutputPort());
		AddTest(*new TestChannelMergerNodeAttributeConstant());
		AddTest(*new TestChannelMergerNodeGetPaletteCategory());
	}
};

Test* GetChannelMergerNodeTest()
{
	static ChannelMergerNodeTest test;
	return &test;
}
