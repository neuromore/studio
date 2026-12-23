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
#include <Engine/Graph/ScreenBrightnessNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ScreenBrightnessNode multiple constructions
class TestScreenBrightnessNodeMultipleConstruction : public TestCase
{
public:
	TestScreenBrightnessNodeMultipleConstruction() : TestCase("ScreenBrightnessNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ScreenBrightnessNode* node = new ScreenBrightnessNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != ScreenBrightnessNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode TYPE_ID consistency
class TestScreenBrightnessNodeTypeIdConsistency : public TestCase
{
public:
	TestScreenBrightnessNodeTypeIdConsistency() : TestCase("ScreenBrightnessNode TYPE_ID consistency") {}

	bool Run() override
	{
		ScreenBrightnessNode node1(nullptr);
		ScreenBrightnessNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ScreenBrightnessNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode input port constant
class TestScreenBrightnessNodeInputPortConstant : public TestCase
{
public:
	TestScreenBrightnessNodeInputPortConstant() : TestCase("ScreenBrightnessNode input port constant") {}

	bool Run() override
	{
		bool passed = (ScreenBrightnessNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode clone type preservation
class TestScreenBrightnessNodeCloneTypePreservation : public TestCase
{
public:
	TestScreenBrightnessNodeCloneTypePreservation() : TestCase("ScreenBrightnessNode clone type preservation") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != ScreenBrightnessNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode color components
class TestScreenBrightnessNodeColorComponents : public TestCase
{
public:
	TestScreenBrightnessNodeColorComponents() : TestCase("ScreenBrightnessNode color components") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode readable type content
class TestScreenBrightnessNodeReadableTypeContent : public TestCase
{
public:
	TestScreenBrightnessNodeReadableTypeContent() : TestCase("ScreenBrightnessNode readable type content") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Brightness Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode rule name format
class TestScreenBrightnessNodeRuleNameFormat : public TestCase
{
public:
	TestScreenBrightnessNodeRuleNameFormat() : TestCase("ScreenBrightnessNode rule name format") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode UUID validity
class TestScreenBrightnessNodeUuidValidity : public TestCase
{
public:
	TestScreenBrightnessNodeUuidValidity() : TestCase("ScreenBrightnessNode UUID validity") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode base type
class TestScreenBrightnessNodeBaseType : public TestCase
{
public:
	TestScreenBrightnessNodeBaseType() : TestCase("ScreenBrightnessNode base type") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode static UUID consistency
class TestScreenBrightnessNodeStaticUuidConsistency : public TestCase
{
public:
	TestScreenBrightnessNodeStaticUuidConsistency() : TestCase("ScreenBrightnessNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = ScreenBrightnessNode::Uuid();
		const char* uuid2 = ScreenBrightnessNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode palette category
class TestScreenBrightnessNodePaletteCategory : public TestCase
{
public:
	TestScreenBrightnessNodePaletteCategory() : TestCase("ScreenBrightnessNode palette category") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode color consistency
class TestScreenBrightnessNodeColorConsistency : public TestCase
{
public:
	TestScreenBrightnessNodeColorConsistency() : TestCase("ScreenBrightnessNode color consistency") {}

	bool Run() override
	{
		ScreenBrightnessNode node1(nullptr);
		ScreenBrightnessNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode rapid clones
class TestScreenBrightnessNodeRapidClones : public TestCase
{
public:
	TestScreenBrightnessNodeRapidClones() : TestCase("ScreenBrightnessNode rapid clones") {}

	bool Run() override
	{
		ScreenBrightnessNode node(nullptr);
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

// Test ScreenBrightnessNode heap allocation
class TestScreenBrightnessNodeHeapAllocation : public TestCase
{
public:
	TestScreenBrightnessNodeHeapAllocation() : TestCase("ScreenBrightnessNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			ScreenBrightnessNode* node = new ScreenBrightnessNode(nullptr);
			if (node->GetType() != ScreenBrightnessNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ScreenBrightnessNode TYPE_ID value
class TestScreenBrightnessNodeTypeIdValue : public TestCase
{
public:
	TestScreenBrightnessNodeTypeIdValue() : TestCase("ScreenBrightnessNode TYPE_ID value") {}

	bool Run() override
	{
		bool passed = (ScreenBrightnessNode::TYPE_ID == 0x0061);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ScreenBrightnessNodeExtendedTest : public Test
{
public:
	ScreenBrightnessNodeExtendedTest() : Test("Graph::ScreenBrightnessNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestScreenBrightnessNodeMultipleConstruction());
		AddTest(*new TestScreenBrightnessNodeTypeIdConsistency());
		AddTest(*new TestScreenBrightnessNodeInputPortConstant());
		AddTest(*new TestScreenBrightnessNodeCloneTypePreservation());
		AddTest(*new TestScreenBrightnessNodeColorComponents());
		AddTest(*new TestScreenBrightnessNodeReadableTypeContent());
		AddTest(*new TestScreenBrightnessNodeRuleNameFormat());
		AddTest(*new TestScreenBrightnessNodeUuidValidity());
		AddTest(*new TestScreenBrightnessNodeBaseType());
		AddTest(*new TestScreenBrightnessNodeStaticUuidConsistency());
		AddTest(*new TestScreenBrightnessNodePaletteCategory());
		AddTest(*new TestScreenBrightnessNodeColorConsistency());
		AddTest(*new TestScreenBrightnessNodeRapidClones());
		AddTest(*new TestScreenBrightnessNodeHeapAllocation());
		AddTest(*new TestScreenBrightnessNodeTypeIdValue());
	}
};

Test* GetScreenBrightnessNodeExtendedTest()
{
	static ScreenBrightnessNodeExtendedTest test;
	return &test;
}
