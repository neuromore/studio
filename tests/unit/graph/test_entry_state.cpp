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
#include <Engine/Graph/EntryState.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test EntryState construction
class TestEntryStateConstruction : public TestCase
{
public:
	TestEntryStateConstruction() : TestCase("EntryState construction") {}

	bool Run() override
	{
		EntryState* state = new EntryState(nullptr);

		bool passed = (state != nullptr);

		delete state;

		mPassed = passed;
		return passed;
	}
};

// Test EntryState GetType
class TestEntryStateGetType : public TestCase
{
public:
	TestEntryStateGetType() : TestCase("EntryState GetType") {}

	bool Run() override
	{
		EntryState state(nullptr);

		bool passed = (state.GetType() == EntryState::TYPE_ID);
		passed = passed && (state.GetType() == 0x1004);

		mPassed = passed;
		return passed;
	}
};

// Test EntryState GetBaseType
class TestEntryStateGetBaseType : public TestCase
{
public:
	TestEntryStateGetBaseType() : TestCase("EntryState GetBaseType") {}

	bool Run() override
	{
		EntryState state(nullptr);

		bool passed = (state.GetBaseType() == State::BASE_TYPE);
		passed = passed && (state.GetBaseType() == 0x006);

		mPassed = passed;
		return passed;
	}
};

// Test EntryState GetReadableType
class TestEntryStateGetReadableType : public TestCase
{
public:
	TestEntryStateGetReadableType() : TestCase("EntryState GetReadableType") {}

	bool Run() override
	{
		EntryState state(nullptr);

		bool passed = (strcmp(state.GetReadableType(), "Start") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test EntryState GetTypeUuid
class TestEntryStateGetTypeUuid : public TestCase
{
public:
	TestEntryStateGetTypeUuid() : TestCase("EntryState GetTypeUuid") {}

	bool Run() override
	{
		EntryState state(nullptr);

		const char* uuid = state.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, EntryState::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test EntryState GetRuleName
class TestEntryStateGetRuleName : public TestCase
{
public:
	TestEntryStateGetRuleName() : TestCase("EntryState GetRuleName") {}

	bool Run() override
	{
		EntryState state(nullptr);

		bool passed = (strcmp(state.GetRuleName(), "STATE_Start") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test EntryState GetColor
class TestEntryStateGetColor : public TestCase
{
public:
	TestEntryStateGetColor() : TestCase("EntryState GetColor") {}

	bool Run() override
	{
		EntryState state(nullptr);

		Color color = state.GetColor();
		// Expected: RGBA(33, 234, 91)
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test EntryState Clone
class TestEntryStateClone : public TestCase
{
public:
	TestEntryStateClone() : TestCase("EntryState Clone") {}

	bool Run() override
	{
		EntryState state(nullptr);

		GraphObject* cloned = state.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == EntryState::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test EntryState GetPaletteCategory
class TestEntryStateGetPaletteCategory : public TestCase
{
public:
	TestEntryStateGetPaletteCategory() : TestCase("EntryState GetPaletteCategory") {}

	bool Run() override
	{
		EntryState state(nullptr);

		bool passed = (state.GetPaletteCategory() == State::CATEGORY_GENERAL);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class EntryStateTest : public Test
{
public:
	EntryStateTest() : Test("Graph::EntryState Tests") {}

	void Setup() override
	{
		AddTest(*new TestEntryStateConstruction());
		AddTest(*new TestEntryStateGetType());
		AddTest(*new TestEntryStateGetBaseType());
		AddTest(*new TestEntryStateGetReadableType());
		AddTest(*new TestEntryStateGetTypeUuid());
		AddTest(*new TestEntryStateGetRuleName());
		AddTest(*new TestEntryStateGetColor());
		AddTest(*new TestEntryStateClone());
		AddTest(*new TestEntryStateGetPaletteCategory());
	}
};

Test* GetEntryStateTest()
{
	static EntryStateTest test;
	return &test;
}
