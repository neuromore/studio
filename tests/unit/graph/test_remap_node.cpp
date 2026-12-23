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
#include <Engine/Graph/RemapNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test RemapNode construction
class TestRemapNodeConstruction : public TestCase
{
public:
	TestRemapNodeConstruction() : TestCase("RemapNode construction") {}

	bool Run() override
	{
		RemapNode* node = new RemapNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode GetType
class TestRemapNodeGetType : public TestCase
{
public:
	TestRemapNodeGetType() : TestCase("RemapNode GetType") {}

	bool Run() override
	{
		RemapNode node(nullptr);

		bool passed = (node.GetType() == RemapNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0010);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode GetReadableType
class TestRemapNodeGetReadableType : public TestCase
{
public:
	TestRemapNodeGetReadableType() : TestCase("RemapNode GetReadableType") {}

	bool Run() override
	{
		RemapNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Remap") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode GetTypeUuid
class TestRemapNodeGetTypeUuid : public TestCase
{
public:
	TestRemapNodeGetTypeUuid() : TestCase("RemapNode GetTypeUuid") {}

	bool Run() override
	{
		RemapNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, RemapNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode GetRuleName
class TestRemapNodeGetRuleName : public TestCase
{
public:
	TestRemapNodeGetRuleName() : TestCase("RemapNode GetRuleName") {}

	bool Run() override
	{
		RemapNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Remap") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode GetColor
class TestRemapNodeGetColor : public TestCase
{
public:
	TestRemapNodeGetColor() : TestCase("RemapNode GetColor") {}

	bool Run() override
	{
		RemapNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode Clone
class TestRemapNodeClone : public TestCase
{
public:
	TestRemapNodeClone() : TestCase("RemapNode Clone") {}

	bool Run() override
	{
		RemapNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == RemapNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode input port constants
class TestRemapNodeInputPorts : public TestCase
{
public:
	TestRemapNodeInputPorts() : TestCase("RemapNode input port constants") {}

	bool Run() override
	{
		bool passed = (RemapNode::INPUTPORT_X == 0);
		passed = passed && (RemapNode::INPUTPORT_MAX_IN == 1);
		passed = passed && (RemapNode::INPUTPORT_MIN_IN == 2);
		passed = passed && (RemapNode::INPUTPORT_MAX_OUT == 3);
		passed = passed && (RemapNode::INPUTPORT_MIN_OUT == 4);
		passed = passed && (RemapNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode attribute constants
class TestRemapNodeAttributeConstants : public TestCase
{
public:
	TestRemapNodeAttributeConstants() : TestCase("RemapNode attribute constants") {}

	bool Run() override
	{
		bool passed = (RemapNode::ATTRIB_INPUTMIN == 0);
		passed = passed && (RemapNode::ATTRIB_INPUTMAX == 1);
		passed = passed && (RemapNode::ATTRIB_OUTPUTMIN == 2);
		passed = passed && (RemapNode::ATTRIB_OUTPUTMAX == 3);
		passed = passed && (RemapNode::ATTRIB_CLAMP == 4);

		mPassed = passed;
		return passed;
	}
};

// Test RemapNode GetPaletteCategory
class TestRemapNodeGetPaletteCategory : public TestCase
{
public:
	TestRemapNodeGetPaletteCategory() : TestCase("RemapNode GetPaletteCategory") {}

	bool Run() override
	{
		RemapNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class RemapNodeTest : public Test
{
public:
	RemapNodeTest() : Test("Graph::RemapNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestRemapNodeConstruction());
		AddTest(*new TestRemapNodeGetType());
		AddTest(*new TestRemapNodeGetReadableType());
		AddTest(*new TestRemapNodeGetTypeUuid());
		AddTest(*new TestRemapNodeGetRuleName());
		AddTest(*new TestRemapNodeGetColor());
		AddTest(*new TestRemapNodeClone());
		AddTest(*new TestRemapNodeInputPorts());
		AddTest(*new TestRemapNodeAttributeConstants());
		AddTest(*new TestRemapNodeGetPaletteCategory());
	}
};

Test* GetRemapNodeTest()
{
	static RemapNodeTest test;
	return &test;
}
