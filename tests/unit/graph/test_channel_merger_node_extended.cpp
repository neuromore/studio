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
#include <Engine/Graph/ChannelMergerNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelMergerNode multiple constructions
class TestChannelMergerNodeMultipleConstruction : public TestCase
{
public:
	TestChannelMergerNodeMultipleConstruction() : TestCase("ChannelMergerNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ChannelMergerNode* node = new ChannelMergerNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != ChannelMergerNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode TYPE_ID consistency
class TestChannelMergerNodeTypeIdConsistency : public TestCase
{
public:
	TestChannelMergerNodeTypeIdConsistency() : TestCase("ChannelMergerNode TYPE_ID consistency") {}

	bool Run() override
	{
		ChannelMergerNode node1(nullptr);
		ChannelMergerNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ChannelMergerNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode output port
class TestChannelMergerNodeOutputPort : public TestCase
{
public:
	TestChannelMergerNodeOutputPort() : TestCase("ChannelMergerNode output port") {}

	bool Run() override
	{
		bool passed = (ChannelMergerNode::OUTPUTPORT_MERGED == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode attribute constant
class TestChannelMergerNodeAttributeConstant : public TestCase
{
public:
	TestChannelMergerNodeAttributeConstant() : TestCase("ChannelMergerNode attribute constant") {}

	bool Run() override
	{
		bool passed = (ChannelMergerNode::ATTRIB_NUMINPUTPORTS == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode clone type preservation
class TestChannelMergerNodeCloneTypePreservation : public TestCase
{
public:
	TestChannelMergerNodeCloneTypePreservation() : TestCase("ChannelMergerNode clone type preservation") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != ChannelMergerNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode color components
class TestChannelMergerNodeColorComponents : public TestCase
{
public:
	TestChannelMergerNodeColorComponents() : TestCase("ChannelMergerNode color components") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode readable type content
class TestChannelMergerNodeReadableTypeContent : public TestCase
{
public:
	TestChannelMergerNodeReadableTypeContent() : TestCase("ChannelMergerNode readable type content") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Merge Channels") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode rule name format
class TestChannelMergerNodeRuleNameFormat : public TestCase
{
public:
	TestChannelMergerNodeRuleNameFormat() : TestCase("ChannelMergerNode rule name format") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode UUID validity
class TestChannelMergerNodeUuidValidity : public TestCase
{
public:
	TestChannelMergerNodeUuidValidity() : TestCase("ChannelMergerNode UUID validity") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode base type
class TestChannelMergerNodeBaseType : public TestCase
{
public:
	TestChannelMergerNodeBaseType() : TestCase("ChannelMergerNode base type") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode static UUID consistency
class TestChannelMergerNodeStaticUuidConsistency : public TestCase
{
public:
	TestChannelMergerNodeStaticUuidConsistency() : TestCase("ChannelMergerNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = ChannelMergerNode::Uuid();
		const char* uuid2 = ChannelMergerNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode rapid clones
class TestChannelMergerNodeRapidClones : public TestCase
{
public:
	TestChannelMergerNodeRapidClones() : TestCase("ChannelMergerNode rapid clones") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);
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

// Test ChannelMergerNode palette category
class TestChannelMergerNodePaletteCategory : public TestCase
{
public:
	TestChannelMergerNodePaletteCategory() : TestCase("ChannelMergerNode palette category") {}

	bool Run() override
	{
		ChannelMergerNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode color consistency
class TestChannelMergerNodeColorConsistency : public TestCase
{
public:
	TestChannelMergerNodeColorConsistency() : TestCase("ChannelMergerNode color consistency") {}

	bool Run() override
	{
		ChannelMergerNode node1(nullptr);
		ChannelMergerNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMergerNode heap allocation
class TestChannelMergerNodeHeapAllocation : public TestCase
{
public:
	TestChannelMergerNodeHeapAllocation() : TestCase("ChannelMergerNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			ChannelMergerNode* node = new ChannelMergerNode(nullptr);
			if (node->GetType() != ChannelMergerNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelMergerNodeExtendedTest : public Test
{
public:
	ChannelMergerNodeExtendedTest() : Test("Graph::ChannelMergerNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelMergerNodeMultipleConstruction());
		AddTest(*new TestChannelMergerNodeTypeIdConsistency());
		AddTest(*new TestChannelMergerNodeOutputPort());
		AddTest(*new TestChannelMergerNodeAttributeConstant());
		AddTest(*new TestChannelMergerNodeCloneTypePreservation());
		AddTest(*new TestChannelMergerNodeColorComponents());
		AddTest(*new TestChannelMergerNodeReadableTypeContent());
		AddTest(*new TestChannelMergerNodeRuleNameFormat());
		AddTest(*new TestChannelMergerNodeUuidValidity());
		AddTest(*new TestChannelMergerNodeBaseType());
		AddTest(*new TestChannelMergerNodeStaticUuidConsistency());
		AddTest(*new TestChannelMergerNodeRapidClones());
		AddTest(*new TestChannelMergerNodePaletteCategory());
		AddTest(*new TestChannelMergerNodeColorConsistency());
		AddTest(*new TestChannelMergerNodeHeapAllocation());
	}
};

Test* GetChannelMergerNodeExtendedTest()
{
	static ChannelMergerNodeExtendedTest test;
	return &test;
}
