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

// Test AnnotationNode construction
class TestAnnotationNodeConstruction : public TestCase
{
public:
	TestAnnotationNodeConstruction() : TestCase("AnnotationNode construction") {}

	bool Run() override
	{
		AnnotationNode* node = new AnnotationNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode GetType
class TestAnnotationNodeGetType : public TestCase
{
public:
	TestAnnotationNodeGetType() : TestCase("AnnotationNode GetType") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		bool passed = (node.GetType() == AnnotationNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0050);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode GetReadableType
class TestAnnotationNodeGetReadableType : public TestCase
{
public:
	TestAnnotationNodeGetReadableType() : TestCase("AnnotationNode GetReadableType") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Note") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode GetTypeUuid
class TestAnnotationNodeGetTypeUuid : public TestCase
{
public:
	TestAnnotationNodeGetTypeUuid() : TestCase("AnnotationNode GetTypeUuid") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, AnnotationNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode GetRuleName
class TestAnnotationNodeGetRuleName : public TestCase
{
public:
	TestAnnotationNodeGetRuleName() : TestCase("AnnotationNode GetRuleName") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Annotation") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode Clone
class TestAnnotationNodeClone : public TestCase
{
public:
	TestAnnotationNodeClone() : TestCase("AnnotationNode Clone") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == AnnotationNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode attribute constants
class TestAnnotationNodeAttributeConstants : public TestCase
{
public:
	TestAnnotationNodeAttributeConstants() : TestCase("AnnotationNode attribute constants") {}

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

// Test AnnotationNode alignment constants
class TestAnnotationNodeAlignmentConstants : public TestCase
{
public:
	TestAnnotationNodeAlignmentConstants() : TestCase("AnnotationNode alignment constants") {}

	bool Run() override
	{
		bool passed = (AnnotationNode::ALIGN_LEFT == 0);
		passed = passed && (AnnotationNode::ALIGN_CENTER == 1);
		passed = passed && (AnnotationNode::ALIGN_RIGHT == 2);
		passed = passed && (AnnotationNode::ALIGN_TOP == 0);
		passed = passed && (AnnotationNode::ALIGN_BOTTOM == 2);

		mPassed = passed;
		return passed;
	}
};

// Test AnnotationNode GetPaletteCategory
class TestAnnotationNodeGetPaletteCategory : public TestCase
{
public:
	TestAnnotationNodeGetPaletteCategory() : TestCase("AnnotationNode GetPaletteCategory") {}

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
class TestAnnotationNodeGetNumLines : public TestCase
{
public:
	TestAnnotationNodeGetNumLines() : TestCase("AnnotationNode GetNumLines") {}

	bool Run() override
	{
		AnnotationNode node(nullptr);

		uint32 numLines = node.GetNumLines();
		bool passed = (numLines >= 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AnnotationNodeTest : public Test
{
public:
	AnnotationNodeTest() : Test("Graph::AnnotationNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestAnnotationNodeConstruction());
		AddTest(*new TestAnnotationNodeGetType());
		AddTest(*new TestAnnotationNodeGetReadableType());
		AddTest(*new TestAnnotationNodeGetTypeUuid());
		AddTest(*new TestAnnotationNodeGetRuleName());
		AddTest(*new TestAnnotationNodeClone());
		AddTest(*new TestAnnotationNodeAttributeConstants());
		AddTest(*new TestAnnotationNodeAlignmentConstants());
		AddTest(*new TestAnnotationNodeGetPaletteCategory());
		AddTest(*new TestAnnotationNodeGetNumLines());
	}
};

Test* GetAnnotationNodeTest()
{
	static AnnotationNodeTest test;
	return &test;
}
