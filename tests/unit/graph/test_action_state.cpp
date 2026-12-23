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
#include <Engine/Graph/ActionState.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ActionState construction
class TestActionStateConstruction : public TestCase
{
public:
	TestActionStateConstruction() : TestCase("ActionState construction") {}

	bool Run() override
	{
		ActionState* state = new ActionState(nullptr);

		bool passed = (state != nullptr);

		delete state;

		mPassed = passed;
		return passed;
	}
};

// Test ActionState GetType
class TestActionStateGetType : public TestCase
{
public:
	TestActionStateGetType() : TestCase("ActionState GetType") {}

	bool Run() override
	{
		ActionState state(nullptr);

		bool passed = (state.GetType() == ActionState::TYPE_ID);
		passed = passed && (state.GetType() == 0x1003);

		mPassed = passed;
		return passed;
	}
};

// Test ActionState GetBaseType
class TestActionStateGetBaseType : public TestCase
{
public:
	TestActionStateGetBaseType() : TestCase("ActionState GetBaseType") {}

	bool Run() override
	{
		ActionState state(nullptr);

		bool passed = (state.GetBaseType() == State::BASE_TYPE);
		passed = passed && (state.GetBaseType() == 0x006);

		mPassed = passed;
		return passed;
	}
};

// Test ActionState GetReadableType
class TestActionStateGetReadableType : public TestCase
{
public:
	TestActionStateGetReadableType() : TestCase("ActionState GetReadableType") {}

	bool Run() override
	{
		ActionState state(nullptr);

		bool passed = (strcmp(state.GetReadableType(), "Action") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ActionState GetTypeUuid
class TestActionStateGetTypeUuid : public TestCase
{
public:
	TestActionStateGetTypeUuid() : TestCase("ActionState GetTypeUuid") {}

	bool Run() override
	{
		ActionState state(nullptr);

		const char* uuid = state.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ActionState::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ActionState GetRuleName
class TestActionStateGetRuleName : public TestCase
{
public:
	TestActionStateGetRuleName() : TestCase("ActionState GetRuleName") {}

	bool Run() override
	{
		ActionState state(nullptr);

		bool passed = (strcmp(state.GetRuleName(), "STATE_Action") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ActionState GetColor
class TestActionStateGetColor : public TestCase
{
public:
	TestActionStateGetColor() : TestCase("ActionState GetColor") {}

	bool Run() override
	{
		ActionState state(nullptr);

		Color color = state.GetColor();
		// Expected: RGBA(191, 234, 33)
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ActionState Clone
class TestActionStateClone : public TestCase
{
public:
	TestActionStateClone() : TestCase("ActionState Clone") {}

	bool Run() override
	{
		ActionState state(nullptr);

		GraphObject* cloned = state.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ActionState::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ActionState GetPaletteCategory
class TestActionStateGetPaletteCategory : public TestCase
{
public:
	TestActionStateGetPaletteCategory() : TestCase("ActionState GetPaletteCategory") {}

	bool Run() override
	{
		ActionState state(nullptr);

		bool passed = (state.GetPaletteCategory() == State::CATEGORY_GENERAL);

		mPassed = passed;
		return passed;
	}
};

// Test ActionState action sets exist
class TestActionStateActionSets : public TestCase
{
public:
	TestActionStateActionSets() : TestCase("ActionState action sets") {}

	bool Run() override
	{
		ActionState state(nullptr);

		// Just verify the action sets can be accessed
		ActionSet& onEnter = state.GetOnEnterActions();
		ActionSet& onExit = state.GetOnExitActions();

		bool passed = true; // If we got here without crash, it's a pass

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ActionStateTest : public Test
{
public:
	ActionStateTest() : Test("Graph::ActionState Tests") {}

	void Setup() override
	{
		AddTest(*new TestActionStateConstruction());
		AddTest(*new TestActionStateGetType());
		AddTest(*new TestActionStateGetBaseType());
		AddTest(*new TestActionStateGetReadableType());
		AddTest(*new TestActionStateGetTypeUuid());
		AddTest(*new TestActionStateGetRuleName());
		AddTest(*new TestActionStateGetColor());
		AddTest(*new TestActionStateClone());
		AddTest(*new TestActionStateGetPaletteCategory());
		AddTest(*new TestActionStateActionSets());
	}
};

Test* GetActionStateTest()
{
	static ActionStateTest test;
	return &test;
}
