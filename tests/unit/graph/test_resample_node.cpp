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
#include <Engine/Graph/ResampleNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ResampleNode construction
class TestResampleNodeConstruction : public TestCase
{
public:
	TestResampleNodeConstruction() : TestCase("ResampleNode construction") {}

	bool Run() override
	{
		ResampleNode* node = new ResampleNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode GetType
class TestResampleNodeGetType : public TestCase
{
public:
	TestResampleNodeGetType() : TestCase("ResampleNode GetType") {}

	bool Run() override
	{
		ResampleNode node(nullptr);

		bool passed = (node.GetType() == ResampleNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0028);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode GetReadableType
class TestResampleNodeGetReadableType : public TestCase
{
public:
	TestResampleNodeGetReadableType() : TestCase("ResampleNode GetReadableType") {}

	bool Run() override
	{
		ResampleNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Resample") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode GetTypeUuid
class TestResampleNodeGetTypeUuid : public TestCase
{
public:
	TestResampleNodeGetTypeUuid() : TestCase("ResampleNode GetTypeUuid") {}

	bool Run() override
	{
		ResampleNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ResampleNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode GetRuleName
class TestResampleNodeGetRuleName : public TestCase
{
public:
	TestResampleNodeGetRuleName() : TestCase("ResampleNode GetRuleName") {}

	bool Run() override
	{
		ResampleNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Resample") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode GetColor
class TestResampleNodeGetColor : public TestCase
{
public:
	TestResampleNodeGetColor() : TestCase("ResampleNode GetColor") {}

	bool Run() override
	{
		ResampleNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode Clone
class TestResampleNodeClone : public TestCase
{
public:
	TestResampleNodeClone() : TestCase("ResampleNode Clone") {}

	bool Run() override
	{
		ResampleNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ResampleNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode port constants
class TestResampleNodePortConstants : public TestCase
{
public:
	TestResampleNodePortConstants() : TestCase("ResampleNode port constants") {}

	bool Run() override
	{
		bool passed = (ResampleNode::INPUTPORT_CHANNEL == 0);
		passed = passed && (ResampleNode::OUTPUTPORT_CHANNEL == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode attribute constants
class TestResampleNodeAttributeConstants : public TestCase
{
public:
	TestResampleNodeAttributeConstants() : TestCase("ResampleNode attribute constants") {}

	bool Run() override
	{
		bool passed = (ResampleNode::ATTRIB_SAMPLERATE == 0);
		passed = passed && (ResampleNode::ATTRIB_MODE == 1);
		passed = passed && (ResampleNode::ATTRIB_ALGORITHM == 2);

		mPassed = passed;
		return passed;
	}
};

// Test ResampleNode GetPaletteCategory
class TestResampleNodeGetPaletteCategory : public TestCase
{
public:
	TestResampleNodeGetPaletteCategory() : TestCase("ResampleNode GetPaletteCategory") {}

	bool Run() override
	{
		ResampleNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ResampleNodeTest : public Test
{
public:
	ResampleNodeTest() : Test("Graph::ResampleNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestResampleNodeConstruction());
		AddTest(*new TestResampleNodeGetType());
		AddTest(*new TestResampleNodeGetReadableType());
		AddTest(*new TestResampleNodeGetTypeUuid());
		AddTest(*new TestResampleNodeGetRuleName());
		AddTest(*new TestResampleNodeGetColor());
		AddTest(*new TestResampleNodeClone());
		AddTest(*new TestResampleNodePortConstants());
		AddTest(*new TestResampleNodeAttributeConstants());
		AddTest(*new TestResampleNodeGetPaletteCategory());
	}
};

Test* GetResampleNodeTest()
{
	static ResampleNodeTest test;
	return &test;
}
