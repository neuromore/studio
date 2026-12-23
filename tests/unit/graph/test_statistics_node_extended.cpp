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
#include <Engine/Graph/StatisticsNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test StatisticsNode multiple constructions
class TestStatisticsNodeMultipleConstruction : public TestCase
{
public:
	TestStatisticsNodeMultipleConstruction() : TestCase("StatisticsNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			StatisticsNode* node = new StatisticsNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != StatisticsNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode TYPE_ID consistency
class TestStatisticsNodeTypeIdConsistency : public TestCase
{
public:
	TestStatisticsNodeTypeIdConsistency() : TestCase("StatisticsNode TYPE_ID consistency") {}

	bool Run() override
	{
		StatisticsNode node1(nullptr);
		StatisticsNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == StatisticsNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode input port
class TestStatisticsNodeInputPort : public TestCase
{
public:
	TestStatisticsNodeInputPort() : TestCase("StatisticsNode input port") {}

	bool Run() override
	{
		bool passed = (StatisticsNode::INPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode output port
class TestStatisticsNodeOutputPort : public TestCase
{
public:
	TestStatisticsNodeOutputPort() : TestCase("StatisticsNode output port") {}

	bool Run() override
	{
		bool passed = (StatisticsNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode all attribute constants
class TestStatisticsNodeAllAttributeConstants : public TestCase
{
public:
	TestStatisticsNodeAllAttributeConstants() : TestCase("StatisticsNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (StatisticsNode::ATTRIB_INTERVAL_TYPE == 0);
		passed = passed && (StatisticsNode::ATTRIB_INTERVAL_DURATION == 1);
		passed = passed && (StatisticsNode::ATTRIB_INTERVAL_SIZE == 2);
		passed = passed && (StatisticsNode::ATTRIB_TYPE == 3);
		passed = passed && (StatisticsNode::ATTRIB_PERCENTILE == 4);
		passed = passed && (StatisticsNode::ATTRIB_EPOCHMODE == 5);
		passed = passed && (StatisticsNode::ATTRIB_ZEROPADDING == 6);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode interval type constants
class TestStatisticsNodeAllIntervalTypes : public TestCase
{
public:
	TestStatisticsNodeAllIntervalTypes() : TestCase("StatisticsNode all interval types") {}

	bool Run() override
	{
		bool passed = (StatisticsNode::INTERVALTYPE_DURATION == 0);
		passed = passed && (StatisticsNode::INTERVALTYPE_NUMSAMPLES == 1);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode epoch mode constants
class TestStatisticsNodeAllEpochModes : public TestCase
{
public:
	TestStatisticsNodeAllEpochModes() : TestCase("StatisticsNode all epoch modes") {}

	bool Run() override
	{
		bool passed = (StatisticsNode::EPOCHMODE_ON == 0);
		passed = passed && (StatisticsNode::EPOCHMODE_OFF == 1);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode clone type preservation
class TestStatisticsNodeCloneTypePreservation : public TestCase
{
public:
	TestStatisticsNodeCloneTypePreservation() : TestCase("StatisticsNode clone type preservation") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != StatisticsNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode color components
class TestStatisticsNodeColorComponents : public TestCase
{
public:
	TestStatisticsNodeColorComponents() : TestCase("StatisticsNode color components") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode readable type content
class TestStatisticsNodeReadableTypeContent : public TestCase
{
public:
	TestStatisticsNodeReadableTypeContent() : TestCase("StatisticsNode readable type content") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Statistics") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode rule name format
class TestStatisticsNodeRuleNameFormat : public TestCase
{
public:
	TestStatisticsNodeRuleNameFormat() : TestCase("StatisticsNode rule name format") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode UUID validity
class TestStatisticsNodeUuidValidity : public TestCase
{
public:
	TestStatisticsNodeUuidValidity() : TestCase("StatisticsNode UUID validity") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode base type
class TestStatisticsNodeBaseType : public TestCase
{
public:
	TestStatisticsNodeBaseType() : TestCase("StatisticsNode base type") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode static UUID consistency
class TestStatisticsNodeStaticUuidConsistency : public TestCase
{
public:
	TestStatisticsNodeStaticUuidConsistency() : TestCase("StatisticsNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = StatisticsNode::Uuid();
		const char* uuid2 = StatisticsNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode rapid clones
class TestStatisticsNodeRapidClones : public TestCase
{
public:
	TestStatisticsNodeRapidClones() : TestCase("StatisticsNode rapid clones") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);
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

// Main test class
class StatisticsNodeExtendedTest : public Test
{
public:
	StatisticsNodeExtendedTest() : Test("Graph::StatisticsNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestStatisticsNodeMultipleConstruction());
		AddTest(*new TestStatisticsNodeTypeIdConsistency());
		AddTest(*new TestStatisticsNodeInputPort());
		AddTest(*new TestStatisticsNodeOutputPort());
		AddTest(*new TestStatisticsNodeAllAttributeConstants());
		AddTest(*new TestStatisticsNodeAllIntervalTypes());
		AddTest(*new TestStatisticsNodeAllEpochModes());
		AddTest(*new TestStatisticsNodeCloneTypePreservation());
		AddTest(*new TestStatisticsNodeColorComponents());
		AddTest(*new TestStatisticsNodeReadableTypeContent());
		AddTest(*new TestStatisticsNodeRuleNameFormat());
		AddTest(*new TestStatisticsNodeUuidValidity());
		AddTest(*new TestStatisticsNodeBaseType());
		AddTest(*new TestStatisticsNodeStaticUuidConsistency());
		AddTest(*new TestStatisticsNodeRapidClones());
	}
};

Test* GetStatisticsNodeExtendedTest()
{
	static StatisticsNodeExtendedTest test;
	return &test;
}
