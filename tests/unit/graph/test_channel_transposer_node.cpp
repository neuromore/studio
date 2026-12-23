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
#include <Engine/Graph/ChannelTransposerNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelTransposerNode construction
class TestChannelTransposerNodeConstruction : public TestCase
{
public:
	TestChannelTransposerNodeConstruction() : TestCase("ChannelTransposerNode construction") {}

	bool Run() override
	{
		ChannelTransposerNode* node = new ChannelTransposerNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode GetType
class TestChannelTransposerNodeGetType : public TestCase
{
public:
	TestChannelTransposerNodeGetType() : TestCase("ChannelTransposerNode GetType") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		bool passed = (node.GetType() == ChannelTransposerNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0056);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode GetReadableType
class TestChannelTransposerNodeGetReadableType : public TestCase
{
public:
	TestChannelTransposerNodeGetReadableType() : TestCase("ChannelTransposerNode GetReadableType") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Transpose Channels") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode GetTypeUuid
class TestChannelTransposerNodeGetTypeUuid : public TestCase
{
public:
	TestChannelTransposerNodeGetTypeUuid() : TestCase("ChannelTransposerNode GetTypeUuid") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ChannelTransposerNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode GetRuleName
class TestChannelTransposerNodeGetRuleName : public TestCase
{
public:
	TestChannelTransposerNodeGetRuleName() : TestCase("ChannelTransposerNode GetRuleName") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_ChannelTransposer") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode GetColor
class TestChannelTransposerNodeGetColor : public TestCase
{
public:
	TestChannelTransposerNodeGetColor() : TestCase("ChannelTransposerNode GetColor") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode Clone
class TestChannelTransposerNodeClone : public TestCase
{
public:
	TestChannelTransposerNodeClone() : TestCase("ChannelTransposerNode Clone") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ChannelTransposerNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode attribute constants
class TestChannelTransposerNodeAttributeConstants : public TestCase
{
public:
	TestChannelTransposerNodeAttributeConstants() : TestCase("ChannelTransposerNode attribute constants") {}

	bool Run() override
	{
		bool passed = (ChannelTransposerNode::ATTRIB_NUMINPUTPORTS == 0);
		passed = passed && (ChannelTransposerNode::ATTRIB_NUMOUTPUTPORTS == 1);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode GetPaletteCategory
class TestChannelTransposerNodeGetPaletteCategory : public TestCase
{
public:
	TestChannelTransposerNodeGetPaletteCategory() : TestCase("ChannelTransposerNode GetPaletteCategory") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelTransposerNodeTest : public Test
{
public:
	ChannelTransposerNodeTest() : Test("Graph::ChannelTransposerNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelTransposerNodeConstruction());
		AddTest(*new TestChannelTransposerNodeGetType());
		AddTest(*new TestChannelTransposerNodeGetReadableType());
		AddTest(*new TestChannelTransposerNodeGetTypeUuid());
		AddTest(*new TestChannelTransposerNodeGetRuleName());
		AddTest(*new TestChannelTransposerNodeGetColor());
		AddTest(*new TestChannelTransposerNodeClone());
		AddTest(*new TestChannelTransposerNodeAttributeConstants());
		AddTest(*new TestChannelTransposerNodeGetPaletteCategory());
	}
};

Test* GetChannelTransposerNodeTest()
{
	static ChannelTransposerNodeTest test;
	return &test;
}
