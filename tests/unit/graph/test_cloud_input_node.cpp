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
#include <Engine/Graph/CloudInputNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test CloudInputNode construction
class TestCloudInputNodeConstruction : public TestCase
{
public:
	TestCloudInputNodeConstruction() : TestCase("CloudInputNode construction") {}

	bool Run() override
	{
		CloudInputNode* node = new CloudInputNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode GetType
class TestCloudInputNodeGetType : public TestCase
{
public:
	TestCloudInputNodeGetType() : TestCase("CloudInputNode GetType") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		bool passed = (node.GetType() == CloudInputNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0042);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode GetReadableType
class TestCloudInputNodeGetReadableType : public TestCase
{
public:
	TestCloudInputNodeGetReadableType() : TestCase("CloudInputNode GetReadableType") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Cloud Input") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode GetTypeUuid
class TestCloudInputNodeGetTypeUuid : public TestCase
{
public:
	TestCloudInputNodeGetTypeUuid() : TestCase("CloudInputNode GetTypeUuid") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, CloudInputNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode GetRuleName
class TestCloudInputNodeGetRuleName : public TestCase
{
public:
	TestCloudInputNodeGetRuleName() : TestCase("CloudInputNode GetRuleName") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_CloudInput") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode GetColor
class TestCloudInputNodeGetColor : public TestCase
{
public:
	TestCloudInputNodeGetColor() : TestCase("CloudInputNode GetColor") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode Clone
class TestCloudInputNodeClone : public TestCase
{
public:
	TestCloudInputNodeClone() : TestCase("CloudInputNode Clone") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == CloudInputNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode attribute constants
class TestCloudInputNodeAttributeConstants : public TestCase
{
public:
	TestCloudInputNodeAttributeConstants() : TestCase("CloudInputNode attribute constants") {}

	bool Run() override
	{
		// Attributes are offset from NUM_INPUTNODEATTRIBUTES
		bool passed = (CloudInputNode::ATTRIB_STORAGETYPE > CloudInputNode::ATTRIB_SAMPLERATE);
		passed = passed && (CloudInputNode::ATTRIB_SAMPLERATE > CloudInputNode::ATTRIB_DEFAULTVALUE);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode port constants
class TestCloudInputNodePortConstants : public TestCase
{
public:
	TestCloudInputNodePortConstants() : TestCase("CloudInputNode port constants") {}

	bool Run() override
	{
		bool passed = (CloudInputNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode GetPaletteCategory
class TestCloudInputNodeGetPaletteCategory : public TestCase
{
public:
	TestCloudInputNodeGetPaletteCategory() : TestCase("CloudInputNode GetPaletteCategory") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CloudInputNodeTest : public Test
{
public:
	CloudInputNodeTest() : Test("Graph::CloudInputNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestCloudInputNodeConstruction());
		AddTest(*new TestCloudInputNodeGetType());
		AddTest(*new TestCloudInputNodeGetReadableType());
		AddTest(*new TestCloudInputNodeGetTypeUuid());
		AddTest(*new TestCloudInputNodeGetRuleName());
		AddTest(*new TestCloudInputNodeGetColor());
		AddTest(*new TestCloudInputNodeClone());
		AddTest(*new TestCloudInputNodeAttributeConstants());
		AddTest(*new TestCloudInputNodePortConstants());
		AddTest(*new TestCloudInputNodeGetPaletteCategory());
	}
};

Test* GetCloudInputNodeTest()
{
	static CloudInputNodeTest test;
	return &test;
}
