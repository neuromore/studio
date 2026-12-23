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
#include <Engine/Graph/MetaInfoNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test MetaInfoNode multiple constructions
class TestMetaInfoNodeMultipleConstruction : public TestCase
{
public:
	TestMetaInfoNodeMultipleConstruction() : TestCase("MetaInfoNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			MetaInfoNode* node = new MetaInfoNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != MetaInfoNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode TYPE_ID consistency
class TestMetaInfoNodeTypeIdConsistency : public TestCase
{
public:
	TestMetaInfoNodeTypeIdConsistency() : TestCase("MetaInfoNode TYPE_ID consistency") {}

	bool Run() override
	{
		MetaInfoNode node1(nullptr);
		MetaInfoNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == MetaInfoNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode all port constants
class TestMetaInfoNodeAllPortConstants : public TestCase
{
public:
	TestMetaInfoNodeAllPortConstants() : TestCase("MetaInfoNode all port constants") {}

	bool Run() override
	{
		bool passed = (MetaInfoNode::INPUTPORT_VALUE == 0);
		passed = passed && (MetaInfoNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode num sensors
class TestMetaInfoNodeNumSensors : public TestCase
{
public:
	TestMetaInfoNodeNumSensors() : TestCase("MetaInfoNode num sensors") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		bool passed = (node.GetNumSensors() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode clone type preservation
class TestMetaInfoNodeCloneTypePreservation : public TestCase
{
public:
	TestMetaInfoNodeCloneTypePreservation() : TestCase("MetaInfoNode clone type preservation") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != MetaInfoNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode color components
class TestMetaInfoNodeColorComponents : public TestCase
{
public:
	TestMetaInfoNodeColorComponents() : TestCase("MetaInfoNode color components") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode readable type content
class TestMetaInfoNodeReadableTypeContent : public TestCase
{
public:
	TestMetaInfoNodeReadableTypeContent() : TestCase("MetaInfoNode readable type content") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Meta Info") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode rule name format
class TestMetaInfoNodeRuleNameFormat : public TestCase
{
public:
	TestMetaInfoNodeRuleNameFormat() : TestCase("MetaInfoNode rule name format") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode UUID validity
class TestMetaInfoNodeUuidValidity : public TestCase
{
public:
	TestMetaInfoNodeUuidValidity() : TestCase("MetaInfoNode UUID validity") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode base type
class TestMetaInfoNodeBaseType : public TestCase
{
public:
	TestMetaInfoNodeBaseType() : TestCase("MetaInfoNode base type") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode static UUID consistency
class TestMetaInfoNodeStaticUuidConsistency : public TestCase
{
public:
	TestMetaInfoNodeStaticUuidConsistency() : TestCase("MetaInfoNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = MetaInfoNode::Uuid();
		const char* uuid2 = MetaInfoNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode rapid clones
class TestMetaInfoNodeRapidClones : public TestCase
{
public:
	TestMetaInfoNodeRapidClones() : TestCase("MetaInfoNode rapid clones") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);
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

// Test MetaInfoNode palette category
class TestMetaInfoNodePaletteCategory : public TestCase
{
public:
	TestMetaInfoNodePaletteCategory() : TestCase("MetaInfoNode palette category") {}

	bool Run() override
	{
		MetaInfoNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode color consistency
class TestMetaInfoNodeColorConsistency : public TestCase
{
public:
	TestMetaInfoNodeColorConsistency() : TestCase("MetaInfoNode color consistency") {}

	bool Run() override
	{
		MetaInfoNode node1(nullptr);
		MetaInfoNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test MetaInfoNode heap allocation
class TestMetaInfoNodeHeapAllocation : public TestCase
{
public:
	TestMetaInfoNodeHeapAllocation() : TestCase("MetaInfoNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			MetaInfoNode* node = new MetaInfoNode(nullptr);
			if (node->GetType() != MetaInfoNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MetaInfoNodeExtendedTest : public Test
{
public:
	MetaInfoNodeExtendedTest() : Test("Graph::MetaInfoNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestMetaInfoNodeMultipleConstruction());
		AddTest(*new TestMetaInfoNodeTypeIdConsistency());
		AddTest(*new TestMetaInfoNodeAllPortConstants());
		AddTest(*new TestMetaInfoNodeNumSensors());
		AddTest(*new TestMetaInfoNodeCloneTypePreservation());
		AddTest(*new TestMetaInfoNodeColorComponents());
		AddTest(*new TestMetaInfoNodeReadableTypeContent());
		AddTest(*new TestMetaInfoNodeRuleNameFormat());
		AddTest(*new TestMetaInfoNodeUuidValidity());
		AddTest(*new TestMetaInfoNodeBaseType());
		AddTest(*new TestMetaInfoNodeStaticUuidConsistency());
		AddTest(*new TestMetaInfoNodeRapidClones());
		AddTest(*new TestMetaInfoNodePaletteCategory());
		AddTest(*new TestMetaInfoNodeColorConsistency());
		AddTest(*new TestMetaInfoNodeHeapAllocation());
	}
};

Test* GetMetaInfoNodeExtendedTest()
{
	static MetaInfoNodeExtendedTest test;
	return &test;
}
