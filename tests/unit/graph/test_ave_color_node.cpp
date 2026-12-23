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
#include <Engine/Graph/AVEColorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test AVEColorNode construction
class TestAVEColorNodeConstruction : public TestCase
{
public:
	TestAVEColorNodeConstruction() : TestCase("AVEColorNode construction") {}

	bool Run() override
	{
		AVEColorNode* node = new AVEColorNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode GetType
class TestAVEColorNodeGetType : public TestCase
{
public:
	TestAVEColorNodeGetType() : TestCase("AVEColorNode GetType") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		bool passed = (node.GetType() == AVEColorNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0052);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode GetReadableType
class TestAVEColorNodeGetReadableType : public TestCase
{
public:
	TestAVEColorNodeGetReadableType() : TestCase("AVEColorNode GetReadableType") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "AVE Color") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode GetTypeUuid
class TestAVEColorNodeGetTypeUuid : public TestCase
{
public:
	TestAVEColorNodeGetTypeUuid() : TestCase("AVEColorNode GetTypeUuid") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, AVEColorNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode GetRuleName
class TestAVEColorNodeGetRuleName : public TestCase
{
public:
	TestAVEColorNodeGetRuleName() : TestCase("AVEColorNode GetRuleName") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_AveColor") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode GetColor
class TestAVEColorNodeGetColor : public TestCase
{
public:
	TestAVEColorNodeGetColor() : TestCase("AVEColorNode GetColor") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode Clone
class TestAVEColorNodeClone : public TestCase
{
public:
	TestAVEColorNodeClone() : TestCase("AVEColorNode Clone") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == AVEColorNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode port constants
class TestAVEColorNodePortConstants : public TestCase
{
public:
	TestAVEColorNodePortConstants() : TestCase("AVEColorNode port constants") {}

	bool Run() override
	{
		bool passed = (AVEColorNode::INPUTPORT_RED == 0);
		passed = passed && (AVEColorNode::INPUTPORT_GREEN == 1);
		passed = passed && (AVEColorNode::INPUTPORT_BLUE == 2);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode attribute constants
class TestAVEColorNodeAttributeConstants : public TestCase
{
public:
	TestAVEColorNodeAttributeConstants() : TestCase("AVEColorNode attribute constants") {}

	bool Run() override
	{
		bool passed = (AVEColorNode::ATTRIB_OUTPUTTYPE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode GetPaletteCategory
class TestAVEColorNodeGetPaletteCategory : public TestCase
{
public:
	TestAVEColorNodeGetPaletteCategory() : TestCase("AVEColorNode GetPaletteCategory") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AVEColorNodeTest : public Test
{
public:
	AVEColorNodeTest() : Test("Graph::AVEColorNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestAVEColorNodeConstruction());
		AddTest(*new TestAVEColorNodeGetType());
		AddTest(*new TestAVEColorNodeGetReadableType());
		AddTest(*new TestAVEColorNodeGetTypeUuid());
		AddTest(*new TestAVEColorNodeGetRuleName());
		AddTest(*new TestAVEColorNodeGetColor());
		AddTest(*new TestAVEColorNodeClone());
		AddTest(*new TestAVEColorNodePortConstants());
		AddTest(*new TestAVEColorNodeAttributeConstants());
		AddTest(*new TestAVEColorNodeGetPaletteCategory());
	}
};

Test* GetAVEColorNodeTest()
{
	static AVEColorNodeTest test;
	return &test;
}
