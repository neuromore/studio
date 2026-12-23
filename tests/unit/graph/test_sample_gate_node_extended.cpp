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
#include <Engine/Graph/SampleGateNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SampleGateNode multiple constructions
class TestSampleGateNodeMultipleConstruction : public TestCase
{
public:
	TestSampleGateNodeMultipleConstruction() : TestCase("SampleGateNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			SampleGateNode* node = new SampleGateNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != SampleGateNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode TYPE_ID consistency
class TestSampleGateNodeTypeIdConsistency : public TestCase
{
public:
	TestSampleGateNodeTypeIdConsistency() : TestCase("SampleGateNode TYPE_ID consistency") {}

	bool Run() override
	{
		SampleGateNode node1(nullptr);
		SampleGateNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == SampleGateNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode all port constants
class TestSampleGateNodeAllPortConstants : public TestCase
{
public:
	TestSampleGateNodeAllPortConstants() : TestCase("SampleGateNode all port constants") {}

	bool Run() override
	{
		bool passed = (SampleGateNode::INPUTPORT_VALUE == 0);
		passed = passed && (SampleGateNode::INPUTPORT_CONTROL == 1);
		passed = passed && (SampleGateNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode all state constants
class TestSampleGateNodeAllStateConstants : public TestCase
{
public:
	TestSampleGateNodeAllStateConstants() : TestCase("SampleGateNode all state constants") {}

	bool Run() override
	{
		bool passed = (SampleGateNode::STATE_CLOSED == 0);
		passed = passed && (SampleGateNode::STATE_OPEN == 1);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode attribute constant
class TestSampleGateNodeAttributeConstant : public TestCase
{
public:
	TestSampleGateNodeAttributeConstant() : TestCase("SampleGateNode attribute constant") {}

	bool Run() override
	{
		bool passed = (SampleGateNode::ATTRIB_DEFAULTSTATE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode clone type preservation
class TestSampleGateNodeCloneTypePreservation : public TestCase
{
public:
	TestSampleGateNodeCloneTypePreservation() : TestCase("SampleGateNode clone type preservation") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != SampleGateNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode color components
class TestSampleGateNodeColorComponents : public TestCase
{
public:
	TestSampleGateNodeColorComponents() : TestCase("SampleGateNode color components") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode readable type content
class TestSampleGateNodeReadableTypeContent : public TestCase
{
public:
	TestSampleGateNodeReadableTypeContent() : TestCase("SampleGateNode readable type content") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Sample Gate") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode rule name format
class TestSampleGateNodeRuleNameFormat : public TestCase
{
public:
	TestSampleGateNodeRuleNameFormat() : TestCase("SampleGateNode rule name format") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode UUID validity
class TestSampleGateNodeUuidValidity : public TestCase
{
public:
	TestSampleGateNodeUuidValidity() : TestCase("SampleGateNode UUID validity") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode base type
class TestSampleGateNodeBaseType : public TestCase
{
public:
	TestSampleGateNodeBaseType() : TestCase("SampleGateNode base type") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode static UUID consistency
class TestSampleGateNodeStaticUuidConsistency : public TestCase
{
public:
	TestSampleGateNodeStaticUuidConsistency() : TestCase("SampleGateNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = SampleGateNode::Uuid();
		const char* uuid2 = SampleGateNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode palette category
class TestSampleGateNodePaletteCategory : public TestCase
{
public:
	TestSampleGateNodePaletteCategory() : TestCase("SampleGateNode palette category") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode color consistency
class TestSampleGateNodeColorConsistency : public TestCase
{
public:
	TestSampleGateNodeColorConsistency() : TestCase("SampleGateNode color consistency") {}

	bool Run() override
	{
		SampleGateNode node1(nullptr);
		SampleGateNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test SampleGateNode rapid clones
class TestSampleGateNodeRapidClones : public TestCase
{
public:
	TestSampleGateNodeRapidClones() : TestCase("SampleGateNode rapid clones") {}

	bool Run() override
	{
		SampleGateNode node(nullptr);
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
class SampleGateNodeExtendedTest : public Test
{
public:
	SampleGateNodeExtendedTest() : Test("Graph::SampleGateNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestSampleGateNodeMultipleConstruction());
		AddTest(*new TestSampleGateNodeTypeIdConsistency());
		AddTest(*new TestSampleGateNodeAllPortConstants());
		AddTest(*new TestSampleGateNodeAllStateConstants());
		AddTest(*new TestSampleGateNodeAttributeConstant());
		AddTest(*new TestSampleGateNodeCloneTypePreservation());
		AddTest(*new TestSampleGateNodeColorComponents());
		AddTest(*new TestSampleGateNodeReadableTypeContent());
		AddTest(*new TestSampleGateNodeRuleNameFormat());
		AddTest(*new TestSampleGateNodeUuidValidity());
		AddTest(*new TestSampleGateNodeBaseType());
		AddTest(*new TestSampleGateNodeStaticUuidConsistency());
		AddTest(*new TestSampleGateNodePaletteCategory());
		AddTest(*new TestSampleGateNodeColorConsistency());
		AddTest(*new TestSampleGateNodeRapidClones());
	}
};

Test* GetSampleGateNodeExtendedTest()
{
	static SampleGateNodeExtendedTest test;
	return &test;
}
