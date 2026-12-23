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
#include <Engine/Graph/PairwiseMathNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test PairwiseMathNode construction
class TestPairwiseMathNodeConstruction : public TestCase
{
public:
	TestPairwiseMathNodeConstruction() : TestCase("PairwiseMathNode construction") {}

	bool Run() override
	{
		PairwiseMathNode* node = new PairwiseMathNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode GetType
class TestPairwiseMathNodeGetType : public TestCase
{
public:
	TestPairwiseMathNodeGetType() : TestCase("PairwiseMathNode GetType") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		bool passed = (node.GetType() == PairwiseMathNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0047);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode GetReadableType
class TestPairwiseMathNodeGetReadableType : public TestCase
{
public:
	TestPairwiseMathNodeGetReadableType() : TestCase("PairwiseMathNode GetReadableType") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Pairwise Math") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode GetTypeUuid
class TestPairwiseMathNodeGetTypeUuid : public TestCase
{
public:
	TestPairwiseMathNodeGetTypeUuid() : TestCase("PairwiseMathNode GetTypeUuid") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, PairwiseMathNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode GetRuleName
class TestPairwiseMathNodeGetRuleName : public TestCase
{
public:
	TestPairwiseMathNodeGetRuleName() : TestCase("PairwiseMathNode GetRuleName") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_PairwiseMath") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode GetColor
class TestPairwiseMathNodeGetColor : public TestCase
{
public:
	TestPairwiseMathNodeGetColor() : TestCase("PairwiseMathNode GetColor") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode Clone
class TestPairwiseMathNodeClone : public TestCase
{
public:
	TestPairwiseMathNodeClone() : TestCase("PairwiseMathNode Clone") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == PairwiseMathNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode port constants
class TestPairwiseMathNodePortConstants : public TestCase
{
public:
	TestPairwiseMathNodePortConstants() : TestCase("PairwiseMathNode port constants") {}

	bool Run() override
	{
		bool passed = (PairwiseMathNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode attribute constants
class TestPairwiseMathNodeAttributeConstants : public TestCase
{
public:
	TestPairwiseMathNodeAttributeConstants() : TestCase("PairwiseMathNode attribute constants") {}

	bool Run() override
	{
		bool passed = (PairwiseMathNode::ATTRIB_NUMINPUTPORTS == 0);
		passed = passed && (PairwiseMathNode::ATTRIB_FUNCTION == 1);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode IsUnstable
class TestPairwiseMathNodeIsUnstable : public TestCase
{
public:
	TestPairwiseMathNodeIsUnstable() : TestCase("PairwiseMathNode IsUnstable") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		bool passed = (node.IsUnstable() == true);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode GetPaletteCategory
class TestPairwiseMathNodeGetPaletteCategory : public TestCase
{
public:
	TestPairwiseMathNodeGetPaletteCategory() : TestCase("PairwiseMathNode GetPaletteCategory") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class PairwiseMathNodeTest : public Test
{
public:
	PairwiseMathNodeTest() : Test("Graph::PairwiseMathNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestPairwiseMathNodeConstruction());
		AddTest(*new TestPairwiseMathNodeGetType());
		AddTest(*new TestPairwiseMathNodeGetReadableType());
		AddTest(*new TestPairwiseMathNodeGetTypeUuid());
		AddTest(*new TestPairwiseMathNodeGetRuleName());
		AddTest(*new TestPairwiseMathNodeGetColor());
		AddTest(*new TestPairwiseMathNodeClone());
		AddTest(*new TestPairwiseMathNodePortConstants());
		AddTest(*new TestPairwiseMathNodeAttributeConstants());
		AddTest(*new TestPairwiseMathNodeIsUnstable());
		AddTest(*new TestPairwiseMathNodeGetPaletteCategory());
	}
};

Test* GetPairwiseMathNodeTest()
{
	static PairwiseMathNodeTest test;
	return &test;
}
