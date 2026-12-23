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

// Test LogicNode multiple constructions
class TestLogicNodeMultipleConstruction : public TestCase
{
public:
	TestLogicNodeMultipleConstruction() : TestCase("LogicNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			LogicNode* node = new LogicNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != LogicNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode TYPE_ID consistency
class TestLogicNodeTypeIdConsistency : public TestCase
{
public:
	TestLogicNodeTypeIdConsistency() : TestCase("LogicNode TYPE_ID consistency") {}

	bool Run() override
	{
		LogicNode node1(nullptr);
		LogicNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == LogicNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode input port X
class TestLogicNodeInputPortX : public TestCase
{
public:
	TestLogicNodeInputPortX() : TestCase("LogicNode input port X") {}

	bool Run() override
	{
		bool passed = (LogicNode::INPUTPORT_X == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode input port Y
class TestLogicNodeInputPortY : public TestCase
{
public:
	TestLogicNodeInputPortY() : TestCase("LogicNode input port Y") {}

	bool Run() override
	{
		bool passed = (LogicNode::INPUTPORT_Y == 1);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode output port
class TestLogicNodeOutputPort : public TestCase
{
public:
	TestLogicNodeOutputPort() : TestCase("LogicNode output port") {}

	bool Run() override
	{
		bool passed = (LogicNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode clone type preservation
class TestLogicNodeCloneTypePreservation : public TestCase
{
public:
	TestLogicNodeCloneTypePreservation() : TestCase("LogicNode clone type preservation") {}

	bool Run() override
	{
		LogicNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != LogicNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode color components
class TestLogicNodeColorComponents : public TestCase
{
public:
	TestLogicNodeColorComponents() : TestCase("LogicNode color components") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode readable type
class TestLogicNodeReadableType : public TestCase
{
public:
	TestLogicNodeReadableType() : TestCase("LogicNode readable type") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode rule name format
class TestLogicNodeRuleNameFormat : public TestCase
{
public:
	TestLogicNodeRuleNameFormat() : TestCase("LogicNode rule name format") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode UUID validity
class TestLogicNodeUuidValidity : public TestCase
{
public:
	TestLogicNodeUuidValidity() : TestCase("LogicNode UUID validity") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode base type
class TestLogicNodeBaseType : public TestCase
{
public:
	TestLogicNodeBaseType() : TestCase("LogicNode base type") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode static UUID consistency
class TestLogicNodeStaticUuidConsistency : public TestCase
{
public:
	TestLogicNodeStaticUuidConsistency() : TestCase("LogicNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = LogicNode::Uuid();
		const char* uuid2 = LogicNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode rapid clones
class TestLogicNodeRapidClones : public TestCase
{
public:
	TestLogicNodeRapidClones() : TestCase("LogicNode rapid clones") {}

	bool Run() override
	{
		LogicNode node(nullptr);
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

// Test LogicNode palette category
class TestLogicNodePaletteCategory : public TestCase
{
public:
	TestLogicNodePaletteCategory() : TestCase("LogicNode palette category") {}

	bool Run() override
	{
		LogicNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test LogicNode color consistency
class TestLogicNodeColorConsistency : public TestCase
{
public:
	TestLogicNodeColorConsistency() : TestCase("LogicNode color consistency") {}

	bool Run() override
	{
		LogicNode node1(nullptr);
		LogicNode node2(nullptr);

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
class LogicNodeExtendedTest : public Test
{
public:
	LogicNodeExtendedTest() : Test("Graph::LogicNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestLogicNodeMultipleConstruction());
		AddTest(*new TestLogicNodeTypeIdConsistency());
		AddTest(*new TestLogicNodeInputPortX());
		AddTest(*new TestLogicNodeInputPortY());
		AddTest(*new TestLogicNodeOutputPort());
		AddTest(*new TestLogicNodeCloneTypePreservation());
		AddTest(*new TestLogicNodeColorComponents());
		AddTest(*new TestLogicNodeReadableType());
		AddTest(*new TestLogicNodeRuleNameFormat());
		AddTest(*new TestLogicNodeUuidValidity());
		AddTest(*new TestLogicNodeBaseType());
		AddTest(*new TestLogicNodeStaticUuidConsistency());
		AddTest(*new TestLogicNodeRapidClones());
		AddTest(*new TestLogicNodePaletteCategory());
		AddTest(*new TestLogicNodeColorConsistency());
	}
};

Test* GetLogicNodeExtendedTest()
{
	static LogicNodeExtendedTest test;
	return &test;
}
