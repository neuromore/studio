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
#include <Engine/Graph/BinSelectorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test BinSelectorNode multiple constructions
class TestBinSelectorNodeMultipleConstruction : public TestCase
{
public:
	TestBinSelectorNodeMultipleConstruction() : TestCase("BinSelectorNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			BinSelectorNode* node = new BinSelectorNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != BinSelectorNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode TYPE_ID consistency
class TestBinSelectorNodeTypeIdConsistency : public TestCase
{
public:
	TestBinSelectorNodeTypeIdConsistency() : TestCase("BinSelectorNode TYPE_ID consistency") {}

	bool Run() override
	{
		BinSelectorNode node1(nullptr);
		BinSelectorNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == BinSelectorNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode all attribute constants
class TestBinSelectorNodeAllAttributeConstants : public TestCase
{
public:
	TestBinSelectorNodeAllAttributeConstants() : TestCase("BinSelectorNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (BinSelectorNode::ATTRIB_USEMULTICHANNEL == 0);
		passed = passed && (BinSelectorNode::ATTRIB_MINFREQ == 1);
		passed = passed && (BinSelectorNode::ATTRIB_MAXFREQ == 2);
		passed = passed && (BinSelectorNode::ATTRIB_NUMOUTPUTPORTS == 3);
		passed = passed && (BinSelectorNode::ATTRIB_LOCK_PORTS == 4);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode all port constants
class TestBinSelectorNodeAllPortConstants : public TestCase
{
public:
	TestBinSelectorNodeAllPortConstants() : TestCase("BinSelectorNode all port constants") {}

	bool Run() override
	{
		bool passed = (BinSelectorNode::INPUTPORT_SPECTRUM == 0);
		passed = passed && (BinSelectorNode::PORTID_INPUT_SPECTRUM == 0);
		passed = passed && (BinSelectorNode::PORTID_OUTPUT_CHANNEL == 1);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode unstable flag
class TestBinSelectorNodeUnstableFlag : public TestCase
{
public:
	TestBinSelectorNodeUnstableFlag() : TestCase("BinSelectorNode unstable flag") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		bool passed = (node.IsUnstable() == true);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode clone type preservation
class TestBinSelectorNodeCloneTypePreservation : public TestCase
{
public:
	TestBinSelectorNodeCloneTypePreservation() : TestCase("BinSelectorNode clone type preservation") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != BinSelectorNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode color components
class TestBinSelectorNodeColorComponents : public TestCase
{
public:
	TestBinSelectorNodeColorComponents() : TestCase("BinSelectorNode color components") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode readable type content
class TestBinSelectorNodeReadableTypeContent : public TestCase
{
public:
	TestBinSelectorNodeReadableTypeContent() : TestCase("BinSelectorNode readable type content") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Select Bins") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode rule name format
class TestBinSelectorNodeRuleNameFormat : public TestCase
{
public:
	TestBinSelectorNodeRuleNameFormat() : TestCase("BinSelectorNode rule name format") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode UUID validity
class TestBinSelectorNodeUuidValidity : public TestCase
{
public:
	TestBinSelectorNodeUuidValidity() : TestCase("BinSelectorNode UUID validity") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode base type
class TestBinSelectorNodeBaseType : public TestCase
{
public:
	TestBinSelectorNodeBaseType() : TestCase("BinSelectorNode base type") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode static UUID consistency
class TestBinSelectorNodeStaticUuidConsistency : public TestCase
{
public:
	TestBinSelectorNodeStaticUuidConsistency() : TestCase("BinSelectorNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = BinSelectorNode::Uuid();
		const char* uuid2 = BinSelectorNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode palette category
class TestBinSelectorNodePaletteCategory : public TestCase
{
public:
	TestBinSelectorNodePaletteCategory() : TestCase("BinSelectorNode palette category") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode color consistency
class TestBinSelectorNodeColorConsistency : public TestCase
{
public:
	TestBinSelectorNodeColorConsistency() : TestCase("BinSelectorNode color consistency") {}

	bool Run() override
	{
		BinSelectorNode node1(nullptr);
		BinSelectorNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test BinSelectorNode rapid clones
class TestBinSelectorNodeRapidClones : public TestCase
{
public:
	TestBinSelectorNodeRapidClones() : TestCase("BinSelectorNode rapid clones") {}

	bool Run() override
	{
		BinSelectorNode node(nullptr);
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
class BinSelectorNodeExtendedTest : public Test
{
public:
	BinSelectorNodeExtendedTest() : Test("Graph::BinSelectorNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestBinSelectorNodeMultipleConstruction());
		AddTest(*new TestBinSelectorNodeTypeIdConsistency());
		AddTest(*new TestBinSelectorNodeAllAttributeConstants());
		AddTest(*new TestBinSelectorNodeAllPortConstants());
		AddTest(*new TestBinSelectorNodeUnstableFlag());
		AddTest(*new TestBinSelectorNodeCloneTypePreservation());
		AddTest(*new TestBinSelectorNodeColorComponents());
		AddTest(*new TestBinSelectorNodeReadableTypeContent());
		AddTest(*new TestBinSelectorNodeRuleNameFormat());
		AddTest(*new TestBinSelectorNodeUuidValidity());
		AddTest(*new TestBinSelectorNodeBaseType());
		AddTest(*new TestBinSelectorNodeStaticUuidConsistency());
		AddTest(*new TestBinSelectorNodePaletteCategory());
		AddTest(*new TestBinSelectorNodeColorConsistency());
		AddTest(*new TestBinSelectorNodeRapidClones());
	}
};

Test* GetBinSelectorNodeExtendedTest()
{
	static BinSelectorNodeExtendedTest test;
	return &test;
}
