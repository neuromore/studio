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
#include <Engine/Graph/SampleGateNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SampleGateNode construction
class TestSampleGateNodeConstruction : public TestCase
{
public:
	TestSampleGateNodeConstruction() : TestCase("SampleGateNode construction") {}

	bool Run() override
	{
		SampleGateNode* node = new SampleGateNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode GetType
class TestSampleGateNodeGetType : public TestCase
{
public:
	TestSampleGateNodeGetType() : TestCase("SampleGateNode GetType") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		bool passed = (node.GetType() == SampleGateNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0046);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode GetReadableType
class TestSampleGateNodeGetReadableType : public TestCase
{
public:
	TestSampleGateNodeGetReadableType() : TestCase("SampleGateNode GetReadableType") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Sample Gate") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode GetTypeUuid
class TestSampleGateNodeGetTypeUuid : public TestCase
{
public:
	TestSampleGateNodeGetTypeUuid() : TestCase("SampleGateNode GetTypeUuid") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, SampleGateNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode GetRuleName
class TestSampleGateNodeGetRuleName : public TestCase
{
public:
	TestSampleGateNodeGetRuleName() : TestCase("SampleGateNode GetRuleName") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_SampleGate") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode GetColor
class TestSampleGateNodeGetColor : public TestCase
{
public:
	TestSampleGateNodeGetColor() : TestCase("SampleGateNode GetColor") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f || color.a > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode Clone
class TestSampleGateNodeClone : public TestCase
{
public:
	TestSampleGateNodeClone() : TestCase("SampleGateNode Clone") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == SampleGateNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode port constants
class TestSampleGateNodePortConstants : public TestCase
{
public:
	TestSampleGateNodePortConstants() : TestCase("SampleGateNode port constants") {}

	bool Run() override
	{
		bool passed = (SampleGateNode::INPUTPORT_VALUE == 0);
		passed = passed && (SampleGateNode::INPUTPORT_CONTROL == 1);
		passed = passed && (SampleGateNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode state constants
class TestSampleGateNodeStateConstants : public TestCase
{
public:
	TestSampleGateNodeStateConstants() : TestCase("SampleGateNode state constants") {}

	bool Run() override
	{
		bool passed = (SampleGateNode::STATE_CLOSED == 0);
		passed = passed && (SampleGateNode::STATE_OPEN == 1);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode attribute constant
class TestSampleGateNodeAttributeConstant : public TestCase
{
public:
	TestSampleGateNodeAttributeConstant() : TestCase("SampleGateNode attribute constant") {}

	bool Run() override
	{
		bool passed = (SampleGateNode::ATTRIB_DEFAULTSTATE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode GetPaletteCategory
class TestSampleGateNodeGetPaletteCategory : public TestCase
{
public:
	TestSampleGateNodeGetPaletteCategory() : TestCase("SampleGateNode GetPaletteCategory") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SampleGateNodeTest : public Test
{
public:
	SampleGateNodeTest() : Test("Graph::SampleGateNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestSampleGateNodeConstruction());
		AddTest(*new TestSampleGateNodeGetType());
		AddTest(*new TestSampleGateNodeGetReadableType());
		AddTest(*new TestSampleGateNodeGetTypeUuid());
		AddTest(*new TestSampleGateNodeGetRuleName());
		AddTest(*new TestSampleGateNodeGetColor());
		AddTest(*new TestSampleGateNodeClone());
		AddTest(*new TestSampleGateNodePortConstants());
		AddTest(*new TestSampleGateNodeStateConstants());
		AddTest(*new TestSampleGateNodeAttributeConstant());
		AddTest(*new TestSampleGateNodeGetPaletteCategory());
	}
};

Test* GetSampleGateNodeTest()
{
	static SampleGateNodeTest test;
	return &test;
}
