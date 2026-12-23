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
#include <Engine/Graph/StateTransitionAudioCondition.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test StateTransitionAudioCondition construction
class TestAudioConditionConstruction : public TestCase
{
public:
	TestAudioConditionConstruction() : TestCase("StateTransitionAudioCondition construction") {}

	bool Run() override
	{
		StateTransitionAudioCondition* condition = new StateTransitionAudioCondition(nullptr);

		bool passed = (condition != nullptr);

		delete condition;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionAudioCondition GetType
class TestAudioConditionGetType : public TestCase
{
public:
	TestAudioConditionGetType() : TestCase("StateTransitionAudioCondition GetType") {}

	bool Run() override
	{
		StateTransitionAudioCondition condition(nullptr);

		bool passed = (condition.GetType() == StateTransitionAudioCondition::TYPE_ID);
		passed = passed && (condition.GetType() == 0x00604);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionAudioCondition GetBaseType
class TestAudioConditionGetBaseType : public TestCase
{
public:
	TestAudioConditionGetBaseType() : TestCase("StateTransitionAudioCondition GetBaseType") {}

	bool Run() override
	{
		StateTransitionAudioCondition condition(nullptr);

		bool passed = (condition.GetBaseType() == StateTransitionCondition::BASE_TYPE);
		passed = passed && (condition.GetBaseType() == 0x004);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionAudioCondition GetReadableType
class TestAudioConditionGetReadableType : public TestCase
{
public:
	TestAudioConditionGetReadableType() : TestCase("StateTransitionAudioCondition GetReadableType") {}

	bool Run() override
	{
		StateTransitionAudioCondition condition(nullptr);

		bool passed = (strcmp(condition.GetReadableType(), "Audio Condition") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionAudioCondition GetTypeUuid
class TestAudioConditionGetTypeUuid : public TestCase
{
public:
	TestAudioConditionGetTypeUuid() : TestCase("StateTransitionAudioCondition GetTypeUuid") {}

	bool Run() override
	{
		StateTransitionAudioCondition condition(nullptr);

		const char* uuid = condition.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, StateTransitionAudioCondition::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionAudioCondition Clone
class TestAudioConditionClone : public TestCase
{
public:
	TestAudioConditionClone() : TestCase("StateTransitionAudioCondition Clone") {}

	bool Run() override
	{
		StateTransitionAudioCondition condition(nullptr);

		GraphObject* cloned = condition.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == StateTransitionAudioCondition::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionAudioCondition attribute constants
class TestAudioConditionAttributeConstants : public TestCase
{
public:
	TestAudioConditionAttributeConstants() : TestCase("StateTransitionAudioCondition attribute constants") {}

	bool Run() override
	{
		bool passed = (StateTransitionAudioCondition::ATTRIB_AUDIOURL == 0);
		passed = passed && (StateTransitionAudioCondition::ATTRIB_FUNCTION == 1);
		passed = passed && (StateTransitionAudioCondition::ATTRIB_NUMLOOPS == 2);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionAudioCondition function enum
class TestAudioConditionFunctionEnum : public TestCase
{
public:
	TestAudioConditionFunctionEnum() : TestCase("StateTransitionAudioCondition function enum") {}

	bool Run() override
	{
		bool passed = (StateTransitionAudioCondition::FUNCTION_REACHEDEND == 0);
		passed = passed && (StateTransitionAudioCondition::FUNCTION_HASREACHEDMAXNUMLOOPS == 1);
		passed = passed && (StateTransitionAudioCondition::FUNCTION_NUMFUNCTIONS == 2);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransitionAudioCondition GetLoops initial value
class TestAudioConditionGetLoops : public TestCase
{
public:
	TestAudioConditionGetLoops() : TestCase("StateTransitionAudioCondition GetLoops") {}

	bool Run() override
	{
		StateTransitionAudioCondition condition(nullptr);

		bool passed = (condition.GetLoops() == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AudioConditionTest : public Test
{
public:
	AudioConditionTest() : Test("Graph::StateTransitionAudioCondition Tests") {}

	void Setup() override
	{
		AddTest(*new TestAudioConditionConstruction());
		AddTest(*new TestAudioConditionGetType());
		AddTest(*new TestAudioConditionGetBaseType());
		AddTest(*new TestAudioConditionGetReadableType());
		AddTest(*new TestAudioConditionGetTypeUuid());
		AddTest(*new TestAudioConditionClone());
		AddTest(*new TestAudioConditionAttributeConstants());
		AddTest(*new TestAudioConditionFunctionEnum());
		AddTest(*new TestAudioConditionGetLoops());
	}
};

Test* GetAudioConditionTest()
{
	static AudioConditionTest test;
	return &test;
}
