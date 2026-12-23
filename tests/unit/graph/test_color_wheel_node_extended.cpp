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
#include <Engine/Graph/ColorWheelNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ColorWheelNode multiple constructions
class TestColorWheelNodeMultipleConstruction : public TestCase
{
public:
	TestColorWheelNodeMultipleConstruction() : TestCase("ColorWheelNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ColorWheelNode* node = new ColorWheelNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != ColorWheelNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode TYPE_ID consistency
class TestColorWheelNodeTypeIdConsistency : public TestCase
{
public:
	TestColorWheelNodeTypeIdConsistency() : TestCase("ColorWheelNode TYPE_ID consistency") {}

	bool Run() override
	{
		ColorWheelNode node1(nullptr);
		ColorWheelNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ColorWheelNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode all input port constants
class TestColorWheelNodeAllInputPortConstants : public TestCase
{
public:
	TestColorWheelNodeAllInputPortConstants() : TestCase("ColorWheelNode all input port constants") {}

	bool Run() override
	{
		bool passed = (ColorWheelNode::INPUTPORT_HUE == 0);
		passed = passed && (ColorWheelNode::INPUTPORT_SAT == 1);
		passed = passed && (ColorWheelNode::INPUTPORT_VAL == 2);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode all output port constants
class TestColorWheelNodeAllOutputPortConstants : public TestCase
{
public:
	TestColorWheelNodeAllOutputPortConstants() : TestCase("ColorWheelNode all output port constants") {}

	bool Run() override
	{
		bool passed = (ColorWheelNode::OUTPUTPORT_RED == 0);
		passed = passed && (ColorWheelNode::OUTPUTPORT_GREEN == 1);
		passed = passed && (ColorWheelNode::OUTPUTPORT_BLUE == 2);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode clone type preservation
class TestColorWheelNodeCloneTypePreservation : public TestCase
{
public:
	TestColorWheelNodeCloneTypePreservation() : TestCase("ColorWheelNode clone type preservation") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != ColorWheelNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode color components
class TestColorWheelNodeColorComponents : public TestCase
{
public:
	TestColorWheelNodeColorComponents() : TestCase("ColorWheelNode color components") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode readable type content
class TestColorWheelNodeReadableTypeContent : public TestCase
{
public:
	TestColorWheelNodeReadableTypeContent() : TestCase("ColorWheelNode readable type content") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Color Wheel") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode rule name format
class TestColorWheelNodeRuleNameFormat : public TestCase
{
public:
	TestColorWheelNodeRuleNameFormat() : TestCase("ColorWheelNode rule name format") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode UUID validity
class TestColorWheelNodeUuidValidity : public TestCase
{
public:
	TestColorWheelNodeUuidValidity() : TestCase("ColorWheelNode UUID validity") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode base type
class TestColorWheelNodeBaseType : public TestCase
{
public:
	TestColorWheelNodeBaseType() : TestCase("ColorWheelNode base type") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode static UUID consistency
class TestColorWheelNodeStaticUuidConsistency : public TestCase
{
public:
	TestColorWheelNodeStaticUuidConsistency() : TestCase("ColorWheelNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = ColorWheelNode::Uuid();
		const char* uuid2 = ColorWheelNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode palette category
class TestColorWheelNodePaletteCategory : public TestCase
{
public:
	TestColorWheelNodePaletteCategory() : TestCase("ColorWheelNode palette category") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode color consistency
class TestColorWheelNodeColorConsistency : public TestCase
{
public:
	TestColorWheelNodeColorConsistency() : TestCase("ColorWheelNode color consistency") {}

	bool Run() override
	{
		ColorWheelNode node1(nullptr);
		ColorWheelNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ColorWheelNode rapid clones
class TestColorWheelNodeRapidClones : public TestCase
{
public:
	TestColorWheelNodeRapidClones() : TestCase("ColorWheelNode rapid clones") {}

	bool Run() override
	{
		ColorWheelNode node(nullptr);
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

// Test ColorWheelNode heap allocation
class TestColorWheelNodeHeapAllocation : public TestCase
{
public:
	TestColorWheelNodeHeapAllocation() : TestCase("ColorWheelNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			ColorWheelNode* node = new ColorWheelNode(nullptr);
			if (node->GetType() != ColorWheelNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ColorWheelNodeExtendedTest : public Test
{
public:
	ColorWheelNodeExtendedTest() : Test("Graph::ColorWheelNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestColorWheelNodeMultipleConstruction());
		AddTest(*new TestColorWheelNodeTypeIdConsistency());
		AddTest(*new TestColorWheelNodeAllInputPortConstants());
		AddTest(*new TestColorWheelNodeAllOutputPortConstants());
		AddTest(*new TestColorWheelNodeCloneTypePreservation());
		AddTest(*new TestColorWheelNodeColorComponents());
		AddTest(*new TestColorWheelNodeReadableTypeContent());
		AddTest(*new TestColorWheelNodeRuleNameFormat());
		AddTest(*new TestColorWheelNodeUuidValidity());
		AddTest(*new TestColorWheelNodeBaseType());
		AddTest(*new TestColorWheelNodeStaticUuidConsistency());
		AddTest(*new TestColorWheelNodePaletteCategory());
		AddTest(*new TestColorWheelNodeColorConsistency());
		AddTest(*new TestColorWheelNodeRapidClones());
		AddTest(*new TestColorWheelNodeHeapAllocation());
	}
};

Test* GetColorWheelNodeExtendedTest()
{
	static ColorWheelNodeExtendedTest test;
	return &test;
}
