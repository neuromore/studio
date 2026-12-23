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
#include <Engine/Graph/CloudOutputNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test CloudOutputNode construction
class TestCloudOutputNodeConstruction : public TestCase
{
public:
	TestCloudOutputNodeConstruction() : TestCase("CloudOutputNode construction") {}

	bool Run() override
	{
		CloudOutputNode* node = new CloudOutputNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode GetType
class TestCloudOutputNodeGetType : public TestCase
{
public:
	TestCloudOutputNodeGetType() : TestCase("CloudOutputNode GetType") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		bool passed = (node.GetType() == CloudOutputNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0043);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode GetReadableType
class TestCloudOutputNodeGetReadableType : public TestCase
{
public:
	TestCloudOutputNodeGetReadableType() : TestCase("CloudOutputNode GetReadableType") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Cloud Output") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode GetTypeUuid
class TestCloudOutputNodeGetTypeUuid : public TestCase
{
public:
	TestCloudOutputNodeGetTypeUuid() : TestCase("CloudOutputNode GetTypeUuid") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, CloudOutputNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode GetRuleName
class TestCloudOutputNodeGetRuleName : public TestCase
{
public:
	TestCloudOutputNodeGetRuleName() : TestCase("CloudOutputNode GetRuleName") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_CloudOutput") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode GetColor
class TestCloudOutputNodeGetColor : public TestCase
{
public:
	TestCloudOutputNodeGetColor() : TestCase("CloudOutputNode GetColor") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode Clone
class TestCloudOutputNodeClone : public TestCase
{
public:
	TestCloudOutputNodeClone() : TestCase("CloudOutputNode Clone") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == CloudOutputNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode attribute constants
class TestCloudOutputNodeAttributeConstants : public TestCase
{
public:
	TestCloudOutputNodeAttributeConstants() : TestCase("CloudOutputNode attribute constants") {}

	bool Run() override
	{
		bool passed = (CloudOutputNode::ATTRIB_STORAGETYPE == 0);
		passed = passed && (CloudOutputNode::ATTRIB_STORAGEMODE == 1);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode port constants
class TestCloudOutputNodePortConstants : public TestCase
{
public:
	TestCloudOutputNodePortConstants() : TestCase("CloudOutputNode port constants") {}

	bool Run() override
	{
		bool passed = (CloudOutputNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode GetPaletteCategory
class TestCloudOutputNodeGetPaletteCategory : public TestCase
{
public:
	TestCloudOutputNodeGetPaletteCategory() : TestCase("CloudOutputNode GetPaletteCategory") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CloudOutputNodeTest : public Test
{
public:
	CloudOutputNodeTest() : Test("Graph::CloudOutputNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestCloudOutputNodeConstruction());
		AddTest(*new TestCloudOutputNodeGetType());
		AddTest(*new TestCloudOutputNodeGetReadableType());
		AddTest(*new TestCloudOutputNodeGetTypeUuid());
		AddTest(*new TestCloudOutputNodeGetRuleName());
		AddTest(*new TestCloudOutputNodeGetColor());
		AddTest(*new TestCloudOutputNodeClone());
		AddTest(*new TestCloudOutputNodeAttributeConstants());
		AddTest(*new TestCloudOutputNodePortConstants());
		AddTest(*new TestCloudOutputNodeGetPaletteCategory());
	}
};

Test* GetCloudOutputNodeTest()
{
	static CloudOutputNodeTest test;
	return &test;
}
