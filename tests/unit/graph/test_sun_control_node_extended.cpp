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
#include <Engine/Graph/SunControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SunControlNode multiple constructions
class TestSunControlNodeMultipleConstruction : public TestCase
{
public:
	TestSunControlNodeMultipleConstruction() : TestCase("SunControlNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			SunControlNode* node = new SunControlNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != SunControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode TYPE_ID consistency
class TestSunControlNodeTypeIdConsistency : public TestCase
{
public:
	TestSunControlNodeTypeIdConsistency() : TestCase("SunControlNode TYPE_ID consistency") {}

	bool Run() override
	{
		SunControlNode node1(nullptr);
		SunControlNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == SunControlNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode input port constant
class TestSunControlNodeInputPortConstant : public TestCase
{
public:
	TestSunControlNodeInputPortConstant() : TestCase("SunControlNode input port constant") {}

	bool Run() override
	{
		bool passed = (SunControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode clone type preservation
class TestSunControlNodeCloneTypePreservation : public TestCase
{
public:
	TestSunControlNodeCloneTypePreservation() : TestCase("SunControlNode clone type preservation") {}

	bool Run() override
	{
		SunControlNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != SunControlNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode color components
class TestSunControlNodeColorComponents : public TestCase
{
public:
	TestSunControlNodeColorComponents() : TestCase("SunControlNode color components") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode readable type content
class TestSunControlNodeReadableTypeContent : public TestCase
{
public:
	TestSunControlNodeReadableTypeContent() : TestCase("SunControlNode readable type content") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Sun Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode rule name format
class TestSunControlNodeRuleNameFormat : public TestCase
{
public:
	TestSunControlNodeRuleNameFormat() : TestCase("SunControlNode rule name format") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode UUID validity
class TestSunControlNodeUuidValidity : public TestCase
{
public:
	TestSunControlNodeUuidValidity() : TestCase("SunControlNode UUID validity") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode base type
class TestSunControlNodeBaseType : public TestCase
{
public:
	TestSunControlNodeBaseType() : TestCase("SunControlNode base type") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode static UUID consistency
class TestSunControlNodeStaticUuidConsistency : public TestCase
{
public:
	TestSunControlNodeStaticUuidConsistency() : TestCase("SunControlNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = SunControlNode::Uuid();
		const char* uuid2 = SunControlNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode palette category
class TestSunControlNodePaletteCategory : public TestCase
{
public:
	TestSunControlNodePaletteCategory() : TestCase("SunControlNode palette category") {}

	bool Run() override
	{
		SunControlNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode color consistency
class TestSunControlNodeColorConsistency : public TestCase
{
public:
	TestSunControlNodeColorConsistency() : TestCase("SunControlNode color consistency") {}

	bool Run() override
	{
		SunControlNode node1(nullptr);
		SunControlNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode rapid clones
class TestSunControlNodeRapidClones : public TestCase
{
public:
	TestSunControlNodeRapidClones() : TestCase("SunControlNode rapid clones") {}

	bool Run() override
	{
		SunControlNode node(nullptr);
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

// Test SunControlNode heap allocation
class TestSunControlNodeHeapAllocation : public TestCase
{
public:
	TestSunControlNodeHeapAllocation() : TestCase("SunControlNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			SunControlNode* node = new SunControlNode(nullptr);
			if (node->GetType() != SunControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SunControlNode TYPE_ID value
class TestSunControlNodeTypeIdValue : public TestCase
{
public:
	TestSunControlNodeTypeIdValue() : TestCase("SunControlNode TYPE_ID value") {}

	bool Run() override
	{
		bool passed = (SunControlNode::TYPE_ID == 0x0063);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SunControlNodeExtendedTest : public Test
{
public:
	SunControlNodeExtendedTest() : Test("Graph::SunControlNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestSunControlNodeMultipleConstruction());
		AddTest(*new TestSunControlNodeTypeIdConsistency());
		AddTest(*new TestSunControlNodeInputPortConstant());
		AddTest(*new TestSunControlNodeCloneTypePreservation());
		AddTest(*new TestSunControlNodeColorComponents());
		AddTest(*new TestSunControlNodeReadableTypeContent());
		AddTest(*new TestSunControlNodeRuleNameFormat());
		AddTest(*new TestSunControlNodeUuidValidity());
		AddTest(*new TestSunControlNodeBaseType());
		AddTest(*new TestSunControlNodeStaticUuidConsistency());
		AddTest(*new TestSunControlNodePaletteCategory());
		AddTest(*new TestSunControlNodeColorConsistency());
		AddTest(*new TestSunControlNodeRapidClones());
		AddTest(*new TestSunControlNodeHeapAllocation());
		AddTest(*new TestSunControlNodeTypeIdValue());
	}
};

Test* GetSunControlNodeExtendedTest()
{
	static SunControlNodeExtendedTest test;
	return &test;
}
