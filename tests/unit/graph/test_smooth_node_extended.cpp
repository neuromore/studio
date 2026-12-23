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
#include <Engine/Graph/SmoothNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SmoothNode TYPE_ID value
class TestSmoothNodeTypeIdValue : public TestCase
{
public:
	TestSmoothNodeTypeIdValue() : TestCase("SmoothNode TYPE_ID value is 0x0013") {}

	bool Run() override
	{
		bool passed = (SmoothNode::TYPE_ID == 0x0013);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode single input/output port
class TestSmoothNodeSinglePorts : public TestCase
{
public:
	TestSmoothNodeSinglePorts() : TestCase("SmoothNode single input/output port") {}

	bool Run() override
	{
		bool passed = (SmoothNode::INPUTPORT == 0);
		passed = passed && (SmoothNode::OUTPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode port ID constants
class TestSmoothNodePortIdConstants : public TestCase
{
public:
	TestSmoothNodePortIdConstants() : TestCase("SmoothNode port ID constants") {}

	bool Run() override
	{
		bool passed = (SmoothNode::PORTID_INPUT == 0);
		passed = passed && (SmoothNode::PORTID_OUTPUT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode attribute constants
class TestSmoothNodeAttributeConstants : public TestCase
{
public:
	TestSmoothNodeAttributeConstants() : TestCase("SmoothNode attribute constants") {}

	bool Run() override
	{
		bool passed = (SmoothNode::ATTRIB_INTERPOLATIONSPEED == 0);
		passed = passed && (SmoothNode::ATTRIB_STARTVALUE == 1);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode multiple instance independence
class TestSmoothNodeMultipleInstances : public TestCase
{
public:
	TestSmoothNodeMultipleInstances() : TestCase("SmoothNode multiple instance independence") {}

	bool Run() override
	{
		SmoothNode node1(nullptr);
		SmoothNode node2(nullptr);

		bool passed = (&node1 != &node2);
		passed = passed && (node1.GetType() == node2.GetType());
		passed = passed && (strcmp(node1.GetTypeUuid(), node2.GetTypeUuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode color components
class TestSmoothNodeColorComponents : public TestCase
{
public:
	TestSmoothNodeColorComponents() : TestCase("SmoothNode color components valid") {}

	bool Run() override
	{
		SmoothNode node(nullptr);
		Color color = node.GetColor();

		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode clone type consistency
class TestSmoothNodeCloneTypeConsistency : public TestCase
{
public:
	TestSmoothNodeCloneTypeConsistency() : TestCase("SmoothNode clone type consistency") {}

	bool Run() override
	{
		SmoothNode node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == node.GetType());
		passed = passed && (strcmp(cloned->GetTypeUuid(), node.GetTypeUuid()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode UUID format
class TestSmoothNodeUuidFormat : public TestCase
{
public:
	TestSmoothNodeUuidFormat() : TestCase("SmoothNode UUID format valid") {}

	bool Run() override
	{
		const char* uuid = SmoothNode::Uuid();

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

// Test SmoothNode readable type
class TestSmoothNodeReadableType : public TestCase
{
public:
	TestSmoothNodeReadableType() : TestCase("SmoothNode readable type is Smoothing") {}

	bool Run() override
	{
		SmoothNode node(nullptr);
		const char* readable = node.GetReadableType();

		bool passed = (readable != nullptr);
		passed = passed && (strcmp(readable, "Smoothing") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode rule name format
class TestSmoothNodeRuleNameFormat : public TestCase
{
public:
	TestSmoothNodeRuleNameFormat() : TestCase("SmoothNode rule name format") {}

	bool Run() override
	{
		SmoothNode node(nullptr);
		const char* ruleName = node.GetRuleName();

		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);
		passed = passed && (strcmp(ruleName, "NODE_Smooth") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode palette category is UTILS
class TestSmoothNodePaletteCategoryUtils : public TestCase
{
public:
	TestSmoothNodePaletteCategoryUtils() : TestCase("SmoothNode palette category is UTILS") {}

	bool Run() override
	{
		SmoothNode node(nullptr);
		uint32 category = node.GetPaletteCategory();

		bool passed = (category == SPNode::CATEGORY_UTILS);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode input equals output port index
class TestSmoothNodePortIndexEquality : public TestCase
{
public:
	TestSmoothNodePortIndexEquality() : TestCase("SmoothNode input equals output port index") {}

	bool Run() override
	{
		bool passed = (SmoothNode::INPUTPORT == SmoothNode::OUTPUTPORT);
		passed = passed && (SmoothNode::PORTID_INPUT == SmoothNode::PORTID_OUTPUT);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode consecutive attributes
class TestSmoothNodeConsecutiveAttributes : public TestCase
{
public:
	TestSmoothNodeConsecutiveAttributes() : TestCase("SmoothNode consecutive attributes") {}

	bool Run() override
	{
		bool passed = (SmoothNode::ATTRIB_STARTVALUE == SmoothNode::ATTRIB_INTERPOLATIONSPEED + 1);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode on heap allocation
class TestSmoothNodeOnHeap : public TestCase
{
public:
	TestSmoothNodeOnHeap() : TestCase("SmoothNode on heap allocation") {}

	bool Run() override
	{
		SmoothNode* node = new SmoothNode(nullptr);

		bool passed = (node != nullptr);
		passed = passed && (node->GetType() == SmoothNode::TYPE_ID);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode static UUID consistency
class TestSmoothNodeStaticUuidConsistency : public TestCase
{
public:
	TestSmoothNodeStaticUuidConsistency() : TestCase("SmoothNode static UUID consistency") {}

	bool Run() override
	{
		SmoothNode node(nullptr);

		bool passed = (strcmp(SmoothNode::Uuid(), node.GetTypeUuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SmoothNodeExtendedTest : public Test
{
public:
	SmoothNodeExtendedTest() : Test("Graph::SmoothNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestSmoothNodeTypeIdValue());
		AddTest(*new TestSmoothNodeSinglePorts());
		AddTest(*new TestSmoothNodePortIdConstants());
		AddTest(*new TestSmoothNodeAttributeConstants());
		AddTest(*new TestSmoothNodeMultipleInstances());
		AddTest(*new TestSmoothNodeColorComponents());
		AddTest(*new TestSmoothNodeCloneTypeConsistency());
		AddTest(*new TestSmoothNodeUuidFormat());
		AddTest(*new TestSmoothNodeReadableType());
		AddTest(*new TestSmoothNodeRuleNameFormat());
		AddTest(*new TestSmoothNodePaletteCategoryUtils());
		AddTest(*new TestSmoothNodePortIndexEquality());
		AddTest(*new TestSmoothNodeConsecutiveAttributes());
		AddTest(*new TestSmoothNodeOnHeap());
		AddTest(*new TestSmoothNodeStaticUuidConsistency());
	}
};

Test* GetSmoothNodeExtendedTest()
{
	static SmoothNodeExtendedTest test;
	return &test;
}
