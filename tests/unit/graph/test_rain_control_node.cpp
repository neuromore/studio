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
#include <Engine/Graph/RainControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test RainControlNode construction
class TestRainControlNodeConstruction : public TestCase
{
public:
	TestRainControlNodeConstruction() : TestCase("RainControlNode construction") {}

	bool Run() override
	{
		RainControlNode* node = new RainControlNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode GetType
class TestRainControlNodeGetType : public TestCase
{
public:
	TestRainControlNodeGetType() : TestCase("RainControlNode GetType") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		bool passed = (node.GetType() == RainControlNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0067);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode GetReadableType
class TestRainControlNodeGetReadableType : public TestCase
{
public:
	TestRainControlNodeGetReadableType() : TestCase("RainControlNode GetReadableType") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Rain Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode GetTypeUuid
class TestRainControlNodeGetTypeUuid : public TestCase
{
public:
	TestRainControlNodeGetTypeUuid() : TestCase("RainControlNode GetTypeUuid") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, RainControlNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode GetRuleName
class TestRainControlNodeGetRuleName : public TestCase
{
public:
	TestRainControlNodeGetRuleName() : TestCase("RainControlNode GetRuleName") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_RainFeedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode GetColor
class TestRainControlNodeGetColor : public TestCase
{
public:
	TestRainControlNodeGetColor() : TestCase("RainControlNode GetColor") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.g >= 0.0f && color.b >= 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode Clone
class TestRainControlNodeClone : public TestCase
{
public:
	TestRainControlNodeClone() : TestCase("RainControlNode Clone") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == RainControlNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode GetRangeMin/Max
class TestRainControlNodeRange : public TestCase
{
public:
	TestRainControlNodeRange() : TestCase("RainControlNode GetRangeMin/Max") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		bool passed = (Math::AbsD(node.GetRangeMin() - 0.0) < 0.001);
		passed = passed && (Math::AbsD(node.GetRangeMax() - 1.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode port constants
class TestRainControlNodePortConstants : public TestCase
{
public:
	TestRainControlNodePortConstants() : TestCase("RainControlNode port constants") {}

	bool Run() override
	{
		bool passed = (RainControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class RainControlNodeTest : public Test
{
public:
	RainControlNodeTest() : Test("Graph::RainControlNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestRainControlNodeConstruction());
		AddTest(*new TestRainControlNodeGetType());
		AddTest(*new TestRainControlNodeGetReadableType());
		AddTest(*new TestRainControlNodeGetTypeUuid());
		AddTest(*new TestRainControlNodeGetRuleName());
		AddTest(*new TestRainControlNodeGetColor());
		AddTest(*new TestRainControlNodeClone());
		AddTest(*new TestRainControlNodeRange());
		AddTest(*new TestRainControlNodePortConstants());
	}
};

Test* GetRainControlNodeTest()
{
	static RainControlNodeTest test;
	return &test;
}
