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
#include <Engine/Graph/ScreenBrightnessNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ScreenBrightnessNode construction
class TestScreenBrightnessNodeConstruction : public TestCase
{
public:
	TestScreenBrightnessNodeConstruction() : TestCase("ScreenBrightnessNode construction") {}

	bool Run() override
	{
		ScreenBrightnessNode* node = new ScreenBrightnessNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode GetType
class TestScreenBrightnessNodeGetType : public TestCase
{
public:
	TestScreenBrightnessNodeGetType() : TestCase("ScreenBrightnessNode GetType") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		bool passed = (node.GetType() == ScreenBrightnessNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0061);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode GetReadableType
class TestScreenBrightnessNodeGetReadableType : public TestCase
{
public:
	TestScreenBrightnessNodeGetReadableType() : TestCase("ScreenBrightnessNode GetReadableType") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Brightness Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode GetTypeUuid
class TestScreenBrightnessNodeGetTypeUuid : public TestCase
{
public:
	TestScreenBrightnessNodeGetTypeUuid() : TestCase("ScreenBrightnessNode GetTypeUuid") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ScreenBrightnessNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode GetRuleName
class TestScreenBrightnessNodeGetRuleName : public TestCase
{
public:
	TestScreenBrightnessNodeGetRuleName() : TestCase("ScreenBrightnessNode GetRuleName") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_ScreenBrightnessFeedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode GetColor
class TestScreenBrightnessNodeGetColor : public TestCase
{
public:
	TestScreenBrightnessNodeGetColor() : TestCase("ScreenBrightnessNode GetColor") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode Clone
class TestScreenBrightnessNodeClone : public TestCase
{
public:
	TestScreenBrightnessNodeClone() : TestCase("ScreenBrightnessNode Clone") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ScreenBrightnessNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode port constants
class TestScreenBrightnessNodePortConstants : public TestCase
{
public:
	TestScreenBrightnessNodePortConstants() : TestCase("ScreenBrightnessNode port constants") {}

	bool Run() override
	{
		bool passed = (ScreenBrightnessNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ScreenBrightnessNodeTest : public Test
{
public:
	ScreenBrightnessNodeTest() : Test("Graph::ScreenBrightnessNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestScreenBrightnessNodeConstruction());
		AddTest(*new TestScreenBrightnessNodeGetType());
		AddTest(*new TestScreenBrightnessNodeGetReadableType());
		AddTest(*new TestScreenBrightnessNodeGetTypeUuid());
		AddTest(*new TestScreenBrightnessNodeGetRuleName());
		AddTest(*new TestScreenBrightnessNodeGetColor());
		AddTest(*new TestScreenBrightnessNodeClone());
		AddTest(*new TestScreenBrightnessNodePortConstants());
	}
};

Test* GetScreenBrightnessNodeTest()
{
	static ScreenBrightnessNodeTest test;
	return &test;
}
