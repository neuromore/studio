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
#include <Engine/Graph/PairwiseMathNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test PairwiseMathNode multiple constructions
class TestPairwiseMathNodeMultipleConstruction : public TestCase
{
public:
	TestPairwiseMathNodeMultipleConstruction() : TestCase("PairwiseMathNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			PairwiseMathNode* node = new PairwiseMathNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != PairwiseMathNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode TYPE_ID consistency
class TestPairwiseMathNodeTypeIdConsistency : public TestCase
{
public:
	TestPairwiseMathNodeTypeIdConsistency() : TestCase("PairwiseMathNode TYPE_ID consistency") {}

	bool Run() override
	{
		PairwiseMathNode node1(nullptr);
		PairwiseMathNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == PairwiseMathNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode output port constant
class TestPairwiseMathNodeOutputPortConstant : public TestCase
{
public:
	TestPairwiseMathNodeOutputPortConstant() : TestCase("PairwiseMathNode output port constant") {}

	bool Run() override
	{
		bool passed = (PairwiseMathNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode all attribute constants
class TestPairwiseMathNodeAllAttributeConstants : public TestCase
{
public:
	TestPairwiseMathNodeAllAttributeConstants() : TestCase("PairwiseMathNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (PairwiseMathNode::ATTRIB_NUMINPUTPORTS == 0);
		passed = passed && (PairwiseMathNode::ATTRIB_FUNCTION == 1);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode IsUnstable
class TestPairwiseMathNodeIsUnstable : public TestCase
{
public:
	TestPairwiseMathNodeIsUnstable() : TestCase("PairwiseMathNode IsUnstable") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		bool passed = (node.IsUnstable() == true);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode clone type preservation
class TestPairwiseMathNodeCloneTypePreservation : public TestCase
{
public:
	TestPairwiseMathNodeCloneTypePreservation() : TestCase("PairwiseMathNode clone type preservation") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != PairwiseMathNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode color components
class TestPairwiseMathNodeColorComponents : public TestCase
{
public:
	TestPairwiseMathNodeColorComponents() : TestCase("PairwiseMathNode color components") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode readable type content
class TestPairwiseMathNodeReadableTypeContent : public TestCase
{
public:
	TestPairwiseMathNodeReadableTypeContent() : TestCase("PairwiseMathNode readable type content") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Pairwise Math") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode rule name format
class TestPairwiseMathNodeRuleNameFormat : public TestCase
{
public:
	TestPairwiseMathNodeRuleNameFormat() : TestCase("PairwiseMathNode rule name format") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode UUID validity
class TestPairwiseMathNodeUuidValidity : public TestCase
{
public:
	TestPairwiseMathNodeUuidValidity() : TestCase("PairwiseMathNode UUID validity") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode base type
class TestPairwiseMathNodeBaseType : public TestCase
{
public:
	TestPairwiseMathNodeBaseType() : TestCase("PairwiseMathNode base type") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode static UUID consistency
class TestPairwiseMathNodeStaticUuidConsistency : public TestCase
{
public:
	TestPairwiseMathNodeStaticUuidConsistency() : TestCase("PairwiseMathNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = PairwiseMathNode::Uuid();
		const char* uuid2 = PairwiseMathNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode palette category
class TestPairwiseMathNodePaletteCategory : public TestCase
{
public:
	TestPairwiseMathNodePaletteCategory() : TestCase("PairwiseMathNode palette category") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode color consistency
class TestPairwiseMathNodeColorConsistency : public TestCase
{
public:
	TestPairwiseMathNodeColorConsistency() : TestCase("PairwiseMathNode color consistency") {}

	bool Run() override
	{
		PairwiseMathNode node1(nullptr);
		PairwiseMathNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test PairwiseMathNode rapid clones
class TestPairwiseMathNodeRapidClones : public TestCase
{
public:
	TestPairwiseMathNodeRapidClones() : TestCase("PairwiseMathNode rapid clones") {}

	bool Run() override
	{
		PairwiseMathNode node(nullptr);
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

// Main test class
class PairwiseMathNodeExtendedTest : public Test
{
public:
	PairwiseMathNodeExtendedTest() : Test("Graph::PairwiseMathNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestPairwiseMathNodeMultipleConstruction());
		AddTest(*new TestPairwiseMathNodeTypeIdConsistency());
		AddTest(*new TestPairwiseMathNodeOutputPortConstant());
		AddTest(*new TestPairwiseMathNodeAllAttributeConstants());
		AddTest(*new TestPairwiseMathNodeIsUnstable());
		AddTest(*new TestPairwiseMathNodeCloneTypePreservation());
		AddTest(*new TestPairwiseMathNodeColorComponents());
		AddTest(*new TestPairwiseMathNodeReadableTypeContent());
		AddTest(*new TestPairwiseMathNodeRuleNameFormat());
		AddTest(*new TestPairwiseMathNodeUuidValidity());
		AddTest(*new TestPairwiseMathNodeBaseType());
		AddTest(*new TestPairwiseMathNodeStaticUuidConsistency());
		AddTest(*new TestPairwiseMathNodePaletteCategory());
		AddTest(*new TestPairwiseMathNodeColorConsistency());
		AddTest(*new TestPairwiseMathNodeRapidClones());
	}
};

Test* GetPairwiseMathNodeExtendedTest()
{
	static PairwiseMathNodeExtendedTest test;
	return &test;
}
