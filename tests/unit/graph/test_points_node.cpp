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
#include <Engine/Graph/PointsNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test PointsNode construction
class TestPointsNodeConstruction : public TestCase
{
public:
	TestPointsNodeConstruction() : TestCase("PointsNode construction") {}

	bool Run() override
	{
		PointsNode* node = new PointsNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode GetType
class TestPointsNodeGetType : public TestCase
{
public:
	TestPointsNodeGetType() : TestCase("PointsNode GetType") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		bool passed = (node.GetType() == PointsNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0015);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode GetReadableType
class TestPointsNodeGetReadableType : public TestCase
{
public:
	TestPointsNodeGetReadableType() : TestCase("PointsNode GetReadableType") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Points") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode GetTypeUuid
class TestPointsNodeGetTypeUuid : public TestCase
{
public:
	TestPointsNodeGetTypeUuid() : TestCase("PointsNode GetTypeUuid") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, PointsNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode GetRuleName
class TestPointsNodeGetRuleName : public TestCase
{
public:
	TestPointsNodeGetRuleName() : TestCase("PointsNode GetRuleName") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Points") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode GetColor
class TestPointsNodeGetColor : public TestCase
{
public:
	TestPointsNodeGetColor() : TestCase("PointsNode GetColor") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode Clone
class TestPointsNodeClone : public TestCase
{
public:
	TestPointsNodeClone() : TestCase("PointsNode Clone") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == PointsNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode port constants
class TestPointsNodePortConstants : public TestCase
{
public:
	TestPointsNodePortConstants() : TestCase("PointsNode port constants") {}

	bool Run() override
	{
		bool passed = (PointsNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode output node type
class TestPointsNodeOutputNodeType : public TestCase
{
public:
	TestPointsNodeOutputNodeType() : TestCase("PointsNode output node type") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		bool passed = (node.GetOutputNodeType() == PointsNode::OUTPUTNODE_TYPE);
		passed = passed && (PointsNode::OUTPUTNODE_TYPE == 0x003);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode GetPoints initial value
class TestPointsNodeGetPoints : public TestCase
{
public:
	TestPointsNodeGetPoints() : TestCase("PointsNode GetPoints initial value") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		double points = node.GetPoints();
		bool passed = (Math::IsValidNumberD(points));

		mPassed = passed;
		return passed;
	}
};

// Main test class
class PointsNodeTest : public Test
{
public:
	PointsNodeTest() : Test("Graph::PointsNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestPointsNodeConstruction());
		AddTest(*new TestPointsNodeGetType());
		AddTest(*new TestPointsNodeGetReadableType());
		AddTest(*new TestPointsNodeGetTypeUuid());
		AddTest(*new TestPointsNodeGetRuleName());
		AddTest(*new TestPointsNodeGetColor());
		AddTest(*new TestPointsNodeClone());
		AddTest(*new TestPointsNodePortConstants());
		AddTest(*new TestPointsNodeOutputNodeType());
		AddTest(*new TestPointsNodeGetPoints());
	}
};

Test* GetPointsNodeTest()
{
	static PointsNodeTest test;
	return &test;
}
