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
#include <Engine/Graph/ChannelTransposerNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelTransposerNode multiple constructions
class TestChannelTransposerNodeMultipleConstruction : public TestCase
{
public:
	TestChannelTransposerNodeMultipleConstruction() : TestCase("ChannelTransposerNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ChannelTransposerNode* node = new ChannelTransposerNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != ChannelTransposerNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode TYPE_ID consistency
class TestChannelTransposerNodeTypeIdConsistency : public TestCase
{
public:
	TestChannelTransposerNodeTypeIdConsistency() : TestCase("ChannelTransposerNode TYPE_ID consistency") {}

	bool Run() override
	{
		ChannelTransposerNode node1(nullptr);
		ChannelTransposerNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ChannelTransposerNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode attribute constants
class TestChannelTransposerNodeAttributeConstants : public TestCase
{
public:
	TestChannelTransposerNodeAttributeConstants() : TestCase("ChannelTransposerNode attribute constants") {}

	bool Run() override
	{
		bool passed = (ChannelTransposerNode::ATTRIB_NUMINPUTPORTS == 0);
		passed = passed && (ChannelTransposerNode::ATTRIB_NUMOUTPUTPORTS == 1);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode clone type preservation
class TestChannelTransposerNodeCloneTypePreservation : public TestCase
{
public:
	TestChannelTransposerNodeCloneTypePreservation() : TestCase("ChannelTransposerNode clone type preservation") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != ChannelTransposerNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode color components
class TestChannelTransposerNodeColorComponents : public TestCase
{
public:
	TestChannelTransposerNodeColorComponents() : TestCase("ChannelTransposerNode color components") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode readable type content
class TestChannelTransposerNodeReadableTypeContent : public TestCase
{
public:
	TestChannelTransposerNodeReadableTypeContent() : TestCase("ChannelTransposerNode readable type content") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Transpose Channels") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode rule name format
class TestChannelTransposerNodeRuleNameFormat : public TestCase
{
public:
	TestChannelTransposerNodeRuleNameFormat() : TestCase("ChannelTransposerNode rule name format") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode UUID validity
class TestChannelTransposerNodeUuidValidity : public TestCase
{
public:
	TestChannelTransposerNodeUuidValidity() : TestCase("ChannelTransposerNode UUID validity") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode base type
class TestChannelTransposerNodeBaseType : public TestCase
{
public:
	TestChannelTransposerNodeBaseType() : TestCase("ChannelTransposerNode base type") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode static UUID consistency
class TestChannelTransposerNodeStaticUuidConsistency : public TestCase
{
public:
	TestChannelTransposerNodeStaticUuidConsistency() : TestCase("ChannelTransposerNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = ChannelTransposerNode::Uuid();
		const char* uuid2 = ChannelTransposerNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode rapid clones
class TestChannelTransposerNodeRapidClones : public TestCase
{
public:
	TestChannelTransposerNodeRapidClones() : TestCase("ChannelTransposerNode rapid clones") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);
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

// Test ChannelTransposerNode palette category
class TestChannelTransposerNodePaletteCategory : public TestCase
{
public:
	TestChannelTransposerNodePaletteCategory() : TestCase("ChannelTransposerNode palette category") {}

	bool Run() override
	{
		ChannelTransposerNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode color consistency
class TestChannelTransposerNodeColorConsistency : public TestCase
{
public:
	TestChannelTransposerNodeColorConsistency() : TestCase("ChannelTransposerNode color consistency") {}

	bool Run() override
	{
		ChannelTransposerNode node1(nullptr);
		ChannelTransposerNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelTransposerNode heap allocation
class TestChannelTransposerNodeHeapAllocation : public TestCase
{
public:
	TestChannelTransposerNodeHeapAllocation() : TestCase("ChannelTransposerNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			ChannelTransposerNode* node = new ChannelTransposerNode(nullptr);
			if (node->GetType() != ChannelTransposerNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelTransposerNodeExtendedTest : public Test
{
public:
	ChannelTransposerNodeExtendedTest() : Test("Graph::ChannelTransposerNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelTransposerNodeMultipleConstruction());
		AddTest(*new TestChannelTransposerNodeTypeIdConsistency());
		AddTest(*new TestChannelTransposerNodeAttributeConstants());
		AddTest(*new TestChannelTransposerNodeCloneTypePreservation());
		AddTest(*new TestChannelTransposerNodeColorComponents());
		AddTest(*new TestChannelTransposerNodeReadableTypeContent());
		AddTest(*new TestChannelTransposerNodeRuleNameFormat());
		AddTest(*new TestChannelTransposerNodeUuidValidity());
		AddTest(*new TestChannelTransposerNodeBaseType());
		AddTest(*new TestChannelTransposerNodeStaticUuidConsistency());
		AddTest(*new TestChannelTransposerNodeRapidClones());
		AddTest(*new TestChannelTransposerNodePaletteCategory());
		AddTest(*new TestChannelTransposerNodeColorConsistency());
		AddTest(*new TestChannelTransposerNodeHeapAllocation());
	}
};

Test* GetChannelTransposerNodeExtendedTest()
{
	static ChannelTransposerNodeExtendedTest test;
	return &test;
}
