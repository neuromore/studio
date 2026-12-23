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
#include <Engine/Graph/TimerState.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test TimerState construction
class TestTimerStateConstruction : public TestCase
{
public:
	TestTimerStateConstruction() : TestCase("TimerState construction") {}

	bool Run() override
	{
		TimerState* state = new TimerState(nullptr);

		bool passed = (state != nullptr);

		delete state;

		mPassed = passed;
		return passed;
	}
};

// Test TimerState GetType
class TestTimerStateGetType : public TestCase
{
public:
	TestTimerStateGetType() : TestCase("TimerState GetType") {}

	bool Run() override
	{
		TimerState state(nullptr);

		bool passed = (state.GetType() == TimerState::TYPE_ID);
		passed = passed && (state.GetType() == 0x1007);

		mPassed = passed;
		return passed;
	}
};

// Test TimerState GetBaseType
class TestTimerStateGetBaseType : public TestCase
{
public:
	TestTimerStateGetBaseType() : TestCase("TimerState GetBaseType") {}

	bool Run() override
	{
		TimerState state(nullptr);

		bool passed = (state.GetBaseType() == State::BASE_TYPE);
		passed = passed && (state.GetBaseType() == 0x006);

		mPassed = passed;
		return passed;
	}
};

// Test TimerState GetReadableType
class TestTimerStateGetReadableType : public TestCase
{
public:
	TestTimerStateGetReadableType() : TestCase("TimerState GetReadableType") {}

	bool Run() override
	{
		TimerState state(nullptr);

		bool passed = (strcmp(state.GetReadableType(), "Timer") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test TimerState GetTypeUuid
class TestTimerStateGetTypeUuid : public TestCase
{
public:
	TestTimerStateGetTypeUuid() : TestCase("TimerState GetTypeUuid") {}

	bool Run() override
	{
		TimerState state(nullptr);

		const char* uuid = state.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, TimerState::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test TimerState GetRuleName
class TestTimerStateGetRuleName : public TestCase
{
public:
	TestTimerStateGetRuleName() : TestCase("TimerState GetRuleName") {}

	bool Run() override
	{
		TimerState state(nullptr);

		bool passed = (strcmp(state.GetRuleName(), "STATE_Timer") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test TimerState GetColor
class TestTimerStateGetColor : public TestCase
{
public:
	TestTimerStateGetColor() : TestCase("TimerState GetColor") {}

	bool Run() override
	{
		TimerState state(nullptr);

		Color color = state.GetColor();
		// Expected: RGBA(33, 191, 234)
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test TimerState Clone
class TestTimerStateClone : public TestCase
{
public:
	TestTimerStateClone() : TestCase("TimerState Clone") {}

	bool Run() override
	{
		TimerState state(nullptr);

		GraphObject* cloned = state.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == TimerState::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test TimerState GetPaletteCategory
class TestTimerStateGetPaletteCategory : public TestCase
{
public:
	TestTimerStateGetPaletteCategory() : TestCase("TimerState GetPaletteCategory") {}

	bool Run() override
	{
		TimerState state(nullptr);

		bool passed = (state.GetPaletteCategory() == State::CATEGORY_GENERAL);

		mPassed = passed;
		return passed;
	}
};

// Test TimerState attribute constants
class TestTimerStateAttributeConstants : public TestCase
{
public:
	TestTimerStateAttributeConstants() : TestCase("TimerState attribute constants") {}

	bool Run() override
	{
		bool passed = (TimerState::ATTRIB_INTERVAL == State::NUM_STATE_ATTRIBUTES);
		passed = passed && (TimerState::ATTRIB_STARTACTIVE == State::NUM_STATE_ATTRIBUTES + 1);
		passed = passed && (TimerState::ATTRIB_ENTRYMODE == State::NUM_STATE_ATTRIBUTES + 2);
		passed = passed && (TimerState::ATTRIB_LOOPMODE == State::NUM_STATE_ATTRIBUTES + 3);
		passed = passed && (TimerState::ATTRIB_NUMLOOPS == State::NUM_STATE_ATTRIBUTES + 4);
		passed = passed && (TimerState::ATTRIB_FIRSTTICK == State::NUM_STATE_ATTRIBUTES + 5);

		mPassed = passed;
		return passed;
	}
};

// Test TimerState entry mode enum
class TestTimerStateEntryModeEnum : public TestCase
{
public:
	TestTimerStateEntryModeEnum() : TestCase("TimerState entry mode enum") {}

	bool Run() override
	{
		bool passed = (TimerState::ENTRYMODE_START == 0);
		passed = passed && (TimerState::ENTRYMODE_RESTART == 1);
		passed = passed && (TimerState::ENTRYMODE_TOGGLE == 2);
		passed = passed && (TimerState::NUM_ENTRYMODES == 3);

		mPassed = passed;
		return passed;
	}
};

// Test TimerState loop mode enum
class TestTimerStateLoopModeEnum : public TestCase
{
public:
	TestTimerStateLoopModeEnum() : TestCase("TimerState loop mode enum") {}

	bool Run() override
	{
		bool passed = (TimerState::LOOPMODE_NONE == 0);
		passed = passed && (TimerState::LOOPMODE_COUNT == 1);
		passed = passed && (TimerState::LOOPMODE_FOREVER == 2);
		passed = passed && (TimerState::NUM_LOOPMODES == 3);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class TimerStateTest : public Test
{
public:
	TimerStateTest() : Test("Graph::TimerState Tests") {}

	void Setup() override
	{
		AddTest(*new TestTimerStateConstruction());
		AddTest(*new TestTimerStateGetType());
		AddTest(*new TestTimerStateGetBaseType());
		AddTest(*new TestTimerStateGetReadableType());
		AddTest(*new TestTimerStateGetTypeUuid());
		AddTest(*new TestTimerStateGetRuleName());
		AddTest(*new TestTimerStateGetColor());
		AddTest(*new TestTimerStateClone());
		AddTest(*new TestTimerStateGetPaletteCategory());
		AddTest(*new TestTimerStateAttributeConstants());
		AddTest(*new TestTimerStateEntryModeEnum());
		AddTest(*new TestTimerStateLoopModeEnum());
	}
};

Test* GetTimerStateTest()
{
	static TimerStateTest test;
	return &test;
}
