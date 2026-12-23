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
#include <Engine/Graph/SwitchNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SwitchNode construction
class TestSwitchNodeConstruction : public TestCase
{
public:
	TestSwitchNodeConstruction() : TestCase("SwitchNode construction") {}

	bool Run() override
	{
		SwitchNode* node = new SwitchNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode GetType
class TestSwitchNodeGetType : public TestCase
{
public:
	TestSwitchNodeGetType() : TestCase("SwitchNode GetType") {}

	bool Run() override
	{
		SwitchNode node(nullptr);

		bool passed = (node.GetType() == SwitchNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0058);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode GetReadableType
class TestSwitchNodeGetReadableType : public TestCase
{
public:
	TestSwitchNodeGetReadableType() : TestCase("SwitchNode GetReadableType") {}

	bool Run() override
	{
		SwitchNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Switch") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode GetTypeUuid
class TestSwitchNodeGetTypeUuid : public TestCase
{
public:
	TestSwitchNodeGetTypeUuid() : TestCase("SwitchNode GetTypeUuid") {}

	bool Run() override
	{
		SwitchNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, SwitchNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode GetRuleName
class TestSwitchNodeGetRuleName : public TestCase
{
public:
	TestSwitchNodeGetRuleName() : TestCase("SwitchNode GetRuleName") {}

	bool Run() override
	{
		SwitchNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Switch") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode GetColor
class TestSwitchNodeGetColor : public TestCase
{
public:
	TestSwitchNodeGetColor() : TestCase("SwitchNode GetColor") {}

	bool Run() override
	{
		SwitchNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode Clone
class TestSwitchNodeClone : public TestCase
{
public:
	TestSwitchNodeClone() : TestCase("SwitchNode Clone") {}

	bool Run() override
	{
		SwitchNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == SwitchNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode port constants
class TestSwitchNodePortConstants : public TestCase
{
public:
	TestSwitchNodePortConstants() : TestCase("SwitchNode port constants") {}

	bool Run() override
	{
		bool passed = (SwitchNode::INPUTPORT_CONTROL == 0);
		passed = passed && (SwitchNode::INPUTPORT_SWITCHPORT0 == 1);
		passed = passed && (SwitchNode::INPUTPORT_SWITCHPORT1 == 2);
		passed = passed && (SwitchNode::OUTPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode attribute constants
class TestSwitchNodeAttributeConstants : public TestCase
{
public:
	TestSwitchNodeAttributeConstants() : TestCase("SwitchNode attribute constants") {}

	bool Run() override
	{
		bool passed = (SwitchNode::ATTRIB_NUMINPUTPORTS == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchNode GetPaletteCategory
class TestSwitchNodeGetPaletteCategory : public TestCase
{
public:
	TestSwitchNodeGetPaletteCategory() : TestCase("SwitchNode GetPaletteCategory") {}

	bool Run() override
	{
		SwitchNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SwitchNodeTest : public Test
{
public:
	SwitchNodeTest() : Test("Graph::SwitchNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestSwitchNodeConstruction());
		AddTest(*new TestSwitchNodeGetType());
		AddTest(*new TestSwitchNodeGetReadableType());
		AddTest(*new TestSwitchNodeGetTypeUuid());
		AddTest(*new TestSwitchNodeGetRuleName());
		AddTest(*new TestSwitchNodeGetColor());
		AddTest(*new TestSwitchNodeClone());
		AddTest(*new TestSwitchNodePortConstants());
		AddTest(*new TestSwitchNodeAttributeConstants());
		AddTest(*new TestSwitchNodeGetPaletteCategory());
	}
};

Test* GetSwitchNodeTest()
{
	static SwitchNodeTest test;
	return &test;
}
