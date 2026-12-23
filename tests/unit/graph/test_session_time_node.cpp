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
#include <Engine/Graph/SessionTimeNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SessionTimeNode construction
class TestSessionTimeNodeConstruction : public TestCase
{
public:
	TestSessionTimeNodeConstruction() : TestCase("SessionTimeNode construction") {}

	bool Run() override
	{
		SessionTimeNode* node = new SessionTimeNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode GetType
class TestSessionTimeNodeGetType : public TestCase
{
public:
	TestSessionTimeNodeGetType() : TestCase("SessionTimeNode GetType") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		bool passed = (node.GetType() == SessionTimeNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0011);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode GetReadableType
class TestSessionTimeNodeGetReadableType : public TestCase
{
public:
	TestSessionTimeNodeGetReadableType() : TestCase("SessionTimeNode GetReadableType") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Session Time") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode GetTypeUuid
class TestSessionTimeNodeGetTypeUuid : public TestCase
{
public:
	TestSessionTimeNodeGetTypeUuid() : TestCase("SessionTimeNode GetTypeUuid") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, SessionTimeNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode GetRuleName
class TestSessionTimeNodeGetRuleName : public TestCase
{
public:
	TestSessionTimeNodeGetRuleName() : TestCase("SessionTimeNode GetRuleName") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_SessionTime") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode GetColor
class TestSessionTimeNodeGetColor : public TestCase
{
public:
	TestSessionTimeNodeGetColor() : TestCase("SessionTimeNode GetColor") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode Clone
class TestSessionTimeNodeClone : public TestCase
{
public:
	TestSessionTimeNodeClone() : TestCase("SessionTimeNode Clone") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == SessionTimeNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode output port constant
class TestSessionTimeNodeOutputPort : public TestCase
{
public:
	TestSessionTimeNodeOutputPort() : TestCase("SessionTimeNode output port constant") {}

	bool Run() override
	{
		bool passed = (SessionTimeNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode time unit constants
class TestSessionTimeNodeTimeUnits : public TestCase
{
public:
	TestSessionTimeNodeTimeUnits() : TestCase("SessionTimeNode time unit constants") {}

	bool Run() override
	{
		bool passed = (SessionTimeNode::UNIT_MILLISECONDS == 0);
		passed = passed && (SessionTimeNode::UNIT_SECONDS == 1);
		passed = passed && (SessionTimeNode::UNIT_MINUTES == 2);
		passed = passed && (SessionTimeNode::UNIT_HOURS == 3);
		passed = passed && (SessionTimeNode::UNIT_NUM == 4);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode IsDeprecated
class TestSessionTimeNodeIsDeprecated : public TestCase
{
public:
	TestSessionTimeNodeIsDeprecated() : TestCase("SessionTimeNode IsDeprecated") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		bool passed = (node.IsDeprecated() == true);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode GetNumSensors
class TestSessionTimeNodeGetNumSensors : public TestCase
{
public:
	TestSessionTimeNodeGetNumSensors() : TestCase("SessionTimeNode GetNumSensors") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		bool passed = (node.GetNumSensors() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode GetPaletteCategory
class TestSessionTimeNodeGetPaletteCategory : public TestCase
{
public:
	TestSessionTimeNodeGetPaletteCategory() : TestCase("SessionTimeNode GetPaletteCategory") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SessionTimeNodeTest : public Test
{
public:
	SessionTimeNodeTest() : Test("Graph::SessionTimeNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestSessionTimeNodeConstruction());
		AddTest(*new TestSessionTimeNodeGetType());
		AddTest(*new TestSessionTimeNodeGetReadableType());
		AddTest(*new TestSessionTimeNodeGetTypeUuid());
		AddTest(*new TestSessionTimeNodeGetRuleName());
		AddTest(*new TestSessionTimeNodeGetColor());
		AddTest(*new TestSessionTimeNodeClone());
		AddTest(*new TestSessionTimeNodeOutputPort());
		AddTest(*new TestSessionTimeNodeTimeUnits());
		AddTest(*new TestSessionTimeNodeIsDeprecated());
		AddTest(*new TestSessionTimeNodeGetNumSensors());
		AddTest(*new TestSessionTimeNodeGetPaletteCategory());
	}
};

Test* GetSessionTimeNodeTest()
{
	static SessionTimeNodeTest test;
	return &test;
}
