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
#include <Engine/Graph/CompareNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test CompareNode multiple constructions
class TestCompareNodeMultipleConstruction : public TestCase
{
public:
	TestCompareNodeMultipleConstruction() : TestCase("CompareNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			CompareNode* node = new CompareNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != CompareNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode TYPE_ID consistency
class TestCompareNodeTypeIdConsistency : public TestCase
{
public:
	TestCompareNodeTypeIdConsistency() : TestCase("CompareNode TYPE_ID consistency") {}

	bool Run() override
	{
		CompareNode node1(nullptr);
		CompareNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == CompareNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode input port X
class TestCompareNodeInputPortX : public TestCase
{
public:
	TestCompareNodeInputPortX() : TestCase("CompareNode input port X") {}

	bool Run() override
	{
		bool passed = (CompareNode::INPUTPORT_X == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode input port Y
class TestCompareNodeInputPortY : public TestCase
{
public:
	TestCompareNodeInputPortY() : TestCase("CompareNode input port Y") {}

	bool Run() override
	{
		bool passed = (CompareNode::INPUTPORT_Y == 1);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode output port
class TestCompareNodeOutputPort : public TestCase
{
public:
	TestCompareNodeOutputPort() : TestCase("CompareNode output port") {}

	bool Run() override
	{
		bool passed = (CompareNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode clone type preservation
class TestCompareNodeCloneTypePreservation : public TestCase
{
public:
	TestCompareNodeCloneTypePreservation() : TestCase("CompareNode clone type preservation") {}

	bool Run() override
	{
		CompareNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != CompareNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode color components
class TestCompareNodeColorComponents : public TestCase
{
public:
	TestCompareNodeColorComponents() : TestCase("CompareNode color components") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode readable type
class TestCompareNodeReadableType : public TestCase
{
public:
	TestCompareNodeReadableType() : TestCase("CompareNode readable type") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode rule name format
class TestCompareNodeRuleNameFormat : public TestCase
{
public:
	TestCompareNodeRuleNameFormat() : TestCase("CompareNode rule name format") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode UUID validity
class TestCompareNodeUuidValidity : public TestCase
{
public:
	TestCompareNodeUuidValidity() : TestCase("CompareNode UUID validity") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode base type
class TestCompareNodeBaseType : public TestCase
{
public:
	TestCompareNodeBaseType() : TestCase("CompareNode base type") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode static UUID consistency
class TestCompareNodeStaticUuidConsistency : public TestCase
{
public:
	TestCompareNodeStaticUuidConsistency() : TestCase("CompareNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = CompareNode::Uuid();
		const char* uuid2 = CompareNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode rapid clones
class TestCompareNodeRapidClones : public TestCase
{
public:
	TestCompareNodeRapidClones() : TestCase("CompareNode rapid clones") {}

	bool Run() override
	{
		CompareNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 20; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned == nullptr)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode palette category
class TestCompareNodePaletteCategory : public TestCase
{
public:
	TestCompareNodePaletteCategory() : TestCase("CompareNode palette category") {}

	bool Run() override
	{
		CompareNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test CompareNode color consistency
class TestCompareNodeColorConsistency : public TestCase
{
public:
	TestCompareNodeColorConsistency() : TestCase("CompareNode color consistency") {}

	bool Run() override
	{
		CompareNode node1(nullptr);
		CompareNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CompareNodeExtendedTest : public Test
{
public:
	CompareNodeExtendedTest() : Test("Graph::CompareNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestCompareNodeMultipleConstruction());
		AddTest(*new TestCompareNodeTypeIdConsistency());
		AddTest(*new TestCompareNodeInputPortX());
		AddTest(*new TestCompareNodeInputPortY());
		AddTest(*new TestCompareNodeOutputPort());
		AddTest(*new TestCompareNodeCloneTypePreservation());
		AddTest(*new TestCompareNodeColorComponents());
		AddTest(*new TestCompareNodeReadableType());
		AddTest(*new TestCompareNodeRuleNameFormat());
		AddTest(*new TestCompareNodeUuidValidity());
		AddTest(*new TestCompareNodeBaseType());
		AddTest(*new TestCompareNodeStaticUuidConsistency());
		AddTest(*new TestCompareNodeRapidClones());
		AddTest(*new TestCompareNodePaletteCategory());
		AddTest(*new TestCompareNodeColorConsistency());
	}
};

Test* GetCompareNodeExtendedTest()
{
	static CompareNodeExtendedTest test;
	return &test;
}
