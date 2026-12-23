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
#include <Engine/Graph/AutoThresholdNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test AutoThresholdNode construction
class TestAutoThresholdNodeConstruction : public TestCase
{
public:
	TestAutoThresholdNodeConstruction() : TestCase("AutoThresholdNode construction") {}

	bool Run() override
	{
		AutoThresholdNode* node = new AutoThresholdNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode GetType
class TestAutoThresholdNodeGetType : public TestCase
{
public:
	TestAutoThresholdNodeGetType() : TestCase("AutoThresholdNode GetType") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		bool passed = (node.GetType() == AutoThresholdNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0057);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode GetReadableType
class TestAutoThresholdNodeGetReadableType : public TestCase
{
public:
	TestAutoThresholdNodeGetReadableType() : TestCase("AutoThresholdNode GetReadableType") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Auto Threshold") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode GetTypeUuid
class TestAutoThresholdNodeGetTypeUuid : public TestCase
{
public:
	TestAutoThresholdNodeGetTypeUuid() : TestCase("AutoThresholdNode GetTypeUuid") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, AutoThresholdNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode GetRuleName
class TestAutoThresholdNodeGetRuleName : public TestCase
{
public:
	TestAutoThresholdNodeGetRuleName() : TestCase("AutoThresholdNode GetRuleName") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_AutoThreshold") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode GetColor
class TestAutoThresholdNodeGetColor : public TestCase
{
public:
	TestAutoThresholdNodeGetColor() : TestCase("AutoThresholdNode GetColor") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode Clone
class TestAutoThresholdNodeClone : public TestCase
{
public:
	TestAutoThresholdNodeClone() : TestCase("AutoThresholdNode Clone") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == AutoThresholdNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode port constants
class TestAutoThresholdNodePortConstants : public TestCase
{
public:
	TestAutoThresholdNodePortConstants() : TestCase("AutoThresholdNode port constants") {}

	bool Run() override
	{
		bool passed = (AutoThresholdNode::INPUTPORT_SIGNAL == 0);
		passed = passed && (AutoThresholdNode::INPUTPORT_TARGET == 1);
		passed = passed && (AutoThresholdNode::INPUTPORT_HIGH == 2);
		passed = passed && (AutoThresholdNode::INPUTPORT_LOW == 3);
		passed = passed && (AutoThresholdNode::OUTPUTPORT_HIGH == 0);
		passed = passed && (AutoThresholdNode::OUTPUTPORT_LOW == 1);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode attribute constants
class TestAutoThresholdNodeAttributeConstants : public TestCase
{
public:
	TestAutoThresholdNodeAttributeConstants() : TestCase("AutoThresholdNode attribute constants") {}

	bool Run() override
	{
		bool passed = (AutoThresholdNode::ATTRIB_NUMBINS == 0);
		passed = passed && (AutoThresholdNode::ATTRIB_NUMSAMPLES == 1);
		passed = passed && (AutoThresholdNode::ATTRIB_TARGETMODE == 2);
		passed = passed && (AutoThresholdNode::ATTRIB_INVERT_TARGET == 3);
		passed = passed && (AutoThresholdNode::ATTRIB_THRESHOLDINPUTMODE == 4);

		mPassed = passed;
		return passed;
	}
};

// Test AutoThresholdNode GetPaletteCategory
class TestAutoThresholdNodeGetPaletteCategory : public TestCase
{
public:
	TestAutoThresholdNodeGetPaletteCategory() : TestCase("AutoThresholdNode GetPaletteCategory") {}

	bool Run() override
	{
		AutoThresholdNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AutoThresholdNodeTest : public Test
{
public:
	AutoThresholdNodeTest() : Test("Graph::AutoThresholdNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestAutoThresholdNodeConstruction());
		AddTest(*new TestAutoThresholdNodeGetType());
		AddTest(*new TestAutoThresholdNodeGetReadableType());
		AddTest(*new TestAutoThresholdNodeGetTypeUuid());
		AddTest(*new TestAutoThresholdNodeGetRuleName());
		AddTest(*new TestAutoThresholdNodeGetColor());
		AddTest(*new TestAutoThresholdNodeClone());
		AddTest(*new TestAutoThresholdNodePortConstants());
		AddTest(*new TestAutoThresholdNodeAttributeConstants());
		AddTest(*new TestAutoThresholdNodeGetPaletteCategory());
	}
};

Test* GetAutoThresholdNodeTest()
{
	static AutoThresholdNodeTest test;
	return &test;
}
