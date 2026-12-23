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
#include <Engine/Graph/IntegralNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test IntegralNode multiple constructions
class TestIntegralNodeMultipleConstruction : public TestCase
{
public:
	TestIntegralNodeMultipleConstruction() : TestCase("IntegralNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			IntegralNode* node = new IntegralNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != IntegralNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode TYPE_ID consistency
class TestIntegralNodeTypeIdConsistency : public TestCase
{
public:
	TestIntegralNodeTypeIdConsistency() : TestCase("IntegralNode TYPE_ID consistency") {}

	bool Run() override
	{
		IntegralNode node1(nullptr);
		IntegralNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == IntegralNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode input port
class TestIntegralNodeInputPort : public TestCase
{
public:
	TestIntegralNodeInputPort() : TestCase("IntegralNode input port") {}

	bool Run() override
	{
		bool passed = (IntegralNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode output port
class TestIntegralNodeOutputPort : public TestCase
{
public:
	TestIntegralNodeOutputPort() : TestCase("IntegralNode output port") {}

	bool Run() override
	{
		bool passed = (IntegralNode::OUTPUTPORT_RESULT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode clone type preservation
class TestIntegralNodeCloneTypePreservation : public TestCase
{
public:
	TestIntegralNodeCloneTypePreservation() : TestCase("IntegralNode clone type preservation") {}

	bool Run() override
	{
		IntegralNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != IntegralNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode color components
class TestIntegralNodeColorComponents : public TestCase
{
public:
	TestIntegralNodeColorComponents() : TestCase("IntegralNode color components") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode readable type content
class TestIntegralNodeReadableTypeContent : public TestCase
{
public:
	TestIntegralNodeReadableTypeContent() : TestCase("IntegralNode readable type content") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Integral") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode rule name format
class TestIntegralNodeRuleNameFormat : public TestCase
{
public:
	TestIntegralNodeRuleNameFormat() : TestCase("IntegralNode rule name format") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode UUID validity
class TestIntegralNodeUuidValidity : public TestCase
{
public:
	TestIntegralNodeUuidValidity() : TestCase("IntegralNode UUID validity") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode base type
class TestIntegralNodeBaseType : public TestCase
{
public:
	TestIntegralNodeBaseType() : TestCase("IntegralNode base type") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode static UUID consistency
class TestIntegralNodeStaticUuidConsistency : public TestCase
{
public:
	TestIntegralNodeStaticUuidConsistency() : TestCase("IntegralNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = IntegralNode::Uuid();
		const char* uuid2 = IntegralNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode rapid clones
class TestIntegralNodeRapidClones : public TestCase
{
public:
	TestIntegralNodeRapidClones() : TestCase("IntegralNode rapid clones") {}

	bool Run() override
	{
		IntegralNode node(nullptr);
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

// Test IntegralNode palette category
class TestIntegralNodePaletteCategory : public TestCase
{
public:
	TestIntegralNodePaletteCategory() : TestCase("IntegralNode palette category") {}

	bool Run() override
	{
		IntegralNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode color consistency
class TestIntegralNodeColorConsistency : public TestCase
{
public:
	TestIntegralNodeColorConsistency() : TestCase("IntegralNode color consistency") {}

	bool Run() override
	{
		IntegralNode node1(nullptr);
		IntegralNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test IntegralNode heap allocation
class TestIntegralNodeHeapAllocation : public TestCase
{
public:
	TestIntegralNodeHeapAllocation() : TestCase("IntegralNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			IntegralNode* node = new IntegralNode(nullptr);
			if (node->GetType() != IntegralNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class IntegralNodeExtendedTest : public Test
{
public:
	IntegralNodeExtendedTest() : Test("Graph::IntegralNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestIntegralNodeMultipleConstruction());
		AddTest(*new TestIntegralNodeTypeIdConsistency());
		AddTest(*new TestIntegralNodeInputPort());
		AddTest(*new TestIntegralNodeOutputPort());
		AddTest(*new TestIntegralNodeCloneTypePreservation());
		AddTest(*new TestIntegralNodeColorComponents());
		AddTest(*new TestIntegralNodeReadableTypeContent());
		AddTest(*new TestIntegralNodeRuleNameFormat());
		AddTest(*new TestIntegralNodeUuidValidity());
		AddTest(*new TestIntegralNodeBaseType());
		AddTest(*new TestIntegralNodeStaticUuidConsistency());
		AddTest(*new TestIntegralNodeRapidClones());
		AddTest(*new TestIntegralNodePaletteCategory());
		AddTest(*new TestIntegralNodeColorConsistency());
		AddTest(*new TestIntegralNodeHeapAllocation());
	}
};

Test* GetIntegralNodeExtendedTest()
{
	static IntegralNodeExtendedTest test;
	return &test;
}
