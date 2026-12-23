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
#include <Engine/Graph/ChannelSelectorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelSelectorNode multiple constructions
class TestChannelSelectorNodeMultipleConstruction : public TestCase
{
public:
	TestChannelSelectorNodeMultipleConstruction() : TestCase("ChannelSelectorNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ChannelSelectorNode* node = new ChannelSelectorNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != ChannelSelectorNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode TYPE_ID consistency
class TestChannelSelectorNodeTypeIdConsistency : public TestCase
{
public:
	TestChannelSelectorNodeTypeIdConsistency() : TestCase("ChannelSelectorNode TYPE_ID consistency") {}

	bool Run() override
	{
		ChannelSelectorNode node1(nullptr);
		ChannelSelectorNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ChannelSelectorNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode all attribute constants
class TestChannelSelectorNodeAllAttributeConstants : public TestCase
{
public:
	TestChannelSelectorNodeAllAttributeConstants() : TestCase("ChannelSelectorNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (ChannelSelectorNode::ATTRIB_NUMOUTPUTPORTS == 0);
		passed = passed && (ChannelSelectorNode::ATTRIB_CHANNELNAMES == 1);
		passed = passed && (ChannelSelectorNode::ATTRIB_SINGLE_OUTPUT == 2);
		passed = passed && (ChannelSelectorNode::ATTRIB_QUICK_CONFIG == 3);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode default ports
class TestChannelSelectorNodeDefaultPorts : public TestCase
{
public:
	TestChannelSelectorNodeDefaultPorts() : TestCase("ChannelSelectorNode default ports") {}

	bool Run() override
	{
		bool passed = (ChannelSelectorNode::NUMPORTSDEFAULT == 64);
		passed = passed && (ChannelSelectorNode::INPUTPORT_SET == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode clone type preservation
class TestChannelSelectorNodeCloneTypePreservation : public TestCase
{
public:
	TestChannelSelectorNodeCloneTypePreservation() : TestCase("ChannelSelectorNode clone type preservation") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != ChannelSelectorNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode color components
class TestChannelSelectorNodeColorComponents : public TestCase
{
public:
	TestChannelSelectorNodeColorComponents() : TestCase("ChannelSelectorNode color components") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode readable type content
class TestChannelSelectorNodeReadableTypeContent : public TestCase
{
public:
	TestChannelSelectorNodeReadableTypeContent() : TestCase("ChannelSelectorNode readable type content") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Select Channels") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode rule name format
class TestChannelSelectorNodeRuleNameFormat : public TestCase
{
public:
	TestChannelSelectorNodeRuleNameFormat() : TestCase("ChannelSelectorNode rule name format") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode UUID validity
class TestChannelSelectorNodeUuidValidity : public TestCase
{
public:
	TestChannelSelectorNodeUuidValidity() : TestCase("ChannelSelectorNode UUID validity") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode base type
class TestChannelSelectorNodeBaseType : public TestCase
{
public:
	TestChannelSelectorNodeBaseType() : TestCase("ChannelSelectorNode base type") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode static UUID consistency
class TestChannelSelectorNodeStaticUuidConsistency : public TestCase
{
public:
	TestChannelSelectorNodeStaticUuidConsistency() : TestCase("ChannelSelectorNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = ChannelSelectorNode::Uuid();
		const char* uuid2 = ChannelSelectorNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode rapid clones
class TestChannelSelectorNodeRapidClones : public TestCase
{
public:
	TestChannelSelectorNodeRapidClones() : TestCase("ChannelSelectorNode rapid clones") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);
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

// Test ChannelSelectorNode palette category
class TestChannelSelectorNodePaletteCategory : public TestCase
{
public:
	TestChannelSelectorNodePaletteCategory() : TestCase("ChannelSelectorNode palette category") {}

	bool Run() override
	{
		ChannelSelectorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode color consistency
class TestChannelSelectorNodeColorConsistency : public TestCase
{
public:
	TestChannelSelectorNodeColorConsistency() : TestCase("ChannelSelectorNode color consistency") {}

	bool Run() override
	{
		ChannelSelectorNode node1(nullptr);
		ChannelSelectorNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelSelectorNode heap allocation
class TestChannelSelectorNodeHeapAllocation : public TestCase
{
public:
	TestChannelSelectorNodeHeapAllocation() : TestCase("ChannelSelectorNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			ChannelSelectorNode* node = new ChannelSelectorNode(nullptr);
			if (node->GetType() != ChannelSelectorNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelSelectorNodeExtendedTest : public Test
{
public:
	ChannelSelectorNodeExtendedTest() : Test("Graph::ChannelSelectorNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelSelectorNodeMultipleConstruction());
		AddTest(*new TestChannelSelectorNodeTypeIdConsistency());
		AddTest(*new TestChannelSelectorNodeAllAttributeConstants());
		AddTest(*new TestChannelSelectorNodeDefaultPorts());
		AddTest(*new TestChannelSelectorNodeCloneTypePreservation());
		AddTest(*new TestChannelSelectorNodeColorComponents());
		AddTest(*new TestChannelSelectorNodeReadableTypeContent());
		AddTest(*new TestChannelSelectorNodeRuleNameFormat());
		AddTest(*new TestChannelSelectorNodeUuidValidity());
		AddTest(*new TestChannelSelectorNodeBaseType());
		AddTest(*new TestChannelSelectorNodeStaticUuidConsistency());
		AddTest(*new TestChannelSelectorNodeRapidClones());
		AddTest(*new TestChannelSelectorNodePaletteCategory());
		AddTest(*new TestChannelSelectorNodeColorConsistency());
		AddTest(*new TestChannelSelectorNodeHeapAllocation());
	}
};

Test* GetChannelSelectorNodeExtendedTest()
{
	static ChannelSelectorNodeExtendedTest test;
	return &test;
}
