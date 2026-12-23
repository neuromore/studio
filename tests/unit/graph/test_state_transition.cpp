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
#include <Engine/Graph/StateTransition.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test StateTransition construction
class TestStateTransitionConstruction : public TestCase
{
public:
	TestStateTransitionConstruction() : TestCase("StateTransition construction") {}

	bool Run() override
	{
		StateTransition* transition = new StateTransition(nullptr);

		bool passed = (transition != nullptr);

		delete transition;

		mPassed = passed;
		return passed;
	}
};

// Test StateTransition GetType
class TestStateTransitionGetType : public TestCase
{
public:
	TestStateTransitionGetType() : TestCase("StateTransition GetType") {}

	bool Run() override
	{
		StateTransition transition(nullptr);

		bool passed = (transition.GetType() == StateTransition::TYPE_ID);
		passed = passed && (transition.GetType() == 0x00600);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransition GetReadableType
class TestStateTransitionGetReadableType : public TestCase
{
public:
	TestStateTransitionGetReadableType() : TestCase("StateTransition GetReadableType") {}

	bool Run() override
	{
		StateTransition transition(nullptr);

		bool passed = (strcmp(transition.GetReadableType(), "State Transition") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransition GetTypeUuid
class TestStateTransitionGetTypeUuid : public TestCase
{
public:
	TestStateTransitionGetTypeUuid() : TestCase("StateTransition GetTypeUuid") {}

	bool Run() override
	{
		StateTransition transition(nullptr);

		const char* uuid = transition.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, StateTransition::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransition attribute constants
class TestStateTransitionAttributeConstants : public TestCase
{
public:
	TestStateTransitionAttributeConstants() : TestCase("StateTransition attribute constants") {}

	bool Run() override
	{
		bool passed = (StateTransition::ATTRIB_DISABLED == 0);
		passed = passed && (StateTransition::ATTRIB_PRIORITY == 1);
		passed = passed && (StateTransition::ATTRIB_TRANSITIONTIME == 2);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransition initial state
class TestStateTransitionInitialState : public TestCase
{
public:
	TestStateTransitionInitialState() : TestCase("StateTransition initial state") {}

	bool Run() override
	{
		StateTransition transition(nullptr);

		bool passed = (!transition.IsTransitioning());
		passed = passed && (transition.IsDone() == false);
		passed = passed && (transition.GetProgress() == 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransition conditions (empty initially)
class TestStateTransitionConditions : public TestCase
{
public:
	TestStateTransitionConditions() : TestCase("StateTransition conditions") {}

	bool Run() override
	{
		StateTransition transition(nullptr);

		bool passed = (transition.GetNumConditions() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransition visual offsets
class TestStateTransitionVisualOffsets : public TestCase
{
public:
	TestStateTransitionVisualOffsets() : TestCase("StateTransition visual offsets") {}

	bool Run() override
	{
		StateTransition transition(nullptr);

		transition.SetVisualOffsets(10, 20, 30, 40);

		bool passed = (transition.GetVisualStartOffsetX() == 10);
		passed = passed && (transition.GetVisualStartOffsetY() == 20);
		passed = passed && (transition.GetVisualEndOffsetX() == 30);
		passed = passed && (transition.GetVisualEndOffsetY() == 40);

		mPassed = passed;
		return passed;
	}
};

// Test StateTransition GetStateMachine (null initially)
class TestStateTransitionGetStateMachine : public TestCase
{
public:
	TestStateTransitionGetStateMachine() : TestCase("StateTransition GetStateMachine") {}

	bool Run() override
	{
		StateTransition transition(nullptr);

		bool passed = (transition.GetStateMachine() == nullptr);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StateTransitionTest : public Test
{
public:
	StateTransitionTest() : Test("Graph::StateTransition Tests") {}

	void Setup() override
	{
		AddTest(*new TestStateTransitionConstruction());
		AddTest(*new TestStateTransitionGetType());
		AddTest(*new TestStateTransitionGetReadableType());
		AddTest(*new TestStateTransitionGetTypeUuid());
		AddTest(*new TestStateTransitionAttributeConstants());
		AddTest(*new TestStateTransitionInitialState());
		AddTest(*new TestStateTransitionConditions());
		AddTest(*new TestStateTransitionVisualOffsets());
		AddTest(*new TestStateTransitionGetStateMachine());
	}
};

Test* GetStateTransitionTest()
{
	static StateTransitionTest test;
	return &test;
}
