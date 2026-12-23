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
#include <Engine/Graph/ActionSet.h>
#include <Engine/Graph/Actions.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ActionSet default construction
class TestActionSetConstruction : public TestCase
{
public:
	TestActionSetConstruction() : TestCase("ActionSet default construction") {}

	bool Run() override
	{
		ActionSet actionSet;

		bool passed = (actionSet.GetNumActions() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ActionSet construction with name
class TestActionSetConstructionWithName : public TestCase
{
public:
	TestActionSetConstructionWithName() : TestCase("ActionSet construction with name") {}

	bool Run() override
	{
		ActionSet actionSet("TestSet");

		bool passed = (actionSet.GetNumActions() == 0);
		passed = passed && (strcmp(actionSet.GetInternalName(), "TestSet") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ActionSet SetInternalName
class TestActionSetSetInternalName : public TestCase
{
public:
	TestActionSetSetInternalName() : TestCase("ActionSet SetInternalName") {}

	bool Run() override
	{
		ActionSet actionSet;
		actionSet.SetInternalName("MyActionSet");

		bool passed = (strcmp(actionSet.GetInternalName(), "MyActionSet") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ActionSet Add action
class TestActionSetAddAction : public TestCase
{
public:
	TestActionSetAddAction() : TestCase("ActionSet Add action") {}

	bool Run() override
	{
		ActionSet actionSet;
		PlayAudioAction* action = new PlayAudioAction(nullptr);

		actionSet.Add(action);

		bool passed = (actionSet.GetNumActions() == 1);
		passed = passed && (actionSet.GetAction(0) == action);

		// ActionSet destructor will clean up

		mPassed = passed;
		return passed;
	}
};

// Test ActionSet Add multiple actions
class TestActionSetAddMultiple : public TestCase
{
public:
	TestActionSetAddMultiple() : TestCase("ActionSet Add multiple actions") {}

	bool Run() override
	{
		ActionSet actionSet;
		PlayAudioAction* action1 = new PlayAudioAction(nullptr);
		StopAudioAction* action2 = new StopAudioAction(nullptr);
		ShowTextAction* action3 = new ShowTextAction(nullptr);

		actionSet.Add(action1);
		actionSet.Add(action2);
		actionSet.Add(action3);

		bool passed = (actionSet.GetNumActions() == 3);
		passed = passed && (actionSet.GetAction(0) == action1);
		passed = passed && (actionSet.GetAction(1) == action2);
		passed = passed && (actionSet.GetAction(2) == action3);

		mPassed = passed;
		return passed;
	}
};

// Test ActionSet FindIndexByPointer
class TestActionSetFindIndex : public TestCase
{
public:
	TestActionSetFindIndex() : TestCase("ActionSet FindIndexByPointer") {}

	bool Run() override
	{
		ActionSet actionSet;
		PlayAudioAction* action1 = new PlayAudioAction(nullptr);
		StopAudioAction* action2 = new StopAudioAction(nullptr);

		actionSet.Add(action1);
		actionSet.Add(action2);

		bool passed = (actionSet.FindIndexByPointer(action1) == 0);
		passed = passed && (actionSet.FindIndexByPointer(action2) == 1);

		mPassed = passed;
		return passed;
	}
};

// Test ActionSet RemoveByIndex
class TestActionSetRemoveByIndex : public TestCase
{
public:
	TestActionSetRemoveByIndex() : TestCase("ActionSet RemoveByIndex") {}

	bool Run() override
	{
		ActionSet actionSet;
		PlayAudioAction* action1 = new PlayAudioAction(nullptr);
		StopAudioAction* action2 = new StopAudioAction(nullptr);

		actionSet.Add(action1);
		actionSet.Add(action2);

		actionSet.RemoveByIndex(0);

		bool passed = (actionSet.GetNumActions() == 1);
		passed = passed && (actionSet.GetAction(0) == action2);

		mPassed = passed;
		return passed;
	}
};

// Test ActionSet Clear
class TestActionSetClear : public TestCase
{
public:
	TestActionSetClear() : TestCase("ActionSet Clear") {}

	bool Run() override
	{
		ActionSet actionSet;
		actionSet.Add(new PlayAudioAction(nullptr));
		actionSet.Add(new StopAudioAction(nullptr));

		actionSet.Clear();

		bool passed = (actionSet.GetNumActions() == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ActionSetTest : public Test
{
public:
	ActionSetTest() : Test("Graph::ActionSet Tests") {}

	void Setup() override
	{
		AddTest(*new TestActionSetConstruction());
		AddTest(*new TestActionSetConstructionWithName());
		AddTest(*new TestActionSetSetInternalName());
		AddTest(*new TestActionSetAddAction());
		AddTest(*new TestActionSetAddMultiple());
		AddTest(*new TestActionSetFindIndex());
		AddTest(*new TestActionSetRemoveByIndex());
		AddTest(*new TestActionSetClear());
	}
};

Test* GetActionSetTest()
{
	static ActionSetTest test;
	return &test;
}
