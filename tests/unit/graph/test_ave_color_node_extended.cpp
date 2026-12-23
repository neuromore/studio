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
#include <Engine/Graph/AVEColorNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test AVEColorNode multiple constructions
class TestAVEColorNodeMultipleConstruction : public TestCase
{
public:
	TestAVEColorNodeMultipleConstruction() : TestCase("AVEColorNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			AVEColorNode* node = new AVEColorNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != AVEColorNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode TYPE_ID consistency
class TestAVEColorNodeTypeIdConsistency : public TestCase
{
public:
	TestAVEColorNodeTypeIdConsistency() : TestCase("AVEColorNode TYPE_ID consistency") {}

	bool Run() override
	{
		AVEColorNode node1(nullptr);
		AVEColorNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == AVEColorNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode all input port constants
class TestAVEColorNodeAllInputPortConstants : public TestCase
{
public:
	TestAVEColorNodeAllInputPortConstants() : TestCase("AVEColorNode all input port constants") {}

	bool Run() override
	{
		bool passed = (AVEColorNode::INPUTPORT_RED == 0);
		passed = passed && (AVEColorNode::INPUTPORT_GREEN == 1);
		passed = passed && (AVEColorNode::INPUTPORT_BLUE == 2);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode attribute constant
class TestAVEColorNodeAttributeConstant : public TestCase
{
public:
	TestAVEColorNodeAttributeConstant() : TestCase("AVEColorNode attribute constant") {}

	bool Run() override
	{
		bool passed = (AVEColorNode::ATTRIB_OUTPUTTYPE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode clone type preservation
class TestAVEColorNodeCloneTypePreservation : public TestCase
{
public:
	TestAVEColorNodeCloneTypePreservation() : TestCase("AVEColorNode clone type preservation") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != AVEColorNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode color components
class TestAVEColorNodeColorComponents : public TestCase
{
public:
	TestAVEColorNodeColorComponents() : TestCase("AVEColorNode color components") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode readable type content
class TestAVEColorNodeReadableTypeContent : public TestCase
{
public:
	TestAVEColorNodeReadableTypeContent() : TestCase("AVEColorNode readable type content") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "AVE Color") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode rule name format
class TestAVEColorNodeRuleNameFormat : public TestCase
{
public:
	TestAVEColorNodeRuleNameFormat() : TestCase("AVEColorNode rule name format") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode UUID validity
class TestAVEColorNodeUuidValidity : public TestCase
{
public:
	TestAVEColorNodeUuidValidity() : TestCase("AVEColorNode UUID validity") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode base type
class TestAVEColorNodeBaseType : public TestCase
{
public:
	TestAVEColorNodeBaseType() : TestCase("AVEColorNode base type") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode static UUID consistency
class TestAVEColorNodeStaticUuidConsistency : public TestCase
{
public:
	TestAVEColorNodeStaticUuidConsistency() : TestCase("AVEColorNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = AVEColorNode::Uuid();
		const char* uuid2 = AVEColorNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode palette category
class TestAVEColorNodePaletteCategory : public TestCase
{
public:
	TestAVEColorNodePaletteCategory() : TestCase("AVEColorNode palette category") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode color consistency
class TestAVEColorNodeColorConsistency : public TestCase
{
public:
	TestAVEColorNodeColorConsistency() : TestCase("AVEColorNode color consistency") {}

	bool Run() override
	{
		AVEColorNode node1(nullptr);
		AVEColorNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test AVEColorNode rapid clones
class TestAVEColorNodeRapidClones : public TestCase
{
public:
	TestAVEColorNodeRapidClones() : TestCase("AVEColorNode rapid clones") {}

	bool Run() override
	{
		AVEColorNode node(nullptr);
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

// Test AVEColorNode heap allocation
class TestAVEColorNodeHeapAllocation : public TestCase
{
public:
	TestAVEColorNodeHeapAllocation() : TestCase("AVEColorNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			AVEColorNode* node = new AVEColorNode(nullptr);
			if (node->GetType() != AVEColorNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AVEColorNodeExtendedTest : public Test
{
public:
	AVEColorNodeExtendedTest() : Test("Graph::AVEColorNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestAVEColorNodeMultipleConstruction());
		AddTest(*new TestAVEColorNodeTypeIdConsistency());
		AddTest(*new TestAVEColorNodeAllInputPortConstants());
		AddTest(*new TestAVEColorNodeAttributeConstant());
		AddTest(*new TestAVEColorNodeCloneTypePreservation());
		AddTest(*new TestAVEColorNodeColorComponents());
		AddTest(*new TestAVEColorNodeReadableTypeContent());
		AddTest(*new TestAVEColorNodeRuleNameFormat());
		AddTest(*new TestAVEColorNodeUuidValidity());
		AddTest(*new TestAVEColorNodeBaseType());
		AddTest(*new TestAVEColorNodeStaticUuidConsistency());
		AddTest(*new TestAVEColorNodePaletteCategory());
		AddTest(*new TestAVEColorNodeColorConsistency());
		AddTest(*new TestAVEColorNodeRapidClones());
		AddTest(*new TestAVEColorNodeHeapAllocation());
	}
};

Test* GetAVEColorNodeExtendedTest()
{
	static AVEColorNodeExtendedTest test;
	return &test;
}
