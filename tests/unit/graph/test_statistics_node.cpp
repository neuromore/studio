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
#include <Engine/Graph/StatisticsNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test StatisticsNode construction
class TestStatisticsNodeConstruction : public TestCase
{
public:
	TestStatisticsNodeConstruction() : TestCase("StatisticsNode construction") {}

	bool Run() override
	{
		StatisticsNode* node = new StatisticsNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode GetType
class TestStatisticsNodeGetType : public TestCase
{
public:
	TestStatisticsNodeGetType() : TestCase("StatisticsNode GetType") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		bool passed = (node.GetType() == StatisticsNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0020);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode GetReadableType
class TestStatisticsNodeGetReadableType : public TestCase
{
public:
	TestStatisticsNodeGetReadableType() : TestCase("StatisticsNode GetReadableType") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Statistics") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode GetTypeUuid
class TestStatisticsNodeGetTypeUuid : public TestCase
{
public:
	TestStatisticsNodeGetTypeUuid() : TestCase("StatisticsNode GetTypeUuid") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, StatisticsNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode GetRuleName
class TestStatisticsNodeGetRuleName : public TestCase
{
public:
	TestStatisticsNodeGetRuleName() : TestCase("StatisticsNode GetRuleName") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Statistics") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode GetColor
class TestStatisticsNodeGetColor : public TestCase
{
public:
	TestStatisticsNodeGetColor() : TestCase("StatisticsNode GetColor") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode Clone
class TestStatisticsNodeClone : public TestCase
{
public:
	TestStatisticsNodeClone() : TestCase("StatisticsNode Clone") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == StatisticsNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode port constants
class TestStatisticsNodePortConstants : public TestCase
{
public:
	TestStatisticsNodePortConstants() : TestCase("StatisticsNode port constants") {}

	bool Run() override
	{
		bool passed = (StatisticsNode::INPUTPORT_CHANNEL == 0);
		passed = passed && (StatisticsNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode attribute constants
class TestStatisticsNodeAttributeConstants : public TestCase
{
public:
	TestStatisticsNodeAttributeConstants() : TestCase("StatisticsNode attribute constants") {}

	bool Run() override
	{
		bool passed = (StatisticsNode::ATTRIB_INTERVAL_TYPE == 0);
		passed = passed && (StatisticsNode::ATTRIB_INTERVAL_DURATION == 1);
		passed = passed && (StatisticsNode::ATTRIB_INTERVAL_SIZE == 2);
		passed = passed && (StatisticsNode::ATTRIB_TYPE == 3);
		passed = passed && (StatisticsNode::ATTRIB_PERCENTILE == 4);
		passed = passed && (StatisticsNode::ATTRIB_EPOCHMODE == 5);
		passed = passed && (StatisticsNode::ATTRIB_ZEROPADDING == 6);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode interval type constants
class TestStatisticsNodeIntervalTypes : public TestCase
{
public:
	TestStatisticsNodeIntervalTypes() : TestCase("StatisticsNode interval type constants") {}

	bool Run() override
	{
		bool passed = (StatisticsNode::INTERVALTYPE_DURATION == 0);
		passed = passed && (StatisticsNode::INTERVALTYPE_NUMSAMPLES == 1);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode epoch mode constants
class TestStatisticsNodeEpochModes : public TestCase
{
public:
	TestStatisticsNodeEpochModes() : TestCase("StatisticsNode epoch mode constants") {}

	bool Run() override
	{
		bool passed = (StatisticsNode::EPOCHMODE_ON == 0);
		passed = passed && (StatisticsNode::EPOCHMODE_OFF == 1);

		mPassed = passed;
		return passed;
	}
};

// Test StatisticsNode GetPaletteCategory
class TestStatisticsNodeGetPaletteCategory : public TestCase
{
public:
	TestStatisticsNodeGetPaletteCategory() : TestCase("StatisticsNode GetPaletteCategory") {}

	bool Run() override
	{
		StatisticsNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StatisticsNodeTest : public Test
{
public:
	StatisticsNodeTest() : Test("Graph::StatisticsNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestStatisticsNodeConstruction());
		AddTest(*new TestStatisticsNodeGetType());
		AddTest(*new TestStatisticsNodeGetReadableType());
		AddTest(*new TestStatisticsNodeGetTypeUuid());
		AddTest(*new TestStatisticsNodeGetRuleName());
		AddTest(*new TestStatisticsNodeGetColor());
		AddTest(*new TestStatisticsNodeClone());
		AddTest(*new TestStatisticsNodePortConstants());
		AddTest(*new TestStatisticsNodeAttributeConstants());
		AddTest(*new TestStatisticsNodeIntervalTypes());
		AddTest(*new TestStatisticsNodeEpochModes());
		AddTest(*new TestStatisticsNodeGetPaletteCategory());
	}
};

Test* GetStatisticsNodeTest()
{
	static StatisticsNodeTest test;
	return &test;
}
