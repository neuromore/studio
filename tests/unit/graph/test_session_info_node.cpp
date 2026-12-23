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
#include <Engine/Graph/SessionInfoNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SessionInfoNode construction
class TestSessionInfoNodeConstruction : public TestCase
{
public:
	TestSessionInfoNodeConstruction() : TestCase("SessionInfoNode construction") {}

	bool Run() override
	{
		SessionInfoNode* node = new SessionInfoNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode GetType
class TestSessionInfoNodeGetType : public TestCase
{
public:
	TestSessionInfoNodeGetType() : TestCase("SessionInfoNode GetType") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		bool passed = (node.GetType() == SessionInfoNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0054);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode GetReadableType
class TestSessionInfoNodeGetReadableType : public TestCase
{
public:
	TestSessionInfoNodeGetReadableType() : TestCase("SessionInfoNode GetReadableType") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Session Info") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode GetTypeUuid
class TestSessionInfoNodeGetTypeUuid : public TestCase
{
public:
	TestSessionInfoNodeGetTypeUuid() : TestCase("SessionInfoNode GetTypeUuid") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, SessionInfoNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode GetRuleName
class TestSessionInfoNodeGetRuleName : public TestCase
{
public:
	TestSessionInfoNodeGetRuleName() : TestCase("SessionInfoNode GetRuleName") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_SessionInfo") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode GetColor
class TestSessionInfoNodeGetColor : public TestCase
{
public:
	TestSessionInfoNodeGetColor() : TestCase("SessionInfoNode GetColor") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode Clone
class TestSessionInfoNodeClone : public TestCase
{
public:
	TestSessionInfoNodeClone() : TestCase("SessionInfoNode Clone") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == SessionInfoNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode output port constants
class TestSessionInfoNodeOutputPorts : public TestCase
{
public:
	TestSessionInfoNodeOutputPorts() : TestCase("SessionInfoNode output port constants") {}

	bool Run() override
	{
		bool passed = (SessionInfoNode::OUTPUTPORT_TIME == 0);
		passed = passed && (SessionInfoNode::OUTPUTPORT_PAUSED == 1);
		passed = passed && (SessionInfoNode::OUTPUTPORT_POINTS == 2);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode time unit constants
class TestSessionInfoNodeTimeUnits : public TestCase
{
public:
	TestSessionInfoNodeTimeUnits() : TestCase("SessionInfoNode time unit constants") {}

	bool Run() override
	{
		bool passed = (SessionInfoNode::UNIT_MILLISECONDS == 0);
		passed = passed && (SessionInfoNode::UNIT_SECONDS == 1);
		passed = passed && (SessionInfoNode::UNIT_MINUTES == 2);
		passed = passed && (SessionInfoNode::UNIT_HOURS == 3);
		passed = passed && (SessionInfoNode::UNIT_NUM == 4);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode GetNumSensors
class TestSessionInfoNodeGetNumSensors : public TestCase
{
public:
	TestSessionInfoNodeGetNumSensors() : TestCase("SessionInfoNode GetNumSensors") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		bool passed = (node.GetNumSensors() == 3);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode GetPaletteCategory
class TestSessionInfoNodeGetPaletteCategory : public TestCase
{
public:
	TestSessionInfoNodeGetPaletteCategory() : TestCase("SessionInfoNode GetPaletteCategory") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SessionInfoNodeTest : public Test
{
public:
	SessionInfoNodeTest() : Test("Graph::SessionInfoNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestSessionInfoNodeConstruction());
		AddTest(*new TestSessionInfoNodeGetType());
		AddTest(*new TestSessionInfoNodeGetReadableType());
		AddTest(*new TestSessionInfoNodeGetTypeUuid());
		AddTest(*new TestSessionInfoNodeGetRuleName());
		AddTest(*new TestSessionInfoNodeGetColor());
		AddTest(*new TestSessionInfoNodeClone());
		AddTest(*new TestSessionInfoNodeOutputPorts());
		AddTest(*new TestSessionInfoNodeTimeUnits());
		AddTest(*new TestSessionInfoNodeGetNumSensors());
		AddTest(*new TestSessionInfoNodeGetPaletteCategory());
	}
};

Test* GetSessionInfoNodeTest()
{
	static SessionInfoNodeTest test;
	return &test;
}
