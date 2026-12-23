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
#include <Engine/Graph/FogControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FogControlNode construction
class TestFogControlNodeConstruction : public TestCase
{
public:
	TestFogControlNodeConstruction() : TestCase("FogControlNode construction") {}

	bool Run() override
	{
		FogControlNode* node = new FogControlNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode GetType
class TestFogControlNodeGetType : public TestCase
{
public:
	TestFogControlNodeGetType() : TestCase("FogControlNode GetType") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		bool passed = (node.GetType() == FogControlNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0066);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode GetReadableType
class TestFogControlNodeGetReadableType : public TestCase
{
public:
	TestFogControlNodeGetReadableType() : TestCase("FogControlNode GetReadableType") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Fog Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode GetTypeUuid
class TestFogControlNodeGetTypeUuid : public TestCase
{
public:
	TestFogControlNodeGetTypeUuid() : TestCase("FogControlNode GetTypeUuid") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, FogControlNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode GetRuleName
class TestFogControlNodeGetRuleName : public TestCase
{
public:
	TestFogControlNodeGetRuleName() : TestCase("FogControlNode GetRuleName") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_FogFeedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode GetColor
class TestFogControlNodeGetColor : public TestCase
{
public:
	TestFogControlNodeGetColor() : TestCase("FogControlNode GetColor") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode Clone
class TestFogControlNodeClone : public TestCase
{
public:
	TestFogControlNodeClone() : TestCase("FogControlNode Clone") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == FogControlNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode port constants
class TestFogControlNodePortConstants : public TestCase
{
public:
	TestFogControlNodePortConstants() : TestCase("FogControlNode port constants") {}

	bool Run() override
	{
		bool passed = (FogControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FogControlNodeTest : public Test
{
public:
	FogControlNodeTest() : Test("Graph::FogControlNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestFogControlNodeConstruction());
		AddTest(*new TestFogControlNodeGetType());
		AddTest(*new TestFogControlNodeGetReadableType());
		AddTest(*new TestFogControlNodeGetTypeUuid());
		AddTest(*new TestFogControlNodeGetRuleName());
		AddTest(*new TestFogControlNodeGetColor());
		AddTest(*new TestFogControlNodeClone());
		AddTest(*new TestFogControlNodePortConstants());
	}
};

Test* GetFogControlNodeTest()
{
	static FogControlNodeTest test;
	return &test;
}
