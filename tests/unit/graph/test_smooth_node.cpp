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
#include <Engine/Graph/SmoothNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SmoothNode construction
class TestSmoothNodeConstruction : public TestCase
{
public:
	TestSmoothNodeConstruction() : TestCase("SmoothNode construction") {}

	bool Run() override
	{
		SmoothNode* node = new SmoothNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode GetType
class TestSmoothNodeGetType : public TestCase
{
public:
	TestSmoothNodeGetType() : TestCase("SmoothNode GetType") {}

	bool Run() override
	{
		SmoothNode node(nullptr);

		bool passed = (node.GetType() == SmoothNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0013);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode GetReadableType
class TestSmoothNodeGetReadableType : public TestCase
{
public:
	TestSmoothNodeGetReadableType() : TestCase("SmoothNode GetReadableType") {}

	bool Run() override
	{
		SmoothNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Smoothing") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode GetTypeUuid
class TestSmoothNodeGetTypeUuid : public TestCase
{
public:
	TestSmoothNodeGetTypeUuid() : TestCase("SmoothNode GetTypeUuid") {}

	bool Run() override
	{
		SmoothNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, SmoothNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode GetRuleName
class TestSmoothNodeGetRuleName : public TestCase
{
public:
	TestSmoothNodeGetRuleName() : TestCase("SmoothNode GetRuleName") {}

	bool Run() override
	{
		SmoothNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Smooth") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode GetColor
class TestSmoothNodeGetColor : public TestCase
{
public:
	TestSmoothNodeGetColor() : TestCase("SmoothNode GetColor") {}

	bool Run() override
	{
		SmoothNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode Clone
class TestSmoothNodeClone : public TestCase
{
public:
	TestSmoothNodeClone() : TestCase("SmoothNode Clone") {}

	bool Run() override
	{
		SmoothNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == SmoothNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode port constants
class TestSmoothNodePortConstants : public TestCase
{
public:
	TestSmoothNodePortConstants() : TestCase("SmoothNode port constants") {}

	bool Run() override
	{
		bool passed = (SmoothNode::INPUTPORT == 0);
		passed = passed && (SmoothNode::OUTPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode static Uuid
class TestSmoothNodeStaticUuid : public TestCase
{
public:
	TestSmoothNodeStaticUuid() : TestCase("SmoothNode static Uuid") {}

	bool Run() override
	{
		const char* uuid = SmoothNode::Uuid();

		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test SmoothNode GetPaletteCategory
class TestSmoothNodeGetPaletteCategory : public TestCase
{
public:
	TestSmoothNodeGetPaletteCategory() : TestCase("SmoothNode GetPaletteCategory") {}

	bool Run() override
	{
		SmoothNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SmoothNodeTest : public Test
{
public:
	SmoothNodeTest() : Test("Graph::SmoothNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestSmoothNodeConstruction());
		AddTest(*new TestSmoothNodeGetType());
		AddTest(*new TestSmoothNodeGetReadableType());
		AddTest(*new TestSmoothNodeGetTypeUuid());
		AddTest(*new TestSmoothNodeGetRuleName());
		AddTest(*new TestSmoothNodeGetColor());
		AddTest(*new TestSmoothNodeClone());
		AddTest(*new TestSmoothNodePortConstants());
		AddTest(*new TestSmoothNodeStaticUuid());
		AddTest(*new TestSmoothNodeGetPaletteCategory());
	}
};

Test* GetSmoothNodeTest()
{
	static SmoothNodeTest test;
	return &test;
}
