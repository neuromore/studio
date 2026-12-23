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
#include <Engine/Graph/VignetteControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test VignetteControlNode construction
class TestVignetteControlNodeConstruction : public TestCase
{
public:
	TestVignetteControlNodeConstruction() : TestCase("VignetteControlNode construction") {}

	bool Run() override
	{
		VignetteControlNode* node = new VignetteControlNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test VignetteControlNode GetType
class TestVignetteControlNodeGetType : public TestCase
{
public:
	TestVignetteControlNodeGetType() : TestCase("VignetteControlNode GetType") {}

	bool Run() override
	{
		VignetteControlNode node(nullptr);

		bool passed = (node.GetType() == VignetteControlNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0068);

		mPassed = passed;
		return passed;
	}
};

// Test VignetteControlNode GetReadableType
class TestVignetteControlNodeGetReadableType : public TestCase
{
public:
	TestVignetteControlNodeGetReadableType() : TestCase("VignetteControlNode GetReadableType") {}

	bool Run() override
	{
		VignetteControlNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Vignette Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test VignetteControlNode GetTypeUuid
class TestVignetteControlNodeGetTypeUuid : public TestCase
{
public:
	TestVignetteControlNodeGetTypeUuid() : TestCase("VignetteControlNode GetTypeUuid") {}

	bool Run() override
	{
		VignetteControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, VignetteControlNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test VignetteControlNode GetRuleName
class TestVignetteControlNodeGetRuleName : public TestCase
{
public:
	TestVignetteControlNodeGetRuleName() : TestCase("VignetteControlNode GetRuleName") {}

	bool Run() override
	{
		VignetteControlNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_VignetteFeedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test VignetteControlNode GetColor
class TestVignetteControlNodeGetColor : public TestCase
{
public:
	TestVignetteControlNodeGetColor() : TestCase("VignetteControlNode GetColor") {}

	bool Run() override
	{
		VignetteControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.g >= 0.0f && color.b >= 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test VignetteControlNode Clone
class TestVignetteControlNodeClone : public TestCase
{
public:
	TestVignetteControlNodeClone() : TestCase("VignetteControlNode Clone") {}

	bool Run() override
	{
		VignetteControlNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == VignetteControlNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test VignetteControlNode GetRangeMin/Max
class TestVignetteControlNodeRange : public TestCase
{
public:
	TestVignetteControlNodeRange() : TestCase("VignetteControlNode GetRangeMin/Max") {}

	bool Run() override
	{
		VignetteControlNode node(nullptr);

		bool passed = (Math::AbsD(node.GetRangeMin() - 0.0) < 0.001);
		passed = passed && (Math::AbsD(node.GetRangeMax() - 1.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test VignetteControlNode port constants
class TestVignetteControlNodePortConstants : public TestCase
{
public:
	TestVignetteControlNodePortConstants() : TestCase("VignetteControlNode port constants") {}

	bool Run() override
	{
		bool passed = (VignetteControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class VignetteControlNodeTest : public Test
{
public:
	VignetteControlNodeTest() : Test("Graph::VignetteControlNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestVignetteControlNodeConstruction());
		AddTest(*new TestVignetteControlNodeGetType());
		AddTest(*new TestVignetteControlNodeGetReadableType());
		AddTest(*new TestVignetteControlNodeGetTypeUuid());
		AddTest(*new TestVignetteControlNodeGetRuleName());
		AddTest(*new TestVignetteControlNodeGetColor());
		AddTest(*new TestVignetteControlNodeClone());
		AddTest(*new TestVignetteControlNodeRange());
		AddTest(*new TestVignetteControlNodePortConstants());
	}
};

Test* GetVignetteControlNodeTest()
{
	static VignetteControlNodeTest test;
	return &test;
}
