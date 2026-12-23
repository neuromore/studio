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
#include <Engine/Graph/ChannelMathNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ChannelMathNode multiple constructions
class TestChannelMathNodeMultipleConstruction : public TestCase
{
public:
	TestChannelMathNodeMultipleConstruction() : TestCase("ChannelMathNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ChannelMathNode* node = new ChannelMathNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != ChannelMathNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode TYPE_ID consistency
class TestChannelMathNodeTypeIdConsistency : public TestCase
{
public:
	TestChannelMathNodeTypeIdConsistency() : TestCase("ChannelMathNode TYPE_ID consistency") {}

	bool Run() override
	{
		ChannelMathNode node1(nullptr);
		ChannelMathNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == ChannelMathNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode output port
class TestChannelMathNodeOutputPort : public TestCase
{
public:
	TestChannelMathNodeOutputPort() : TestCase("ChannelMathNode output port") {}

	bool Run() override
	{
		bool passed = (ChannelMathNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode attribute constants
class TestChannelMathNodeAllAttributeConstants : public TestCase
{
public:
	TestChannelMathNodeAllAttributeConstants() : TestCase("ChannelMathNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (ChannelMathNode::ATTRIB_NUMINPUTPORTS == 0);
		passed = passed && (ChannelMathNode::ATTRIB_FUNCTION == 1);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode clone type preservation
class TestChannelMathNodeCloneTypePreservation : public TestCase
{
public:
	TestChannelMathNodeCloneTypePreservation() : TestCase("ChannelMathNode clone type preservation") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != ChannelMathNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode color components
class TestChannelMathNodeColorComponents : public TestCase
{
public:
	TestChannelMathNodeColorComponents() : TestCase("ChannelMathNode color components") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode readable type content
class TestChannelMathNodeReadableTypeContent : public TestCase
{
public:
	TestChannelMathNodeReadableTypeContent() : TestCase("ChannelMathNode readable type content") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode rule name format
class TestChannelMathNodeRuleNameFormat : public TestCase
{
public:
	TestChannelMathNodeRuleNameFormat() : TestCase("ChannelMathNode rule name format") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode UUID validity
class TestChannelMathNodeUuidValidity : public TestCase
{
public:
	TestChannelMathNodeUuidValidity() : TestCase("ChannelMathNode UUID validity") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode base type
class TestChannelMathNodeBaseType : public TestCase
{
public:
	TestChannelMathNodeBaseType() : TestCase("ChannelMathNode base type") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode static UUID consistency
class TestChannelMathNodeStaticUuidConsistency : public TestCase
{
public:
	TestChannelMathNodeStaticUuidConsistency() : TestCase("ChannelMathNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = ChannelMathNode::Uuid();
		const char* uuid2 = ChannelMathNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode rapid clones
class TestChannelMathNodeRapidClones : public TestCase
{
public:
	TestChannelMathNodeRapidClones() : TestCase("ChannelMathNode rapid clones") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);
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

// Test ChannelMathNode palette category
class TestChannelMathNodePaletteCategory : public TestCase
{
public:
	TestChannelMathNodePaletteCategory() : TestCase("ChannelMathNode palette category") {}

	bool Run() override
	{
		ChannelMathNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode color consistency
class TestChannelMathNodeColorConsistency : public TestCase
{
public:
	TestChannelMathNodeColorConsistency() : TestCase("ChannelMathNode color consistency") {}

	bool Run() override
	{
		ChannelMathNode node1(nullptr);
		ChannelMathNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test ChannelMathNode heap allocation
class TestChannelMathNodeHeapAllocation : public TestCase
{
public:
	TestChannelMathNodeHeapAllocation() : TestCase("ChannelMathNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			ChannelMathNode* node = new ChannelMathNode(nullptr);
			if (node->GetType() != ChannelMathNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelMathNodeExtendedTest : public Test
{
public:
	ChannelMathNodeExtendedTest() : Test("Graph::ChannelMathNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelMathNodeMultipleConstruction());
		AddTest(*new TestChannelMathNodeTypeIdConsistency());
		AddTest(*new TestChannelMathNodeOutputPort());
		AddTest(*new TestChannelMathNodeAllAttributeConstants());
		AddTest(*new TestChannelMathNodeCloneTypePreservation());
		AddTest(*new TestChannelMathNodeColorComponents());
		AddTest(*new TestChannelMathNodeReadableTypeContent());
		AddTest(*new TestChannelMathNodeRuleNameFormat());
		AddTest(*new TestChannelMathNodeUuidValidity());
		AddTest(*new TestChannelMathNodeBaseType());
		AddTest(*new TestChannelMathNodeStaticUuidConsistency());
		AddTest(*new TestChannelMathNodeRapidClones());
		AddTest(*new TestChannelMathNodePaletteCategory());
		AddTest(*new TestChannelMathNodeColorConsistency());
		AddTest(*new TestChannelMathNodeHeapAllocation());
	}
};

Test* GetChannelMathNodeExtendedTest()
{
	static ChannelMathNodeExtendedTest test;
	return &test;
}
