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
#include <Engine/Graph/RecolorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test RecolorNode construction
class TestRecolorNodeConstruction : public TestCase
{
public:
	TestRecolorNodeConstruction() : TestCase("RecolorNode construction") {}

	bool Run() override
	{
		RecolorNode* node = new RecolorNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode GetType
class TestRecolorNodeGetType : public TestCase
{
public:
	TestRecolorNodeGetType() : TestCase("RecolorNode GetType") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		bool passed = (node.GetType() == RecolorNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0059);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode GetReadableType
class TestRecolorNodeGetReadableType : public TestCase
{
public:
	TestRecolorNodeGetReadableType() : TestCase("RecolorNode GetReadableType") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Recolor") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode GetTypeUuid
class TestRecolorNodeGetTypeUuid : public TestCase
{
public:
	TestRecolorNodeGetTypeUuid() : TestCase("RecolorNode GetTypeUuid") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, RecolorNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode GetRuleName
class TestRecolorNodeGetRuleName : public TestCase
{
public:
	TestRecolorNodeGetRuleName() : TestCase("RecolorNode GetRuleName") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Recolor") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode GetColor
class TestRecolorNodeGetColor : public TestCase
{
public:
	TestRecolorNodeGetColor() : TestCase("RecolorNode GetColor") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode Clone
class TestRecolorNodeClone : public TestCase
{
public:
	TestRecolorNodeClone() : TestCase("RecolorNode Clone") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == RecolorNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode attribute constants
class TestRecolorNodeAttributeConstants : public TestCase
{
public:
	TestRecolorNodeAttributeConstants() : TestCase("RecolorNode attribute constants") {}

	bool Run() override
	{
		bool passed = (RecolorNode::ATTRIB_CHANNELCOLORS == 0);
		passed = passed && (RecolorNode::ATTRIB_COLORPICKER == 1);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode port constants
class TestRecolorNodePortConstants : public TestCase
{
public:
	TestRecolorNodePortConstants() : TestCase("RecolorNode port constants") {}

	bool Run() override
	{
		bool passed = (RecolorNode::INPUTPORT == 0);
		passed = passed && (RecolorNode::OUTPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode GetPaletteCategory
class TestRecolorNodeGetPaletteCategory : public TestCase
{
public:
	TestRecolorNodeGetPaletteCategory() : TestCase("RecolorNode GetPaletteCategory") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class RecolorNodeTest : public Test
{
public:
	RecolorNodeTest() : Test("Graph::RecolorNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestRecolorNodeConstruction());
		AddTest(*new TestRecolorNodeGetType());
		AddTest(*new TestRecolorNodeGetReadableType());
		AddTest(*new TestRecolorNodeGetTypeUuid());
		AddTest(*new TestRecolorNodeGetRuleName());
		AddTest(*new TestRecolorNodeGetColor());
		AddTest(*new TestRecolorNodeClone());
		AddTest(*new TestRecolorNodeAttributeConstants());
		AddTest(*new TestRecolorNodePortConstants());
		AddTest(*new TestRecolorNodeGetPaletteCategory());
	}
};

Test* GetRecolorNodeTest()
{
	static RecolorNodeTest test;
	return &test;
}
