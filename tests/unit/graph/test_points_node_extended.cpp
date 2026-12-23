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
#include <Engine/Graph/PointsNode.h>
#include <Engine/Graph/OutputNode.h>
#include <Engine/Core/Math.h>
#include <cstring>

using namespace Core;

// Test PointsNode multiple constructions
class TestPointsNodeMultipleConstruction : public TestCase
{
public:
	TestPointsNodeMultipleConstruction() : TestCase("PointsNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			PointsNode* node = new PointsNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != PointsNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode TYPE_ID consistency
class TestPointsNodeTypeIdConsistency : public TestCase
{
public:
	TestPointsNodeTypeIdConsistency() : TestCase("PointsNode TYPE_ID consistency") {}

	bool Run() override
	{
		PointsNode node1(nullptr);
		PointsNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == PointsNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode input port constant
class TestPointsNodeInputPortConstant : public TestCase
{
public:
	TestPointsNodeInputPortConstant() : TestCase("PointsNode input port constant") {}

	bool Run() override
	{
		bool passed = (PointsNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode output node type constant
class TestPointsNodeOutputNodeTypeConstant : public TestCase
{
public:
	TestPointsNodeOutputNodeTypeConstant() : TestCase("PointsNode output node type constant") {}

	bool Run() override
	{
		bool passed = (PointsNode::OUTPUTNODE_TYPE == 0x003);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode clone type preservation
class TestPointsNodeCloneTypePreservation : public TestCase
{
public:
	TestPointsNodeCloneTypePreservation() : TestCase("PointsNode clone type preservation") {}

	bool Run() override
	{
		PointsNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != PointsNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode color components
class TestPointsNodeColorComponents : public TestCase
{
public:
	TestPointsNodeColorComponents() : TestCase("PointsNode color components") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r >= 0.0f && color.r <= 1.0f);
		passed = passed && (color.g >= 0.0f && color.g <= 1.0f);
		passed = passed && (color.b >= 0.0f && color.b <= 1.0f);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode readable type content
class TestPointsNodeReadableTypeContent : public TestCase
{
public:
	TestPointsNodeReadableTypeContent() : TestCase("PointsNode readable type content") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Points") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode rule name format
class TestPointsNodeRuleNameFormat : public TestCase
{
public:
	TestPointsNodeRuleNameFormat() : TestCase("PointsNode rule name format") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode UUID validity
class TestPointsNodeUuidValidity : public TestCase
{
public:
	TestPointsNodeUuidValidity() : TestCase("PointsNode UUID validity") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode base type
class TestPointsNodeBaseType : public TestCase
{
public:
	TestPointsNodeBaseType() : TestCase("PointsNode base type") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode static UUID consistency
class TestPointsNodeStaticUuidConsistency : public TestCase
{
public:
	TestPointsNodeStaticUuidConsistency() : TestCase("PointsNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = PointsNode::Uuid();
		const char* uuid2 = PointsNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode rapid clones
class TestPointsNodeRapidClones : public TestCase
{
public:
	TestPointsNodeRapidClones() : TestCase("PointsNode rapid clones") {}

	bool Run() override
	{
		PointsNode node(nullptr);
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

// Test PointsNode GetPoints validity
class TestPointsNodeGetPointsValidity : public TestCase
{
public:
	TestPointsNodeGetPointsValidity() : TestCase("PointsNode GetPoints validity") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		double points = node.GetPoints();
		bool passed = Math::IsValidNumberD(points);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode output node type match
class TestPointsNodeOutputNodeTypeMatch : public TestCase
{
public:
	TestPointsNodeOutputNodeTypeMatch() : TestCase("PointsNode output node type match") {}

	bool Run() override
	{
		PointsNode node(nullptr);

		bool passed = (node.GetOutputNodeType() == PointsNode::OUTPUTNODE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test PointsNode color consistency
class TestPointsNodeColorConsistency : public TestCase
{
public:
	TestPointsNodeColorConsistency() : TestCase("PointsNode color consistency") {}

	bool Run() override
	{
		PointsNode node1(nullptr);
		PointsNode node2(nullptr);

		Color color1 = node1.GetColor();
		Color color2 = node2.GetColor();

		bool passed = (Math::AbsD(color1.r - color2.r) < 0.001);
		passed = passed && (Math::AbsD(color1.g - color2.g) < 0.001);
		passed = passed && (Math::AbsD(color1.b - color2.b) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test OutputNode custom name attribute constant (Use Custom Name option)
class TestOutputNodeCustomNameAttributeConstant : public TestCase
{
public:
	TestOutputNodeCustomNameAttributeConstant() : TestCase("OutputNode custom name attribute constant") {}

	bool Run() override
	{
		bool passed = (OutputNode::ATTRIB_CUSTOMNAME == 3);
		passed = passed && (OutputNode::NUM_BASEATTRIBUTES == 4);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class PointsNodeExtendedTest : public Test
{
public:
	PointsNodeExtendedTest() : Test("Graph::PointsNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestPointsNodeMultipleConstruction());
		AddTest(*new TestPointsNodeTypeIdConsistency());
		AddTest(*new TestPointsNodeInputPortConstant());
		AddTest(*new TestPointsNodeOutputNodeTypeConstant());
		AddTest(*new TestPointsNodeCloneTypePreservation());
		AddTest(*new TestPointsNodeColorComponents());
		AddTest(*new TestPointsNodeReadableTypeContent());
		AddTest(*new TestPointsNodeRuleNameFormat());
		AddTest(*new TestPointsNodeUuidValidity());
		AddTest(*new TestPointsNodeBaseType());
		AddTest(*new TestPointsNodeStaticUuidConsistency());
		AddTest(*new TestPointsNodeRapidClones());
		AddTest(*new TestPointsNodeGetPointsValidity());
		AddTest(*new TestPointsNodeOutputNodeTypeMatch());
		AddTest(*new TestPointsNodeColorConsistency());
		AddTest(*new TestOutputNodeCustomNameAttributeConstant());
	}
};

Test* GetPointsNodeExtendedTest()
{
	static PointsNodeExtendedTest test;
	return &test;
}
