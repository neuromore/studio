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
#include <Engine/Graph/ViewNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ViewNode construction
class TestViewNodeConstruction : public TestCase
{
public:
	TestViewNodeConstruction() : TestCase("ViewNode construction") {}

	bool Run() override
	{
		ViewNode* node = new ViewNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode GetType
class TestViewNodeGetType : public TestCase
{
public:
	TestViewNodeGetType() : TestCase("ViewNode GetType") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		bool passed = (node.GetType() == ViewNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0033);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode GetReadableType
class TestViewNodeGetReadableType : public TestCase
{
public:
	TestViewNodeGetReadableType() : TestCase("ViewNode GetReadableType") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "View") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode GetTypeUuid
class TestViewNodeGetTypeUuid : public TestCase
{
public:
	TestViewNodeGetTypeUuid() : TestCase("ViewNode GetTypeUuid") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ViewNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode GetRuleName
class TestViewNodeGetRuleName : public TestCase
{
public:
	TestViewNodeGetRuleName() : TestCase("ViewNode GetRuleName") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_View") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode GetColor
class TestViewNodeGetColor : public TestCase
{
public:
	TestViewNodeGetColor() : TestCase("ViewNode GetColor") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode Clone
class TestViewNodeClone : public TestCase
{
public:
	TestViewNodeClone() : TestCase("ViewNode Clone") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ViewNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode input port constants
class TestViewNodeInputPortConstants : public TestCase
{
public:
	TestViewNodeInputPortConstants() : TestCase("ViewNode input port constants") {}

	bool Run() override
	{
		bool passed = (ViewNode::INPUTPORT_DOUBLE == 0);
		passed = passed && (ViewNode::INPUTPORT_SPECTRUM == 1);
		passed = passed && (ViewNode::INPUTPORT_ENABLE == 2);
		passed = passed && (ViewNode::INPUTPORT_LENGTH == 3);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode attribute constants
class TestViewNodeAttributeConstants : public TestCase
{
public:
	TestViewNodeAttributeConstants() : TestCase("ViewNode attribute constants") {}

	bool Run() override
	{
		bool passed = (ViewNode::ATTRIB_SCALING == 0);
		passed = passed && (ViewNode::ATTRIB_RANGEMIN == 1);
		passed = passed && (ViewNode::ATTRIB_RANGEMAX == 2);
		passed = passed && (ViewNode::ATTRIB_USECOLOR == 3);
		passed = passed && (ViewNode::ATTRIB_COLORPICK == 4);
		passed = passed && (ViewNode::ATTRIB_COMBINE == 5);
		passed = passed && (ViewNode::ATTRIB_LENGTH == 6);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode scaling mode constants
class TestViewNodeScalingModeConstants : public TestCase
{
public:
	TestViewNodeScalingModeConstants() : TestCase("ViewNode scaling mode constants") {}

	bool Run() override
	{
		bool passed = (ViewNode::SCALING_PEAK == 0);
		passed = passed && (ViewNode::SCALING_STDDEV == 1);
		passed = passed && (ViewNode::SCALING_CUSTOM == 2);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode view duration constants
class TestViewNodeViewDurationConstants : public TestCase
{
public:
	TestViewNodeViewDurationConstants() : TestCase("ViewNode view duration constants") {}

	bool Run() override
	{
		bool passed = (ViewNode::VIEWDURATION == 30);
		passed = passed && (ViewNode::VIEWDURATIONMAX == 1200);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode GetPaletteCategory
class TestViewNodeGetPaletteCategory : public TestCase
{
public:
	TestViewNodeGetPaletteCategory() : TestCase("ViewNode GetPaletteCategory") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ViewNodeTest : public Test
{
public:
	ViewNodeTest() : Test("Graph::ViewNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestViewNodeConstruction());
		AddTest(*new TestViewNodeGetType());
		AddTest(*new TestViewNodeGetReadableType());
		AddTest(*new TestViewNodeGetTypeUuid());
		AddTest(*new TestViewNodeGetRuleName());
		AddTest(*new TestViewNodeGetColor());
		AddTest(*new TestViewNodeClone());
		AddTest(*new TestViewNodeInputPortConstants());
		AddTest(*new TestViewNodeAttributeConstants());
		AddTest(*new TestViewNodeScalingModeConstants());
		AddTest(*new TestViewNodeViewDurationConstants());
		AddTest(*new TestViewNodeGetPaletteCategory());
	}
};

Test* GetViewNodeTest()
{
	static ViewNodeTest test;
	return &test;
}
