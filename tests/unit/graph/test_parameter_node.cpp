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
#include <Engine/Graph/ParameterNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ParameterNode construction
class TestParameterNodeConstruction : public TestCase
{
public:
	TestParameterNodeConstruction() : TestCase("ParameterNode construction") {}

	bool Run() override
	{
		ParameterNode* node = new ParameterNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode GetType
class TestParameterNodeGetType : public TestCase
{
public:
	TestParameterNodeGetType() : TestCase("ParameterNode GetType") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		bool passed = (node.GetType() == ParameterNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0003);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode GetReadableType
class TestParameterNodeGetReadableType : public TestCase
{
public:
	TestParameterNodeGetReadableType() : TestCase("ParameterNode GetReadableType") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Parameter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode GetTypeUuid
class TestParameterNodeGetTypeUuid : public TestCase
{
public:
	TestParameterNodeGetTypeUuid() : TestCase("ParameterNode GetTypeUuid") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ParameterNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode GetRuleName
class TestParameterNodeGetRuleName : public TestCase
{
public:
	TestParameterNodeGetRuleName() : TestCase("ParameterNode GetRuleName") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Parameter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode GetColor
class TestParameterNodeGetColor : public TestCase
{
public:
	TestParameterNodeGetColor() : TestCase("ParameterNode GetColor") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode Clone
class TestParameterNodeClone : public TestCase
{
public:
	TestParameterNodeClone() : TestCase("ParameterNode Clone") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ParameterNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode port constants
class TestParameterNodePortConstants : public TestCase
{
public:
	TestParameterNodePortConstants() : TestCase("ParameterNode port constants") {}

	bool Run() override
	{
		bool passed = (ParameterNode::INPUTPORT_SHOWCONTROL == 0);
		passed = passed && (ParameterNode::INPUTPORT_ENABLECONTROL == 1);
		passed = passed && (ParameterNode::NUM_INPUTPORTS == 2);
		passed = passed && (ParameterNode::OUTPUTPORT_VALUE == 0);
		passed = passed && (ParameterNode::NUM_OUTPUTPORTS == 1);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode control type constants
class TestParameterNodeControlTypes : public TestCase
{
public:
	TestParameterNodeControlTypes() : TestCase("ParameterNode control type constants") {}

	bool Run() override
	{
		bool passed = (ParameterNode::CONTROLTYPE_SEPARATOR == 0);
		passed = passed && (ParameterNode::CONTROLTYPE_SLIDER == 1);
		passed = passed && (ParameterNode::CONTROLTYPE_CHECKBOX == 2);
		passed = passed && (ParameterNode::CONTROLTYPE_DROPDOWN == 3);
		passed = passed && (ParameterNode::CONTROLTYPE_SELECTION_BUTTONS == 4);
		passed = passed && (ParameterNode::CONTROLTYPE_EVENT_BUTTONS == 5);
		passed = passed && (ParameterNode::NUM_CONTROLTYPES == 6);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode default sample rate
class TestParameterNodeDefaultSampleRate : public TestCase
{
public:
	TestParameterNodeDefaultSampleRate() : TestCase("ParameterNode default sample rate") {}

	bool Run() override
	{
		bool passed = (Math::AbsD(ParameterNode::DEFAULTSAMPLERATE - 128.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode GetPaletteCategory
class TestParameterNodeGetPaletteCategory : public TestCase
{
public:
	TestParameterNodeGetPaletteCategory() : TestCase("ParameterNode GetPaletteCategory") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ParameterNodeTest : public Test
{
public:
	ParameterNodeTest() : Test("Graph::ParameterNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestParameterNodeConstruction());
		AddTest(*new TestParameterNodeGetType());
		AddTest(*new TestParameterNodeGetReadableType());
		AddTest(*new TestParameterNodeGetTypeUuid());
		AddTest(*new TestParameterNodeGetRuleName());
		AddTest(*new TestParameterNodeGetColor());
		AddTest(*new TestParameterNodeClone());
		AddTest(*new TestParameterNodePortConstants());
		AddTest(*new TestParameterNodeControlTypes());
		AddTest(*new TestParameterNodeDefaultSampleRate());
		AddTest(*new TestParameterNodeGetPaletteCategory());
	}
};

Test* GetParameterNodeTest()
{
	static ParameterNodeTest test;
	return &test;
}
