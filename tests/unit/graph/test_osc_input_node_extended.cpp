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
#include <Engine/Graph/OscInputNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test OscInputNode multiple constructions
class TestOscInputNodeMultipleConstruction : public TestCase
{
public:
	TestOscInputNodeMultipleConstruction() : TestCase("OscInputNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			OscInputNode* node = new OscInputNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != OscInputNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode TYPE_ID consistency
class TestOscInputNodeTypeIdConsistency : public TestCase
{
public:
	TestOscInputNodeTypeIdConsistency() : TestCase("OscInputNode TYPE_ID consistency") {}

	bool Run() override
	{
		OscInputNode node1(nullptr);
		OscInputNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == OscInputNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode output port constant
class TestOscInputNodeOutputPortConstant : public TestCase
{
public:
	TestOscInputNodeOutputPortConstant() : TestCase("OscInputNode output port constant") {}

	bool Run() override
	{
		bool passed = (OscInputNode::OUTPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode attribute ordering
class TestOscInputNodeAttributeOrdering : public TestCase
{
public:
	TestOscInputNodeAttributeOrdering() : TestCase("OscInputNode attribute ordering") {}

	bool Run() override
	{
		bool passed = (OscInputNode::ATTRIB_SAMPLERATE > OscInputNode::ATTRIB_OSCADDRESS);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode clone type preservation
class TestOscInputNodeCloneTypePreservation : public TestCase
{
public:
	TestOscInputNodeCloneTypePreservation() : TestCase("OscInputNode clone type preservation") {}

	bool Run() override
	{
		OscInputNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != OscInputNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode color components
class TestOscInputNodeColorComponents : public TestCase
{
public:
	TestOscInputNodeColorComponents() : TestCase("OscInputNode color components") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode readable type content
class TestOscInputNodeReadableTypeContent : public TestCase
{
public:
	TestOscInputNodeReadableTypeContent() : TestCase("OscInputNode readable type content") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "OSC Input") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode rule name format
class TestOscInputNodeRuleNameFormat : public TestCase
{
public:
	TestOscInputNodeRuleNameFormat() : TestCase("OscInputNode rule name format") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode UUID validity
class TestOscInputNodeUuidValidity : public TestCase
{
public:
	TestOscInputNodeUuidValidity() : TestCase("OscInputNode UUID validity") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode base type
class TestOscInputNodeBaseType : public TestCase
{
public:
	TestOscInputNodeBaseType() : TestCase("OscInputNode base type") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode static UUID consistency
class TestOscInputNodeStaticUuidConsistency : public TestCase
{
public:
	TestOscInputNodeStaticUuidConsistency() : TestCase("OscInputNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = OscInputNode::Uuid();
		const char* uuid2 = OscInputNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode palette category
class TestOscInputNodePaletteCategory : public TestCase
{
public:
	TestOscInputNodePaletteCategory() : TestCase("OscInputNode palette category") {}

	bool Run() override
	{
		OscInputNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode color consistency
class TestOscInputNodeColorConsistency : public TestCase
{
public:
	TestOscInputNodeColorConsistency() : TestCase("OscInputNode color consistency") {}

	bool Run() override
	{
		OscInputNode node1(nullptr);
		OscInputNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test OscInputNode rapid clones
class TestOscInputNodeRapidClones : public TestCase
{
public:
	TestOscInputNodeRapidClones() : TestCase("OscInputNode rapid clones") {}

	bool Run() override
	{
		OscInputNode node(nullptr);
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

// Test OscInputNode heap allocation
class TestOscInputNodeHeapAllocation : public TestCase
{
public:
	TestOscInputNodeHeapAllocation() : TestCase("OscInputNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			OscInputNode* node = new OscInputNode(nullptr);
			if (node->GetType() != OscInputNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class OscInputNodeExtendedTest : public Test
{
public:
	OscInputNodeExtendedTest() : Test("Graph::OscInputNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestOscInputNodeMultipleConstruction());
		AddTest(*new TestOscInputNodeTypeIdConsistency());
		AddTest(*new TestOscInputNodeOutputPortConstant());
		AddTest(*new TestOscInputNodeAttributeOrdering());
		AddTest(*new TestOscInputNodeCloneTypePreservation());
		AddTest(*new TestOscInputNodeColorComponents());
		AddTest(*new TestOscInputNodeReadableTypeContent());
		AddTest(*new TestOscInputNodeRuleNameFormat());
		AddTest(*new TestOscInputNodeUuidValidity());
		AddTest(*new TestOscInputNodeBaseType());
		AddTest(*new TestOscInputNodeStaticUuidConsistency());
		AddTest(*new TestOscInputNodePaletteCategory());
		AddTest(*new TestOscInputNodeColorConsistency());
		AddTest(*new TestOscInputNodeRapidClones());
		AddTest(*new TestOscInputNodeHeapAllocation());
	}
};

Test* GetOscInputNodeExtendedTest()
{
	static OscInputNodeExtendedTest test;
	return &test;
}
