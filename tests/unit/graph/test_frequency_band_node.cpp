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
#include <Engine/Graph/FrequencyBandNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FrequencyBandNode construction
class TestFrequencyBandNodeConstruction : public TestCase
{
public:
	TestFrequencyBandNodeConstruction() : TestCase("FrequencyBandNode construction") {}

	bool Run() override
	{
		FrequencyBandNode* node = new FrequencyBandNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode GetType
class TestFrequencyBandNodeGetType : public TestCase
{
public:
	TestFrequencyBandNodeGetType() : TestCase("FrequencyBandNode GetType") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);

		bool passed = (node.GetType() == FrequencyBandNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0017);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode GetReadableType
class TestFrequencyBandNodeGetReadableType : public TestCase
{
public:
	TestFrequencyBandNodeGetReadableType() : TestCase("FrequencyBandNode GetReadableType") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Frequency Band") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode GetTypeUuid
class TestFrequencyBandNodeGetTypeUuid : public TestCase
{
public:
	TestFrequencyBandNodeGetTypeUuid() : TestCase("FrequencyBandNode GetTypeUuid") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, FrequencyBandNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode GetRuleName
class TestFrequencyBandNodeGetRuleName : public TestCase
{
public:
	TestFrequencyBandNodeGetRuleName() : TestCase("FrequencyBandNode GetRuleName") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_FrequencyBand") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode GetColor
class TestFrequencyBandNodeGetColor : public TestCase
{
public:
	TestFrequencyBandNodeGetColor() : TestCase("FrequencyBandNode GetColor") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode Clone
class TestFrequencyBandNodeClone : public TestCase
{
public:
	TestFrequencyBandNodeClone() : TestCase("FrequencyBandNode Clone") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == FrequencyBandNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode port constants
class TestFrequencyBandNodePortConstants : public TestCase
{
public:
	TestFrequencyBandNodePortConstants() : TestCase("FrequencyBandNode port constants") {}

	bool Run() override
	{
		bool passed = (FrequencyBandNode::INPUTPORT_SPECTRUM == 0);
		passed = passed && (FrequencyBandNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode attribute constants
class TestFrequencyBandNodeAttributeConstants : public TestCase
{
public:
	TestFrequencyBandNodeAttributeConstants() : TestCase("FrequencyBandNode attribute constants") {}

	bool Run() override
	{
		bool passed = (FrequencyBandNode::ATTRIB_VALUETYPE == 0);
		passed = passed && (FrequencyBandNode::ATTRIB_BAND == 1);
		passed = passed && (FrequencyBandNode::ATTRIB_MAXFREQ == 2);
		passed = passed && (FrequencyBandNode::ATTRIB_MINFREQ == 3);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode value type constants
class TestFrequencyBandNodeValueTypes : public TestCase
{
public:
	TestFrequencyBandNodeValueTypes() : TestCase("FrequencyBandNode value type constants") {}

	bool Run() override
	{
		bool passed = (FrequencyBandNode::VALUE_AMPLITUDE == 0);
		passed = passed && (FrequencyBandNode::VALUE_POWER == 1);
		passed = passed && (FrequencyBandNode::VALUE_PHASE == 2);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBandNode GetPaletteCategory
class TestFrequencyBandNodeGetPaletteCategory : public TestCase
{
public:
	TestFrequencyBandNodeGetPaletteCategory() : TestCase("FrequencyBandNode GetPaletteCategory") {}

	bool Run() override
	{
		FrequencyBandNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FrequencyBandNodeTest : public Test
{
public:
	FrequencyBandNodeTest() : Test("Graph::FrequencyBandNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestFrequencyBandNodeConstruction());
		AddTest(*new TestFrequencyBandNodeGetType());
		AddTest(*new TestFrequencyBandNodeGetReadableType());
		AddTest(*new TestFrequencyBandNodeGetTypeUuid());
		AddTest(*new TestFrequencyBandNodeGetRuleName());
		AddTest(*new TestFrequencyBandNodeGetColor());
		AddTest(*new TestFrequencyBandNodeClone());
		AddTest(*new TestFrequencyBandNodePortConstants());
		AddTest(*new TestFrequencyBandNodeAttributeConstants());
		AddTest(*new TestFrequencyBandNodeValueTypes());
		AddTest(*new TestFrequencyBandNodeGetPaletteCategory());
	}
};

Test* GetFrequencyBandNodeTest()
{
	static FrequencyBandNodeTest test;
	return &test;
}
