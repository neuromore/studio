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
#include <Engine/Graph/RenameNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test RenameNode multiple constructions
class TestRenameNodeMultipleConstruction : public TestCase
{
public:
	TestRenameNodeMultipleConstruction() : TestCase("RenameNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			RenameNode* node = new RenameNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != RenameNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode TYPE_ID consistency
class TestRenameNodeTypeIdConsistency : public TestCase
{
public:
	TestRenameNodeTypeIdConsistency() : TestCase("RenameNode TYPE_ID consistency") {}

	bool Run() override
	{
		RenameNode node1(nullptr);
		RenameNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == RenameNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode all port constants
class TestRenameNodeAllPortConstants : public TestCase
{
public:
	TestRenameNodeAllPortConstants() : TestCase("RenameNode all port constants") {}

	bool Run() override
	{
		bool passed = (RenameNode::OUTPUTPORT == 0);
		passed = passed && (RenameNode::INPUTPORT == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode all attribute constants
class TestRenameNodeAllAttributeConstants : public TestCase
{
public:
	TestRenameNodeAllAttributeConstants() : TestCase("RenameNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (RenameNode::ATTRIB_CHANNELNAMES == 0);
		passed = passed && (RenameNode::ATTRIB_MODE == 1);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode all mode constants
class TestRenameNodeAllModeConstants : public TestCase
{
public:
	TestRenameNodeAllModeConstants() : TestCase("RenameNode all mode constants") {}

	bool Run() override
	{
		bool passed = (RenameNode::MODE_RENAME == 0);
		passed = passed && (RenameNode::MODE_PREFIX == 1);
		passed = passed && (RenameNode::MODE_POSTFIX == 2);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode clone type preservation
class TestRenameNodeCloneTypePreservation : public TestCase
{
public:
	TestRenameNodeCloneTypePreservation() : TestCase("RenameNode clone type preservation") {}

	bool Run() override
	{
		RenameNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != RenameNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode color components
class TestRenameNodeColorComponents : public TestCase
{
public:
	TestRenameNodeColorComponents() : TestCase("RenameNode color components") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode readable type content
class TestRenameNodeReadableTypeContent : public TestCase
{
public:
	TestRenameNodeReadableTypeContent() : TestCase("RenameNode readable type content") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Rename") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode rule name format
class TestRenameNodeRuleNameFormat : public TestCase
{
public:
	TestRenameNodeRuleNameFormat() : TestCase("RenameNode rule name format") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode UUID validity
class TestRenameNodeUuidValidity : public TestCase
{
public:
	TestRenameNodeUuidValidity() : TestCase("RenameNode UUID validity") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode base type
class TestRenameNodeBaseType : public TestCase
{
public:
	TestRenameNodeBaseType() : TestCase("RenameNode base type") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode static UUID consistency
class TestRenameNodeStaticUuidConsistency : public TestCase
{
public:
	TestRenameNodeStaticUuidConsistency() : TestCase("RenameNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = RenameNode::Uuid();
		const char* uuid2 = RenameNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode palette category
class TestRenameNodePaletteCategory : public TestCase
{
public:
	TestRenameNodePaletteCategory() : TestCase("RenameNode palette category") {}

	bool Run() override
	{
		RenameNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode color consistency
class TestRenameNodeColorConsistency : public TestCase
{
public:
	TestRenameNodeColorConsistency() : TestCase("RenameNode color consistency") {}

	bool Run() override
	{
		RenameNode node1(nullptr);
		RenameNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test RenameNode rapid clones
class TestRenameNodeRapidClones : public TestCase
{
public:
	TestRenameNodeRapidClones() : TestCase("RenameNode rapid clones") {}

	bool Run() override
	{
		RenameNode node(nullptr);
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

// Main test class
class RenameNodeExtendedTest : public Test
{
public:
	RenameNodeExtendedTest() : Test("Graph::RenameNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestRenameNodeMultipleConstruction());
		AddTest(*new TestRenameNodeTypeIdConsistency());
		AddTest(*new TestRenameNodeAllPortConstants());
		AddTest(*new TestRenameNodeAllAttributeConstants());
		AddTest(*new TestRenameNodeAllModeConstants());
		AddTest(*new TestRenameNodeCloneTypePreservation());
		AddTest(*new TestRenameNodeColorComponents());
		AddTest(*new TestRenameNodeReadableTypeContent());
		AddTest(*new TestRenameNodeRuleNameFormat());
		AddTest(*new TestRenameNodeUuidValidity());
		AddTest(*new TestRenameNodeBaseType());
		AddTest(*new TestRenameNodeStaticUuidConsistency());
		AddTest(*new TestRenameNodePaletteCategory());
		AddTest(*new TestRenameNodeColorConsistency());
		AddTest(*new TestRenameNodeRapidClones());
	}
};

Test* GetRenameNodeExtendedTest()
{
	static RenameNodeExtendedTest test;
	return &test;
}
