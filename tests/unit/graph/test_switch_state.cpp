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
#include <Engine/Graph/SwitchState.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SwitchState construction
class TestSwitchStateConstruction : public TestCase
{
public:
	TestSwitchStateConstruction() : TestCase("SwitchState construction") {}

	bool Run() override
	{
		SwitchState* state = new SwitchState(nullptr);

		bool passed = (state != nullptr);

		delete state;

		mPassed = passed;
		return passed;
	}
};

// Test SwitchState GetType
class TestSwitchStateGetType : public TestCase
{
public:
	TestSwitchStateGetType() : TestCase("SwitchState GetType") {}

	bool Run() override
	{
		SwitchState state(nullptr);

		bool passed = (state.GetType() == SwitchState::TYPE_ID);
		passed = passed && (state.GetType() == 0x1009);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchState GetBaseType
class TestSwitchStateGetBaseType : public TestCase
{
public:
	TestSwitchStateGetBaseType() : TestCase("SwitchState GetBaseType") {}

	bool Run() override
	{
		SwitchState state(nullptr);

		bool passed = (state.GetBaseType() == State::BASE_TYPE);
		passed = passed && (state.GetBaseType() == 0x006);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchState GetReadableType
class TestSwitchStateGetReadableType : public TestCase
{
public:
	TestSwitchStateGetReadableType() : TestCase("SwitchState GetReadableType") {}

	bool Run() override
	{
		SwitchState state(nullptr);

		bool passed = (strcmp(state.GetReadableType(), "Switch") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchState GetTypeUuid
class TestSwitchStateGetTypeUuid : public TestCase
{
public:
	TestSwitchStateGetTypeUuid() : TestCase("SwitchState GetTypeUuid") {}

	bool Run() override
	{
		SwitchState state(nullptr);

		const char* uuid = state.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, SwitchState::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchState GetRuleName
class TestSwitchStateGetRuleName : public TestCase
{
public:
	TestSwitchStateGetRuleName() : TestCase("SwitchState GetRuleName") {}

	bool Run() override
	{
		SwitchState state(nullptr);

		bool passed = (strcmp(state.GetRuleName(), "STATE_Switch") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchState GetColor
class TestSwitchStateGetColor : public TestCase
{
public:
	TestSwitchStateGetColor() : TestCase("SwitchState GetColor") {}

	bool Run() override
	{
		SwitchState state(nullptr);

		Color color = state.GetColor();
		// Expected: RGBA(33, 234, 191)
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SwitchState Clone
class TestSwitchStateClone : public TestCase
{
public:
	TestSwitchStateClone() : TestCase("SwitchState Clone") {}

	bool Run() override
	{
		SwitchState state(nullptr);

		GraphObject* cloned = state.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == SwitchState::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SwitchState GetPaletteCategory
class TestSwitchStateGetPaletteCategory : public TestCase
{
public:
	TestSwitchStateGetPaletteCategory() : TestCase("SwitchState GetPaletteCategory") {}

	bool Run() override
	{
		SwitchState state(nullptr);

		bool passed = (state.GetPaletteCategory() == State::CATEGORY_GENERAL);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SwitchStateTest : public Test
{
public:
	SwitchStateTest() : Test("Graph::SwitchState Tests") {}

	void Setup() override
	{
		AddTest(*new TestSwitchStateConstruction());
		AddTest(*new TestSwitchStateGetType());
		AddTest(*new TestSwitchStateGetBaseType());
		AddTest(*new TestSwitchStateGetReadableType());
		AddTest(*new TestSwitchStateGetTypeUuid());
		AddTest(*new TestSwitchStateGetRuleName());
		AddTest(*new TestSwitchStateGetColor());
		AddTest(*new TestSwitchStateClone());
		AddTest(*new TestSwitchStateGetPaletteCategory());
	}
};

Test* GetSwitchStateTest()
{
	static SwitchStateTest test;
	return &test;
}
