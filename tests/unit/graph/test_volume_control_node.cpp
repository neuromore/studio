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
#include <Engine/Graph/VolumeControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test VolumeControlNode construction
class TestVolumeControlNodeConstruction : public TestCase
{
public:
	TestVolumeControlNodeConstruction() : TestCase("VolumeControlNode construction") {}

	bool Run() override
	{
		VolumeControlNode* node = new VolumeControlNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode GetType
class TestVolumeControlNodeGetType : public TestCase
{
public:
	TestVolumeControlNodeGetType() : TestCase("VolumeControlNode GetType") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		bool passed = (node.GetType() == VolumeControlNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0060);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode GetReadableType
class TestVolumeControlNodeGetReadableType : public TestCase
{
public:
	TestVolumeControlNodeGetReadableType() : TestCase("VolumeControlNode GetReadableType") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Volume Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode GetTypeUuid
class TestVolumeControlNodeGetTypeUuid : public TestCase
{
public:
	TestVolumeControlNodeGetTypeUuid() : TestCase("VolumeControlNode GetTypeUuid") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, VolumeControlNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode GetRuleName
class TestVolumeControlNodeGetRuleName : public TestCase
{
public:
	TestVolumeControlNodeGetRuleName() : TestCase("VolumeControlNode GetRuleName") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_VOLUMECONTROL") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode GetColor
class TestVolumeControlNodeGetColor : public TestCase
{
public:
	TestVolumeControlNodeGetColor() : TestCase("VolumeControlNode GetColor") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode Clone
class TestVolumeControlNodeClone : public TestCase
{
public:
	TestVolumeControlNodeClone() : TestCase("VolumeControlNode Clone") {}

	bool Run() override
	{
		VolumeControlNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == VolumeControlNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test VolumeControlNode port constants
class TestVolumeControlNodePortConstants : public TestCase
{
public:
	TestVolumeControlNodePortConstants() : TestCase("VolumeControlNode port constants") {}

	bool Run() override
	{
		bool passed = (VolumeControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class VolumeControlNodeTest : public Test
{
public:
	VolumeControlNodeTest() : Test("Graph::VolumeControlNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestVolumeControlNodeConstruction());
		AddTest(*new TestVolumeControlNodeGetType());
		AddTest(*new TestVolumeControlNodeGetReadableType());
		AddTest(*new TestVolumeControlNodeGetTypeUuid());
		AddTest(*new TestVolumeControlNodeGetRuleName());
		AddTest(*new TestVolumeControlNodeGetColor());
		AddTest(*new TestVolumeControlNodeClone());
		AddTest(*new TestVolumeControlNodePortConstants());
	}
};

Test* GetVolumeControlNodeTest()
{
	static VolumeControlNodeTest test;
	return &test;
}
