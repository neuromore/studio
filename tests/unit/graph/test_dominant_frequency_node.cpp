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
#include <Engine/Graph/DominantFrequencyNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test DominantFrequencyNode construction
class TestDominantFrequencyNodeConstruction : public TestCase
{
public:
	TestDominantFrequencyNodeConstruction() : TestCase("DominantFrequencyNode construction") {}

	bool Run() override
	{
		DominantFrequencyNode* node = new DominantFrequencyNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode GetType
class TestDominantFrequencyNodeGetType : public TestCase
{
public:
	TestDominantFrequencyNodeGetType() : TestCase("DominantFrequencyNode GetType") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		bool passed = (node.GetType() == DominantFrequencyNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x00029);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode GetReadableType
class TestDominantFrequencyNodeGetReadableType : public TestCase
{
public:
	TestDominantFrequencyNodeGetReadableType() : TestCase("DominantFrequencyNode GetReadableType") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Dominant Frequency") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode GetTypeUuid
class TestDominantFrequencyNodeGetTypeUuid : public TestCase
{
public:
	TestDominantFrequencyNodeGetTypeUuid() : TestCase("DominantFrequencyNode GetTypeUuid") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, DominantFrequencyNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode GetRuleName
class TestDominantFrequencyNodeGetRuleName : public TestCase
{
public:
	TestDominantFrequencyNodeGetRuleName() : TestCase("DominantFrequencyNode GetRuleName") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_DominantFrequency") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode GetColor
class TestDominantFrequencyNodeGetColor : public TestCase
{
public:
	TestDominantFrequencyNodeGetColor() : TestCase("DominantFrequencyNode GetColor") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode Clone
class TestDominantFrequencyNodeClone : public TestCase
{
public:
	TestDominantFrequencyNodeClone() : TestCase("DominantFrequencyNode Clone") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == DominantFrequencyNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode attribute constants
class TestDominantFrequencyNodeAttributeConstants : public TestCase
{
public:
	TestDominantFrequencyNodeAttributeConstants() : TestCase("DominantFrequencyNode attribute constants") {}

	bool Run() override
	{
		bool passed = (DominantFrequencyNode::ATTRIB_PRESET == 0);
		passed = passed && (DominantFrequencyNode::ATTRIB_MINFREQ == 1);
		passed = passed && (DominantFrequencyNode::ATTRIB_MAXFREQ == 2);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode port constants
class TestDominantFrequencyNodePortConstants : public TestCase
{
public:
	TestDominantFrequencyNodePortConstants() : TestCase("DominantFrequencyNode port constants") {}

	bool Run() override
	{
		bool passed = (DominantFrequencyNode::INPUTPORT_SPECTRUM == 0);
		passed = passed && (DominantFrequencyNode::OUTPUTPORT_CHANNEL == 0);
		passed = passed && (DominantFrequencyNode::PORTID_INPUT_SPECTRUM == 0);
		passed = passed && (DominantFrequencyNode::PORTID_OUTPUT_CHANNEL == 1);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode GetPaletteCategory
class TestDominantFrequencyNodeGetPaletteCategory : public TestCase
{
public:
	TestDominantFrequencyNodeGetPaletteCategory() : TestCase("DominantFrequencyNode GetPaletteCategory") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class DominantFrequencyNodeTest : public Test
{
public:
	DominantFrequencyNodeTest() : Test("Graph::DominantFrequencyNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestDominantFrequencyNodeConstruction());
		AddTest(*new TestDominantFrequencyNodeGetType());
		AddTest(*new TestDominantFrequencyNodeGetReadableType());
		AddTest(*new TestDominantFrequencyNodeGetTypeUuid());
		AddTest(*new TestDominantFrequencyNodeGetRuleName());
		AddTest(*new TestDominantFrequencyNodeGetColor());
		AddTest(*new TestDominantFrequencyNodeClone());
		AddTest(*new TestDominantFrequencyNodeAttributeConstants());
		AddTest(*new TestDominantFrequencyNodePortConstants());
		AddTest(*new TestDominantFrequencyNodeGetPaletteCategory());
	}
};

Test* GetDominantFrequencyNodeTest()
{
	static DominantFrequencyNodeTest test;
	return &test;
}
