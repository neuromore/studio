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
#include <Engine/Graph/OscOutputNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test OscOutputNode multiple constructions
class TestOscOutputNodeMultipleConstruction : public TestCase
{
public:
	TestOscOutputNodeMultipleConstruction() : TestCase("OscOutputNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			OscOutputNode* node = new OscOutputNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != OscOutputNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode TYPE_ID consistency
class TestOscOutputNodeTypeIdConsistency : public TestCase
{
public:
	TestOscOutputNodeTypeIdConsistency() : TestCase("OscOutputNode TYPE_ID consistency") {}

	bool Run() override
	{
		OscOutputNode node1(nullptr);
		OscOutputNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == OscOutputNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode input port constant
class TestOscOutputNodeInputPortConstant : public TestCase
{
public:
	TestOscOutputNodeInputPortConstant() : TestCase("OscOutputNode input port constant") {}

	bool Run() override
	{
		bool passed = (OscOutputNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode attribute constant
class TestOscOutputNodeAttributeConstant : public TestCase
{
public:
	TestOscOutputNodeAttributeConstant() : TestCase("OscOutputNode attribute constant") {}

	bool Run() override
	{
		bool passed = (OscOutputNode::ATTRIB_OSCADDRESS >= 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode clone type preservation
class TestOscOutputNodeCloneTypePreservation : public TestCase
{
public:
	TestOscOutputNodeCloneTypePreservation() : TestCase("OscOutputNode clone type preservation") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != OscOutputNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode color components
class TestOscOutputNodeColorComponents : public TestCase
{
public:
	TestOscOutputNodeColorComponents() : TestCase("OscOutputNode color components") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode readable type content
class TestOscOutputNodeReadableTypeContent : public TestCase
{
public:
	TestOscOutputNodeReadableTypeContent() : TestCase("OscOutputNode readable type content") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "OSC Output") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode rule name format
class TestOscOutputNodeRuleNameFormat : public TestCase
{
public:
	TestOscOutputNodeRuleNameFormat() : TestCase("OscOutputNode rule name format") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode UUID validity
class TestOscOutputNodeUuidValidity : public TestCase
{
public:
	TestOscOutputNodeUuidValidity() : TestCase("OscOutputNode UUID validity") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode base type
class TestOscOutputNodeBaseType : public TestCase
{
public:
	TestOscOutputNodeBaseType() : TestCase("OscOutputNode base type") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode static UUID consistency
class TestOscOutputNodeStaticUuidConsistency : public TestCase
{
public:
	TestOscOutputNodeStaticUuidConsistency() : TestCase("OscOutputNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = OscOutputNode::Uuid();
		const char* uuid2 = OscOutputNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode palette category
class TestOscOutputNodePaletteCategory : public TestCase
{
public:
	TestOscOutputNodePaletteCategory() : TestCase("OscOutputNode palette category") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode color consistency
class TestOscOutputNodeColorConsistency : public TestCase
{
public:
	TestOscOutputNodeColorConsistency() : TestCase("OscOutputNode color consistency") {}

	bool Run() override
	{
		OscOutputNode node1(nullptr);
		OscOutputNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test OscOutputNode rapid clones
class TestOscOutputNodeRapidClones : public TestCase
{
public:
	TestOscOutputNodeRapidClones() : TestCase("OscOutputNode rapid clones") {}

	bool Run() override
	{
		OscOutputNode node(nullptr);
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

// Test OscOutputNode heap allocation
class TestOscOutputNodeHeapAllocation : public TestCase
{
public:
	TestOscOutputNodeHeapAllocation() : TestCase("OscOutputNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			OscOutputNode* node = new OscOutputNode(nullptr);
			if (node->GetType() != OscOutputNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class OscOutputNodeExtendedTest : public Test
{
public:
	OscOutputNodeExtendedTest() : Test("Graph::OscOutputNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestOscOutputNodeMultipleConstruction());
		AddTest(*new TestOscOutputNodeTypeIdConsistency());
		AddTest(*new TestOscOutputNodeInputPortConstant());
		AddTest(*new TestOscOutputNodeAttributeConstant());
		AddTest(*new TestOscOutputNodeCloneTypePreservation());
		AddTest(*new TestOscOutputNodeColorComponents());
		AddTest(*new TestOscOutputNodeReadableTypeContent());
		AddTest(*new TestOscOutputNodeRuleNameFormat());
		AddTest(*new TestOscOutputNodeUuidValidity());
		AddTest(*new TestOscOutputNodeBaseType());
		AddTest(*new TestOscOutputNodeStaticUuidConsistency());
		AddTest(*new TestOscOutputNodePaletteCategory());
		AddTest(*new TestOscOutputNodeColorConsistency());
		AddTest(*new TestOscOutputNodeRapidClones());
		AddTest(*new TestOscOutputNodeHeapAllocation());
	}
};

Test* GetOscOutputNodeExtendedTest()
{
	static OscOutputNodeExtendedTest test;
	return &test;
}
