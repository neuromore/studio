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
#include <Engine/Graph/BodyFeedbackNode.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test BodyFeedbackNode construction
class TestBodyFeedbackNodeConstruction : public TestCase
{
public:
	TestBodyFeedbackNodeConstruction() : TestCase("BodyFeedbackNode construction") {}

	bool Run() override
	{
		BodyFeedbackNode* node = new BodyFeedbackNode(nullptr);

		bool passed = (node != nullptr);

		delete node;

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode GetType
class TestBodyFeedbackNodeGetType : public TestCase
{
public:
	TestBodyFeedbackNodeGetType() : TestCase("BodyFeedbackNode GetType") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		bool passed = (node.GetType() == BodyFeedbackNode::TYPE_ID);
		passed = passed && (node.GetType() == 0x0104);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode GetReadableType
class TestBodyFeedbackNodeGetReadableType : public TestCase
{
public:
	TestBodyFeedbackNodeGetReadableType() : TestCase("BodyFeedbackNode GetReadableType") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		bool passed = (strcmp(node.GetReadableType(), "Body Feedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode GetTypeUuid
class TestBodyFeedbackNodeGetTypeUuid : public TestCase
{
public:
	TestBodyFeedbackNodeGetTypeUuid() : TestCase("BodyFeedbackNode GetTypeUuid") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		const char* uuid = node.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, BodyFeedbackNode::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode GetRuleName
class TestBodyFeedbackNodeGetRuleName : public TestCase
{
public:
	TestBodyFeedbackNodeGetRuleName() : TestCase("BodyFeedbackNode GetRuleName") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		bool passed = (strcmp(node.GetRuleName(), "NODE_BodyFeedback") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode GetColor
class TestBodyFeedbackNodeGetColor : public TestCase
{
public:
	TestBodyFeedbackNodeGetColor() : TestCase("BodyFeedbackNode GetColor") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		Color color = node.GetColor();
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode Clone
class TestBodyFeedbackNodeClone : public TestCase
{
public:
	TestBodyFeedbackNodeClone() : TestCase("BodyFeedbackNode Clone") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		GraphObject* cloned = node.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == BodyFeedbackNode::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode input port constants
class TestBodyFeedbackNodeInputPortConstants : public TestCase
{
public:
	TestBodyFeedbackNodeInputPortConstants() : TestCase("BodyFeedbackNode input port constants") {}

	bool Run() override
	{
		bool passed = (BodyFeedbackNode::INPUTPORT_HEARTRATE == 0);
		passed = passed && (BodyFeedbackNode::INPUTPORT_HRV == 1);
		passed = passed && (BodyFeedbackNode::INPUTPORT_BREATHINGRATE == 2);

		mPassed = passed;
		return passed;
	}
};

// Test BodyFeedbackNode IsDeprecated
class TestBodyFeedbackNodeIsDeprecated : public TestCase
{
public:
	TestBodyFeedbackNodeIsDeprecated() : TestCase("BodyFeedbackNode IsDeprecated") {}

	bool Run() override
	{
		BodyFeedbackNode node(nullptr);

		bool passed = (node.IsDeprecated() == true);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class BodyFeedbackNodeTest : public Test
{
public:
	BodyFeedbackNodeTest() : Test("Graph::BodyFeedbackNode Tests") {}

	void Setup() override
	{
		AddTest(*new TestBodyFeedbackNodeConstruction());
		AddTest(*new TestBodyFeedbackNodeGetType());
		AddTest(*new TestBodyFeedbackNodeGetReadableType());
		AddTest(*new TestBodyFeedbackNodeGetTypeUuid());
		AddTest(*new TestBodyFeedbackNodeGetRuleName());
		AddTest(*new TestBodyFeedbackNodeGetColor());
		AddTest(*new TestBodyFeedbackNodeClone());
		AddTest(*new TestBodyFeedbackNodeInputPortConstants());
		AddTest(*new TestBodyFeedbackNodeIsDeprecated());
	}
};

Test* GetBodyFeedbackNodeTest()
{
	static BodyFeedbackNodeTest test;
	return &test;
}
