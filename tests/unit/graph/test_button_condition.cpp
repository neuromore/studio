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
#include <Engine/Graph/StateTransitionButtonCondition.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test StateTransitionButtonCondition construction
class TestButtonConditionConstruction : public TestCase
{
public:
	TestButtonConditionConstruction() : TestCase("StateTransitionButtonCondition construction") {}

	bool Run() override
	{
		StateTransitionButtonCondition* condition = new StateTransitionButtonCondition(nullptr);

		bool passed = (condition != nullptr);

		delete condition;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionButtonCondition GetType
class TestButtonConditionGetType : public TestCase
{
public:
	TestButtonConditionGetType() : TestCase("StateTransitionButtonCondition GetType") {}

	bool Run() override
	{
		StateTransitionButtonCondition condition(nullptr);

		bool passed = (condition.GetType() == StateTransitionButtonCondition::TYPE_ID);
		passed = passed && (condition.GetType() == 0x00603);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionButtonCondition GetBaseType
class TestButtonConditionGetBaseType : public TestCase
{
public:
	TestButtonConditionGetBaseType() : TestCase("StateTransitionButtonCondition GetBaseType") {}

	bool Run() override
	{
		StateTransitionButtonCondition condition(nullptr);

		bool passed = (condition.GetBaseType() == StateTransitionCondition::BASE_TYPE);
		passed = passed && (condition.GetBaseType() == 0x004);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionButtonCondition GetReadableType
class TestButtonConditionGetReadableType : public TestCase
{
public:
	TestButtonConditionGetReadableType() : TestCase("StateTransitionButtonCondition GetReadableType") {}

	bool Run() override
	{
		StateTransitionButtonCondition condition(nullptr);

		bool passed = (strcmp(condition.GetReadableType(), "Button Condition") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionButtonCondition GetTypeUuid
class TestButtonConditionGetTypeUuid : public TestCase
{
public:
	TestButtonConditionGetTypeUuid() : TestCase("StateTransitionButtonCondition GetTypeUuid") {}

	bool Run() override
	{
		StateTransitionButtonCondition condition(nullptr);

		const char* uuid = condition.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, StateTransitionButtonCondition::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionButtonCondition Clone
class TestButtonConditionClone : public TestCase
{
public:
	TestButtonConditionClone() : TestCase("StateTransitionButtonCondition Clone") {}

	bool Run() override
	{
		StateTransitionButtonCondition condition(nullptr);

		GraphObject* cloned = condition.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == StateTransitionButtonCondition::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionButtonCondition attribute constants
class TestButtonConditionAttributeConstants : public TestCase
{
public:
	TestButtonConditionAttributeConstants() : TestCase("StateTransitionButtonCondition attribute constants") {}

	bool Run() override
	{
		bool passed = (StateTransitionButtonCondition::ATTRIB_TEXT == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ButtonConditionTest : public Test
{
public:
	ButtonConditionTest() : Test("Graph::StateTransitionButtonCondition Tests") {}

	void Setup() override
	{
		AddTest(*new TestButtonConditionConstruction());
		AddTest(*new TestButtonConditionGetType());
		AddTest(*new TestButtonConditionGetBaseType());
		AddTest(*new TestButtonConditionGetReadableType());
		AddTest(*new TestButtonConditionGetTypeUuid());
		AddTest(*new TestButtonConditionClone());
		AddTest(*new TestButtonConditionAttributeConstants());
	}
};

Test* GetButtonConditionTest()
{
	static ButtonConditionTest test;
	return &test;
}
