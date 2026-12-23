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
#include <Engine/Graph/AnnotationNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test AnnotationNode multiple constructions
class TestAnnotationNodeMultipleConstruction : public TestCase
{
public:
	TestAnnotationNodeMultipleConstruction() : TestCase("AnnotationNode multiple constructions") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			AnnotationNode* node = new AnnotationNode(nullptr);
			if (node == nullptr)
				passed = false;
			if (node->GetType() != AnnotationNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode TYPE_ID consistency
class TestAnnotationNodeTypeIdConsistency : public TestCase
{
public:
	TestAnnotationNodeTypeIdConsistency() : TestCase("AnnotationNode TYPE_ID consistency") {}

	bool Run() override
	{
		AnnotationNode node1(nullptr);
		AnnotationNode node2(nullptr);

		bool passed = (node1.GetType() == node2.GetType());
		passed = passed && (node1.GetType() == AnnotationNode::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode all attribute constants
class TestAnnotationNodeAllAttributeConstants : public TestCase
{
public:
	TestAnnotationNodeAllAttributeConstants() : TestCase("AnnotationNode all attribute constants") {}

	bool Run() override
	{
		bool passed = (AnnotationNode::ATTRIB_TEXT == 0);
		passed = passed && (AnnotationNode::ATTRIB_ALIGN_HORIZONTAL == 1);
		passed = passed && (AnnotationNode::ATTRIB_ALIGN_VERTICAL == 2);
		passed = passed && (AnnotationNode::ATTRIB_NODE_WIDTH == 3);
		passed = passed && (AnnotationNode::ATTRIB_NODE_HEIGHT == 4);
		passed = passed && (AnnotationNode::ATTRIB_COLORPICK == 5);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode horizontal alignment constants
class TestAnnotationNodeHorizontalAlignmentConstants : public TestCase
{
public:
	TestAnnotationNodeHorizontalAlignmentConstants() : TestCase("AnnotationNode horizontal alignment constants") {}

	bool Run() override
	{
		bool passed = (AnnotationNode::ALIGN_LEFT == 0);
		passed = passed && (AnnotationNode::ALIGN_CENTER == 1);
		passed = passed && (AnnotationNode::ALIGN_RIGHT == 2);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode vertical alignment constants
class TestAnnotationNodeVerticalAlignmentConstants : public TestCase
{
public:
	TestAnnotationNodeVerticalAlignmentConstants() : TestCase("AnnotationNode vertical alignment constants") {}

	bool Run() override
	{
		bool passed = (AnnotationNode::ALIGN_TOP == 0);
		passed = passed && (AnnotationNode::ALIGN_CENTER == 1);
		passed = passed && (AnnotationNode::ALIGN_BOTTOM == 2);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode clone type preservation
class TestAnnotationNodeCloneTypePreservation : public TestCase
{
public:
	TestAnnotationNodeCloneTypePreservation() : TestCase("AnnotationNode clone type preservation") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			GraphObject* cloned = node.Clone(nullptr);
			if (cloned->GetType() != AnnotationNode::TYPE_ID)
				passed = false;
			delete cloned;
		}

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode readable type content
class TestAnnotationNodeReadableTypeContent : public TestCase
{
public:
	TestAnnotationNodeReadableTypeContent() : TestCase("AnnotationNode readable type content") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		const char* readable = node.GetReadableType();
		bool passed = (readable != nullptr);
		passed = passed && (strlen(readable) > 0);
		passed = passed && (strcmp(readable, "Note") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode rule name format
class TestAnnotationNodeRuleNameFormat : public TestCase
{
public:
	TestAnnotationNodeRuleNameFormat() : TestCase("AnnotationNode rule name format") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		const char* ruleName = node.GetRuleName();
		bool passed = (ruleName != nullptr);
		passed = passed && (strncmp(ruleName, "NODE_", 5) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode UUID validity
class TestAnnotationNodeUuidValidity : public TestCase
{
public:
	TestAnnotationNodeUuidValidity() : TestCase("AnnotationNode UUID validity") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) >= 32);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode base type
class TestAnnotationNodeBaseType : public TestCase
{
public:
	TestAnnotationNodeBaseType() : TestCase("AnnotationNode base type") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		bool passed = (node.GetBaseType() == Node::BASE_TYPE);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode static UUID consistency
class TestAnnotationNodeStaticUuidConsistency : public TestCase
{
public:
	TestAnnotationNodeStaticUuidConsistency() : TestCase("AnnotationNode static UUID consistency") {}

	bool Run() override
	{
		const char* uuid1 = AnnotationNode::Uuid();
		const char* uuid2 = AnnotationNode::Uuid();

		bool passed = (strcmp(uuid1, uuid2) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode rapid clones
class TestAnnotationNodeRapidClones : public TestCase
{
public:
	TestAnnotationNodeRapidClones() : TestCase("AnnotationNode rapid clones") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);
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

// Test AnnotationNode palette category
class TestAnnotationNodePaletteCategory : public TestCase
{
public:
	TestAnnotationNodePaletteCategory() : TestCase("AnnotationNode palette category") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		uint32 category = node.GetPaletteCategory();
		bool passed = (category != CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode GetNumLines
class TestAnnotationNodeGetNumLinesCheck : public TestCase
{
public:
	TestAnnotationNodeGetNumLinesCheck() : TestCase("AnnotationNode GetNumLines check") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		uint32 numLines = node.GetNumLines();
		bool passed = (numLines >= 0);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode heap allocation
class TestAnnotationNodeHeapAllocation : public TestCase
{
public:
	TestAnnotationNodeHeapAllocation() : TestCase("AnnotationNode heap allocation") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			AnnotationNode* node = new AnnotationNode(nullptr);
			if (node->GetType() != AnnotationNode::TYPE_ID)
				passed = false;
			delete node;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AnnotationNodeExtendedTest : public Test
{
public:
	AnnotationNodeExtendedTest() : Test("Graph::AnnotationNode Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestAnnotationNodeMultipleConstruction());
		AddTest(*new TestAnnotationNodeTypeIdConsistency());
		AddTest(*new TestAnnotationNodeAllAttributeConstants());
		AddTest(*new TestAnnotationNodeHorizontalAlignmentConstants());
		AddTest(*new TestAnnotationNodeVerticalAlignmentConstants());
		AddTest(*new TestAnnotationNodeCloneTypePreservation());
		AddTest(*new TestAnnotationNodeReadableTypeContent());
		AddTest(*new TestAnnotationNodeRuleNameFormat());
		AddTest(*new TestAnnotationNodeUuidValidity());
		AddTest(*new TestAnnotationNodeBaseType());
		AddTest(*new TestAnnotationNodeStaticUuidConsistency());
		AddTest(*new TestAnnotationNodeRapidClones());
		AddTest(*new TestAnnotationNodePaletteCategory());
		AddTest(*new TestAnnotationNodeGetNumLinesCheck());
		AddTest(*new TestAnnotationNodeHeapAllocation());
	}
};

Test* GetAnnotationNodeExtendedTest()
{
	static AnnotationNodeExtendedTest test;
	return &test;
}
