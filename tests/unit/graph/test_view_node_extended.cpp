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
#include <Engine/Graph/ViewNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ViewNode multiple constructions
class TestViewNodeMultipleConstruction : public TestCase
{
public:
	TestViewNodeMultipleConstruction() : TestCase("ViewNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ViewNode* node = new ViewNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != ViewNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode TYPE_ID consistency
class TestViewNodeTypeIdConsistency : public TestCase
{
public:
	TestViewNodeTypeIdConsistency() : TestCase("ViewNode TYPE_ID consistency") {}

	bool Run() override
	{
		ViewNode node1(nullptr);
		ViewNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ViewNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode all input port constants
class TestViewNodeAllInputPortConstants : public TestCase
{
public:
	TestViewNodeAllInputPortConstants() : TestCase("ViewNode all input port constants") {}

	bool Run() override
	{
		bool passed = (ViewNode::INPUTPORT_DOUBLE == 0);
		passed = passed && (ViewNode::INPUTPORT_SPECTRUM == 1);
		passed = passed && (ViewNode::INPUTPORT_ENABLE == 2);
		passed = passed && (ViewNode::INPUTPORT_LENGTH == 3);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode all attribute constants
class TestViewNodeAllAttributeConstants : public TestCase
{
public:
	TestViewNodeAllAttributeConstants() : TestCase("ViewNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (ViewNode::ATTRIB_SCALING == 0);
		passed = passed && (ViewNode::ATTRIB_RANGEMIN == 1);
		passed = passed && (ViewNode::ATTRIB_RANGEMAX == 2);
		passed = passed && (ViewNode::ATTRIB_USECOLOR == 3);
		passed = passed && (ViewNode::ATTRIB_COLORPICK == 4);
		passed = passed && (ViewNode::ATTRIB_COMBINE == 5);
		passed = passed && (ViewNode::ATTRIB_LENGTH == 6);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode all scaling mode constants
class TestViewNodeAllScalingModeConstants : public TestCase
{
public:
	TestViewNodeAllScalingModeConstants() : TestCase("ViewNode all scaling mode constants") {}

	bool Run() override
	{
		bool passed = (ViewNode::SCALING_PEAK == 0);
		passed = passed && (ViewNode::SCALING_STDDEV == 1);
		passed = passed && (ViewNode::SCALING_CUSTOM == 2);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode view duration constants
class TestViewNodeViewDurationConstants : public TestCase
{
public:
	TestViewNodeViewDurationConstants() : TestCase("ViewNode view duration constants") {}

	bool Run() override
	{
		bool passed = (ViewNode::VIEWDURATION == 30);
		passed = passed && (ViewNode::VIEWDURATIONMAX == 1200);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode clone type preservation
class TestViewNodeCloneTypePreservation : public TestCase
{
public:
	TestViewNodeCloneTypePreservation() : TestCase("ViewNode clone type preservation") {}

	bool Run() override
	{
		ViewNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != ViewNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode color components
class TestViewNodeColorComponents : public TestCase
{
public:
	TestViewNodeColorComponents() : TestCase("ViewNode color components") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode readable type content
class TestViewNodeReadableTypeContent : public TestCase
{
public:
	TestViewNodeReadableTypeContent() : TestCase("ViewNode readable type content") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "View") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode rule name format
class TestViewNodeRuleNameFormat : public TestCase
{
public:
	TestViewNodeRuleNameFormat() : TestCase("ViewNode rule name format") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode UUID validity
class TestViewNodeUuidValidity : public TestCase
{
public:
	TestViewNodeUuidValidity() : TestCase("ViewNode UUID validity") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode base type
class TestViewNodeBaseType : public TestCase
{
public:
	TestViewNodeBaseType() : TestCase("ViewNode base type") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode static UUID consistency
class TestViewNodeStaticUuidConsistency : public TestCase
{
public:
	TestViewNodeStaticUuidConsistency() : TestCase("ViewNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = ViewNode::Uuid();
		const char* uuid2 = ViewNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode palette category
class TestViewNodePaletteCategory : public TestCase
{
public:
	TestViewNodePaletteCategory() : TestCase("ViewNode palette category") {}

	bool Run() override
	{
		ViewNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ViewNode color consistency
class TestViewNodeColorConsistency : public TestCase
{
public:
	TestViewNodeColorConsistency() : TestCase("ViewNode color consistency") {}

	bool Run() override
	{
		ViewNode node1(nullptr);
		ViewNode node2(nullptr);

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
class ViewNodeExtendedTest : public Test
{
public:
	ViewNodeExtendedTest() : Test("Graph::ViewNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestViewNodeMultipleConstruction());
		AddTest(*new TestViewNodeTypeIdConsistency());
		AddTest(*new TestViewNodeAllInputPortConstants());
		AddTest(*new TestViewNodeAllAttributeConstants());
		AddTest(*new TestViewNodeAllScalingModeConstants());
		AddTest(*new TestViewNodeViewDurationConstants());
		AddTest(*new TestViewNodeCloneTypePreservation());
		AddTest(*new TestViewNodeColorComponents());
		AddTest(*new TestViewNodeReadableTypeContent());
		AddTest(*new TestViewNodeRuleNameFormat());
		AddTest(*new TestViewNodeUuidValidity());
		AddTest(*new TestViewNodeBaseType());
		AddTest(*new TestViewNodeStaticUuidConsistency());
		AddTest(*new TestViewNodePaletteCategory());
		AddTest(*new TestViewNodeColorConsistency());
	}
};

Test* GetViewNodeExtendedTest()
{
	static ViewNodeExtendedTest test;
	return &test;
}
