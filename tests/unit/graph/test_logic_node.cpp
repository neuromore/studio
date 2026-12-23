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
#include <Engine/Graph/LogicNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test LogicNode construction
class TestLogicNodeConstruction : public TestCase
{
public:
	TestLogicNodeConstruction() : TestCase("LogicNode construction") {}

	bool Run() override
	{
		LogicNode* node = new LogicNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode GetType
class TestLogicNodeGetType : public TestCase
{
public:
	TestLogicNodeGetType() : TestCase("LogicNode GetType") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		bool passed = (node.GetType() == LogicNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0002);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode GetReadableType
class TestLogicNodeGetReadableType : public TestCase
{
public:
	TestLogicNodeGetReadableType() : TestCase("LogicNode GetReadableType") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Logic") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode GetTypeUuid
class TestLogicNodeGetTypeUuid : public TestCase
{
public:
	TestLogicNodeGetTypeUuid() : TestCase("LogicNode GetTypeUuid") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, LogicNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode GetRuleName
class TestLogicNodeGetRuleName : public TestCase
{
public:
	TestLogicNodeGetRuleName() : TestCase("LogicNode GetRuleName") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Logic") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode GetColor
class TestLogicNodeGetColor : public TestCase
{
public:
	TestLogicNodeGetColor() : TestCase("LogicNode GetColor") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode Clone
class TestLogicNodeClone : public TestCase
{
public:
	TestLogicNodeClone() : TestCase("LogicNode Clone") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == LogicNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode input/output port constants
class TestLogicNodePortConstants : public TestCase
{
public:
	TestLogicNodePortConstants() : TestCase("LogicNode port constants") {}

	bool Run() override
	{
		bool passed = (LogicNode::INPUTPORT_X == 0);
		passed = passed && (LogicNode::INPUTPORT_Y == 1);
		passed = passed && (LogicNode::OUTPUTPORT_VALUE == 0);
		passed = passed && (LogicNode::OUTPUTPORT_BOOL == 1);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode static Uuid
class TestLogicNodeStaticUuid : public TestCase
{
public:
	TestLogicNodeStaticUuid() : TestCase("LogicNode static Uuid") {}

	bool Run() override
	{
		const char* uuid = LogicNode::Uuid();

		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode GetPaletteCategory
class TestLogicNodeGetPaletteCategory : public TestCase
{
public:
	TestLogicNodeGetPaletteCategory() : TestCase("LogicNode GetPaletteCategory") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class LogicNodeTest : public Test
{
public:
	LogicNodeTest() : Test("Graph::LogicNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestLogicNodeConstruction());
		AddTest(*new TestLogicNodeGetType());
		AddTest(*new TestLogicNodeGetReadableType());
		AddTest(*new TestLogicNodeGetTypeUuid());
		AddTest(*new TestLogicNodeGetRuleName());
		AddTest(*new TestLogicNodeGetColor());
		AddTest(*new TestLogicNodeClone());
		AddTest(*new TestLogicNodePortConstants());
		AddTest(*new TestLogicNodeStaticUuid());
		AddTest(*new TestLogicNodeGetPaletteCategory());
	}
};

Test* GetLogicNodeTest()
{
	static LogicNodeTest test;
	return &test;
}
