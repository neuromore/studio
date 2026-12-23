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
#include <Engine/Graph/CloudsControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test CloudsControlNode construction
class TestCloudsControlNodeConstruction : public TestCase
{
public:
	TestCloudsControlNodeConstruction() : TestCase("CloudsControlNode construction") {}

	bool Run() override
	{
		CloudsControlNode* node = new CloudsControlNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode GetType
class TestCloudsControlNodeGetType : public TestCase
{
public:
	TestCloudsControlNodeGetType() : TestCase("CloudsControlNode GetType") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		bool passed = (node.GetType() == CloudsControlNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0064);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode GetReadableType
class TestCloudsControlNodeGetReadableType : public TestCase
{
public:
	TestCloudsControlNodeGetReadableType() : TestCase("CloudsControlNode GetReadableType") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Clouds Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode GetTypeUuid
class TestCloudsControlNodeGetTypeUuid : public TestCase
{
public:
	TestCloudsControlNodeGetTypeUuid() : TestCase("CloudsControlNode GetTypeUuid") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, CloudsControlNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode GetRuleName
class TestCloudsControlNodeGetRuleName : public TestCase
{
public:
	TestCloudsControlNodeGetRuleName() : TestCase("CloudsControlNode GetRuleName") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_CloudsFeedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode GetColor
class TestCloudsControlNodeGetColor : public TestCase
{
public:
	TestCloudsControlNodeGetColor() : TestCase("CloudsControlNode GetColor") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.g >= 0.0f && color.b >= 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode Clone
class TestCloudsControlNodeClone : public TestCase
{
public:
	TestCloudsControlNodeClone() : TestCase("CloudsControlNode Clone") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == CloudsControlNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode GetRangeMin/Max
class TestCloudsControlNodeRange : public TestCase
{
public:
	TestCloudsControlNodeRange() : TestCase("CloudsControlNode GetRangeMin/Max") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		bool passed = (Math::AbsD(node.GetRangeMin() - 0.0) < 0.001);
		passed = passed && (Math::AbsD(node.GetRangeMax() - 1.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode port constants
class TestCloudsControlNodePortConstants : public TestCase
{
public:
	TestCloudsControlNodePortConstants() : TestCase("CloudsControlNode port constants") {}

	bool Run() override
	{
		bool passed = (CloudsControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CloudsControlNodeTest : public Test
{
public:
	CloudsControlNodeTest() : Test("Graph::CloudsControlNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestCloudsControlNodeConstruction());
		AddTest(*new TestCloudsControlNodeGetType());
		AddTest(*new TestCloudsControlNodeGetReadableType());
		AddTest(*new TestCloudsControlNodeGetTypeUuid());
		AddTest(*new TestCloudsControlNodeGetRuleName());
		AddTest(*new TestCloudsControlNodeGetColor());
		AddTest(*new TestCloudsControlNodeClone());
		AddTest(*new TestCloudsControlNodeRange());
		AddTest(*new TestCloudsControlNodePortConstants());
	}
};

Test* GetCloudsControlNodeTest()
{
	static CloudsControlNodeTest test;
	return &test;
}
