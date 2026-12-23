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
#include <Engine/Graph/CustomFeedbackNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test CustomFeedbackNode construction
class TestCustomFeedbackNodeConstruction : public TestCase
{
public:
	TestCustomFeedbackNodeConstruction() : TestCase("CustomFeedbackNode construction") {}

	bool Run() override
	{
		CustomFeedbackNode* node = new CustomFeedbackNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode GetType
class TestCustomFeedbackNodeGetType : public TestCase
{
public:
	TestCustomFeedbackNodeGetType() : TestCase("CustomFeedbackNode GetType") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);

		bool passed = (node.GetType() == CustomFeedbackNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0004);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode GetReadableType
class TestCustomFeedbackNodeGetReadableType : public TestCase
{
public:
	TestCustomFeedbackNodeGetReadableType() : TestCase("CustomFeedbackNode GetReadableType") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Custom Feedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode GetTypeUuid
class TestCustomFeedbackNodeGetTypeUuid : public TestCase
{
public:
	TestCustomFeedbackNodeGetTypeUuid() : TestCase("CustomFeedbackNode GetTypeUuid") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, CustomFeedbackNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode GetRuleName
class TestCustomFeedbackNodeGetRuleName : public TestCase
{
public:
	TestCustomFeedbackNodeGetRuleName() : TestCase("CustomFeedbackNode GetRuleName") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_Feedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode Clone
class TestCustomFeedbackNodeClone : public TestCase
{
public:
	TestCustomFeedbackNodeClone() : TestCase("CustomFeedbackNode Clone") {}

	bool Run() override
	{
		CustomFeedbackNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == CustomFeedbackNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode port constants
class TestCustomFeedbackNodePortConstants : public TestCase
{
public:
	TestCustomFeedbackNodePortConstants() : TestCase("CustomFeedbackNode port constants") {}

	bool Run() override
	{
		bool passed = (CustomFeedbackNode::INPUTPORT_VALUE == 0);

		mPassed = passed;
		return passed;
	}
};

// Test CustomFeedbackNode attribute constants
class TestCustomFeedbackNodeAttributeConstants : public TestCase
{
public:
	TestCustomFeedbackNodeAttributeConstants() : TestCase("CustomFeedbackNode attribute constants") {}

	bool Run() override
	{
		bool passed = (CustomFeedbackNode::ATTRIB_ISRANGED >= 0);
		passed = passed && (CustomFeedbackNode::ATTRIB_RANGEMIN >= 0);
		passed = passed && (CustomFeedbackNode::ATTRIB_RANGEMAX >= 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CustomFeedbackNodeTest : public Test
{
public:
	CustomFeedbackNodeTest() : Test("Graph::CustomFeedbackNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestCustomFeedbackNodeConstruction());
		AddTest(*new TestCustomFeedbackNodeGetType());
		AddTest(*new TestCustomFeedbackNodeGetReadableType());
		AddTest(*new TestCustomFeedbackNodeGetTypeUuid());
		AddTest(*new TestCustomFeedbackNodeGetRuleName());
		AddTest(*new TestCustomFeedbackNodeClone());
		AddTest(*new TestCustomFeedbackNodePortConstants());
		AddTest(*new TestCustomFeedbackNodeAttributeConstants());
	}
};

Test* GetCustomFeedbackNodeTest()
{
	static CustomFeedbackNodeTest test;
	return &test;
}
