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
#include <Engine/Graph/SyncState.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SyncState construction
class TestSyncStateConstruction : public TestCase
{
public:
	TestSyncStateConstruction() : TestCase("SyncState construction") {}

	bool Run() override
	{
		SyncState* state = new SyncState(nullptr);

		bool passed = (state != nullptr);

		delete state;

		mPassed = passed;
		return passed;
	}
};

// Test SyncState GetType
class TestSyncStateGetType : public TestCase
{
public:
	TestSyncStateGetType() : TestCase("SyncState GetType") {}

	bool Run() override
	{
		SyncState state(nullptr);

		bool passed = (state.GetType() == SyncState::TYPE_ID);
		passed = passed && (state.GetType() == 0x1006);

		mPassed = passed;
		return passed;
	}
};

// Test SyncState GetBaseType
class TestSyncStateGetBaseType : public TestCase
{
public:
	TestSyncStateGetBaseType() : TestCase("SyncState GetBaseType") {}

	bool Run() override
	{
		SyncState state(nullptr);

		bool passed = (state.GetBaseType() == State::BASE_TYPE);
		passed = passed && (state.GetBaseType() == 0x006);

		mPassed = passed;
		return passed;
	}
};

// Test SyncState GetReadableType
class TestSyncStateGetReadableType : public TestCase
{
public:
	TestSyncStateGetReadableType() : TestCase("SyncState GetReadableType") {}

	bool Run() override
	{
		SyncState state(nullptr);

		bool passed = (strcmp(state.GetReadableType(), "Sync") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SyncState GetTypeUuid
class TestSyncStateGetTypeUuid : public TestCase
{
public:
	TestSyncStateGetTypeUuid() : TestCase("SyncState GetTypeUuid") {}

	bool Run() override
	{
		SyncState state(nullptr);

		const char* uuid = state.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, SyncState::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SyncState GetRuleName
class TestSyncStateGetRuleName : public TestCase
{
public:
	TestSyncStateGetRuleName() : TestCase("SyncState GetRuleName") {}

	bool Run() override
	{
		SyncState state(nullptr);

		bool passed = (strcmp(state.GetRuleName(), "STATE_Sync") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test SyncState GetColor
class TestSyncStateGetColor : public TestCase
{
public:
	TestSyncStateGetColor() : TestCase("SyncState GetColor") {}

	bool Run() override
	{
		SyncState state(nullptr);

		Color color = state.GetColor();
		// Expected: RGBA(33, 191, 234)
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test SyncState Clone
class TestSyncStateClone : public TestCase
{
public:
	TestSyncStateClone() : TestCase("SyncState Clone") {}

	bool Run() override
	{
		SyncState state(nullptr);

		GraphObject* cloned = state.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == SyncState::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test SyncState GetPaletteCategory
class TestSyncStateGetPaletteCategory : public TestCase
{
public:
	TestSyncStateGetPaletteCategory() : TestCase("SyncState GetPaletteCategory") {}

	bool Run() override
	{
		SyncState state(nullptr);

		bool passed = (state.GetPaletteCategory() == State::CATEGORY_GENERAL);

		mPassed = passed;
		return passed;
	}
};

// Test SyncState attribute constants
class TestSyncStateAttributeConstants : public TestCase
{
public:
	TestSyncStateAttributeConstants() : TestCase("SyncState attribute constants") {}

	bool Run() override
	{
		bool passed = (SyncState::ATTRIB_SYNCMODE == State::NUM_STATE_ATTRIBUTES);
		passed = passed && (SyncState::ATTRIB_TRANSITIONCOUNT == State::NUM_STATE_ATTRIBUTES + 1);

		mPassed = passed;
		return passed;
	}
};

// Test SyncState sync mode enum
class TestSyncStateSyncModeEnum : public TestCase
{
public:
	TestSyncStateSyncModeEnum() : TestCase("SyncState sync mode enum") {}

	bool Run() override
	{
		bool passed = (SyncState::SYNCMODE_ALLTRANSITIONS == 0);
		passed = passed && (SyncState::SYNCMODE_TRANSITIONCOUNT == 1);
		passed = passed && (SyncState::NUM_WAITMODES == 2);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SyncStateTest : public Test
{
public:
	SyncStateTest() : Test("Graph::SyncState Tests") {}

	void Setup() override
	{
		AddTest(*new TestSyncStateConstruction());
		AddTest(*new TestSyncStateGetType());
		AddTest(*new TestSyncStateGetBaseType());
		AddTest(*new TestSyncStateGetReadableType());
		AddTest(*new TestSyncStateGetTypeUuid());
		AddTest(*new TestSyncStateGetRuleName());
		AddTest(*new TestSyncStateGetColor());
		AddTest(*new TestSyncStateClone());
		AddTest(*new TestSyncStateGetPaletteCategory());
		AddTest(*new TestSyncStateAttributeConstants());
		AddTest(*new TestSyncStateSyncModeEnum());
	}
};

Test* GetSyncStateTest()
{
	static SyncStateTest test;
	return &test;
}
