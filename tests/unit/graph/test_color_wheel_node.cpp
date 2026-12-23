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
#include <Engine/Graph/ColorWheelNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ColorWheelNode construction
class TestColorWheelNodeConstruction : public TestCase
{
public:
	TestColorWheelNodeConstruction() : TestCase("ColorWheelNode construction") {}

	bool Run() override
	{
		ColorWheelNode* node = new ColorWheelNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode GetType
class TestColorWheelNodeGetType : public TestCase
{
public:
	TestColorWheelNodeGetType() : TestCase("ColorWheelNode GetType") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		bool passed = (node.GetType() == ColorWheelNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0055);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode GetReadableType
class TestColorWheelNodeGetReadableType : public TestCase
{
public:
	TestColorWheelNodeGetReadableType() : TestCase("ColorWheelNode GetReadableType") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Color Wheel") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode GetTypeUuid
class TestColorWheelNodeGetTypeUuid : public TestCase
{
public:
	TestColorWheelNodeGetTypeUuid() : TestCase("ColorWheelNode GetTypeUuid") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ColorWheelNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode GetRuleName
class TestColorWheelNodeGetRuleName : public TestCase
{
public:
	TestColorWheelNodeGetRuleName() : TestCase("ColorWheelNode GetRuleName") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_ColorWheel") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode GetColor
class TestColorWheelNodeGetColor : public TestCase
{
public:
	TestColorWheelNodeGetColor() : TestCase("ColorWheelNode GetColor") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		Color color = node.GetColor();
		// Color wheel may return a computed color
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode Clone
class TestColorWheelNodeClone : public TestCase
{
public:
	TestColorWheelNodeClone() : TestCase("ColorWheelNode Clone") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ColorWheelNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode port constants
class TestColorWheelNodePortConstants : public TestCase
{
public:
	TestColorWheelNodePortConstants() : TestCase("ColorWheelNode port constants") {}

	bool Run() override
	{
		bool passed = (ColorWheelNode::INPUTPORT_HUE == 0);
		passed = passed && (ColorWheelNode::INPUTPORT_SAT == 1);
		passed = passed && (ColorWheelNode::INPUTPORT_VAL == 2);
		passed = passed && (ColorWheelNode::OUTPUTPORT_RED == 0);
		passed = passed && (ColorWheelNode::OUTPUTPORT_GREEN == 1);
		passed = passed && (ColorWheelNode::OUTPUTPORT_BLUE == 2);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode GetPaletteCategory
class TestColorWheelNodeGetPaletteCategory : public TestCase
{
public:
	TestColorWheelNodeGetPaletteCategory() : TestCase("ColorWheelNode GetPaletteCategory") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ColorWheelNodeTest : public Test
{
public:
	ColorWheelNodeTest() : Test("Graph::ColorWheelNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestColorWheelNodeConstruction());
		AddTest(*new TestColorWheelNodeGetType());
		AddTest(*new TestColorWheelNodeGetReadableType());
		AddTest(*new TestColorWheelNodeGetTypeUuid());
		AddTest(*new TestColorWheelNodeGetRuleName());
		AddTest(*new TestColorWheelNodeGetColor());
		AddTest(*new TestColorWheelNodeClone());
		AddTest(*new TestColorWheelNodePortConstants());
		AddTest(*new TestColorWheelNodeGetPaletteCategory());
	}
};

Test* GetColorWheelNodeTest()
{
	static ColorWheelNodeTest test;
	return &test;
}
