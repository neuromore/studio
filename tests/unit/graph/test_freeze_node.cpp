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
#include <Engine/Graph/FreezeNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FreezeNode construction
class TestFreezeNodeConstruction : public TestCase
{
public:
	TestFreezeNodeConstruction() : TestCase("FreezeNode construction") {}

	bool Run() override
	{
		FreezeNode* node = new FreezeNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode GetType
class TestFreezeNodeGetType : public TestCase
{
public:
	TestFreezeNodeGetType() : TestCase("FreezeNode GetType") {}

	bool Run() override
	{
		FreezeNode node(nullptr);

		bool passed = (node.GetType() == FreezeNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0030);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode GetReadableType
class TestFreezeNodeGetReadableType : public TestCase
{
public:
	TestFreezeNodeGetReadableType() : TestCase("FreezeNode GetReadableType") {}

	bool Run() override
	{
		FreezeNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Freeze") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode GetTypeUuid
class TestFreezeNodeGetTypeUuid : public TestCase
{
public:
	TestFreezeNodeGetTypeUuid() : TestCase("FreezeNode GetTypeUuid") {}

	bool Run() override
	{
		FreezeNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, FreezeNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode GetRuleName
class TestFreezeNodeGetRuleName : public TestCase
{
public:
	TestFreezeNodeGetRuleName() : TestCase("FreezeNode GetRuleName") {}

	bool Run() override
	{
		FreezeNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Freeze") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode GetColor
class TestFreezeNodeGetColor : public TestCase
{
public:
	TestFreezeNodeGetColor() : TestCase("FreezeNode GetColor") {}

	bool Run() override
	{
		FreezeNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode Clone
class TestFreezeNodeClone : public TestCase
{
public:
	TestFreezeNodeClone() : TestCase("FreezeNode Clone") {}

	bool Run() override
	{
		FreezeNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == FreezeNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode port constants
class TestFreezeNodePortConstants : public TestCase
{
public:
	TestFreezeNodePortConstants() : TestCase("FreezeNode port constants") {}

	bool Run() override
	{
		bool passed = (FreezeNode::INPUTPORT_VALUE == 0);
		passed = passed && (FreezeNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode attribute constants
class TestFreezeNodeAttributeConstants : public TestCase
{
public:
	TestFreezeNodeAttributeConstants() : TestCase("FreezeNode attribute constants") {}

	bool Run() override
	{
		bool passed = (FreezeNode::ATTRIB_DELAY_TYPE == 0);
		passed = passed && (FreezeNode::ATTRIB_DELAY_DURATION == 1);
		passed = passed && (FreezeNode::ATTRIB_DELAY_NUMSAMPLES == 2);
		passed = passed && (FreezeNode::ATTRIB_PASSTHROUGH == 3);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode delay type constants
class TestFreezeNodeDelayTypeConstants : public TestCase
{
public:
	TestFreezeNodeDelayTypeConstants() : TestCase("FreezeNode delay type constants") {}

	bool Run() override
	{
		bool passed = (FreezeNode::DELAYTYPE_DURATION == 0);
		passed = passed && (FreezeNode::DELAYTPE_NUMSAMPLES == 1);

		mPassed = passed;
		return passed;
	}
};

// Test FreezeNode GetPaletteCategory
class TestFreezeNodeGetPaletteCategory : public TestCase
{
public:
	TestFreezeNodeGetPaletteCategory() : TestCase("FreezeNode GetPaletteCategory") {}

	bool Run() override
	{
		FreezeNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FreezeNodeTest : public Test
{
public:
	FreezeNodeTest() : Test("Graph::FreezeNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestFreezeNodeConstruction());
		AddTest(*new TestFreezeNodeGetType());
		AddTest(*new TestFreezeNodeGetReadableType());
		AddTest(*new TestFreezeNodeGetTypeUuid());
		AddTest(*new TestFreezeNodeGetRuleName());
		AddTest(*new TestFreezeNodeGetColor());
		AddTest(*new TestFreezeNodeClone());
		AddTest(*new TestFreezeNodePortConstants());
		AddTest(*new TestFreezeNodeAttributeConstants());
		AddTest(*new TestFreezeNodeDelayTypeConstants());
		AddTest(*new TestFreezeNodeGetPaletteCategory());
	}
};

Test* GetFreezeNodeTest()
{
	static FreezeNodeTest test;
	return &test;
}
