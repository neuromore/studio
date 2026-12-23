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
#include <Engine/Graph/CloudsControlNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test CloudsControlNode multiple constructions
class TestCloudsControlNodeMultipleConstruction : public TestCase
{
public:
	TestCloudsControlNodeMultipleConstruction() : TestCase("CloudsControlNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			CloudsControlNode* node = new CloudsControlNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != CloudsControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode TYPE_ID consistency
class TestCloudsControlNodeTypeIdConsistency : public TestCase
{
public:
	TestCloudsControlNodeTypeIdConsistency() : TestCase("CloudsControlNode TYPE_ID consistency") {}

	bool Run() override
	{
		CloudsControlNode node1(nullptr);
		CloudsControlNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == CloudsControlNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode input port constant
class TestCloudsControlNodeInputPortConstant : public TestCase
{
public:
	TestCloudsControlNodeInputPortConstant() : TestCase("CloudsControlNode input port constant") {}

	bool Run() override
	{
		bool passed = (CloudsControlNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode clone type preservation
class TestCloudsControlNodeCloneTypePreservation : public TestCase
{
public:
	TestCloudsControlNodeCloneTypePreservation() : TestCase("CloudsControlNode clone type preservation") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != CloudsControlNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode color components
class TestCloudsControlNodeColorComponents : public TestCase
{
public:
	TestCloudsControlNodeColorComponents() : TestCase("CloudsControlNode color components") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode readable type content
class TestCloudsControlNodeReadableTypeContent : public TestCase
{
public:
	TestCloudsControlNodeReadableTypeContent() : TestCase("CloudsControlNode readable type content") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Clouds Control") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode rule name format
class TestCloudsControlNodeRuleNameFormat : public TestCase
{
public:
	TestCloudsControlNodeRuleNameFormat() : TestCase("CloudsControlNode rule name format") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode UUID validity
class TestCloudsControlNodeUuidValidity : public TestCase
{
public:
	TestCloudsControlNodeUuidValidity() : TestCase("CloudsControlNode UUID validity") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode base type
class TestCloudsControlNodeBaseType : public TestCase
{
public:
	TestCloudsControlNodeBaseType() : TestCase("CloudsControlNode base type") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode static UUID consistency
class TestCloudsControlNodeStaticUuidConsistency : public TestCase
{
public:
	TestCloudsControlNodeStaticUuidConsistency() : TestCase("CloudsControlNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = CloudsControlNode::Uuid();
		const char* uuid2 = CloudsControlNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode palette category
class TestCloudsControlNodePaletteCategory : public TestCase
{
public:
	TestCloudsControlNodePaletteCategory() : TestCase("CloudsControlNode palette category") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode color consistency
class TestCloudsControlNodeColorConsistency : public TestCase
{
public:
	TestCloudsControlNodeColorConsistency() : TestCase("CloudsControlNode color consistency") {}

	bool Run() override
	{
		CloudsControlNode node1(nullptr);
		CloudsControlNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode rapid clones
class TestCloudsControlNodeRapidClones : public TestCase
{
public:
	TestCloudsControlNodeRapidClones() : TestCase("CloudsControlNode rapid clones") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);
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

// Test CloudsControlNode heap allocation
class TestCloudsControlNodeHeapAllocation : public TestCase
{
public:
	TestCloudsControlNodeHeapAllocation() : TestCase("CloudsControlNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			CloudsControlNode* node = new CloudsControlNode(nullptr);
			if (node->GetType() != CloudsControlNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test CloudsControlNode range values
class TestCloudsControlNodeRangeValues : public TestCase
{
public:
	TestCloudsControlNodeRangeValues() : TestCase("CloudsControlNode range values") {}

	bool Run() override
	{
		CloudsControlNode node(nullptr);

		bool passed = (Math::AbsD(node.GetRangeMin() - 0.0) < 0.001);
		passed = passed && (Math::AbsD(node.GetRangeMax() - 1.0) < 0.001);
		passed = passed && (node.GetRangeMax() > node.GetRangeMin());

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CloudsControlNodeExtendedTest : public Test
{
public:
	CloudsControlNodeExtendedTest() : Test("Graph::CloudsControlNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestCloudsControlNodeMultipleConstruction());
		AddTest(*new TestCloudsControlNodeTypeIdConsistency());
		AddTest(*new TestCloudsControlNodeInputPortConstant());
		AddTest(*new TestCloudsControlNodeCloneTypePreservation());
		AddTest(*new TestCloudsControlNodeColorComponents());
		AddTest(*new TestCloudsControlNodeReadableTypeContent());
		AddTest(*new TestCloudsControlNodeRuleNameFormat());
		AddTest(*new TestCloudsControlNodeUuidValidity());
		AddTest(*new TestCloudsControlNodeBaseType());
		AddTest(*new TestCloudsControlNodeStaticUuidConsistency());
		AddTest(*new TestCloudsControlNodePaletteCategory());
		AddTest(*new TestCloudsControlNodeColorConsistency());
		AddTest(*new TestCloudsControlNodeRapidClones());
		AddTest(*new TestCloudsControlNodeHeapAllocation());
		AddTest(*new TestCloudsControlNodeRangeValues());
	}
};

Test* GetCloudsControlNodeExtendedTest()
{
	static CloudsControlNodeExtendedTest test;
	return &test;
}
