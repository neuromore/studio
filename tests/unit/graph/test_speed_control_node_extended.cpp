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
#include <Engine/Graph/SpeedControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SpeedControlNode multiple constructions
class TestSpeedControlNodeMultipleConstruction : public TestCase
{
public:
	TestSpeedControlNodeMultipleConstruction() : TestCase("SpeedControlNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			SpeedControlNode* node = new SpeedControlNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != SpeedControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode TYPE_ID consistency
class TestSpeedControlNodeTypeIdConsistency : public TestCase
{
public:
	TestSpeedControlNodeTypeIdConsistency() : TestCase("SpeedControlNode TYPE_ID consistency") {}

	bool Run() override
	{
		SpeedControlNode node1(nullptr);
		SpeedControlNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == SpeedControlNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode input port constant
class TestSpeedControlNodeInputPortConstant : public TestCase
{
public:
	TestSpeedControlNodeInputPortConstant() : TestCase("SpeedControlNode input port constant") {}

	bool Run() override
	{
		bool passed = (SpeedControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode clone type preservation
class TestSpeedControlNodeCloneTypePreservation : public TestCase
{
public:
	TestSpeedControlNodeCloneTypePreservation() : TestCase("SpeedControlNode clone type preservation") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != SpeedControlNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode color components
class TestSpeedControlNodeColorComponents : public TestCase
{
public:
	TestSpeedControlNodeColorComponents() : TestCase("SpeedControlNode color components") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode readable type content
class TestSpeedControlNodeReadableTypeContent : public TestCase
{
public:
	TestSpeedControlNodeReadableTypeContent() : TestCase("SpeedControlNode readable type content") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Speed Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode rule name format
class TestSpeedControlNodeRuleNameFormat : public TestCase
{
public:
	TestSpeedControlNodeRuleNameFormat() : TestCase("SpeedControlNode rule name format") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode UUID validity
class TestSpeedControlNodeUuidValidity : public TestCase
{
public:
	TestSpeedControlNodeUuidValidity() : TestCase("SpeedControlNode UUID validity") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode base type
class TestSpeedControlNodeBaseType : public TestCase
{
public:
	TestSpeedControlNodeBaseType() : TestCase("SpeedControlNode base type") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode static UUID consistency
class TestSpeedControlNodeStaticUuidConsistency : public TestCase
{
public:
	TestSpeedControlNodeStaticUuidConsistency() : TestCase("SpeedControlNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = SpeedControlNode::Uuid();
		const char* uuid2 = SpeedControlNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode palette category
class TestSpeedControlNodePaletteCategory : public TestCase
{
public:
	TestSpeedControlNodePaletteCategory() : TestCase("SpeedControlNode palette category") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode color consistency
class TestSpeedControlNodeColorConsistency : public TestCase
{
public:
	TestSpeedControlNodeColorConsistency() : TestCase("SpeedControlNode color consistency") {}

	bool Run() override
	{
		SpeedControlNode node1(nullptr);
		SpeedControlNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode rapid clones
class TestSpeedControlNodeRapidClones : public TestCase
{
public:
	TestSpeedControlNodeRapidClones() : TestCase("SpeedControlNode rapid clones") {}

	bool Run() override
	{
		SpeedControlNode node(nullptr);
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

// Test SpeedControlNode heap allocation
class TestSpeedControlNodeHeapAllocation : public TestCase
{
public:
	TestSpeedControlNodeHeapAllocation() : TestCase("SpeedControlNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			SpeedControlNode* node = new SpeedControlNode(nullptr);
			if (node->GetType() != SpeedControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SpeedControlNode TYPE_ID value
class TestSpeedControlNodeTypeIdValue : public TestCase
{
public:
	TestSpeedControlNodeTypeIdValue() : TestCase("SpeedControlNode TYPE_ID value") {}

	bool Run() override
	{
		bool passed = (SpeedControlNode::TYPE_ID == 0x0062);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SpeedControlNodeExtendedTest : public Test
{
public:
	SpeedControlNodeExtendedTest() : Test("Graph::SpeedControlNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestSpeedControlNodeMultipleConstruction());
		AddTest(*new TestSpeedControlNodeTypeIdConsistency());
		AddTest(*new TestSpeedControlNodeInputPortConstant());
		AddTest(*new TestSpeedControlNodeCloneTypePreservation());
		AddTest(*new TestSpeedControlNodeColorComponents());
		AddTest(*new TestSpeedControlNodeReadableTypeContent());
		AddTest(*new TestSpeedControlNodeRuleNameFormat());
		AddTest(*new TestSpeedControlNodeUuidValidity());
		AddTest(*new TestSpeedControlNodeBaseType());
		AddTest(*new TestSpeedControlNodeStaticUuidConsistency());
		AddTest(*new TestSpeedControlNodePaletteCategory());
		AddTest(*new TestSpeedControlNodeColorConsistency());
		AddTest(*new TestSpeedControlNodeRapidClones());
		AddTest(*new TestSpeedControlNodeHeapAllocation());
		AddTest(*new TestSpeedControlNodeTypeIdValue());
	}
};

Test* GetSpeedControlNodeExtendedTest()
{
	static SpeedControlNodeExtendedTest test;
	return &test;
}
