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
#include <Engine/Graph/BinSelectorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test BinSelectorNode construction
class TestBinSelectorNodeConstruction : public TestCase
{
public:
	TestBinSelectorNodeConstruction() : TestCase("BinSelectorNode construction") {}

	bool Run() override
	{
		BinSelectorNode* node = new BinSelectorNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode GetType
class TestBinSelectorNodeGetType : public TestCase
{
public:
	TestBinSelectorNodeGetType() : TestCase("BinSelectorNode GetType") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		bool passed = (node.GetType() == BinSelectorNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0040);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode GetReadableType
class TestBinSelectorNodeGetReadableType : public TestCase
{
public:
	TestBinSelectorNodeGetReadableType() : TestCase("BinSelectorNode GetReadableType") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Select Bins") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode GetTypeUuid
class TestBinSelectorNodeGetTypeUuid : public TestCase
{
public:
	TestBinSelectorNodeGetTypeUuid() : TestCase("BinSelectorNode GetTypeUuid") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, BinSelectorNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode GetRuleName
class TestBinSelectorNodeGetRuleName : public TestCase
{
public:
	TestBinSelectorNodeGetRuleName() : TestCase("BinSelectorNode GetRuleName") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_BinSelector") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode GetColor
class TestBinSelectorNodeGetColor : public TestCase
{
public:
	TestBinSelectorNodeGetColor() : TestCase("BinSelectorNode GetColor") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode Clone
class TestBinSelectorNodeClone : public TestCase
{
public:
	TestBinSelectorNodeClone() : TestCase("BinSelectorNode Clone") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == BinSelectorNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode attribute constants
class TestBinSelectorNodeAttributeConstants : public TestCase
{
public:
	TestBinSelectorNodeAttributeConstants() : TestCase("BinSelectorNode attribute constants") {}

	bool Run() override
	{
		bool passed = (BinSelectorNode::ATTRIB_USEMULTICHANNEL == 0);
		passed = passed && (BinSelectorNode::ATTRIB_MINFREQ == 1);
		passed = passed && (BinSelectorNode::ATTRIB_MAXFREQ == 2);
		passed = passed && (BinSelectorNode::ATTRIB_NUMOUTPUTPORTS == 3);
		passed = passed && (BinSelectorNode::ATTRIB_LOCK_PORTS == 4);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode port constants
class TestBinSelectorNodePortConstants : public TestCase
{
public:
	TestBinSelectorNodePortConstants() : TestCase("BinSelectorNode port constants") {}

	bool Run() override
	{
		bool passed = (BinSelectorNode::INPUTPORT_SPECTRUM == 0);
		passed = passed && (BinSelectorNode::PORTID_INPUT_SPECTRUM == 0);
		passed = passed && (BinSelectorNode::PORTID_OUTPUT_CHANNEL == 1);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode IsUnstable
class TestBinSelectorNodeIsUnstable : public TestCase
{
public:
	TestBinSelectorNodeIsUnstable() : TestCase("BinSelectorNode IsUnstable") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		bool passed = (node.IsUnstable() == true);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode GetPaletteCategory
class TestBinSelectorNodeGetPaletteCategory : public TestCase
{
public:
	TestBinSelectorNodeGetPaletteCategory() : TestCase("BinSelectorNode GetPaletteCategory") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class BinSelectorNodeTest : public Test
{
public:
	BinSelectorNodeTest() : Test("Graph::BinSelectorNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestBinSelectorNodeConstruction());
		AddTest(*new TestBinSelectorNodeGetType());
		AddTest(*new TestBinSelectorNodeGetReadableType());
		AddTest(*new TestBinSelectorNodeGetTypeUuid());
		AddTest(*new TestBinSelectorNodeGetRuleName());
		AddTest(*new TestBinSelectorNodeGetColor());
		AddTest(*new TestBinSelectorNodeClone());
		AddTest(*new TestBinSelectorNodeAttributeConstants());
		AddTest(*new TestBinSelectorNodePortConstants());
		AddTest(*new TestBinSelectorNodeIsUnstable());
		AddTest(*new TestBinSelectorNodeGetPaletteCategory());
	}
};

Test* GetBinSelectorNodeTest()
{
	static BinSelectorNodeTest test;
	return &test;
}
