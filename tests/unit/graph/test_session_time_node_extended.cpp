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

// Test SessionTimeNode multiple constructions
class TestSessionTimeNodeMultipleConstruction : public TestCase
{
public:
	TestSessionTimeNodeMultipleConstruction() : TestCase("SessionTimeNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			SessionTimeNode* node = new SessionTimeNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != SessionTimeNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode TYPE_ID consistency
class TestSessionTimeNodeTypeIdConsistency : public TestCase
{
public:
	TestSessionTimeNodeTypeIdConsistency() : TestCase("SessionTimeNode TYPE_ID consistency") {}

	bool Run() override
	{
		SessionTimeNode node1(nullptr);
		SessionTimeNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == SessionTimeNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode output port
class TestSessionTimeNodeOutputPort : public TestCase
{
public:
	TestSessionTimeNodeOutputPort() : TestCase("SessionTimeNode output port") {}

	bool Run() override
	{
		bool passed = (SessionTimeNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode all time units
class TestSessionTimeNodeAllTimeUnits : public TestCase
{
public:
	TestSessionTimeNodeAllTimeUnits() : TestCase("SessionTimeNode all time units") {}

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

// Test SessionTimeNode deprecated
class TestSessionTimeNodeDeprecated : public TestCase
{
public:
	TestSessionTimeNodeDeprecated() : TestCase("SessionTimeNode deprecated") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		bool passed = (node.IsDeprecated() == true);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode clone type preservation
class TestSessionTimeNodeCloneTypePreservation : public TestCase
{
public:
	TestSessionTimeNodeCloneTypePreservation() : TestCase("SessionTimeNode clone type preservation") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != SessionTimeNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode color components
class TestSessionTimeNodeColorComponents : public TestCase
{
public:
	TestSessionTimeNodeColorComponents() : TestCase("SessionTimeNode color components") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode readable type content
class TestSessionTimeNodeReadableTypeContent : public TestCase
{
public:
	TestSessionTimeNodeReadableTypeContent() : TestCase("SessionTimeNode readable type content") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Session Time") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode rule name format
class TestSessionTimeNodeRuleNameFormat : public TestCase
{
public:
	TestSessionTimeNodeRuleNameFormat() : TestCase("SessionTimeNode rule name format") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode UUID validity
class TestSessionTimeNodeUuidValidity : public TestCase
{
public:
	TestSessionTimeNodeUuidValidity() : TestCase("SessionTimeNode UUID validity") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode base type
class TestSessionTimeNodeBaseType : public TestCase
{
public:
	TestSessionTimeNodeBaseType() : TestCase("SessionTimeNode base type") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode num sensors
class TestSessionTimeNodeNumSensors : public TestCase
{
public:
	TestSessionTimeNodeNumSensors() : TestCase("SessionTimeNode num sensors") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		bool passed = (node.GetNumSensors() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode static UUID consistency
class TestSessionTimeNodeStaticUuidConsistency : public TestCase
{
public:
	TestSessionTimeNodeStaticUuidConsistency() : TestCase("SessionTimeNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = SessionTimeNode::Uuid();
		const char* uuid2 = SessionTimeNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode palette category
class TestSessionTimeNodePaletteCategory : public TestCase
{
public:
	TestSessionTimeNodePaletteCategory() : TestCase("SessionTimeNode palette category") {}

	bool Run() override
	{
		SessionTimeNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test SessionTimeNode color consistency
class TestSessionTimeNodeColorConsistency : public TestCase
{
public:
	TestSessionTimeNodeColorConsistency() : TestCase("SessionTimeNode color consistency") {}

	bool Run() override
	{
		SessionTimeNode node1(nullptr);
		SessionTimeNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SessionTimeNodeExtendedTest : public Test
{
public:
	SessionTimeNodeExtendedTest() : Test("Graph::SessionTimeNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestSessionTimeNodeMultipleConstruction());
		AddTest(*new TestSessionTimeNodeTypeIdConsistency());
		AddTest(*new TestSessionTimeNodeOutputPort());
		AddTest(*new TestSessionTimeNodeAllTimeUnits());
		AddTest(*new TestSessionTimeNodeDeprecated());
		AddTest(*new TestSessionTimeNodeCloneTypePreservation());
		AddTest(*new TestSessionTimeNodeColorComponents());
		AddTest(*new TestSessionTimeNodeReadableTypeContent());
		AddTest(*new TestSessionTimeNodeRuleNameFormat());
		AddTest(*new TestSessionTimeNodeUuidValidity());
		AddTest(*new TestSessionTimeNodeBaseType());
		AddTest(*new TestSessionTimeNodeNumSensors());
		AddTest(*new TestSessionTimeNodeStaticUuidConsistency());
		AddTest(*new TestSessionTimeNodePaletteCategory());
		AddTest(*new TestSessionTimeNodeColorConsistency());
	}
};

Test* GetSessionTimeNodeExtendedTest()
{
	static SessionTimeNodeExtendedTest test;
	return &test;
}
