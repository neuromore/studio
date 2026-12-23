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
#include <Engine/Graph/SunControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SunControlNode construction
class TestSunControlNodeConstruction : public TestCase
{
public:
	TestSunControlNodeConstruction() : TestCase("SunControlNode construction") {}

	bool Run() override
	{
		SunControlNode* node = new SunControlNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode GetType
class TestSunControlNodeGetType : public TestCase
{
public:
	TestSunControlNodeGetType() : TestCase("SunControlNode GetType") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		bool passed = (node.GetType() == SunControlNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0063);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode GetReadableType
class TestSunControlNodeGetReadableType : public TestCase
{
public:
	TestSunControlNodeGetReadableType() : TestCase("SunControlNode GetReadableType") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Sun Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode GetTypeUuid
class TestSunControlNodeGetTypeUuid : public TestCase
{
public:
	TestSunControlNodeGetTypeUuid() : TestCase("SunControlNode GetTypeUuid") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, SunControlNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode GetRuleName
class TestSunControlNodeGetRuleName : public TestCase
{
public:
	TestSunControlNodeGetRuleName() : TestCase("SunControlNode GetRuleName") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_SunFeedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode GetColor
class TestSunControlNodeGetColor : public TestCase
{
public:
	TestSunControlNodeGetColor() : TestCase("SunControlNode GetColor") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode Clone
class TestSunControlNodeClone : public TestCase
{
public:
	TestSunControlNodeClone() : TestCase("SunControlNode Clone") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == SunControlNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode port constants
class TestSunControlNodePortConstants : public TestCase
{
public:
	TestSunControlNodePortConstants() : TestCase("SunControlNode port constants") {}

	bool Run() override
	{
		bool passed = (SunControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SunControlNodeTest : public Test
{
public:
	SunControlNodeTest() : Test("Graph::SunControlNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestSunControlNodeConstruction());
		AddTest(*new TestSunControlNodeGetType());
		AddTest(*new TestSunControlNodeGetReadableType());
		AddTest(*new TestSunControlNodeGetTypeUuid());
		AddTest(*new TestSunControlNodeGetRuleName());
		AddTest(*new TestSunControlNodeGetColor());
		AddTest(*new TestSunControlNodeClone());
		AddTest(*new TestSunControlNodePortConstants());
	}
};

Test* GetSunControlNodeTest()
{
	static SunControlNodeTest test;
	return &test;
}
