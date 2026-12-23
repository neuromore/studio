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
#include <Engine/Graph/RecolorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test RecolorNode multiple constructions
class TestRecolorNodeMultipleConstruction : public TestCase
{
public:
	TestRecolorNodeMultipleConstruction() : TestCase("RecolorNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			RecolorNode* node = new RecolorNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != RecolorNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode TYPE_ID consistency
class TestRecolorNodeTypeIdConsistency : public TestCase
{
public:
	TestRecolorNodeTypeIdConsistency() : TestCase("RecolorNode TYPE_ID consistency") {}

	bool Run() override
	{
		RecolorNode node1(nullptr);
		RecolorNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == RecolorNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode all port constants
class TestRecolorNodeAllPortConstants : public TestCase
{
public:
	TestRecolorNodeAllPortConstants() : TestCase("RecolorNode all port constants") {}

	bool Run() override
	{
		bool passed = (RecolorNode::INPUTPORT == 0);
		passed = passed && (RecolorNode::OUTPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode all attribute constants
class TestRecolorNodeAllAttributeConstants : public TestCase
{
public:
	TestRecolorNodeAllAttributeConstants() : TestCase("RecolorNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (RecolorNode::ATTRIB_CHANNELCOLORS == 0);
		passed = passed && (RecolorNode::ATTRIB_COLORPICKER == 1);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode clone type preservation
class TestRecolorNodeCloneTypePreservation : public TestCase
{
public:
	TestRecolorNodeCloneTypePreservation() : TestCase("RecolorNode clone type preservation") {}

	bool Run() override
	{
		RecolorNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != RecolorNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode color components
class TestRecolorNodeColorComponents : public TestCase
{
public:
	TestRecolorNodeColorComponents() : TestCase("RecolorNode color components") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode readable type content
class TestRecolorNodeReadableTypeContent : public TestCase
{
public:
	TestRecolorNodeReadableTypeContent() : TestCase("RecolorNode readable type content") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Recolor") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode rule name format
class TestRecolorNodeRuleNameFormat : public TestCase
{
public:
	TestRecolorNodeRuleNameFormat() : TestCase("RecolorNode rule name format") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode UUID validity
class TestRecolorNodeUuidValidity : public TestCase
{
public:
	TestRecolorNodeUuidValidity() : TestCase("RecolorNode UUID validity") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode base type
class TestRecolorNodeBaseType : public TestCase
{
public:
	TestRecolorNodeBaseType() : TestCase("RecolorNode base type") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode static UUID consistency
class TestRecolorNodeStaticUuidConsistency : public TestCase
{
public:
	TestRecolorNodeStaticUuidConsistency() : TestCase("RecolorNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = RecolorNode::Uuid();
		const char* uuid2 = RecolorNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode palette category
class TestRecolorNodePaletteCategory : public TestCase
{
public:
	TestRecolorNodePaletteCategory() : TestCase("RecolorNode palette category") {}

	bool Run() override
	{
		RecolorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode color consistency
class TestRecolorNodeColorConsistency : public TestCase
{
public:
	TestRecolorNodeColorConsistency() : TestCase("RecolorNode color consistency") {}

	bool Run() override
	{
		RecolorNode node1(nullptr);
		RecolorNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test RecolorNode rapid clones
class TestRecolorNodeRapidClones : public TestCase
{
public:
	TestRecolorNodeRapidClones() : TestCase("RecolorNode rapid clones") {}

	bool Run() override
	{
		RecolorNode node(nullptr);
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

// Test RecolorNode heap allocation
class TestRecolorNodeHeapAllocation : public TestCase
{
public:
	TestRecolorNodeHeapAllocation() : TestCase("RecolorNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			RecolorNode* node = new RecolorNode(nullptr);
			if (node->GetType() != RecolorNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class RecolorNodeExtendedTest : public Test
{
public:
	RecolorNodeExtendedTest() : Test("Graph::RecolorNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestRecolorNodeMultipleConstruction());
		AddTest(*new TestRecolorNodeTypeIdConsistency());
		AddTest(*new TestRecolorNodeAllPortConstants());
		AddTest(*new TestRecolorNodeAllAttributeConstants());
		AddTest(*new TestRecolorNodeCloneTypePreservation());
		AddTest(*new TestRecolorNodeColorComponents());
		AddTest(*new TestRecolorNodeReadableTypeContent());
		AddTest(*new TestRecolorNodeRuleNameFormat());
		AddTest(*new TestRecolorNodeUuidValidity());
		AddTest(*new TestRecolorNodeBaseType());
		AddTest(*new TestRecolorNodeStaticUuidConsistency());
		AddTest(*new TestRecolorNodePaletteCategory());
		AddTest(*new TestRecolorNodeColorConsistency());
		AddTest(*new TestRecolorNodeRapidClones());
		AddTest(*new TestRecolorNodeHeapAllocation());
	}
};

Test* GetRecolorNodeExtendedTest()
{
	static RecolorNodeExtendedTest test;
	return &test;
}
