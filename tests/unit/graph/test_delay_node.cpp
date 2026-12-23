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
#include <Engine/Graph/DelayNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test DelayNode construction
class TestDelayNodeConstruction : public TestCase
{
public:
	TestDelayNodeConstruction() : TestCase("DelayNode construction") {}

	bool Run() override
	{
		DelayNode* node = new DelayNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode GetType
class TestDelayNodeGetType : public TestCase
{
public:
	TestDelayNodeGetType() : TestCase("DelayNode GetType") {}

	bool Run() override
	{
		DelayNode node(nullptr);

		bool passed = (node.GetType() == DelayNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0027);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode GetReadableType
class TestDelayNodeGetReadableType : public TestCase
{
public:
	TestDelayNodeGetReadableType() : TestCase("DelayNode GetReadableType") {}

	bool Run() override
	{
		DelayNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Delay") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode GetTypeUuid
class TestDelayNodeGetTypeUuid : public TestCase
{
public:
	TestDelayNodeGetTypeUuid() : TestCase("DelayNode GetTypeUuid") {}

	bool Run() override
	{
		DelayNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, DelayNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode GetRuleName
class TestDelayNodeGetRuleName : public TestCase
{
public:
	TestDelayNodeGetRuleName() : TestCase("DelayNode GetRuleName") {}

	bool Run() override
	{
		DelayNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Delay") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode GetColor
class TestDelayNodeGetColor : public TestCase
{
public:
	TestDelayNodeGetColor() : TestCase("DelayNode GetColor") {}

	bool Run() override
	{
		DelayNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode Clone
class TestDelayNodeClone : public TestCase
{
public:
	TestDelayNodeClone() : TestCase("DelayNode Clone") {}

	bool Run() override
	{
		DelayNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == DelayNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode port constants
class TestDelayNodePortConstants : public TestCase
{
public:
	TestDelayNodePortConstants() : TestCase("DelayNode port constants") {}

	bool Run() override
	{
		bool passed = (DelayNode::INPUTPORT_VALUE == 0);
		passed = passed && (DelayNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode attribute constants
class TestDelayNodeAttributeConstants : public TestCase
{
public:
	TestDelayNodeAttributeConstants() : TestCase("DelayNode attribute constants") {}

	bool Run() override
	{
		bool passed = (DelayNode::ATTRIB_DELAY_SETBYTIME == 0);
		passed = passed && (DelayNode::ATTRIB_DELAY_DURATION == 1);
		passed = passed && (DelayNode::ATTRIB_DELAY_NUMSAMPLES == 2);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode GetPaletteCategory
class TestDelayNodeGetPaletteCategory : public TestCase
{
public:
	TestDelayNodeGetPaletteCategory() : TestCase("DelayNode GetPaletteCategory") {}

	bool Run() override
	{
		DelayNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class DelayNodeTest : public Test
{
public:
	DelayNodeTest() : Test("Graph::DelayNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestDelayNodeConstruction());
		AddTest(*new TestDelayNodeGetType());
		AddTest(*new TestDelayNodeGetReadableType());
		AddTest(*new TestDelayNodeGetTypeUuid());
		AddTest(*new TestDelayNodeGetRuleName());
		AddTest(*new TestDelayNodeGetColor());
		AddTest(*new TestDelayNodeClone());
		AddTest(*new TestDelayNodePortConstants());
		AddTest(*new TestDelayNodeAttributeConstants());
		AddTest(*new TestDelayNodeGetPaletteCategory());
	}
};

Test* GetDelayNodeTest()
{
	static DelayNodeTest test;
	return &test;
}
