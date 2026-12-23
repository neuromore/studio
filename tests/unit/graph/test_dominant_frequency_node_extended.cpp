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
#include <Engine/Graph/DominantFrequencyNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test DominantFrequencyNode multiple constructions
class TestDominantFrequencyNodeMultipleConstruction : public TestCase
{
public:
	TestDominantFrequencyNodeMultipleConstruction() : TestCase("DominantFrequencyNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			DominantFrequencyNode* node = new DominantFrequencyNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != DominantFrequencyNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode TYPE_ID consistency
class TestDominantFrequencyNodeTypeIdConsistency : public TestCase
{
public:
	TestDominantFrequencyNodeTypeIdConsistency() : TestCase("DominantFrequencyNode TYPE_ID consistency") {}

	bool Run() override
	{
		DominantFrequencyNode node1(nullptr);
		DominantFrequencyNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == DominantFrequencyNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode all attribute constants
class TestDominantFrequencyNodeAllAttributeConstants : public TestCase
{
public:
	TestDominantFrequencyNodeAllAttributeConstants() : TestCase("DominantFrequencyNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (DominantFrequencyNode::ATTRIB_PRESET == 0);
		passed = passed && (DominantFrequencyNode::ATTRIB_MINFREQ == 1);
		passed = passed && (DominantFrequencyNode::ATTRIB_MAXFREQ == 2);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode all port constants
class TestDominantFrequencyNodeAllPortConstants : public TestCase
{
public:
	TestDominantFrequencyNodeAllPortConstants() : TestCase("DominantFrequencyNode all port constants") {}

	bool Run() override
	{
		bool passed = (DominantFrequencyNode::INPUTPORT_SPECTRUM == 0);
		passed = passed && (DominantFrequencyNode::OUTPUTPORT_CHANNEL == 0);
		passed = passed && (DominantFrequencyNode::PORTID_INPUT_SPECTRUM == 0);
		passed = passed && (DominantFrequencyNode::PORTID_OUTPUT_CHANNEL == 1);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode clone type preservation
class TestDominantFrequencyNodeCloneTypePreservation : public TestCase
{
public:
	TestDominantFrequencyNodeCloneTypePreservation() : TestCase("DominantFrequencyNode clone type preservation") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != DominantFrequencyNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode color components
class TestDominantFrequencyNodeColorComponents : public TestCase
{
public:
	TestDominantFrequencyNodeColorComponents() : TestCase("DominantFrequencyNode color components") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode readable type content
class TestDominantFrequencyNodeReadableTypeContent : public TestCase
{
public:
	TestDominantFrequencyNodeReadableTypeContent() : TestCase("DominantFrequencyNode readable type content") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Dominant Frequency") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode rule name format
class TestDominantFrequencyNodeRuleNameFormat : public TestCase
{
public:
	TestDominantFrequencyNodeRuleNameFormat() : TestCase("DominantFrequencyNode rule name format") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode UUID validity
class TestDominantFrequencyNodeUuidValidity : public TestCase
{
public:
	TestDominantFrequencyNodeUuidValidity() : TestCase("DominantFrequencyNode UUID validity") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode base type
class TestDominantFrequencyNodeBaseType : public TestCase
{
public:
	TestDominantFrequencyNodeBaseType() : TestCase("DominantFrequencyNode base type") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode static UUID consistency
class TestDominantFrequencyNodeStaticUuidConsistency : public TestCase
{
public:
	TestDominantFrequencyNodeStaticUuidConsistency() : TestCase("DominantFrequencyNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = DominantFrequencyNode::Uuid();
		const char* uuid2 = DominantFrequencyNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode palette category
class TestDominantFrequencyNodePaletteCategory : public TestCase
{
public:
	TestDominantFrequencyNodePaletteCategory() : TestCase("DominantFrequencyNode palette category") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode color consistency
class TestDominantFrequencyNodeColorConsistency : public TestCase
{
public:
	TestDominantFrequencyNodeColorConsistency() : TestCase("DominantFrequencyNode color consistency") {}

	bool Run() override
	{
		DominantFrequencyNode node1(nullptr);
		DominantFrequencyNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test DominantFrequencyNode rapid clones
class TestDominantFrequencyNodeRapidClones : public TestCase
{
public:
	TestDominantFrequencyNodeRapidClones() : TestCase("DominantFrequencyNode rapid clones") {}

	bool Run() override
	{
		DominantFrequencyNode node(nullptr);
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

// Test DominantFrequencyNode heap allocation
class TestDominantFrequencyNodeHeapAllocation : public TestCase
{
public:
	TestDominantFrequencyNodeHeapAllocation() : TestCase("DominantFrequencyNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			DominantFrequencyNode* node = new DominantFrequencyNode(nullptr);
			if (node->GetType() != DominantFrequencyNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class DominantFrequencyNodeExtendedTest : public Test
{
public:
	DominantFrequencyNodeExtendedTest() : Test("Graph::DominantFrequencyNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestDominantFrequencyNodeMultipleConstruction());
		AddTest(*new TestDominantFrequencyNodeTypeIdConsistency());
		AddTest(*new TestDominantFrequencyNodeAllAttributeConstants());
		AddTest(*new TestDominantFrequencyNodeAllPortConstants());
		AddTest(*new TestDominantFrequencyNodeCloneTypePreservation());
		AddTest(*new TestDominantFrequencyNodeColorComponents());
		AddTest(*new TestDominantFrequencyNodeReadableTypeContent());
		AddTest(*new TestDominantFrequencyNodeRuleNameFormat());
		AddTest(*new TestDominantFrequencyNodeUuidValidity());
		AddTest(*new TestDominantFrequencyNodeBaseType());
		AddTest(*new TestDominantFrequencyNodeStaticUuidConsistency());
		AddTest(*new TestDominantFrequencyNodePaletteCategory());
		AddTest(*new TestDominantFrequencyNodeColorConsistency());
		AddTest(*new TestDominantFrequencyNodeRapidClones());
		AddTest(*new TestDominantFrequencyNodeHeapAllocation());
	}
};

Test* GetDominantFrequencyNodeExtendedTest()
{
	static DominantFrequencyNodeExtendedTest test;
	return &test;
}
