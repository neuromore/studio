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

// Test DelayNode TYPE_ID value
class TestDelayNodeTypeIdValue : public TestCase
{
public:
	TestDelayNodeTypeIdValue() : TestCase("DelayNode TYPE_ID value is 0x0027") {}

	bool Run() override
	{
		bool passed = (DelayNode::TYPE_ID == 0x0027);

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

// Test DelayNode attribute constants ordering
class TestDelayNodeAttributeOrdering : public TestCase
{
public:
	TestDelayNodeAttributeOrdering() : TestCase("DelayNode attribute ordering") {}

	bool Run() override
	{
		bool passed = (DelayNode::ATTRIB_DELAY_SETBYTIME == 0);
		passed = passed && (DelayNode::ATTRIB_DELAY_DURATION == 1);
		passed = passed && (DelayNode::ATTRIB_DELAY_NUMSAMPLES == 2);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode consecutive attributes
class TestDelayNodeConsecutiveAttributes : public TestCase
{
public:
	TestDelayNodeConsecutiveAttributes() : TestCase("DelayNode consecutive attributes") {}

	bool Run() override
	{
		bool passed = (DelayNode::ATTRIB_DELAY_DURATION == DelayNode::ATTRIB_DELAY_SETBYTIME + 1);
		passed = passed && (DelayNode::ATTRIB_DELAY_NUMSAMPLES == DelayNode::ATTRIB_DELAY_DURATION + 1);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode multiple instance independence
class TestDelayNodeMultipleInstances : public TestCase
{
public:
	TestDelayNodeMultipleInstances() : TestCase("DelayNode multiple instance independence") {}

	bool Run() override
	{
		DelayNode node1(nullptr);
		DelayNode node2(nullptr);

		bool passed = (&node1 != &node2);
		passed = passed && (node1.GetType() == node2.GetType());
		passed = passed && (strcmp(node1.GetTypeUuid(), node2.GetTypeUuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode color components
class TestDelayNodeColorComponents : public TestCase
{
public:
	TestDelayNodeColorComponents() : TestCase("DelayNode color components valid") {}

	bool Run() override
	{
		DelayNode node(nullptr);
		Color color = node.GetColor();

		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode clone type consistency
class TestDelayNodeCloneTypeConsistency : public TestCase
{
public:
	TestDelayNodeCloneTypeConsistency() : TestCase("DelayNode clone type consistency") {}

	bool Run() override
	{
		DelayNode node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == node.GetType());
		passed = passed && (strcmp(cloned->GetTypeUuid(), node.GetTypeUuid()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode UUID format
class TestDelayNodeUuidFormat : public TestCase
{
public:
	TestDelayNodeUuidFormat() : TestCase("DelayNode UUID format valid") {}

	bool Run() override
	{
		const char* uuid = DelayNode::Uuid();

		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) == 36);  // UUID format: 8-4-4-4-12
		passed = passed && (uuid[8] == '-');
		passed = passed && (uuid[13] == '-');
		passed = passed && (uuid[18] == '-');
		passed = passed && (uuid[23] == '-');

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode readable type
class TestDelayNodeReadableType : public TestCase
{
public:
	TestDelayNodeReadableType() : TestCase("DelayNode readable type is Delay") {}

	bool Run() override
	{
		DelayNode node(nullptr);
		const char* readable = node.GetReadableType();

		bool passed = (readable != nullptr);
		passed = passed && (strcmp(readable, "Delay") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode rule name format
class TestDelayNodeRuleNameFormat : public TestCase
{
public:
	TestDelayNodeRuleNameFormat() : TestCase("DelayNode rule name format") {}

	bool Run() override
	{
		DelayNode node(nullptr);
		const char* ruleName = node.GetRuleName();

		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);
		passed = passed && (strcmp(ruleName, "NODE_Delay") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode palette category is UTILS
class TestDelayNodePaletteCategoryUtils : public TestCase
{
public:
	TestDelayNodePaletteCategoryUtils() : TestCase("DelayNode palette category is UTILS") {}

	bool Run() override
	{
		DelayNode node(nullptr);
		uint32 category = node.GetPaletteCategory();

		bool passed = (category == SPNode::CATEGORY_UTILS);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode input equals output port index
class TestDelayNodePortIndexEquality : public TestCase
{
public:
	TestDelayNodePortIndexEquality() : TestCase("DelayNode input equals output port index") {}

	bool Run() override
	{
		bool passed = (DelayNode::INPUTPORT_VALUE == DelayNode::OUTPUTPORT_RESULT);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode on heap allocation
class TestDelayNodeOnHeap : public TestCase
{
public:
	TestDelayNodeOnHeap() : TestCase("DelayNode on heap allocation") {}

	bool Run() override
	{
		DelayNode* node = new DelayNode(nullptr);

		bool passed = (node != nullptr);
		passed = passed && (node->GetType() == DelayNode::TYPE_ID);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode static UUID consistency
class TestDelayNodeStaticUuidConsistency : public TestCase
{
public:
	TestDelayNodeStaticUuidConsistency() : TestCase("DelayNode static UUID consistency") {}

	bool Run() override
	{
		DelayNode node(nullptr);

		bool passed = (strcmp(DelayNode::Uuid(), node.GetTypeUuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DelayNode attribute starts at zero
class TestDelayNodeAttributeStartsAtZero : public TestCase
{
public:
	TestDelayNodeAttributeStartsAtZero() : TestCase("DelayNode attribute starts at zero") {}

	bool Run() override
	{
		bool passed = (DelayNode::ATTRIB_DELAY_SETBYTIME == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class DelayNodeExtendedTest : public Test
{
public:
	DelayNodeExtendedTest() : Test("Graph::DelayNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestDelayNodeTypeIdValue());
		AddTest(*new TestDelayNodePortConstants());
		AddTest(*new TestDelayNodeAttributeOrdering());
		AddTest(*new TestDelayNodeConsecutiveAttributes());
		AddTest(*new TestDelayNodeMultipleInstances());
		AddTest(*new TestDelayNodeColorComponents());
		AddTest(*new TestDelayNodeCloneTypeConsistency());
		AddTest(*new TestDelayNodeUuidFormat());
		AddTest(*new TestDelayNodeReadableType());
		AddTest(*new TestDelayNodeRuleNameFormat());
		AddTest(*new TestDelayNodePaletteCategoryUtils());
		AddTest(*new TestDelayNodePortIndexEquality());
		AddTest(*new TestDelayNodeOnHeap());
		AddTest(*new TestDelayNodeStaticUuidConsistency());
		AddTest(*new TestDelayNodeAttributeStartsAtZero());
	}
};

Test* GetDelayNodeExtendedTest()
{
	static DelayNodeExtendedTest test;
	return &test;
}
