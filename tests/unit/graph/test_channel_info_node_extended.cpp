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
#include <Engine/Graph/ChannelInfoNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelInfoNode multiple constructions
class TestChannelInfoNodeMultipleConstruction : public TestCase
{
public:
	TestChannelInfoNodeMultipleConstruction() : TestCase("ChannelInfoNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ChannelInfoNode* node = new ChannelInfoNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != ChannelInfoNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode TYPE_ID consistency
class TestChannelInfoNodeTypeIdConsistency : public TestCase
{
public:
	TestChannelInfoNodeTypeIdConsistency() : TestCase("ChannelInfoNode TYPE_ID consistency") {}

	bool Run() override
	{
		ChannelInfoNode node1(nullptr);
		ChannelInfoNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ChannelInfoNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode all port constants
class TestChannelInfoNodeAllPortConstants : public TestCase
{
public:
	TestChannelInfoNodeAllPortConstants() : TestCase("ChannelInfoNode all port constants") {}

	bool Run() override
	{
		bool passed = (ChannelInfoNode::INPUTPORT_DOUBLE == 0);
		passed = passed && (ChannelInfoNode::INPUTPORT_SPECTRUM == 1);
		passed = passed && (ChannelInfoNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode attribute constant
class TestChannelInfoNodeAttributeConstant : public TestCase
{
public:
	TestChannelInfoNodeAttributeConstant() : TestCase("ChannelInfoNode attribute constant") {}

	bool Run() override
	{
		bool passed = (ChannelInfoNode::ATTRIB_INFOTYPE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode clone type preservation
class TestChannelInfoNodeCloneTypePreservation : public TestCase
{
public:
	TestChannelInfoNodeCloneTypePreservation() : TestCase("ChannelInfoNode clone type preservation") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != ChannelInfoNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode color components
class TestChannelInfoNodeColorComponents : public TestCase
{
public:
	TestChannelInfoNodeColorComponents() : TestCase("ChannelInfoNode color components") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode readable type content
class TestChannelInfoNodeReadableTypeContent : public TestCase
{
public:
	TestChannelInfoNodeReadableTypeContent() : TestCase("ChannelInfoNode readable type content") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Channel Info") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode rule name format
class TestChannelInfoNodeRuleNameFormat : public TestCase
{
public:
	TestChannelInfoNodeRuleNameFormat() : TestCase("ChannelInfoNode rule name format") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode UUID validity
class TestChannelInfoNodeUuidValidity : public TestCase
{
public:
	TestChannelInfoNodeUuidValidity() : TestCase("ChannelInfoNode UUID validity") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode base type
class TestChannelInfoNodeBaseType : public TestCase
{
public:
	TestChannelInfoNodeBaseType() : TestCase("ChannelInfoNode base type") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode static UUID consistency
class TestChannelInfoNodeStaticUuidConsistency : public TestCase
{
public:
	TestChannelInfoNodeStaticUuidConsistency() : TestCase("ChannelInfoNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = ChannelInfoNode::Uuid();
		const char* uuid2 = ChannelInfoNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode rapid clones
class TestChannelInfoNodeRapidClones : public TestCase
{
public:
	TestChannelInfoNodeRapidClones() : TestCase("ChannelInfoNode rapid clones") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);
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

// Test ChannelInfoNode palette category
class TestChannelInfoNodePaletteCategory : public TestCase
{
public:
	TestChannelInfoNodePaletteCategory() : TestCase("ChannelInfoNode palette category") {}

	bool Run() override
	{
		ChannelInfoNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode color consistency
class TestChannelInfoNodeColorConsistency : public TestCase
{
public:
	TestChannelInfoNodeColorConsistency() : TestCase("ChannelInfoNode color consistency") {}

	bool Run() override
	{
		ChannelInfoNode node1(nullptr);
		ChannelInfoNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelInfoNode heap allocation
class TestChannelInfoNodeHeapAllocation : public TestCase
{
public:
	TestChannelInfoNodeHeapAllocation() : TestCase("ChannelInfoNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			ChannelInfoNode* node = new ChannelInfoNode(nullptr);
			if (node->GetType() != ChannelInfoNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelInfoNodeExtendedTest : public Test
{
public:
	ChannelInfoNodeExtendedTest() : Test("Graph::ChannelInfoNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelInfoNodeMultipleConstruction());
		AddTest(*new TestChannelInfoNodeTypeIdConsistency());
		AddTest(*new TestChannelInfoNodeAllPortConstants());
		AddTest(*new TestChannelInfoNodeAttributeConstant());
		AddTest(*new TestChannelInfoNodeCloneTypePreservation());
		AddTest(*new TestChannelInfoNodeColorComponents());
		AddTest(*new TestChannelInfoNodeReadableTypeContent());
		AddTest(*new TestChannelInfoNodeRuleNameFormat());
		AddTest(*new TestChannelInfoNodeUuidValidity());
		AddTest(*new TestChannelInfoNodeBaseType());
		AddTest(*new TestChannelInfoNodeStaticUuidConsistency());
		AddTest(*new TestChannelInfoNodeRapidClones());
		AddTest(*new TestChannelInfoNodePaletteCategory());
		AddTest(*new TestChannelInfoNodeColorConsistency());
		AddTest(*new TestChannelInfoNodeHeapAllocation());
	}
};

Test* GetChannelInfoNodeExtendedTest()
{
	static ChannelInfoNodeExtendedTest test;
	return &test;
}
