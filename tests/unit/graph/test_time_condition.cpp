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
#include <Engine/Graph/StateTransitionTimeCondition.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test StateTransitionTimeCondition construction
class TestTimeConditionConstruction : public TestCase
{
public:
	TestTimeConditionConstruction() : TestCase("StateTransitionTimeCondition construction") {}

	bool Run() override
	{
		StateTransitionTimeCondition* condition = new StateTransitionTimeCondition(nullptr);

		bool passed = (condition != nullptr);

		delete condition;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionTimeCondition GetType
class TestTimeConditionGetType : public TestCase
{
public:
	TestTimeConditionGetType() : TestCase("StateTransitionTimeCondition GetType") {}

	bool Run() override
	{
		StateTransitionTimeCondition condition(nullptr);

		bool passed = (condition.GetType() == StateTransitionTimeCondition::TYPE_ID);
		passed = passed && (condition.GetType() == 0x00601);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionTimeCondition GetBaseType
class TestTimeConditionGetBaseType : public TestCase
{
public:
	TestTimeConditionGetBaseType() : TestCase("StateTransitionTimeCondition GetBaseType") {}

	bool Run() override
	{
		StateTransitionTimeCondition condition(nullptr);

		bool passed = (condition.GetBaseType() == StateTransitionCondition::BASE_TYPE);
		passed = passed && (condition.GetBaseType() == 0x004);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionTimeCondition GetReadableType
class TestTimeConditionGetReadableType : public TestCase
{
public:
	TestTimeConditionGetReadableType() : TestCase("StateTransitionTimeCondition GetReadableType") {}

	bool Run() override
	{
		StateTransitionTimeCondition condition(nullptr);

		bool passed = (strcmp(condition.GetReadableType(), "Time Condition") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionTimeCondition GetTypeUuid
class TestTimeConditionGetTypeUuid : public TestCase
{
public:
	TestTimeConditionGetTypeUuid() : TestCase("StateTransitionTimeCondition GetTypeUuid") {}

	bool Run() override
	{
		StateTransitionTimeCondition condition(nullptr);

		const char* uuid = condition.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, StateTransitionTimeCondition::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionTimeCondition Clone
class TestTimeConditionClone : public TestCase
{
public:
	TestTimeConditionClone() : TestCase("StateTransitionTimeCondition Clone") {}

	bool Run() override
	{
		StateTransitionTimeCondition condition(nullptr);

		GraphObject* cloned = condition.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == StateTransitionTimeCondition::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionTimeCondition attribute constants
class TestTimeConditionAttributeConstants : public TestCase
{
public:
	TestTimeConditionAttributeConstants() : TestCase("StateTransitionTimeCondition attribute constants") {}

	bool Run() override
	{
		bool passed = (StateTransitionTimeCondition::ATTRIB_USERANDOMIZATION == 0);
		passed = passed && (StateTransitionTimeCondition::ATTRIB_COUNTDOWNTIME == 1);
		passed = passed && (StateTransitionTimeCondition::ATTRIB_MINRANDOMTIME == 2);
		passed = passed && (StateTransitionTimeCondition::ATTRIB_MAXRANDOMTIME == 3);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class TimeConditionTest : public Test
{
public:
	TimeConditionTest() : Test("Graph::StateTransitionTimeCondition Tests") {}

	void Setup() override
	{
		AddTest(*new TestTimeConditionConstruction());
		AddTest(*new TestTimeConditionGetType());
		AddTest(*new TestTimeConditionGetBaseType());
		AddTest(*new TestTimeConditionGetReadableType());
		AddTest(*new TestTimeConditionGetTypeUuid());
		AddTest(*new TestTimeConditionClone());
		AddTest(*new TestTimeConditionAttributeConstants());
	}
};

Test* GetTimeConditionTest()
{
	static TimeConditionTest test;
	return &test;
}
