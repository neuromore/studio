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
#include <Engine/Graph/SpeedControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SpeedControlNode construction
class TestSpeedControlNodeConstruction : public TestCase
{
public:
	TestSpeedControlNodeConstruction() : TestCase("SpeedControlNode construction") {}

	bool Run() override
	{
		SpeedControlNode* node = new SpeedControlNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode GetType
class TestSpeedControlNodeGetType : public TestCase
{
public:
	TestSpeedControlNodeGetType() : TestCase("SpeedControlNode GetType") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		bool passed = (node.GetType() == SpeedControlNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0062);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode GetReadableType
class TestSpeedControlNodeGetReadableType : public TestCase
{
public:
	TestSpeedControlNodeGetReadableType() : TestCase("SpeedControlNode GetReadableType") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Speed Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode GetTypeUuid
class TestSpeedControlNodeGetTypeUuid : public TestCase
{
public:
	TestSpeedControlNodeGetTypeUuid() : TestCase("SpeedControlNode GetTypeUuid") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, SpeedControlNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode GetRuleName
class TestSpeedControlNodeGetRuleName : public TestCase
{
public:
	TestSpeedControlNodeGetRuleName() : TestCase("SpeedControlNode GetRuleName") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_SpeedFeedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode GetColor
class TestSpeedControlNodeGetColor : public TestCase
{
public:
	TestSpeedControlNodeGetColor() : TestCase("SpeedControlNode GetColor") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode Clone
class TestSpeedControlNodeClone : public TestCase
{
public:
	TestSpeedControlNodeClone() : TestCase("SpeedControlNode Clone") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == SpeedControlNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode port constants
class TestSpeedControlNodePortConstants : public TestCase
{
public:
	TestSpeedControlNodePortConstants() : TestCase("SpeedControlNode port constants") {}

	bool Run() override
	{
		bool passed = (SpeedControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SpeedControlNodeTest : public Test
{
public:
	SpeedControlNodeTest() : Test("Graph::SpeedControlNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestSpeedControlNodeConstruction());
		AddTest(*new TestSpeedControlNodeGetType());
		AddTest(*new TestSpeedControlNodeGetReadableType());
		AddTest(*new TestSpeedControlNodeGetTypeUuid());
		AddTest(*new TestSpeedControlNodeGetRuleName());
		AddTest(*new TestSpeedControlNodeGetColor());
		AddTest(*new TestSpeedControlNodeClone());
		AddTest(*new TestSpeedControlNodePortConstants());
	}
};

Test* GetSpeedControlNodeTest()
{
	static SpeedControlNodeTest test;
	return &test;
}
