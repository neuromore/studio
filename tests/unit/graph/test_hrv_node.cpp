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
#include <Engine/Graph/HrvNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test HrvNode construction
class TestHrvNodeConstruction : public TestCase
{
public:
	TestHrvNodeConstruction() : TestCase("HrvNode construction") {}

	bool Run() override
	{
		HrvNode* node = new HrvNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode GetType
class TestHrvNodeGetType : public TestCase
{
public:
	TestHrvNodeGetType() : TestCase("HrvNode GetType") {}

	bool Run() override
	{
		HrvNode node(nullptr);

		bool passed = (node.GetType() == HrvNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0039);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode GetReadableType
class TestHrvNodeGetReadableType : public TestCase
{
public:
	TestHrvNodeGetReadableType() : TestCase("HrvNode GetReadableType") {}

	bool Run() override
	{
		HrvNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "HRV") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode GetTypeUuid
class TestHrvNodeGetTypeUuid : public TestCase
{
public:
	TestHrvNodeGetTypeUuid() : TestCase("HrvNode GetTypeUuid") {}

	bool Run() override
	{
		HrvNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, HrvNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode GetRuleName
class TestHrvNodeGetRuleName : public TestCase
{
public:
	TestHrvNodeGetRuleName() : TestCase("HrvNode GetRuleName") {}

	bool Run() override
	{
		HrvNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_HrvAnalysis") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode GetColor
class TestHrvNodeGetColor : public TestCase
{
public:
	TestHrvNodeGetColor() : TestCase("HrvNode GetColor") {}

	bool Run() override
	{
		HrvNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode Clone
class TestHrvNodeClone : public TestCase
{
public:
	TestHrvNodeClone() : TestCase("HrvNode Clone") {}

	bool Run() override
	{
		HrvNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == HrvNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode port constants
class TestHrvNodePortConstants : public TestCase
{
public:
	TestHrvNodePortConstants() : TestCase("HrvNode port constants") {}

	bool Run() override
	{
		bool passed = (HrvNode::INPUTPORT_CHANNEL == 0);
		passed = passed && (HrvNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode attribute constants
class TestHrvNodeAttributeConstants : public TestCase
{
public:
	TestHrvNodeAttributeConstants() : TestCase("HrvNode attribute constants") {}

	bool Run() override
	{
		bool passed = (HrvNode::ATTRIB_METHOD == 0);
		passed = passed && (HrvNode::ATTRIB_NUM_RR_INTERVALS == 1);

		mPassed = passed;
		return passed;
	}
};

// Test HrvNode GetPaletteCategory
class TestHrvNodeGetPaletteCategory : public TestCase
{
public:
	TestHrvNodeGetPaletteCategory() : TestCase("HrvNode GetPaletteCategory") {}

	bool Run() override
	{
		HrvNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class HrvNodeTest : public Test
{
public:
	HrvNodeTest() : Test("Graph::HrvNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestHrvNodeConstruction());
		AddTest(*new TestHrvNodeGetType());
		AddTest(*new TestHrvNodeGetReadableType());
		AddTest(*new TestHrvNodeGetTypeUuid());
		AddTest(*new TestHrvNodeGetRuleName());
		AddTest(*new TestHrvNodeGetColor());
		AddTest(*new TestHrvNodeClone());
		AddTest(*new TestHrvNodePortConstants());
		AddTest(*new TestHrvNodeAttributeConstants());
		AddTest(*new TestHrvNodeGetPaletteCategory());
	}
};

Test* GetHrvNodeTest()
{
	static HrvNodeTest test;
	return &test;
}
