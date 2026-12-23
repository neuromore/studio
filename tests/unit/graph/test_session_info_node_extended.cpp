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

// Test SessionInfoNode multiple constructions
class TestSessionInfoNodeMultipleConstruction : public TestCase
{
public:
	TestSessionInfoNodeMultipleConstruction() : TestCase("SessionInfoNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			SessionInfoNode* node = new SessionInfoNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != SessionInfoNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode TYPE_ID consistency
class TestSessionInfoNodeTypeIdConsistency : public TestCase
{
public:
	TestSessionInfoNodeTypeIdConsistency() : TestCase("SessionInfoNode TYPE_ID consistency") {}

	bool Run() override
	{
		SessionInfoNode node1(nullptr);
		SessionInfoNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == SessionInfoNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode all output ports
class TestSessionInfoNodeAllOutputPorts : public TestCase
{
public:
	TestSessionInfoNodeAllOutputPorts() : TestCase("SessionInfoNode all output ports") {}

	bool Run() override
	{
		bool passed = (SessionInfoNode::OUTPUTPORT_TIME == 0);
		passed = passed && (SessionInfoNode::OUTPUTPORT_PAUSED == 1);
		passed = passed && (SessionInfoNode::OUTPUTPORT_POINTS == 2);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode all time units
class TestSessionInfoNodeAllTimeUnits : public TestCase
{
public:
	TestSessionInfoNodeAllTimeUnits() : TestCase("SessionInfoNode all time units") {}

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

// Test SessionInfoNode clone type preservation
class TestSessionInfoNodeCloneTypePreservation : public TestCase
{
public:
	TestSessionInfoNodeCloneTypePreservation() : TestCase("SessionInfoNode clone type preservation") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != SessionInfoNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode color components
class TestSessionInfoNodeColorComponents : public TestCase
{
public:
	TestSessionInfoNodeColorComponents() : TestCase("SessionInfoNode color components") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode readable type content
class TestSessionInfoNodeReadableTypeContent : public TestCase
{
public:
	TestSessionInfoNodeReadableTypeContent() : TestCase("SessionInfoNode readable type content") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Session Info") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode rule name format
class TestSessionInfoNodeRuleNameFormat : public TestCase
{
public:
	TestSessionInfoNodeRuleNameFormat() : TestCase("SessionInfoNode rule name format") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode UUID validity
class TestSessionInfoNodeUuidValidity : public TestCase
{
public:
	TestSessionInfoNodeUuidValidity() : TestCase("SessionInfoNode UUID validity") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode base type
class TestSessionInfoNodeBaseType : public TestCase
{
public:
	TestSessionInfoNodeBaseType() : TestCase("SessionInfoNode base type") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode num sensors
class TestSessionInfoNodeNumSensors : public TestCase
{
public:
	TestSessionInfoNodeNumSensors() : TestCase("SessionInfoNode num sensors") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		bool passed = (node.GetNumSensors() == 3);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode static UUID consistency
class TestSessionInfoNodeStaticUuidConsistency : public TestCase
{
public:
	TestSessionInfoNodeStaticUuidConsistency() : TestCase("SessionInfoNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = SessionInfoNode::Uuid();
		const char* uuid2 = SessionInfoNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode rapid clones
class TestSessionInfoNodeRapidClones : public TestCase
{
public:
	TestSessionInfoNodeRapidClones() : TestCase("SessionInfoNode rapid clones") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 20; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned == nullptr)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode palette category
class TestSessionInfoNodePaletteCategory : public TestCase
{
public:
	TestSessionInfoNodePaletteCategory() : TestCase("SessionInfoNode palette category") {}

	bool Run() override
	{
		SessionInfoNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test SessionInfoNode color consistency
class TestSessionInfoNodeColorConsistency : public TestCase
{
public:
	TestSessionInfoNodeColorConsistency() : TestCase("SessionInfoNode color consistency") {}

	bool Run() override
	{
		SessionInfoNode node1(nullptr);
		SessionInfoNode node2(nullptr);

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
class SessionInfoNodeExtendedTest : public Test
{
public:
	SessionInfoNodeExtendedTest() : Test("Graph::SessionInfoNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestSessionInfoNodeMultipleConstruction());
		AddTest(*new TestSessionInfoNodeTypeIdConsistency());
		AddTest(*new TestSessionInfoNodeAllOutputPorts());
		AddTest(*new TestSessionInfoNodeAllTimeUnits());
		AddTest(*new TestSessionInfoNodeCloneTypePreservation());
		AddTest(*new TestSessionInfoNodeColorComponents());
		AddTest(*new TestSessionInfoNodeReadableTypeContent());
		AddTest(*new TestSessionInfoNodeRuleNameFormat());
		AddTest(*new TestSessionInfoNodeUuidValidity());
		AddTest(*new TestSessionInfoNodeBaseType());
		AddTest(*new TestSessionInfoNodeNumSensors());
		AddTest(*new TestSessionInfoNodeStaticUuidConsistency());
		AddTest(*new TestSessionInfoNodeRapidClones());
		AddTest(*new TestSessionInfoNodePaletteCategory());
		AddTest(*new TestSessionInfoNodeColorConsistency());
	}
};

Test* GetSessionInfoNodeExtendedTest()
{
	static SessionInfoNodeExtendedTest test;
	return &test;
}
