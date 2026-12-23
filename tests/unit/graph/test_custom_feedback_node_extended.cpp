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
#include <Engine/Graph/CustomFeedbackNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test CustomFeedbackNode multiple constructions
class TestCustomFeedbackNodeMultipleConstruction : public TestCase
{
public:
	TestCustomFeedbackNodeMultipleConstruction() : TestCase("CustomFeedbackNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			CustomFeedbackNode* node = new CustomFeedbackNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != CustomFeedbackNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode TYPE_ID consistency
class TestCustomFeedbackNodeTypeIdConsistency : public TestCase
{
public:
	TestCustomFeedbackNodeTypeIdConsistency() : TestCase("CustomFeedbackNode TYPE_ID consistency") {}

	bool Run() override
	{
		CustomFeedbackNode node1(nullptr);
		CustomFeedbackNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == CustomFeedbackNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode input port constant
class TestCustomFeedbackNodeInputPortConstant : public TestCase
{
public:
	TestCustomFeedbackNodeInputPortConstant() : TestCase("CustomFeedbackNode input port constant") {}

	bool Run() override
	{
		bool passed = (CustomFeedbackNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode range attribute constants
class TestCustomFeedbackNodeRangeAttributeConstants : public TestCase
{
public:
	TestCustomFeedbackNodeRangeAttributeConstants() : TestCase("CustomFeedbackNode range attribute constants") {}

	bool Run() override
	{
		bool passed = (CustomFeedbackNode::ATTRIB_ISRANGED >= 0);
		passed = passed && (CustomFeedbackNode::ATTRIB_RANGEMIN >= 0);
		passed = passed && (CustomFeedbackNode::ATTRIB_RANGEMAX >= 0);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode clone type preservation
class TestCustomFeedbackNodeCloneTypePreservation : public TestCase
{
public:
	TestCustomFeedbackNodeCloneTypePreservation() : TestCase("CustomFeedbackNode clone type preservation") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != CustomFeedbackNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode readable type content
class TestCustomFeedbackNodeReadableTypeContent : public TestCase
{
public:
	TestCustomFeedbackNodeReadableTypeContent() : TestCase("CustomFeedbackNode readable type content") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Custom Feedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode rule name format
class TestCustomFeedbackNodeRuleNameFormat : public TestCase
{
public:
	TestCustomFeedbackNodeRuleNameFormat() : TestCase("CustomFeedbackNode rule name format") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode UUID validity
class TestCustomFeedbackNodeUuidValidity : public TestCase
{
public:
	TestCustomFeedbackNodeUuidValidity() : TestCase("CustomFeedbackNode UUID validity") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode base type
class TestCustomFeedbackNodeBaseType : public TestCase
{
public:
	TestCustomFeedbackNodeBaseType() : TestCase("CustomFeedbackNode base type") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode static UUID consistency
class TestCustomFeedbackNodeStaticUuidConsistency : public TestCase
{
public:
	TestCustomFeedbackNodeStaticUuidConsistency() : TestCase("CustomFeedbackNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = CustomFeedbackNode::Uuid();
		const char* uuid2 = CustomFeedbackNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode rapid clones
class TestCustomFeedbackNodeRapidClones : public TestCase
{
public:
	TestCustomFeedbackNodeRapidClones() : TestCase("CustomFeedbackNode rapid clones") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);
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

// Test CustomFeedbackNode palette category
class TestCustomFeedbackNodePaletteCategory : public TestCase
{
public:
	TestCustomFeedbackNodePaletteCategory() : TestCase("CustomFeedbackNode palette category") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode heap allocation
class TestCustomFeedbackNodeHeapAllocation : public TestCase
{
public:
	TestCustomFeedbackNodeHeapAllocation() : TestCase("CustomFeedbackNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			CustomFeedbackNode* node = new CustomFeedbackNode(nullptr);
			if (node->GetType() != CustomFeedbackNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode static color by index
class TestCustomFeedbackNodeStaticColorByIndex : public TestCase
{
public:
	TestCustomFeedbackNodeStaticColorByIndex() : TestCase("CustomFeedbackNode static color by index") {}

	bool Run() override
	{
		// Test the static GetColor(uint32 index) method which doesn't require parent graph
		Color color0 = CustomFeedbackNode::GetColor(0);
		Color color1 = CustomFeedbackNode::GetColor(1);

		bool passed = (color0.r >= 0.0f && color0.r <= 1.0f);
		passed = passed && (color0.g >= 0.0f && color0.g <= 1.0f);
		passed = passed && (color0.b >= 0.0f && color0.b <= 1.0f);
		passed = passed && (color1.r >= 0.0f && color1.r <= 1.0f);
		// Color0 and Color1 should be different
		passed = passed && ((color0.r != color1.r) || (color0.g != color1.g) || (color0.b != color1.b));

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode static color consistency
class TestCustomFeedbackNodeStaticColorConsistency : public TestCase
{
public:
	TestCustomFeedbackNodeStaticColorConsistency() : TestCase("CustomFeedbackNode static color consistency") {}

	bool Run() override
	{
		// Static color by index should return same color for same index
		Color color1 = CustomFeedbackNode::GetColor(5);
		Color color2 = CustomFeedbackNode::GetColor(5);

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CustomFeedbackNodeExtendedTest : public Test
{
public:
	CustomFeedbackNodeExtendedTest() : Test("Graph::CustomFeedbackNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestCustomFeedbackNodeMultipleConstruction());
		AddTest(*new TestCustomFeedbackNodeTypeIdConsistency());
		AddTest(*new TestCustomFeedbackNodeInputPortConstant());
		AddTest(*new TestCustomFeedbackNodeRangeAttributeConstants());
		AddTest(*new TestCustomFeedbackNodeCloneTypePreservation());
		AddTest(*new TestCustomFeedbackNodeReadableTypeContent());
		AddTest(*new TestCustomFeedbackNodeRuleNameFormat());
		AddTest(*new TestCustomFeedbackNodeUuidValidity());
		AddTest(*new TestCustomFeedbackNodeBaseType());
		AddTest(*new TestCustomFeedbackNodeStaticUuidConsistency());
		AddTest(*new TestCustomFeedbackNodeRapidClones());
		AddTest(*new TestCustomFeedbackNodePaletteCategory());
		AddTest(*new TestCustomFeedbackNodeHeapAllocation());
		AddTest(*new TestCustomFeedbackNodeStaticColorByIndex());
		AddTest(*new TestCustomFeedbackNodeStaticColorConsistency());
	}
};

Test* GetCustomFeedbackNodeExtendedTest()
{
	static CustomFeedbackNodeExtendedTest test;
	return &test;
}
