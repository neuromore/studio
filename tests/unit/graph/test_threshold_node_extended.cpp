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
#include <Engine/Graph/ThresholdNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ThresholdNode TYPE_ID value
class TestThresholdNodeTypeIdValue : public TestCase
{
public:
	TestThresholdNodeTypeIdValue() : TestCase("ThresholdNode TYPE_ID value is 0x0037") {}

	bool Run() override
	{
		bool passed = (ThresholdNode::TYPE_ID == 0x0037);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode input port value ordering
class TestThresholdNodeInputPortOrdering : public TestCase
{
public:
	TestThresholdNodeInputPortOrdering() : TestCase("ThresholdNode input port ordering") {}

	bool Run() override
	{
		bool passed = (ThresholdNode::INPUTPORT_VALUE < ThresholdNode::INPUTPORT_LOW_THRESHOLD);
		passed = passed && (ThresholdNode::INPUTPORT_LOW_THRESHOLD < ThresholdNode::INPUTPORT_HIGH_THRESHOLD);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode output port value ordering
class TestThresholdNodeOutputPortOrdering : public TestCase
{
public:
	TestThresholdNodeOutputPortOrdering() : TestCase("ThresholdNode output port ordering") {}

	bool Run() override
	{
		bool passed = (ThresholdNode::OUTPUTPORT_RATIO < ThresholdNode::OUTPUTPORT_AUGMENT);
		passed = passed && (ThresholdNode::OUTPUTPORT_AUGMENT < ThresholdNode::OUTPUTPORT_INHIBIT);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode attribute constants ordering
class TestThresholdNodeAttributeOrdering : public TestCase
{
public:
	TestThresholdNodeAttributeOrdering() : TestCase("ThresholdNode attribute ordering") {}

	bool Run() override
	{
		bool passed = (ThresholdNode::ATTRIB_INTERVAL_LENGTH == 0);
		passed = passed && (ThresholdNode::ATTRIB_USE_RANGE == 1);
		passed = passed && (ThresholdNode::ATTRIB_LOW_THRESHOLD == 2);
		passed = passed && (ThresholdNode::ATTRIB_HIGH_THRESHOLD == 3);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode multiple instance independence
class TestThresholdNodeMultipleInstances : public TestCase
{
public:
	TestThresholdNodeMultipleInstances() : TestCase("ThresholdNode multiple instance independence") {}

	bool Run() override
	{
		ThresholdNode node1(nullptr);
		ThresholdNode node2(nullptr);

		bool passed = (&node1 != &node2);
		passed = passed && (node1.GetType() == node2.GetType());
		passed = passed && (strcmp(node1.GetTypeUuid(), node2.GetTypeUuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode color components
class TestThresholdNodeColorComponents : public TestCase
{
public:
	TestThresholdNodeColorComponents() : TestCase("ThresholdNode color components valid") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);
		Color color = node.GetColor();

		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);
		passed = passed && (color.a >= 0.0f && color.a <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode clone type consistency
class TestThresholdNodeCloneTypeConsistency : public TestCase
{
public:
	TestThresholdNodeCloneTypeConsistency() : TestCase("ThresholdNode clone type consistency") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);
		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == node.GetType());
		passed = passed && (strcmp(cloned->GetTypeUuid(), node.GetTypeUuid()) == 0);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode UUID format
class TestThresholdNodeUuidFormat : public TestCase
{
public:
	TestThresholdNodeUuidFormat() : TestCase("ThresholdNode UUID format valid") {}

	bool Run() override
	{
		const char* uuid = ThresholdNode::Uuid();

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

// Test ThresholdNode readable type not empty
class TestThresholdNodeReadableTypeNotEmpty : public TestCase
{
public:
	TestThresholdNodeReadableTypeNotEmpty() : TestCase("ThresholdNode readable type not empty") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);
		const char* readable = node.GetReadableType();

		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Threshold") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode rule name format
class TestThresholdNodeRuleNameFormat : public TestCase
{
public:
	TestThresholdNodeRuleNameFormat() : TestCase("ThresholdNode rule name format") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);
		const char* ruleName = node.GetRuleName();

		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode palette category is BIO
class TestThresholdNodePaletteCategoryBio : public TestCase
{
public:
	TestThresholdNodePaletteCategoryBio() : TestCase("ThresholdNode palette category is BIO") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);
		uint32 category = node.GetPaletteCategory();

		bool passed = (category == SPNode::CATEGORY_BIO);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode input port value starts at zero
class TestThresholdNodeInputPortStartsAtZero : public TestCase
{
public:
	TestThresholdNodeInputPortStartsAtZero() : TestCase("ThresholdNode input port starts at zero") {}

	bool Run() override
	{
		bool passed = (ThresholdNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode output port ratio starts at zero
class TestThresholdNodeOutputPortStartsAtZero : public TestCase
{
public:
	TestThresholdNodeOutputPortStartsAtZero() : TestCase("ThresholdNode output port starts at zero") {}

	bool Run() override
	{
		bool passed = (ThresholdNode::OUTPUTPORT_RATIO == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode consecutive input ports
class TestThresholdNodeConsecutiveInputPorts : public TestCase
{
public:
	TestThresholdNodeConsecutiveInputPorts() : TestCase("ThresholdNode consecutive input ports") {}

	bool Run() override
	{
		bool passed = (ThresholdNode::INPUTPORT_LOW_THRESHOLD == ThresholdNode::INPUTPORT_VALUE + 1);
		passed = passed && (ThresholdNode::INPUTPORT_HIGH_THRESHOLD == ThresholdNode::INPUTPORT_LOW_THRESHOLD + 1);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode consecutive output ports
class TestThresholdNodeConsecutiveOutputPorts : public TestCase
{
public:
	TestThresholdNodeConsecutiveOutputPorts() : TestCase("ThresholdNode consecutive output ports") {}

	bool Run() override
	{
		bool passed = (ThresholdNode::OUTPUTPORT_AUGMENT == ThresholdNode::OUTPUTPORT_RATIO + 1);
		passed = passed && (ThresholdNode::OUTPUTPORT_INHIBIT == ThresholdNode::OUTPUTPORT_AUGMENT + 1);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ThresholdNodeExtendedTest : public Test
{
public:
	ThresholdNodeExtendedTest() : Test("Graph::ThresholdNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestThresholdNodeTypeIdValue());
		AddTest(*new TestThresholdNodeInputPortOrdering());
		AddTest(*new TestThresholdNodeOutputPortOrdering());
		AddTest(*new TestThresholdNodeAttributeOrdering());
		AddTest(*new TestThresholdNodeMultipleInstances());
		AddTest(*new TestThresholdNodeColorComponents());
		AddTest(*new TestThresholdNodeCloneTypeConsistency());
		AddTest(*new TestThresholdNodeUuidFormat());
		AddTest(*new TestThresholdNodeReadableTypeNotEmpty());
		AddTest(*new TestThresholdNodeRuleNameFormat());
		AddTest(*new TestThresholdNodePaletteCategoryBio());
		AddTest(*new TestThresholdNodeInputPortStartsAtZero());
		AddTest(*new TestThresholdNodeOutputPortStartsAtZero());
		AddTest(*new TestThresholdNodeConsecutiveInputPorts());
		AddTest(*new TestThresholdNodeConsecutiveOutputPorts());
	}
};

Test* GetThresholdNodeExtendedTest()
{
	static ThresholdNodeExtendedTest test;
	return &test;
}
