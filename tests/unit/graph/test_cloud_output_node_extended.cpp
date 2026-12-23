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
#include <Engine/Graph/CloudOutputNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test CloudOutputNode multiple constructions
class TestCloudOutputNodeMultipleConstruction : public TestCase
{
public:
	TestCloudOutputNodeMultipleConstruction() : TestCase("CloudOutputNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			CloudOutputNode* node = new CloudOutputNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != CloudOutputNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode TYPE_ID consistency
class TestCloudOutputNodeTypeIdConsistency : public TestCase
{
public:
	TestCloudOutputNodeTypeIdConsistency() : TestCase("CloudOutputNode TYPE_ID consistency") {}

	bool Run() override
	{
		CloudOutputNode node1(nullptr);
		CloudOutputNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == CloudOutputNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode input port constant
class TestCloudOutputNodeInputPortConstant : public TestCase
{
public:
	TestCloudOutputNodeInputPortConstant() : TestCase("CloudOutputNode input port constant") {}

	bool Run() override
	{
		bool passed = (CloudOutputNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode all attribute constants
class TestCloudOutputNodeAllAttributeConstants : public TestCase
{
public:
	TestCloudOutputNodeAllAttributeConstants() : TestCase("CloudOutputNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (CloudOutputNode::ATTRIB_STORAGETYPE == 0);
		passed = passed && (CloudOutputNode::ATTRIB_STORAGEMODE == 1);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode clone type preservation
class TestCloudOutputNodeCloneTypePreservation : public TestCase
{
public:
	TestCloudOutputNodeCloneTypePreservation() : TestCase("CloudOutputNode clone type preservation") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != CloudOutputNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode color components
class TestCloudOutputNodeColorComponents : public TestCase
{
public:
	TestCloudOutputNodeColorComponents() : TestCase("CloudOutputNode color components") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode readable type content
class TestCloudOutputNodeReadableTypeContent : public TestCase
{
public:
	TestCloudOutputNodeReadableTypeContent() : TestCase("CloudOutputNode readable type content") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Cloud Output") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode rule name format
class TestCloudOutputNodeRuleNameFormat : public TestCase
{
public:
	TestCloudOutputNodeRuleNameFormat() : TestCase("CloudOutputNode rule name format") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode UUID validity
class TestCloudOutputNodeUuidValidity : public TestCase
{
public:
	TestCloudOutputNodeUuidValidity() : TestCase("CloudOutputNode UUID validity") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode base type
class TestCloudOutputNodeBaseType : public TestCase
{
public:
	TestCloudOutputNodeBaseType() : TestCase("CloudOutputNode base type") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode static UUID consistency
class TestCloudOutputNodeStaticUuidConsistency : public TestCase
{
public:
	TestCloudOutputNodeStaticUuidConsistency() : TestCase("CloudOutputNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = CloudOutputNode::Uuid();
		const char* uuid2 = CloudOutputNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode palette category
class TestCloudOutputNodePaletteCategory : public TestCase
{
public:
	TestCloudOutputNodePaletteCategory() : TestCase("CloudOutputNode palette category") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode color consistency
class TestCloudOutputNodeColorConsistency : public TestCase
{
public:
	TestCloudOutputNodeColorConsistency() : TestCase("CloudOutputNode color consistency") {}

	bool Run() override
	{
		CloudOutputNode node1(nullptr);
		CloudOutputNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test CloudOutputNode rapid clones
class TestCloudOutputNodeRapidClones : public TestCase
{
public:
	TestCloudOutputNodeRapidClones() : TestCase("CloudOutputNode rapid clones") {}

	bool Run() override
	{
		CloudOutputNode node(nullptr);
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

// Test CloudOutputNode heap allocation
class TestCloudOutputNodeHeapAllocation : public TestCase
{
public:
	TestCloudOutputNodeHeapAllocation() : TestCase("CloudOutputNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			CloudOutputNode* node = new CloudOutputNode(nullptr);
			if (node->GetType() != CloudOutputNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CloudOutputNodeExtendedTest : public Test
{
public:
	CloudOutputNodeExtendedTest() : Test("Graph::CloudOutputNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestCloudOutputNodeMultipleConstruction());
		AddTest(*new TestCloudOutputNodeTypeIdConsistency());
		AddTest(*new TestCloudOutputNodeInputPortConstant());
		AddTest(*new TestCloudOutputNodeAllAttributeConstants());
		AddTest(*new TestCloudOutputNodeCloneTypePreservation());
		AddTest(*new TestCloudOutputNodeColorComponents());
		AddTest(*new TestCloudOutputNodeReadableTypeContent());
		AddTest(*new TestCloudOutputNodeRuleNameFormat());
		AddTest(*new TestCloudOutputNodeUuidValidity());
		AddTest(*new TestCloudOutputNodeBaseType());
		AddTest(*new TestCloudOutputNodeStaticUuidConsistency());
		AddTest(*new TestCloudOutputNodePaletteCategory());
		AddTest(*new TestCloudOutputNodeColorConsistency());
		AddTest(*new TestCloudOutputNodeRapidClones());
		AddTest(*new TestCloudOutputNodeHeapAllocation());
	}
};

Test* GetCloudOutputNodeExtendedTest()
{
	static CloudOutputNodeExtendedTest test;
	return &test;
}
