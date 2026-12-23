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
#include <Engine/Graph/RenameNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test RenameNode construction
class TestRenameNodeConstruction : public TestCase
{
public:
	TestRenameNodeConstruction() : TestCase("RenameNode construction") {}

	bool Run() override
	{
		RenameNode* node = new RenameNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode GetType
class TestRenameNodeGetType : public TestCase
{
public:
	TestRenameNodeGetType() : TestCase("RenameNode GetType") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		bool passed = (node.GetType() == RenameNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0036);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode GetReadableType
class TestRenameNodeGetReadableType : public TestCase
{
public:
	TestRenameNodeGetReadableType() : TestCase("RenameNode GetReadableType") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Rename") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode GetTypeUuid
class TestRenameNodeGetTypeUuid : public TestCase
{
public:
	TestRenameNodeGetTypeUuid() : TestCase("RenameNode GetTypeUuid") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, RenameNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode GetRuleName
class TestRenameNodeGetRuleName : public TestCase
{
public:
	TestRenameNodeGetRuleName() : TestCase("RenameNode GetRuleName") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Rename") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode GetColor
class TestRenameNodeGetColor : public TestCase
{
public:
	TestRenameNodeGetColor() : TestCase("RenameNode GetColor") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode Clone
class TestRenameNodeClone : public TestCase
{
public:
	TestRenameNodeClone() : TestCase("RenameNode Clone") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == RenameNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode port constants
class TestRenameNodePortConstants : public TestCase
{
public:
	TestRenameNodePortConstants() : TestCase("RenameNode port constants") {}

	bool Run() override
	{
		bool passed = (RenameNode::OUTPUTPORT == 0);
		passed = passed && (RenameNode::INPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode attribute constants
class TestRenameNodeAttributeConstants : public TestCase
{
public:
	TestRenameNodeAttributeConstants() : TestCase("RenameNode attribute constants") {}

	bool Run() override
	{
		bool passed = (RenameNode::ATTRIB_CHANNELNAMES == 0);
		passed = passed && (RenameNode::ATTRIB_MODE == 1);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode mode constants
class TestRenameNodeModeConstants : public TestCase
{
public:
	TestRenameNodeModeConstants() : TestCase("RenameNode mode constants") {}

	bool Run() override
	{
		bool passed = (RenameNode::MODE_RENAME == 0);
		passed = passed && (RenameNode::MODE_PREFIX == 1);
		passed = passed && (RenameNode::MODE_POSTFIX == 2);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode GetPaletteCategory
class TestRenameNodeGetPaletteCategory : public TestCase
{
public:
	TestRenameNodeGetPaletteCategory() : TestCase("RenameNode GetPaletteCategory") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class RenameNodeTest : public Test
{
public:
	RenameNodeTest() : Test("Graph::RenameNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestRenameNodeConstruction());
		AddTest(*new TestRenameNodeGetType());
		AddTest(*new TestRenameNodeGetReadableType());
		AddTest(*new TestRenameNodeGetTypeUuid());
		AddTest(*new TestRenameNodeGetRuleName());
		AddTest(*new TestRenameNodeGetColor());
		AddTest(*new TestRenameNodeClone());
		AddTest(*new TestRenameNodePortConstants());
		AddTest(*new TestRenameNodeAttributeConstants());
		AddTest(*new TestRenameNodeModeConstants());
		AddTest(*new TestRenameNodeGetPaletteCategory());
	}
};

Test* GetRenameNodeTest()
{
	static RenameNodeTest test;
	return &test;
}
