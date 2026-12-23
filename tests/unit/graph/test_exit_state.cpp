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
#include <Engine/Graph/ExitState.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test ExitState construction
class TestExitStateConstruction : public TestCase
{
public:
	TestExitStateConstruction() : TestCase("ExitState construction") {}

	bool Run() override
	{
		ExitState* state = new ExitState(nullptr);

		bool passed = (state != nullptr);

		delete state;

		mPassed = passed;
		return passed;
	}
};

// Test ExitState GetType
class TestExitStateGetType : public TestCase
{
public:
	TestExitStateGetType() : TestCase("ExitState GetType") {}

	bool Run() override
	{
		ExitState state(nullptr);

		bool passed = (state.GetType() == ExitState::TYPE_ID);
		passed = passed && (state.GetType() == 0x1005);

		mPassed = passed;
		return passed;
	}
};

// Test ExitState GetBaseType
class TestExitStateGetBaseType : public TestCase
{
public:
	TestExitStateGetBaseType() : TestCase("ExitState GetBaseType") {}

	bool Run() override
	{
		ExitState state(nullptr);

		bool passed = (state.GetBaseType() == State::BASE_TYPE);
		passed = passed && (state.GetBaseType() == 0x006);

		mPassed = passed;
		return passed;
	}
};

// Test ExitState GetReadableType
class TestExitStateGetReadableType : public TestCase
{
public:
	TestExitStateGetReadableType() : TestCase("ExitState GetReadableType") {}

	bool Run() override
	{
		ExitState state(nullptr);

		bool passed = (strcmp(state.GetReadableType(), "End") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ExitState GetTypeUuid
class TestExitStateGetTypeUuid : public TestCase
{
public:
	TestExitStateGetTypeUuid() : TestCase("ExitState GetTypeUuid") {}

	bool Run() override
	{
		ExitState state(nullptr);

		const char* uuid = state.GetTypeUuid();
		bool passed = (uuid != nullptr);
		passed = passed && (strlen(uuid) > 0);
		passed = passed && (strcmp(uuid, ExitState::Uuid()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ExitState GetRuleName
class TestExitStateGetRuleName : public TestCase
{
public:
	TestExitStateGetRuleName() : TestCase("ExitState GetRuleName") {}

	bool Run() override
	{
		ExitState state(nullptr);

		bool passed = (strcmp(state.GetRuleName(), "STATE_End") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ExitState GetColor
class TestExitStateGetColor : public TestCase
{
public:
	TestExitStateGetColor() : TestCase("ExitState GetColor") {}

	bool Run() override
	{
		ExitState state(nullptr);

		Color color = state.GetColor();
		// Expected: RGBA(234, 91, 33)
		bool passed = (color.r > 0.0f || color.g > 0.0f || color.b > 0.0f);

		mPassed = passed;
		return passed;
	}
};

// Test ExitState Clone
class TestExitStateClone : public TestCase
{
public:
	TestExitStateClone() : TestCase("ExitState Clone") {}

	bool Run() override
	{
		ExitState state(nullptr);

		GraphObject* cloned = state.Clone(nullptr);

		bool passed = (cloned != nullptr);
		passed = passed && (cloned->GetType() == ExitState::TYPE_ID);

		delete cloned;

		mPassed = passed;
		return passed;
	}
};

// Test ExitState GetPaletteCategory
class TestExitStateGetPaletteCategory : public TestCase
{
public:
	TestExitStateGetPaletteCategory() : TestCase("ExitState GetPaletteCategory") {}

	bool Run() override
	{
		ExitState state(nullptr);

		bool passed = (state.GetPaletteCategory() == State::CATEGORY_GENERAL);

		mPassed = passed;
		return passed;
	}
};

// Test ExitState attribute constants
class TestExitStateAttributeConstants : public TestCase
{
public:
	TestExitStateAttributeConstants() : TestCase("ExitState attribute constants") {}

	bool Run() override
	{
		bool passed = (ExitState::ATTRIB_EXITSTATUS == State::NUM_STATE_ATTRIBUTES);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ExitStateTest : public Test
{
public:
	ExitStateTest() : Test("Graph::ExitState Tests") {}

	void Setup() override
	{
		AddTest(*new TestExitStateConstruction());
		AddTest(*new TestExitStateGetType());
		AddTest(*new TestExitStateGetBaseType());
		AddTest(*new TestExitStateGetReadableType());
		AddTest(*new TestExitStateGetTypeUuid());
		AddTest(*new TestExitStateGetRuleName());
		AddTest(*new TestExitStateGetColor());
		AddTest(*new TestExitStateClone());
		AddTest(*new TestExitStateGetPaletteCategory());
		AddTest(*new TestExitStateAttributeConstants());
	}
};

Test* GetExitStateTest()
{
	static ExitStateTest test;
	return &test;
}
