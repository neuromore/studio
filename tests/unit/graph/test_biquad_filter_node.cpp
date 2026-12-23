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
#include <Engine/Graph/BiquadFilterNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test BiquadFilterNode construction
class TestBiquadFilterNodeConstruction : public TestCase
{
public:
	TestBiquadFilterNodeConstruction() : TestCase("BiquadFilterNode construction") {}

	bool Run() override
	{
		BiquadFilterNode* node = new BiquadFilterNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode GetType
class TestBiquadFilterNodeGetType : public TestCase
{
public:
	TestBiquadFilterNodeGetType() : TestCase("BiquadFilterNode GetType") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		bool passed = (node.GetType() == BiquadFilterNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0025);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode GetReadableType
class TestBiquadFilterNodeGetReadableType : public TestCase
{
public:
	TestBiquadFilterNodeGetReadableType() : TestCase("BiquadFilterNode GetReadableType") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Biquad Filter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode GetTypeUuid
class TestBiquadFilterNodeGetTypeUuid : public TestCase
{
public:
	TestBiquadFilterNodeGetTypeUuid() : TestCase("BiquadFilterNode GetTypeUuid") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, BiquadFilterNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode GetRuleName
class TestBiquadFilterNodeGetRuleName : public TestCase
{
public:
	TestBiquadFilterNodeGetRuleName() : TestCase("BiquadFilterNode GetRuleName") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_BiquadFilter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode GetColor
class TestBiquadFilterNodeGetColor : public TestCase
{
public:
	TestBiquadFilterNodeGetColor() : TestCase("BiquadFilterNode GetColor") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode Clone
class TestBiquadFilterNodeClone : public TestCase
{
public:
	TestBiquadFilterNodeClone() : TestCase("BiquadFilterNode Clone") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == BiquadFilterNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode attribute constants
class TestBiquadFilterNodeAttributeConstants : public TestCase
{
public:
	TestBiquadFilterNodeAttributeConstants() : TestCase("BiquadFilterNode attribute constants") {}

	bool Run() override
	{
		bool passed = (BiquadFilterNode::ATTRIB_B0 == 0);
		passed = passed && (BiquadFilterNode::ATTRIB_B1 == 1);
		passed = passed && (BiquadFilterNode::ATTRIB_B2 == 2);
		passed = passed && (BiquadFilterNode::ATTRIB_A1 == 3);
		passed = passed && (BiquadFilterNode::ATTRIB_A2 == 4);
		passed = passed && (BiquadFilterNode::ATTRIB_GAIN == 5);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode port constants
class TestBiquadFilterNodePortConstants : public TestCase
{
public:
	TestBiquadFilterNodePortConstants() : TestCase("BiquadFilterNode port constants") {}

	bool Run() override
	{
		bool passed = (BiquadFilterNode::INPUTPORT_CHANNEL == 0);
		passed = passed && (BiquadFilterNode::OUTPUTPORT_CHANNEL == 0);
		passed = passed && (BiquadFilterNode::PORTID_INPUT == 0);
		passed = passed && (BiquadFilterNode::PORTID_OUTPUT == 1);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode GetPaletteCategory
class TestBiquadFilterNodeGetPaletteCategory : public TestCase
{
public:
	TestBiquadFilterNodeGetPaletteCategory() : TestCase("BiquadFilterNode GetPaletteCategory") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class BiquadFilterNodeTest : public Test
{
public:
	BiquadFilterNodeTest() : Test("Graph::BiquadFilterNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestBiquadFilterNodeConstruction());
		AddTest(*new TestBiquadFilterNodeGetType());
		AddTest(*new TestBiquadFilterNodeGetReadableType());
		AddTest(*new TestBiquadFilterNodeGetTypeUuid());
		AddTest(*new TestBiquadFilterNodeGetRuleName());
		AddTest(*new TestBiquadFilterNodeGetColor());
		AddTest(*new TestBiquadFilterNodeClone());
		AddTest(*new TestBiquadFilterNodeAttributeConstants());
		AddTest(*new TestBiquadFilterNodePortConstants());
		AddTest(*new TestBiquadFilterNodeGetPaletteCategory());
	}
};

Test* GetBiquadFilterNodeTest()
{
	static BiquadFilterNodeTest test;
	return &test;
}
