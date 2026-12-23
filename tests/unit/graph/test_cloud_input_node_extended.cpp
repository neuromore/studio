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
#include <Engine/Graph/CloudInputNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test CloudInputNode multiple constructions
class TestCloudInputNodeMultipleConstruction : public TestCase
{
public:
	TestCloudInputNodeMultipleConstruction() : TestCase("CloudInputNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			CloudInputNode* node = new CloudInputNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != CloudInputNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode TYPE_ID consistency
class TestCloudInputNodeTypeIdConsistency : public TestCase
{
public:
	TestCloudInputNodeTypeIdConsistency() : TestCase("CloudInputNode TYPE_ID consistency") {}

	bool Run() override
	{
		CloudInputNode node1(nullptr);
		CloudInputNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == CloudInputNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode output port constant
class TestCloudInputNodeOutputPortConstant : public TestCase
{
public:
	TestCloudInputNodeOutputPortConstant() : TestCase("CloudInputNode output port constant") {}

	bool Run() override
	{
		bool passed = (CloudInputNode::OUTPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode attribute ordering
class TestCloudInputNodeAttributeOrdering : public TestCase
{
public:
	TestCloudInputNodeAttributeOrdering() : TestCase("CloudInputNode attribute ordering") {}

	bool Run() override
	{
		bool passed = (CloudInputNode::ATTRIB_STORAGETYPE > CloudInputNode::ATTRIB_SAMPLERATE);
		passed = passed && (CloudInputNode::ATTRIB_SAMPLERATE > CloudInputNode::ATTRIB_DEFAULTVALUE);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode clone type preservation
class TestCloudInputNodeCloneTypePreservation : public TestCase
{
public:
	TestCloudInputNodeCloneTypePreservation() : TestCase("CloudInputNode clone type preservation") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != CloudInputNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode color components
class TestCloudInputNodeColorComponents : public TestCase
{
public:
	TestCloudInputNodeColorComponents() : TestCase("CloudInputNode color components") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode readable type content
class TestCloudInputNodeReadableTypeContent : public TestCase
{
public:
	TestCloudInputNodeReadableTypeContent() : TestCase("CloudInputNode readable type content") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Cloud Input") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode rule name format
class TestCloudInputNodeRuleNameFormat : public TestCase
{
public:
	TestCloudInputNodeRuleNameFormat() : TestCase("CloudInputNode rule name format") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode UUID validity
class TestCloudInputNodeUuidValidity : public TestCase
{
public:
	TestCloudInputNodeUuidValidity() : TestCase("CloudInputNode UUID validity") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode base type
class TestCloudInputNodeBaseType : public TestCase
{
public:
	TestCloudInputNodeBaseType() : TestCase("CloudInputNode base type") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode static UUID consistency
class TestCloudInputNodeStaticUuidConsistency : public TestCase
{
public:
	TestCloudInputNodeStaticUuidConsistency() : TestCase("CloudInputNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = CloudInputNode::Uuid();
		const char* uuid2 = CloudInputNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode palette category
class TestCloudInputNodePaletteCategory : public TestCase
{
public:
	TestCloudInputNodePaletteCategory() : TestCase("CloudInputNode palette category") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode color consistency
class TestCloudInputNodeColorConsistency : public TestCase
{
public:
	TestCloudInputNodeColorConsistency() : TestCase("CloudInputNode color consistency") {}

	bool Run() override
	{
		CloudInputNode node1(nullptr);
		CloudInputNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test CloudInputNode rapid clones
class TestCloudInputNodeRapidClones : public TestCase
{
public:
	TestCloudInputNodeRapidClones() : TestCase("CloudInputNode rapid clones") {}

	bool Run() override
	{
		CloudInputNode node(nullptr);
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

// Test CloudInputNode heap allocation
class TestCloudInputNodeHeapAllocation : public TestCase
{
public:
	TestCloudInputNodeHeapAllocation() : TestCase("CloudInputNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			CloudInputNode* node = new CloudInputNode(nullptr);
			if (node->GetType() != CloudInputNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CloudInputNodeExtendedTest : public Test
{
public:
	CloudInputNodeExtendedTest() : Test("Graph::CloudInputNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestCloudInputNodeMultipleConstruction());
		AddTest(*new TestCloudInputNodeTypeIdConsistency());
		AddTest(*new TestCloudInputNodeOutputPortConstant());
		AddTest(*new TestCloudInputNodeAttributeOrdering());
		AddTest(*new TestCloudInputNodeCloneTypePreservation());
		AddTest(*new TestCloudInputNodeColorComponents());
		AddTest(*new TestCloudInputNodeReadableTypeContent());
		AddTest(*new TestCloudInputNodeRuleNameFormat());
		AddTest(*new TestCloudInputNodeUuidValidity());
		AddTest(*new TestCloudInputNodeBaseType());
		AddTest(*new TestCloudInputNodeStaticUuidConsistency());
		AddTest(*new TestCloudInputNodePaletteCategory());
		AddTest(*new TestCloudInputNodeColorConsistency());
		AddTest(*new TestCloudInputNodeRapidClones());
		AddTest(*new TestCloudInputNodeHeapAllocation());
	}
};

Test* GetCloudInputNodeExtendedTest()
{
	static CloudInputNodeExtendedTest test;
	return &test;
}
