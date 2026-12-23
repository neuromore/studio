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
#include <Engine/Graph/StateMachine.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test StateMachine construction
class TestStateMachineConstruction : public TestCase
{
public:
	TestStateMachineConstruction() : TestCase("StateMachine construction") {}

	bool Run() override
	{
		StateMachine* sm = new StateMachine(nullptr);

		bool passed = (sm != nullptr);

		delete sm;

		mPassed = passed;
		return passed;
	}
};

// Test StateMachine GetType
class TestStateMachineGetType : public TestCase
{
public:
	TestStateMachineGetType() : TestCase("StateMachine GetType") {}

	bool Run() override
	{
		StateMachine sm(nullptr);

		bool passed = (sm.GetType() == StateMachine::TYPE_ID);
		passed = passed && (sm.GetType() == 0x1002);

		mPassed = passed;
		return passed;
	}
};

// Test StateMachine GetReadableType
class TestStateMachineGetReadableType : public TestCase
{
public:
	TestStateMachineGetReadableType() : TestCase("StateMachine GetReadableType") {}

	bool Run() override
	{
		StateMachine sm(nullptr);

		bool passed = (strcmp(sm.GetReadableType(), "State Machine") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateMachine GetTypeUuid
class TestStateMachineGetTypeUuid : public TestCase
{
public:
	TestStateMachineGetTypeUuid() : TestCase("StateMachine GetTypeUuid") {}

	bool Run() override
	{
		StateMachine sm(nullptr);

		const char* uuid = sm.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateMachine Clone
class TestStateMachineClone : public TestCase
{
public:
	TestStateMachineClone() : TestCase("StateMachine Clone") {}

	bool Run() override
	{
		StateMachine sm(nullptr);

		GraphObject* cloned = sm.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == StateMachine::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test StateMachine attribute constants
class TestStateMachineAttributeConstants : public TestCase
{
public:
	TestStateMachineAttributeConstants() : TestCase("StateMachine attribute constants") {}

	bool Run() override
	{
		bool passed = (StateMachine::ATTRIBUTE_MEDIAROOT == 0);
		passed = passed && (StateMachine::NUM_STATEMACHINE_ATTRIBUTES == 1);

		mPassed = passed;
		return passed;
	}
};

// Test StateMachine initial state counts
class TestStateMachineInitialStateCounts : public TestCase
{
public:
	TestStateMachineInitialStateCounts() : TestCase("StateMachine initial state counts") {}

	bool Run() override
	{
		StateMachine sm(nullptr);

		bool passed = (sm.GetNumActiveStates() == 0);
		passed = passed && (sm.GetNumEntryStates() == 0);
		passed = passed && (sm.GetNumExitStates() == 0);
		passed = passed && (sm.GetNumActiveTransitions() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateMachine initial transitioning state
class TestStateMachineInitialTransitioning : public TestCase
{
public:
	TestStateMachineInitialTransitioning() : TestCase("StateMachine initial transitioning state") {}

	bool Run() override
	{
		StateMachine sm(nullptr);

		bool passed = (!sm.IsTransitioning());

		mPassed = passed;
		return passed;
	}
};

// Test StateMachine GetExitStatus
class TestStateMachineGetExitStatus : public TestCase
{
public:
	TestStateMachineGetExitStatus() : TestCase("StateMachine GetExitStatus") {}

	bool Run() override
	{
		StateMachine sm(nullptr);

		// Default exit status should be 0
		bool passed = (sm.GetExitStatus() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StateMachine Asset struct
class TestStateMachineAssetStruct : public TestCase
{
public:
	TestStateMachineAssetStruct() : TestCase("StateMachine Asset struct") {}

	bool Run() override
	{
		StateMachine::Asset asset;

		bool passed = (asset.mActivity == StateMachine::Asset::INACTIVE);
		passed = passed && (asset.mAllowStreaming == false);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StateMachineTest : public Test
{
public:
	StateMachineTest() : Test("Graph::StateMachine Tests") {}

	void Setup() override
	{
		AddTest(*new TestStateMachineConstruction());
		AddTest(*new TestStateMachineGetType());
		AddTest(*new TestStateMachineGetReadableType());
		AddTest(*new TestStateMachineGetTypeUuid());
		AddTest(*new TestStateMachineClone());
		AddTest(*new TestStateMachineAttributeConstants());
		AddTest(*new TestStateMachineInitialStateCounts());
		AddTest(*new TestStateMachineInitialTransitioning());
		AddTest(*new TestStateMachineGetExitStatus());
		AddTest(*new TestStateMachineAssetStruct());
	}
};

Test* GetStateMachineTest()
{
	static StateMachineTest test;
	return &test;
}
