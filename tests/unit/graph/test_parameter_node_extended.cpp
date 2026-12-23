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
#include <Engine/Graph/ParameterNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ParameterNode multiple constructions
class TestParameterNodeMultipleConstruction : public TestCase
{
public:
	TestParameterNodeMultipleConstruction() : TestCase("ParameterNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ParameterNode* node = new ParameterNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != ParameterNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode TYPE_ID consistency
class TestParameterNodeTypeIdConsistency : public TestCase
{
public:
	TestParameterNodeTypeIdConsistency() : TestCase("ParameterNode TYPE_ID consistency") {}

	bool Run() override
	{
		ParameterNode node1(nullptr);
		ParameterNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ParameterNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode all port constants
class TestParameterNodeAllPortConstants : public TestCase
{
public:
	TestParameterNodeAllPortConstants() : TestCase("ParameterNode all port constants") {}

	bool Run() override
	{
		bool passed = (ParameterNode::INPUTPORT_SHOWCONTROL == 0);
		passed = passed && (ParameterNode::INPUTPORT_ENABLECONTROL == 1);
		passed = passed && (ParameterNode::NUM_INPUTPORTS == 2);
		passed = passed && (ParameterNode::OUTPUTPORT_VALUE == 0);
		passed = passed && (ParameterNode::NUM_OUTPUTPORTS == 1);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode all control types
class TestParameterNodeAllControlTypes : public TestCase
{
public:
	TestParameterNodeAllControlTypes() : TestCase("ParameterNode all control types") {}

	bool Run() override
	{
		bool passed = (ParameterNode::CONTROLTYPE_SEPARATOR == 0);
		passed = passed && (ParameterNode::CONTROLTYPE_SLIDER == 1);
		passed = passed && (ParameterNode::CONTROLTYPE_CHECKBOX == 2);
		passed = passed && (ParameterNode::CONTROLTYPE_DROPDOWN == 3);
		passed = passed && (ParameterNode::CONTROLTYPE_SELECTION_BUTTONS == 4);
		passed = passed && (ParameterNode::CONTROLTYPE_EVENT_BUTTONS == 5);
		passed = passed && (ParameterNode::NUM_CONTROLTYPES == 6);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode default sample rate
class TestParameterNodeDefaultSampleRate : public TestCase
{
public:
	TestParameterNodeDefaultSampleRate() : TestCase("ParameterNode default sample rate") {}

	bool Run() override
	{
		bool passed = (Math::AbsD(ParameterNode::DEFAULTSAMPLERATE - 128.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode clone type preservation
class TestParameterNodeCloneTypePreservation : public TestCase
{
public:
	TestParameterNodeCloneTypePreservation() : TestCase("ParameterNode clone type preservation") {}

	bool Run() override
	{
		ParameterNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != ParameterNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode color components
class TestParameterNodeColorComponents : public TestCase
{
public:
	TestParameterNodeColorComponents() : TestCase("ParameterNode color components") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode readable type content
class TestParameterNodeReadableTypeContent : public TestCase
{
public:
	TestParameterNodeReadableTypeContent() : TestCase("ParameterNode readable type content") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Parameter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode rule name format
class TestParameterNodeRuleNameFormat : public TestCase
{
public:
	TestParameterNodeRuleNameFormat() : TestCase("ParameterNode rule name format") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode UUID validity
class TestParameterNodeUuidValidity : public TestCase
{
public:
	TestParameterNodeUuidValidity() : TestCase("ParameterNode UUID validity") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode base type
class TestParameterNodeBaseType : public TestCase
{
public:
	TestParameterNodeBaseType() : TestCase("ParameterNode base type") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode static UUID consistency
class TestParameterNodeStaticUuidConsistency : public TestCase
{
public:
	TestParameterNodeStaticUuidConsistency() : TestCase("ParameterNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = ParameterNode::Uuid();
		const char* uuid2 = ParameterNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode rapid clones
class TestParameterNodeRapidClones : public TestCase
{
public:
	TestParameterNodeRapidClones() : TestCase("ParameterNode rapid clones") {}

	bool Run() override
	{
		ParameterNode node(nullptr);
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

// Test ParameterNode palette category
class TestParameterNodePaletteCategory : public TestCase
{
public:
	TestParameterNodePaletteCategory() : TestCase("ParameterNode palette category") {}

	bool Run() override
	{
		ParameterNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterNode color consistency
class TestParameterNodeColorConsistency : public TestCase
{
public:
	TestParameterNodeColorConsistency() : TestCase("ParameterNode color consistency") {}

	bool Run() override
	{
		ParameterNode node1(nullptr);
		ParameterNode node2(nullptr);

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
class ParameterNodeExtendedTest : public Test
{
public:
	ParameterNodeExtendedTest() : Test("Graph::ParameterNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestParameterNodeMultipleConstruction());
		AddTest(*new TestParameterNodeTypeIdConsistency());
		AddTest(*new TestParameterNodeAllPortConstants());
		AddTest(*new TestParameterNodeAllControlTypes());
		AddTest(*new TestParameterNodeDefaultSampleRate());
		AddTest(*new TestParameterNodeCloneTypePreservation());
		AddTest(*new TestParameterNodeColorComponents());
		AddTest(*new TestParameterNodeReadableTypeContent());
		AddTest(*new TestParameterNodeRuleNameFormat());
		AddTest(*new TestParameterNodeUuidValidity());
		AddTest(*new TestParameterNodeBaseType());
		AddTest(*new TestParameterNodeStaticUuidConsistency());
		AddTest(*new TestParameterNodeRapidClones());
		AddTest(*new TestParameterNodePaletteCategory());
		AddTest(*new TestParameterNodeColorConsistency());
	}
};

Test* GetParameterNodeExtendedTest()
{
	static ParameterNodeExtendedTest test;
	return &test;
}
