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

// Test ThresholdNode construction
class TestThresholdNodeConstruction : public TestCase
{
public:
	TestThresholdNodeConstruction() : TestCase("ThresholdNode construction") {}

	bool Run() override
	{
		ThresholdNode* node = new ThresholdNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode GetType
class TestThresholdNodeGetType : public TestCase
{
public:
	TestThresholdNodeGetType() : TestCase("ThresholdNode GetType") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);

		bool passed = (node.GetType() == ThresholdNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0037);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode GetReadableType
class TestThresholdNodeGetReadableType : public TestCase
{
public:
	TestThresholdNodeGetReadableType() : TestCase("ThresholdNode GetReadableType") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Threshold") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode GetTypeUuid
class TestThresholdNodeGetTypeUuid : public TestCase
{
public:
	TestThresholdNodeGetTypeUuid() : TestCase("ThresholdNode GetTypeUuid") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ThresholdNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode GetRuleName
class TestThresholdNodeGetRuleName : public TestCase
{
public:
	TestThresholdNodeGetRuleName() : TestCase("ThresholdNode GetRuleName") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Threshold") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode GetColor
class TestThresholdNodeGetColor : public TestCase
{
public:
	TestThresholdNodeGetColor() : TestCase("ThresholdNode GetColor") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode Clone
class TestThresholdNodeClone : public TestCase
{
public:
	TestThresholdNodeClone() : TestCase("ThresholdNode Clone") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ThresholdNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode input port constants
class TestThresholdNodeInputPorts : public TestCase
{
public:
	TestThresholdNodeInputPorts() : TestCase("ThresholdNode input port constants") {}

	bool Run() override
	{
		bool passed = (ThresholdNode::INPUTPORT_VALUE == 0);
		passed = passed && (ThresholdNode::INPUTPORT_LOW_THRESHOLD == 1);
		passed = passed && (ThresholdNode::INPUTPORT_HIGH_THRESHOLD == 2);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode output port constants
class TestThresholdNodeOutputPorts : public TestCase
{
public:
	TestThresholdNodeOutputPorts() : TestCase("ThresholdNode output port constants") {}

	bool Run() override
	{
		bool passed = (ThresholdNode::OUTPUTPORT_RATIO == 0);
		passed = passed && (ThresholdNode::OUTPUTPORT_AUGMENT == 1);
		passed = passed && (ThresholdNode::OUTPUTPORT_INHIBIT == 2);

		mPassed = passed;
		return passed;
	}
};

// Test ThresholdNode GetPaletteCategory
class TestThresholdNodeGetPaletteCategory : public TestCase
{
public:
	TestThresholdNodeGetPaletteCategory() : TestCase("ThresholdNode GetPaletteCategory") {}

	bool Run() override
	{
		ThresholdNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ThresholdNodeTest : public Test
{
public:
	ThresholdNodeTest() : Test("Graph::ThresholdNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestThresholdNodeConstruction());
		AddTest(*new TestThresholdNodeGetType());
		AddTest(*new TestThresholdNodeGetReadableType());
		AddTest(*new TestThresholdNodeGetTypeUuid());
		AddTest(*new TestThresholdNodeGetRuleName());
		AddTest(*new TestThresholdNodeGetColor());
		AddTest(*new TestThresholdNodeClone());
		AddTest(*new TestThresholdNodeInputPorts());
		AddTest(*new TestThresholdNodeOutputPorts());
		AddTest(*new TestThresholdNodeGetPaletteCategory());
	}
};

Test* GetThresholdNodeTest()
{
	static ThresholdNodeTest test;
	return &test;
}
