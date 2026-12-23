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
#include <Engine/Graph/BodyFeedbackNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test BodyFeedbackNode multiple constructions
class TestBodyFeedbackNodeMultipleConstruction : public TestCase
{
public:
	TestBodyFeedbackNodeMultipleConstruction() : TestCase("BodyFeedbackNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			BodyFeedbackNode* node = new BodyFeedbackNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != BodyFeedbackNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode TYPE_ID consistency
class TestBodyFeedbackNodeTypeIdConsistency : public TestCase
{
public:
	TestBodyFeedbackNodeTypeIdConsistency() : TestCase("BodyFeedbackNode TYPE_ID consistency") {}

	bool Run() override
	{
		BodyFeedbackNode node1(nullptr);
		BodyFeedbackNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == BodyFeedbackNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode all input port constants
class TestBodyFeedbackNodeAllInputPortConstants : public TestCase
{
public:
	TestBodyFeedbackNodeAllInputPortConstants() : TestCase("BodyFeedbackNode all input port constants") {}

	bool Run() override
	{
		bool passed = (BodyFeedbackNode::INPUTPORT_HEARTRATE == 0);
		passed = passed && (BodyFeedbackNode::INPUTPORT_HRV == 1);
		passed = passed && (BodyFeedbackNode::INPUTPORT_BREATHINGRATE == 2);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode deprecated flag
class TestBodyFeedbackNodeDeprecatedFlag : public TestCase
{
public:
	TestBodyFeedbackNodeDeprecatedFlag() : TestCase("BodyFeedbackNode deprecated flag") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		bool passed = (node.IsDeprecated() == true);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode clone type preservation
class TestBodyFeedbackNodeCloneTypePreservation : public TestCase
{
public:
	TestBodyFeedbackNodeCloneTypePreservation() : TestCase("BodyFeedbackNode clone type preservation") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != BodyFeedbackNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode color components
class TestBodyFeedbackNodeColorComponents : public TestCase
{
public:
	TestBodyFeedbackNodeColorComponents() : TestCase("BodyFeedbackNode color components") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode readable type content
class TestBodyFeedbackNodeReadableTypeContent : public TestCase
{
public:
	TestBodyFeedbackNodeReadableTypeContent() : TestCase("BodyFeedbackNode readable type content") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Body Feedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode rule name format
class TestBodyFeedbackNodeRuleNameFormat : public TestCase
{
public:
	TestBodyFeedbackNodeRuleNameFormat() : TestCase("BodyFeedbackNode rule name format") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode UUID validity
class TestBodyFeedbackNodeUuidValidity : public TestCase
{
public:
	TestBodyFeedbackNodeUuidValidity() : TestCase("BodyFeedbackNode UUID validity") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode base type
class TestBodyFeedbackNodeBaseType : public TestCase
{
public:
	TestBodyFeedbackNodeBaseType() : TestCase("BodyFeedbackNode base type") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode static UUID consistency
class TestBodyFeedbackNodeStaticUuidConsistency : public TestCase
{
public:
	TestBodyFeedbackNodeStaticUuidConsistency() : TestCase("BodyFeedbackNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = BodyFeedbackNode::Uuid();
		const char* uuid2 = BodyFeedbackNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode rapid clones
class TestBodyFeedbackNodeRapidClones : public TestCase
{
public:
	TestBodyFeedbackNodeRapidClones() : TestCase("BodyFeedbackNode rapid clones") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);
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

// Test BodyFeedbackNode palette category
class TestBodyFeedbackNodePaletteCategory : public TestCase
{
public:
	TestBodyFeedbackNodePaletteCategory() : TestCase("BodyFeedbackNode palette category") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode color consistency
class TestBodyFeedbackNodeColorConsistency : public TestCase
{
public:
	TestBodyFeedbackNodeColorConsistency() : TestCase("BodyFeedbackNode color consistency") {}

	bool Run() override
	{
		BodyFeedbackNode node1(nullptr);
		BodyFeedbackNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode heap allocation
class TestBodyFeedbackNodeHeapAllocation : public TestCase
{
public:
	TestBodyFeedbackNodeHeapAllocation() : TestCase("BodyFeedbackNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			BodyFeedbackNode* node = new BodyFeedbackNode(nullptr);
			if (node->GetType() != BodyFeedbackNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class BodyFeedbackNodeExtendedTest : public Test
{
public:
	BodyFeedbackNodeExtendedTest() : Test("Graph::BodyFeedbackNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestBodyFeedbackNodeMultipleConstruction());
		AddTest(*new TestBodyFeedbackNodeTypeIdConsistency());
		AddTest(*new TestBodyFeedbackNodeAllInputPortConstants());
		AddTest(*new TestBodyFeedbackNodeDeprecatedFlag());
		AddTest(*new TestBodyFeedbackNodeCloneTypePreservation());
		AddTest(*new TestBodyFeedbackNodeColorComponents());
		AddTest(*new TestBodyFeedbackNodeReadableTypeContent());
		AddTest(*new TestBodyFeedbackNodeRuleNameFormat());
		AddTest(*new TestBodyFeedbackNodeUuidValidity());
		AddTest(*new TestBodyFeedbackNodeBaseType());
		AddTest(*new TestBodyFeedbackNodeStaticUuidConsistency());
		AddTest(*new TestBodyFeedbackNodeRapidClones());
		AddTest(*new TestBodyFeedbackNodePaletteCategory());
		AddTest(*new TestBodyFeedbackNodeColorConsistency());
		AddTest(*new TestBodyFeedbackNodeHeapAllocation());
	}
};

Test* GetBodyFeedbackNodeExtendedTest()
{
	static BodyFeedbackNodeExtendedTest test;
	return &test;
}
