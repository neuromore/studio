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
#include <Engine/Graph/LoretaNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test LoretaNode multiple constructions
class TestLoretaNodeMultipleConstruction : public TestCase
{
public:
	TestLoretaNodeMultipleConstruction() : TestCase("LoretaNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			LoretaNode* node = new LoretaNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != LoretaNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode TYPE_ID consistency
class TestLoretaNodeTypeIdConsistency : public TestCase
{
public:
	TestLoretaNodeTypeIdConsistency() : TestCase("LoretaNode TYPE_ID consistency") {}

	bool Run() override
	{
		LoretaNode node1(nullptr);
		LoretaNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == LoretaNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode input port constant
class TestLoretaNodeInputPortConstant : public TestCase
{
public:
	TestLoretaNodeInputPortConstant() : TestCase("LoretaNode input port constant") {}

	bool Run() override
	{
		bool passed = (LoretaNode::INPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode clone type preservation
class TestLoretaNodeCloneTypePreservation : public TestCase
{
public:
	TestLoretaNodeCloneTypePreservation() : TestCase("LoretaNode clone type preservation") {}

	bool Run() override
	{
		LoretaNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != LoretaNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode color components
class TestLoretaNodeColorComponents : public TestCase
{
public:
	TestLoretaNodeColorComponents() : TestCase("LoretaNode color components") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode readable type content
class TestLoretaNodeReadableTypeContent : public TestCase
{
public:
	TestLoretaNodeReadableTypeContent() : TestCase("LoretaNode readable type content") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "sLORETA") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode rule name format
class TestLoretaNodeRuleNameFormat : public TestCase
{
public:
	TestLoretaNodeRuleNameFormat() : TestCase("LoretaNode rule name format") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode UUID validity
class TestLoretaNodeUuidValidity : public TestCase
{
public:
	TestLoretaNodeUuidValidity() : TestCase("LoretaNode UUID validity") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode base type
class TestLoretaNodeBaseType : public TestCase
{
public:
	TestLoretaNodeBaseType() : TestCase("LoretaNode base type") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode static UUID consistency
class TestLoretaNodeStaticUuidConsistency : public TestCase
{
public:
	TestLoretaNodeStaticUuidConsistency() : TestCase("LoretaNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = LoretaNode::Uuid();
		const char* uuid2 = LoretaNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode palette category
class TestLoretaNodePaletteCategory : public TestCase
{
public:
	TestLoretaNodePaletteCategory() : TestCase("LoretaNode palette category") {}

	bool Run() override
	{
		LoretaNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode color consistency
class TestLoretaNodeColorConsistency : public TestCase
{
public:
	TestLoretaNodeColorConsistency() : TestCase("LoretaNode color consistency") {}

	bool Run() override
	{
		LoretaNode node1(nullptr);
		LoretaNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode rapid clones
class TestLoretaNodeRapidClones : public TestCase
{
public:
	TestLoretaNodeRapidClones() : TestCase("LoretaNode rapid clones") {}

	bool Run() override
	{
		LoretaNode node(nullptr);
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

// Test LoretaNode heap allocation
class TestLoretaNodeHeapAllocation : public TestCase
{
public:
	TestLoretaNodeHeapAllocation() : TestCase("LoretaNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			LoretaNode* node = new LoretaNode(nullptr);
			if (node->GetType() != LoretaNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test LoretaNode TYPE_ID value
class TestLoretaNodeTypeIdValue : public TestCase
{
public:
	TestLoretaNodeTypeIdValue() : TestCase("LoretaNode TYPE_ID value") {}

	bool Run() override
	{
		bool passed = (LoretaNode::TYPE_ID == 0x0034);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class LoretaNodeExtendedTest : public Test
{
public:
	LoretaNodeExtendedTest() : Test("Graph::LoretaNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestLoretaNodeMultipleConstruction());
		AddTest(*new TestLoretaNodeTypeIdConsistency());
		AddTest(*new TestLoretaNodeInputPortConstant());
		AddTest(*new TestLoretaNodeCloneTypePreservation());
		AddTest(*new TestLoretaNodeColorComponents());
		AddTest(*new TestLoretaNodeReadableTypeContent());
		AddTest(*new TestLoretaNodeRuleNameFormat());
		AddTest(*new TestLoretaNodeUuidValidity());
		AddTest(*new TestLoretaNodeBaseType());
		AddTest(*new TestLoretaNodeStaticUuidConsistency());
		AddTest(*new TestLoretaNodePaletteCategory());
		AddTest(*new TestLoretaNodeColorConsistency());
		AddTest(*new TestLoretaNodeRapidClones());
		AddTest(*new TestLoretaNodeHeapAllocation());
		AddTest(*new TestLoretaNodeTypeIdValue());
	}
};

Test* GetLoretaNodeExtendedTest()
{
	static LoretaNodeExtendedTest test;
	return &test;
}
