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
#include <Engine/Graph/StateTransitionVideoCondition.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test StateTransitionVideoCondition construction
class TestVideoConditionConstruction : public TestCase
{
public:
	TestVideoConditionConstruction() : TestCase("StateTransitionVideoCondition construction") {}

	bool Run() override
	{
		StateTransitionVideoCondition* condition = new StateTransitionVideoCondition(nullptr);

		bool passed = (condition != nullptr);

		delete condition;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionVideoCondition GetType
class TestVideoConditionGetType : public TestCase
{
public:
	TestVideoConditionGetType() : TestCase("StateTransitionVideoCondition GetType") {}

	bool Run() override
	{
		StateTransitionVideoCondition condition(nullptr);

		bool passed = (condition.GetType() == StateTransitionVideoCondition::TYPE_ID);
		passed = passed && (condition.GetType() == 0x00605);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionVideoCondition GetBaseType
class TestVideoConditionGetBaseType : public TestCase
{
public:
	TestVideoConditionGetBaseType() : TestCase("StateTransitionVideoCondition GetBaseType") {}

	bool Run() override
	{
		StateTransitionVideoCondition condition(nullptr);

		bool passed = (condition.GetBaseType() == StateTransitionCondition::BASE_TYPE);
		passed = passed && (condition.GetBaseType() == 0x004);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionVideoCondition GetReadableType
class TestVideoConditionGetReadableType : public TestCase
{
public:
	TestVideoConditionGetReadableType() : TestCase("StateTransitionVideoCondition GetReadableType") {}

	bool Run() override
	{
		StateTransitionVideoCondition condition(nullptr);

		bool passed = (strcmp(condition.GetReadableType(), "Video Condition") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionVideoCondition GetTypeUuid
class TestVideoConditionGetTypeUuid : public TestCase
{
public:
	TestVideoConditionGetTypeUuid() : TestCase("StateTransitionVideoCondition GetTypeUuid") {}

	bool Run() override
	{
		StateTransitionVideoCondition condition(nullptr);

		const char* uuid = condition.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, StateTransitionVideoCondition::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionVideoCondition Clone
class TestVideoConditionClone : public TestCase
{
public:
	TestVideoConditionClone() : TestCase("StateTransitionVideoCondition Clone") {}

	bool Run() override
	{
		StateTransitionVideoCondition condition(nullptr);

		GraphObject* cloned = condition.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == StateTransitionVideoCondition::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionVideoCondition attribute constants
class TestVideoConditionAttributeConstants : public TestCase
{
public:
	TestVideoConditionAttributeConstants() : TestCase("StateTransitionVideoCondition attribute constants") {}

	bool Run() override
	{
		bool passed = (StateTransitionVideoCondition::ATTRIB_URL == 0);
		passed = passed && (StateTransitionVideoCondition::ATTRIB_FUNCTION == 1);
		passed = passed && (StateTransitionVideoCondition::ATTRIB_NUMLOOPS == 2);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionVideoCondition function enum
class TestVideoConditionFunctionEnum : public TestCase
{
public:
	TestVideoConditionFunctionEnum() : TestCase("StateTransitionVideoCondition function enum") {}

	bool Run() override
	{
		bool passed = (StateTransitionVideoCondition::FUNCTION_REACHEDEND == 0);
		passed = passed && (StateTransitionVideoCondition::FUNCTION_HASREACHEDMAXNUMLOOPS == 1);
		passed = passed && (StateTransitionVideoCondition::FUNCTION_NUMFUNCTIONS == 2);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionVideoCondition GetLoops initial value
class TestVideoConditionGetLoops : public TestCase
{
public:
	TestVideoConditionGetLoops() : TestCase("StateTransitionVideoCondition GetLoops") {}

	bool Run() override
	{
		StateTransitionVideoCondition condition(nullptr);

		bool passed = (condition.GetLoops() == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class VideoConditionTest : public Test
{
public:
	VideoConditionTest() : Test("Graph::StateTransitionVideoCondition Tests") {}

	void Setup() override
	{
		AddTest(*new TestVideoConditionConstruction());
		AddTest(*new TestVideoConditionGetType());
		AddTest(*new TestVideoConditionGetBaseType());
		AddTest(*new TestVideoConditionGetReadableType());
		AddTest(*new TestVideoConditionGetTypeUuid());
		AddTest(*new TestVideoConditionClone());
		AddTest(*new TestVideoConditionAttributeConstants());
		AddTest(*new TestVideoConditionFunctionEnum());
		AddTest(*new TestVideoConditionGetLoops());
	}
};

Test* GetVideoConditionTest()
{
	static VideoConditionTest test;
	return &test;
}
