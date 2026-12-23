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
#include <Engine/Graph/LinearFilterNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test LinearFilterNode construction
class TestLinearFilterNodeConstruction : public TestCase
{
public:
	TestLinearFilterNodeConstruction() : TestCase("LinearFilterNode construction") {}

	bool Run() override
	{
		LinearFilterNode* node = new LinearFilterNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode GetType
class TestLinearFilterNodeGetType : public TestCase
{
public:
	TestLinearFilterNodeGetType() : TestCase("LinearFilterNode GetType") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);

		bool passed = (node.GetType() == LinearFilterNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0021);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode GetReadableType
class TestLinearFilterNodeGetReadableType : public TestCase
{
public:
	TestLinearFilterNodeGetReadableType() : TestCase("LinearFilterNode GetReadableType") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "IIR/FIR Filter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode GetTypeUuid
class TestLinearFilterNodeGetTypeUuid : public TestCase
{
public:
	TestLinearFilterNodeGetTypeUuid() : TestCase("LinearFilterNode GetTypeUuid") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, LinearFilterNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode GetRuleName
class TestLinearFilterNodeGetRuleName : public TestCase
{
public:
	TestLinearFilterNodeGetRuleName() : TestCase("LinearFilterNode GetRuleName") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_LinearFilter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode GetColor
class TestLinearFilterNodeGetColor : public TestCase
{
public:
	TestLinearFilterNodeGetColor() : TestCase("LinearFilterNode GetColor") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode Clone
class TestLinearFilterNodeClone : public TestCase
{
public:
	TestLinearFilterNodeClone() : TestCase("LinearFilterNode Clone") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == LinearFilterNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode port constants
class TestLinearFilterNodePortConstants : public TestCase
{
public:
	TestLinearFilterNodePortConstants() : TestCase("LinearFilterNode port constants") {}

	bool Run() override
	{
		bool passed = (LinearFilterNode::INPUTPORT_CHANNEL == 0);
		passed = passed && (LinearFilterNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode attribute constants
class TestLinearFilterNodeAttributeConstants : public TestCase
{
public:
	TestLinearFilterNodeAttributeConstants() : TestCase("LinearFilterNode attribute constants") {}

	bool Run() override
	{
		bool passed = (LinearFilterNode::ATTRIB_FILTERTYPE == 0);
		passed = passed && (LinearFilterNode::ATTRIB_FILTERMETHOD == 1);
		passed = passed && (LinearFilterNode::ATTRIB_FILTERORDER == 2);
		passed = passed && (LinearFilterNode::ATTRIB_CASCADELENGTH == 3);
		passed = passed && (LinearFilterNode::ATTRIB_LOWCUTFREQ == 4);
		passed = passed && (LinearFilterNode::ATTRIB_HIGHCUTFREQ == 5);
		passed = passed && (LinearFilterNode::ATTRIB_CHEBYSHEVRIPPLE == 6);

		mPassed = passed;
		return passed;
	}
};

// Test LinearFilterNode GetPaletteCategory
class TestLinearFilterNodeGetPaletteCategory : public TestCase
{
public:
	TestLinearFilterNodeGetPaletteCategory() : TestCase("LinearFilterNode GetPaletteCategory") {}

	bool Run() override
	{
		LinearFilterNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class LinearFilterNodeTest : public Test
{
public:
	LinearFilterNodeTest() : Test("Graph::LinearFilterNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestLinearFilterNodeConstruction());
		AddTest(*new TestLinearFilterNodeGetType());
		AddTest(*new TestLinearFilterNodeGetReadableType());
		AddTest(*new TestLinearFilterNodeGetTypeUuid());
		AddTest(*new TestLinearFilterNodeGetRuleName());
		AddTest(*new TestLinearFilterNodeGetColor());
		AddTest(*new TestLinearFilterNodeClone());
		AddTest(*new TestLinearFilterNodePortConstants());
		AddTest(*new TestLinearFilterNodeAttributeConstants());
		AddTest(*new TestLinearFilterNodeGetPaletteCategory());
	}
};

Test* GetLinearFilterNodeTest()
{
	static LinearFilterNodeTest test;
	return &test;
}
