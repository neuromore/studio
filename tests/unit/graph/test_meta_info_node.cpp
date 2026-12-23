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
#include <Engine/Graph/MetaInfoNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test MetaInfoNode construction
class TestMetaInfoNodeConstruction : public TestCase
{
public:
	TestMetaInfoNodeConstruction() : TestCase("MetaInfoNode construction") {}

	bool Run() override
	{
		MetaInfoNode* node = new MetaInfoNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode GetType
class TestMetaInfoNodeGetType : public TestCase
{
public:
	TestMetaInfoNodeGetType() : TestCase("MetaInfoNode GetType") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		bool passed = (node.GetType() == MetaInfoNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0045);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode GetReadableType
class TestMetaInfoNodeGetReadableType : public TestCase
{
public:
	TestMetaInfoNodeGetReadableType() : TestCase("MetaInfoNode GetReadableType") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Meta Info") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode GetTypeUuid
class TestMetaInfoNodeGetTypeUuid : public TestCase
{
public:
	TestMetaInfoNodeGetTypeUuid() : TestCase("MetaInfoNode GetTypeUuid") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, MetaInfoNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode GetRuleName
class TestMetaInfoNodeGetRuleName : public TestCase
{
public:
	TestMetaInfoNodeGetRuleName() : TestCase("MetaInfoNode GetRuleName") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_MetaInfo") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode GetColor
class TestMetaInfoNodeGetColor : public TestCase
{
public:
	TestMetaInfoNodeGetColor() : TestCase("MetaInfoNode GetColor") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode Clone
class TestMetaInfoNodeClone : public TestCase
{
public:
	TestMetaInfoNodeClone() : TestCase("MetaInfoNode Clone") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == MetaInfoNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode port constants
class TestMetaInfoNodePortConstants : public TestCase
{
public:
	TestMetaInfoNodePortConstants() : TestCase("MetaInfoNode port constants") {}

	bool Run() override
	{
		bool passed = (MetaInfoNode::INPUTPORT_VALUE == 0);
		passed = passed && (MetaInfoNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode GetNumSensors
class TestMetaInfoNodeGetNumSensors : public TestCase
{
public:
	TestMetaInfoNodeGetNumSensors() : TestCase("MetaInfoNode GetNumSensors") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		bool passed = (node.GetNumSensors() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode GetPaletteCategory
class TestMetaInfoNodeGetPaletteCategory : public TestCase
{
public:
	TestMetaInfoNodeGetPaletteCategory() : TestCase("MetaInfoNode GetPaletteCategory") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MetaInfoNodeTest : public Test
{
public:
	MetaInfoNodeTest() : Test("Graph::MetaInfoNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestMetaInfoNodeConstruction());
		AddTest(*new TestMetaInfoNodeGetType());
		AddTest(*new TestMetaInfoNodeGetReadableType());
		AddTest(*new TestMetaInfoNodeGetTypeUuid());
		AddTest(*new TestMetaInfoNodeGetRuleName());
		AddTest(*new TestMetaInfoNodeGetColor());
		AddTest(*new TestMetaInfoNodeClone());
		AddTest(*new TestMetaInfoNodePortConstants());
		AddTest(*new TestMetaInfoNodeGetNumSensors());
		AddTest(*new TestMetaInfoNodeGetPaletteCategory());
	}
};

Test* GetMetaInfoNodeTest()
{
	static MetaInfoNodeTest test;
	return &test;
}
