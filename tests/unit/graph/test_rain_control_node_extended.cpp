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
#include <Engine/Graph/RainControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test RainControlNode multiple constructions
class TestRainControlNodeMultipleConstruction : public TestCase
{
public:
	TestRainControlNodeMultipleConstruction() : TestCase("RainControlNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			RainControlNode* node = new RainControlNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != RainControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode TYPE_ID consistency
class TestRainControlNodeTypeIdConsistency : public TestCase
{
public:
	TestRainControlNodeTypeIdConsistency() : TestCase("RainControlNode TYPE_ID consistency") {}

	bool Run() override
	{
		RainControlNode node1(nullptr);
		RainControlNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == RainControlNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode input port constant
class TestRainControlNodeInputPortConstant : public TestCase
{
public:
	TestRainControlNodeInputPortConstant() : TestCase("RainControlNode input port constant") {}

	bool Run() override
	{
		bool passed = (RainControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode clone type preservation
class TestRainControlNodeCloneTypePreservation : public TestCase
{
public:
	TestRainControlNodeCloneTypePreservation() : TestCase("RainControlNode clone type preservation") {}

	bool Run() override
	{
		RainControlNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != RainControlNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode color components
class TestRainControlNodeColorComponents : public TestCase
{
public:
	TestRainControlNodeColorComponents() : TestCase("RainControlNode color components") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode readable type content
class TestRainControlNodeReadableTypeContent : public TestCase
{
public:
	TestRainControlNodeReadableTypeContent() : TestCase("RainControlNode readable type content") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Rain Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode rule name format
class TestRainControlNodeRuleNameFormat : public TestCase
{
public:
	TestRainControlNodeRuleNameFormat() : TestCase("RainControlNode rule name format") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode UUID validity
class TestRainControlNodeUuidValidity : public TestCase
{
public:
	TestRainControlNodeUuidValidity() : TestCase("RainControlNode UUID validity") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode base type
class TestRainControlNodeBaseType : public TestCase
{
public:
	TestRainControlNodeBaseType() : TestCase("RainControlNode base type") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode static UUID consistency
class TestRainControlNodeStaticUuidConsistency : public TestCase
{
public:
	TestRainControlNodeStaticUuidConsistency() : TestCase("RainControlNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = RainControlNode::Uuid();
		const char* uuid2 = RainControlNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode palette category
class TestRainControlNodePaletteCategory : public TestCase
{
public:
	TestRainControlNodePaletteCategory() : TestCase("RainControlNode palette category") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode color consistency
class TestRainControlNodeColorConsistency : public TestCase
{
public:
	TestRainControlNodeColorConsistency() : TestCase("RainControlNode color consistency") {}

	bool Run() override
	{
		RainControlNode node1(nullptr);
		RainControlNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode rapid clones
class TestRainControlNodeRapidClones : public TestCase
{
public:
	TestRainControlNodeRapidClones() : TestCase("RainControlNode rapid clones") {}

	bool Run() override
	{
		RainControlNode node(nullptr);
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

// Test RainControlNode heap allocation
class TestRainControlNodeHeapAllocation : public TestCase
{
public:
	TestRainControlNodeHeapAllocation() : TestCase("RainControlNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			RainControlNode* node = new RainControlNode(nullptr);
			if (node->GetType() != RainControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test RainControlNode range values
class TestRainControlNodeRangeValues : public TestCase
{
public:
	TestRainControlNodeRangeValues() : TestCase("RainControlNode range values") {}

	bool Run() override
	{
		RainControlNode node(nullptr);

		bool passed = (Math::AbsD(node.GetRangeMin() - 0.0) < 0.001);
		passed = passed && (Math::AbsD(node.GetRangeMax() - 1.0) < 0.001);
		passed = passed && (node.GetRangeMax() > node.GetRangeMin());

		mPassed = passed;
		return passed;
	}
};

// Main test class
class RainControlNodeExtendedTest : public Test
{
public:
	RainControlNodeExtendedTest() : Test("Graph::RainControlNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestRainControlNodeMultipleConstruction());
		AddTest(*new TestRainControlNodeTypeIdConsistency());
		AddTest(*new TestRainControlNodeInputPortConstant());
		AddTest(*new TestRainControlNodeCloneTypePreservation());
		AddTest(*new TestRainControlNodeColorComponents());
		AddTest(*new TestRainControlNodeReadableTypeContent());
		AddTest(*new TestRainControlNodeRuleNameFormat());
		AddTest(*new TestRainControlNodeUuidValidity());
		AddTest(*new TestRainControlNodeBaseType());
		AddTest(*new TestRainControlNodeStaticUuidConsistency());
		AddTest(*new TestRainControlNodePaletteCategory());
		AddTest(*new TestRainControlNodeColorConsistency());
		AddTest(*new TestRainControlNodeRapidClones());
		AddTest(*new TestRainControlNodeHeapAllocation());
		AddTest(*new TestRainControlNodeRangeValues());
	}
};

Test* GetRainControlNodeExtendedTest()
{
	static RainControlNodeExtendedTest test;
	return &test;
}
