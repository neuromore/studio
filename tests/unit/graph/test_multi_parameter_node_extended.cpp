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
#include <Engine/Graph/MultiParameterNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test MultiParameterNode multiple constructions
class TestMultiParameterNodeMultipleConstruction : public TestCase
{
public:
	TestMultiParameterNodeMultipleConstruction() : TestCase("MultiParameterNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			MultiParameterNode* node = new MultiParameterNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != MultiParameterNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode TYPE_ID consistency
class TestMultiParameterNodeTypeIdConsistency : public TestCase
{
public:
	TestMultiParameterNodeTypeIdConsistency() : TestCase("MultiParameterNode TYPE_ID consistency") {}

	bool Run() override
	{
		MultiParameterNode node1(nullptr);
		MultiParameterNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == MultiParameterNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode output port constant
class TestMultiParameterNodeOutputPortConstant : public TestCase
{
public:
	TestMultiParameterNodeOutputPortConstant() : TestCase("MultiParameterNode output port constant") {}

	bool Run() override
	{
		bool passed = (MultiParameterNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode attribute constant order
class TestMultiParameterNodeAttributeConstantOrder : public TestCase
{
public:
	TestMultiParameterNodeAttributeConstantOrder() : TestCase("MultiParameterNode attribute constant order") {}

	bool Run() override
	{
		// ATTRIB_VALUES is offset from InputNode base attributes
		bool passed = (MultiParameterNode::ATTRIB_VALUES > 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode clone type preservation
class TestMultiParameterNodeCloneTypePreservation : public TestCase
{
public:
	TestMultiParameterNodeCloneTypePreservation() : TestCase("MultiParameterNode clone type preservation") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != MultiParameterNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode color components
class TestMultiParameterNodeColorComponents : public TestCase
{
public:
	TestMultiParameterNodeColorComponents() : TestCase("MultiParameterNode color components") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode readable type content
class TestMultiParameterNodeReadableTypeContent : public TestCase
{
public:
	TestMultiParameterNodeReadableTypeContent() : TestCase("MultiParameterNode readable type content") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Multi Parameter") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode rule name format
class TestMultiParameterNodeRuleNameFormat : public TestCase
{
public:
	TestMultiParameterNodeRuleNameFormat() : TestCase("MultiParameterNode rule name format") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode UUID validity
class TestMultiParameterNodeUuidValidity : public TestCase
{
public:
	TestMultiParameterNodeUuidValidity() : TestCase("MultiParameterNode UUID validity") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode base type
class TestMultiParameterNodeBaseType : public TestCase
{
public:
	TestMultiParameterNodeBaseType() : TestCase("MultiParameterNode base type") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode static UUID consistency
class TestMultiParameterNodeStaticUuidConsistency : public TestCase
{
public:
	TestMultiParameterNodeStaticUuidConsistency() : TestCase("MultiParameterNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = MultiParameterNode::Uuid();
		const char* uuid2 = MultiParameterNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode palette category
class TestMultiParameterNodePaletteCategory : public TestCase
{
public:
	TestMultiParameterNodePaletteCategory() : TestCase("MultiParameterNode palette category") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode color consistency
class TestMultiParameterNodeColorConsistency : public TestCase
{
public:
	TestMultiParameterNodeColorConsistency() : TestCase("MultiParameterNode color consistency") {}

	bool Run() override
	{
		MultiParameterNode node1(nullptr);
		MultiParameterNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test MultiParameterNode rapid clones
class TestMultiParameterNodeRapidClones : public TestCase
{
public:
	TestMultiParameterNodeRapidClones() : TestCase("MultiParameterNode rapid clones") {}

	bool Run() override
	{
		MultiParameterNode node(nullptr);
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

// Test MultiParameterNode heap allocation
class TestMultiParameterNodeHeapAllocation : public TestCase
{
public:
	TestMultiParameterNodeHeapAllocation() : TestCase("MultiParameterNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			MultiParameterNode* node = new MultiParameterNode(nullptr);
			if (node->GetType() != MultiParameterNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MultiParameterNodeExtendedTest : public Test
{
public:
	MultiParameterNodeExtendedTest() : Test("Graph::MultiParameterNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestMultiParameterNodeMultipleConstruction());
		AddTest(*new TestMultiParameterNodeTypeIdConsistency());
		AddTest(*new TestMultiParameterNodeOutputPortConstant());
		AddTest(*new TestMultiParameterNodeAttributeConstantOrder());
		AddTest(*new TestMultiParameterNodeCloneTypePreservation());
		AddTest(*new TestMultiParameterNodeColorComponents());
		AddTest(*new TestMultiParameterNodeReadableTypeContent());
		AddTest(*new TestMultiParameterNodeRuleNameFormat());
		AddTest(*new TestMultiParameterNodeUuidValidity());
		AddTest(*new TestMultiParameterNodeBaseType());
		AddTest(*new TestMultiParameterNodeStaticUuidConsistency());
		AddTest(*new TestMultiParameterNodePaletteCategory());
		AddTest(*new TestMultiParameterNodeColorConsistency());
		AddTest(*new TestMultiParameterNodeRapidClones());
		AddTest(*new TestMultiParameterNodeHeapAllocation());
	}
};

Test* GetMultiParameterNodeExtendedTest()
{
	static MultiParameterNodeExtendedTest test;
	return &test;
}
