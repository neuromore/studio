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
#include <Engine/Graph/BiquadFilterNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test BiquadFilterNode multiple constructions
class TestBiquadFilterNodeMultipleConstruction : public TestCase
{
public:
	TestBiquadFilterNodeMultipleConstruction() : TestCase("BiquadFilterNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			BiquadFilterNode* node = new BiquadFilterNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != BiquadFilterNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode TYPE_ID consistency
class TestBiquadFilterNodeTypeIdConsistency : public TestCase
{
public:
	TestBiquadFilterNodeTypeIdConsistency() : TestCase("BiquadFilterNode TYPE_ID consistency") {}

	bool Run() override
	{
		BiquadFilterNode node1(nullptr);
		BiquadFilterNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == BiquadFilterNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode all attribute constants
class TestBiquadFilterNodeAllAttributeConstants : public TestCase
{
public:
	TestBiquadFilterNodeAllAttributeConstants() : TestCase("BiquadFilterNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (BiquadFilterNode::ATTRIB_B0 == 0);
		passed = passed && (BiquadFilterNode::ATTRIB_B1 == 1);
		passed = passed && (BiquadFilterNode::ATTRIB_B2 == 2);
		passed = passed && (BiquadFilterNode::ATTRIB_A1 == 3);
		passed = passed && (BiquadFilterNode::ATTRIB_A2 == 4);
		passed = passed && (BiquadFilterNode::ATTRIB_GAIN == 5);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode all port constants
class TestBiquadFilterNodeAllPortConstants : public TestCase
{
public:
	TestBiquadFilterNodeAllPortConstants() : TestCase("BiquadFilterNode all port constants") {}

	bool Run() override
	{
		bool passed = (BiquadFilterNode::INPUTPORT_CHANNEL == 0);
		passed = passed && (BiquadFilterNode::OUTPUTPORT_CHANNEL == 0);
		passed = passed && (BiquadFilterNode::PORTID_INPUT == 0);
		passed = passed && (BiquadFilterNode::PORTID_OUTPUT == 1);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode clone type preservation
class TestBiquadFilterNodeCloneTypePreservation : public TestCase
{
public:
	TestBiquadFilterNodeCloneTypePreservation() : TestCase("BiquadFilterNode clone type preservation") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != BiquadFilterNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode color components
class TestBiquadFilterNodeColorComponents : public TestCase
{
public:
	TestBiquadFilterNodeColorComponents() : TestCase("BiquadFilterNode color components") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode readable type content
class TestBiquadFilterNodeReadableTypeContent : public TestCase
{
public:
	TestBiquadFilterNodeReadableTypeContent() : TestCase("BiquadFilterNode readable type content") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Biquad Filter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode rule name format
class TestBiquadFilterNodeRuleNameFormat : public TestCase
{
public:
	TestBiquadFilterNodeRuleNameFormat() : TestCase("BiquadFilterNode rule name format") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode UUID validity
class TestBiquadFilterNodeUuidValidity : public TestCase
{
public:
	TestBiquadFilterNodeUuidValidity() : TestCase("BiquadFilterNode UUID validity") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode base type
class TestBiquadFilterNodeBaseType : public TestCase
{
public:
	TestBiquadFilterNodeBaseType() : TestCase("BiquadFilterNode base type") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode static UUID consistency
class TestBiquadFilterNodeStaticUuidConsistency : public TestCase
{
public:
	TestBiquadFilterNodeStaticUuidConsistency() : TestCase("BiquadFilterNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = BiquadFilterNode::Uuid();
		const char* uuid2 = BiquadFilterNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode palette category
class TestBiquadFilterNodePaletteCategory : public TestCase
{
public:
	TestBiquadFilterNodePaletteCategory() : TestCase("BiquadFilterNode palette category") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode color consistency
class TestBiquadFilterNodeColorConsistency : public TestCase
{
public:
	TestBiquadFilterNodeColorConsistency() : TestCase("BiquadFilterNode color consistency") {}

	bool Run() override
	{
		BiquadFilterNode node1(nullptr);
		BiquadFilterNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test BiquadFilterNode rapid clones
class TestBiquadFilterNodeRapidClones : public TestCase
{
public:
	TestBiquadFilterNodeRapidClones() : TestCase("BiquadFilterNode rapid clones") {}

	bool Run() override
	{
		BiquadFilterNode node(nullptr);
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

// Test BiquadFilterNode heap allocation
class TestBiquadFilterNodeHeapAllocation : public TestCase
{
public:
	TestBiquadFilterNodeHeapAllocation() : TestCase("BiquadFilterNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			BiquadFilterNode* node = new BiquadFilterNode(nullptr);
			if (node->GetType() != BiquadFilterNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class BiquadFilterNodeExtendedTest : public Test
{
public:
	BiquadFilterNodeExtendedTest() : Test("Graph::BiquadFilterNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestBiquadFilterNodeMultipleConstruction());
		AddTest(*new TestBiquadFilterNodeTypeIdConsistency());
		AddTest(*new TestBiquadFilterNodeAllAttributeConstants());
		AddTest(*new TestBiquadFilterNodeAllPortConstants());
		AddTest(*new TestBiquadFilterNodeCloneTypePreservation());
		AddTest(*new TestBiquadFilterNodeColorComponents());
		AddTest(*new TestBiquadFilterNodeReadableTypeContent());
		AddTest(*new TestBiquadFilterNodeRuleNameFormat());
		AddTest(*new TestBiquadFilterNodeUuidValidity());
		AddTest(*new TestBiquadFilterNodeBaseType());
		AddTest(*new TestBiquadFilterNodeStaticUuidConsistency());
		AddTest(*new TestBiquadFilterNodePaletteCategory());
		AddTest(*new TestBiquadFilterNodeColorConsistency());
		AddTest(*new TestBiquadFilterNodeRapidClones());
		AddTest(*new TestBiquadFilterNodeHeapAllocation());
	}
};

Test* GetBiquadFilterNodeExtendedTest()
{
	static BiquadFilterNodeExtendedTest test;
	return &test;
}
