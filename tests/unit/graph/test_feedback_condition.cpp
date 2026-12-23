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
#include <Engine/Graph/StateTransitionFeedbackCondition.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test StateTransitionFeedbackCondition construction
class TestFeedbackConditionConstruction : public TestCase
{
public:
	TestFeedbackConditionConstruction() : TestCase("StateTransitionFeedbackCondition construction") {}

	bool Run() override
	{
		StateTransitionFeedbackCondition* condition = new StateTransitionFeedbackCondition(nullptr);

		bool passed = (condition != nullptr);

		delete condition;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionFeedbackCondition GetType
class TestFeedbackConditionGetType : public TestCase
{
public:
	TestFeedbackConditionGetType() : TestCase("StateTransitionFeedbackCondition GetType") {}

	bool Run() override
	{
		StateTransitionFeedbackCondition condition(nullptr);

		bool passed = (condition.GetType() == StateTransitionFeedbackCondition::TYPE_ID);
		passed = passed && (condition.GetType() == 0x00602);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionFeedbackCondition GetBaseType
class TestFeedbackConditionGetBaseType : public TestCase
{
public:
	TestFeedbackConditionGetBaseType() : TestCase("StateTransitionFeedbackCondition GetBaseType") {}

	bool Run() override
	{
		StateTransitionFeedbackCondition condition(nullptr);

		bool passed = (condition.GetBaseType() == StateTransitionCondition::BASE_TYPE);
		passed = passed && (condition.GetBaseType() == 0x004);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionFeedbackCondition GetReadableType
class TestFeedbackConditionGetReadableType : public TestCase
{
public:
	TestFeedbackConditionGetReadableType() : TestCase("StateTransitionFeedbackCondition GetReadableType") {}

	bool Run() override
	{
		StateTransitionFeedbackCondition condition(nullptr);

		bool passed = (strcmp(condition.GetReadableType(), "Feedback Condition") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionFeedbackCondition GetTypeUuid
class TestFeedbackConditionGetTypeUuid : public TestCase
{
public:
	TestFeedbackConditionGetTypeUuid() : TestCase("StateTransitionFeedbackCondition GetTypeUuid") {}

	bool Run() override
	{
		StateTransitionFeedbackCondition condition(nullptr);

		const char* uuid = condition.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, StateTransitionFeedbackCondition::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionFeedbackCondition Clone
class TestFeedbackConditionClone : public TestCase
{
public:
	TestFeedbackConditionClone() : TestCase("StateTransitionFeedbackCondition Clone") {}

	bool Run() override
	{
		StateTransitionFeedbackCondition condition(nullptr);

		GraphObject* cloned = condition.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == StateTransitionFeedbackCondition::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionFeedbackCondition attribute constants
class TestFeedbackConditionAttributeConstants : public TestCase
{
public:
	TestFeedbackConditionAttributeConstants() : TestCase("StateTransitionFeedbackCondition attribute constants") {}

	bool Run() override
	{
		bool passed = (StateTransitionFeedbackCondition::ATTRIB_FEEDBACK == 0);
		passed = passed && (StateTransitionFeedbackCondition::ATTRIB_TESTVALUE == 1);
		passed = passed && (StateTransitionFeedbackCondition::ATTRIB_RANGEVALUE == 2);
		passed = passed && (StateTransitionFeedbackCondition::ATTRIB_FUNCTION == 3);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionFeedbackCondition function enum
class TestFeedbackConditionFunctionEnum : public TestCase
{
public:
	TestFeedbackConditionFunctionEnum() : TestCase("StateTransitionFeedbackCondition function enum") {}

	bool Run() override
	{
		bool passed = (StateTransitionFeedbackCondition::FUNCTION_GREATER == 0);
		passed = passed && (StateTransitionFeedbackCondition::FUNCTION_GREATEREQUAL == 1);
		passed = passed && (StateTransitionFeedbackCondition::FUNCTION_LESS == 2);
		passed = passed && (StateTransitionFeedbackCondition::FUNCTION_LESSEQUAL == 3);
		passed = passed && (StateTransitionFeedbackCondition::FUNCTION_NOTEQUAL == 4);
		passed = passed && (StateTransitionFeedbackCondition::FUNCTION_EQUAL == 5);
		passed = passed && (StateTransitionFeedbackCondition::FUNCTION_INRANGE == 6);
		passed = passed && (StateTransitionFeedbackCondition::FUNCTION_NOTINRANGE == 7);
		passed = passed && (StateTransitionFeedbackCondition::FUNCTION_NUMFUNCTIONS == 8);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FeedbackConditionTest : public Test
{
public:
	FeedbackConditionTest() : Test("Graph::StateTransitionFeedbackCondition Tests") {}

	void Setup() override
	{
		AddTest(*new TestFeedbackConditionConstruction());
		AddTest(*new TestFeedbackConditionGetType());
		AddTest(*new TestFeedbackConditionGetBaseType());
		AddTest(*new TestFeedbackConditionGetReadableType());
		AddTest(*new TestFeedbackConditionGetTypeUuid());
		AddTest(*new TestFeedbackConditionClone());
		AddTest(*new TestFeedbackConditionAttributeConstants());
		AddTest(*new TestFeedbackConditionFunctionEnum());
	}
};

Test* GetFeedbackConditionTest()
{
	static FeedbackConditionTest test;
	return &test;
}
