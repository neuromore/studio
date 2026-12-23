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
#include <Engine/Graph/FogControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FogControlNode multiple constructions
class TestFogControlNodeMultipleConstruction : public TestCase
{
public:
	TestFogControlNodeMultipleConstruction() : TestCase("FogControlNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			FogControlNode* node = new FogControlNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != FogControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode TYPE_ID consistency
class TestFogControlNodeTypeIdConsistency : public TestCase
{
public:
	TestFogControlNodeTypeIdConsistency() : TestCase("FogControlNode TYPE_ID consistency") {}

	bool Run() override
	{
		FogControlNode node1(nullptr);
		FogControlNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == FogControlNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode input port constant
class TestFogControlNodeInputPortConstant : public TestCase
{
public:
	TestFogControlNodeInputPortConstant() : TestCase("FogControlNode input port constant") {}

	bool Run() override
	{
		bool passed = (FogControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode clone type preservation
class TestFogControlNodeCloneTypePreservation : public TestCase
{
public:
	TestFogControlNodeCloneTypePreservation() : TestCase("FogControlNode clone type preservation") {}

	bool Run() override
	{
		FogControlNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != FogControlNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode color components
class TestFogControlNodeColorComponents : public TestCase
{
public:
	TestFogControlNodeColorComponents() : TestCase("FogControlNode color components") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode readable type content
class TestFogControlNodeReadableTypeContent : public TestCase
{
public:
	TestFogControlNodeReadableTypeContent() : TestCase("FogControlNode readable type content") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Fog Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode rule name format
class TestFogControlNodeRuleNameFormat : public TestCase
{
public:
	TestFogControlNodeRuleNameFormat() : TestCase("FogControlNode rule name format") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode UUID validity
class TestFogControlNodeUuidValidity : public TestCase
{
public:
	TestFogControlNodeUuidValidity() : TestCase("FogControlNode UUID validity") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode base type
class TestFogControlNodeBaseType : public TestCase
{
public:
	TestFogControlNodeBaseType() : TestCase("FogControlNode base type") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode static UUID consistency
class TestFogControlNodeStaticUuidConsistency : public TestCase
{
public:
	TestFogControlNodeStaticUuidConsistency() : TestCase("FogControlNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = FogControlNode::Uuid();
		const char* uuid2 = FogControlNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode palette category
class TestFogControlNodePaletteCategory : public TestCase
{
public:
	TestFogControlNodePaletteCategory() : TestCase("FogControlNode palette category") {}

	bool Run() override
	{
		FogControlNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode color consistency
class TestFogControlNodeColorConsistency : public TestCase
{
public:
	TestFogControlNodeColorConsistency() : TestCase("FogControlNode color consistency") {}

	bool Run() override
	{
		FogControlNode node1(nullptr);
		FogControlNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode rapid clones
class TestFogControlNodeRapidClones : public TestCase
{
public:
	TestFogControlNodeRapidClones() : TestCase("FogControlNode rapid clones") {}

	bool Run() override
	{
		FogControlNode node(nullptr);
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

// Test FogControlNode heap allocation
class TestFogControlNodeHeapAllocation : public TestCase
{
public:
	TestFogControlNodeHeapAllocation() : TestCase("FogControlNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			FogControlNode* node = new FogControlNode(nullptr);
			if (node->GetType() != FogControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test FogControlNode TYPE_ID value
class TestFogControlNodeTypeIdValue : public TestCase
{
public:
	TestFogControlNodeTypeIdValue() : TestCase("FogControlNode TYPE_ID value") {}

	bool Run() override
	{
		bool passed = (FogControlNode::TYPE_ID == 0x0066);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FogControlNodeExtendedTest : public Test
{
public:
	FogControlNodeExtendedTest() : Test("Graph::FogControlNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestFogControlNodeMultipleConstruction());
		AddTest(*new TestFogControlNodeTypeIdConsistency());
		AddTest(*new TestFogControlNodeInputPortConstant());
		AddTest(*new TestFogControlNodeCloneTypePreservation());
		AddTest(*new TestFogControlNodeColorComponents());
		AddTest(*new TestFogControlNodeReadableTypeContent());
		AddTest(*new TestFogControlNodeRuleNameFormat());
		AddTest(*new TestFogControlNodeUuidValidity());
		AddTest(*new TestFogControlNodeBaseType());
		AddTest(*new TestFogControlNodeStaticUuidConsistency());
		AddTest(*new TestFogControlNodePaletteCategory());
		AddTest(*new TestFogControlNodeColorConsistency());
		AddTest(*new TestFogControlNodeRapidClones());
		AddTest(*new TestFogControlNodeHeapAllocation());
		AddTest(*new TestFogControlNodeTypeIdValue());
	}
};

Test* GetFogControlNodeExtendedTest()
{
	static FogControlNodeExtendedTest test;
	return &test;
}
