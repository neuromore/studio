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
#include <Engine/Graph/Actions.h>
#include <Engine/Graph/Action.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test PlayAudioAction construction and type
class TestPlayAudioAction : public TestCase
{
public:
	TestPlayAudioAction() : TestCase("PlayAudioAction construction and type") {}

	bool Run() override
	{
		PlayAudioAction* action = new PlayAudioAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == PlayAudioAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00700);
		passed = passed && (strcmp(action->GetReadableType(), "Play Audio Action") == 0);
		passed = passed && (action->GetBaseType() == Action::BASE_TYPE);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test StopAudioAction
class TestStopAudioAction : public TestCase
{
public:
	TestStopAudioAction() : TestCase("StopAudioAction construction and type") {}

	bool Run() override
	{
		StopAudioAction* action = new StopAudioAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == StopAudioAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00701);
		passed = passed && (strcmp(action->GetReadableType(), "Stop Audio Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test PauseAudioAction
class TestPauseAudioAction : public TestCase
{
public:
	TestPauseAudioAction() : TestCase("PauseAudioAction construction and type") {}

	bool Run() override
	{
		PauseAudioAction* action = new PauseAudioAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == PauseAudioAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00712);
		passed = passed && (strcmp(action->GetReadableType(), "Pause Audio Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test SeekAudioAction
class TestSeekAudioAction : public TestCase
{
public:
	TestSeekAudioAction() : TestCase("SeekAudioAction construction and type") {}

	bool Run() override
	{
		SeekAudioAction* action = new SeekAudioAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == SeekAudioAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00715);
		passed = passed && (strcmp(action->GetReadableType(), "Seek Audio Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test ShowImageAction
class TestShowImageAction : public TestCase
{
public:
	TestShowImageAction() : TestCase("ShowImageAction construction and type") {}

	bool Run() override
	{
		ShowImageAction* action = new ShowImageAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == ShowImageAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00702);
		passed = passed && (strcmp(action->GetReadableType(), "Show Image Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test HideImageAction
class TestHideImageAction : public TestCase
{
public:
	TestHideImageAction() : TestCase("HideImageAction construction and type") {}

	bool Run() override
	{
		HideImageAction* action = new HideImageAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == HideImageAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00703);
		passed = passed && (strcmp(action->GetReadableType(), "Hide Image Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test ShowTextAction
class TestShowTextAction : public TestCase
{
public:
	TestShowTextAction() : TestCase("ShowTextAction construction and type") {}

	bool Run() override
	{
		ShowTextAction* action = new ShowTextAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == ShowTextAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00704);
		passed = passed && (strcmp(action->GetReadableType(), "Show Text Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test HideTextAction
class TestHideTextAction : public TestCase
{
public:
	TestHideTextAction() : TestCase("HideTextAction construction and type") {}

	bool Run() override
	{
		HideTextAction* action = new HideTextAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == HideTextAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00705);
		passed = passed && (strcmp(action->GetReadableType(), "Hide Text Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test CommandAction
class TestCommandAction : public TestCase
{
public:
	TestCommandAction() : TestCase("CommandAction construction and type") {}

	bool Run() override
	{
		CommandAction* action = new CommandAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == CommandAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00706);
		passed = passed && (strcmp(action->GetReadableType(), "Command Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test PlayVideoAction
class TestPlayVideoAction : public TestCase
{
public:
	TestPlayVideoAction() : TestCase("PlayVideoAction construction and type") {}

	bool Run() override
	{
		PlayVideoAction* action = new PlayVideoAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == PlayVideoAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00707);
		passed = passed && (strcmp(action->GetReadableType(), "Play Video Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test StopVideoAction
class TestStopVideoAction : public TestCase
{
public:
	TestStopVideoAction() : TestCase("StopVideoAction construction and type") {}

	bool Run() override
	{
		StopVideoAction* action = new StopVideoAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == StopVideoAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00708);
		passed = passed && (strcmp(action->GetReadableType(), "Stop Video Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test ParameterAction
class TestParameterAction : public TestCase
{
public:
	TestParameterAction() : TestCase("ParameterAction construction and type") {}

	bool Run() override
	{
		ParameterAction* action = new ParameterAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == ParameterAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00709);
		passed = passed && (strcmp(action->GetReadableType(), "Parameter Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test ClearButtonsAction
class TestClearButtonsAction : public TestCase
{
public:
	TestClearButtonsAction() : TestCase("ClearButtonsAction construction and type") {}

	bool Run() override
	{
		ClearButtonsAction* action = new ClearButtonsAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == ClearButtonsAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00710);
		passed = passed && (strcmp(action->GetReadableType(), "Clear Buttons Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test SetBackgroundColorAction
class TestSetBackgroundColorAction : public TestCase
{
public:
	TestSetBackgroundColorAction() : TestCase("SetBackgroundColorAction construction and type") {}

	bool Run() override
	{
		SetBackgroundColorAction* action = new SetBackgroundColorAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == SetBackgroundColorAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00711);
		passed = passed && (strcmp(action->GetReadableType(), "Set Background Color Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test OpenUrlAction
class TestOpenUrlAction : public TestCase
{
public:
	TestOpenUrlAction() : TestCase("OpenUrlAction construction and type") {}

	bool Run() override
	{
		OpenUrlAction* action = new OpenUrlAction(nullptr);

		bool passed = (action != nullptr);
		passed = passed && (action->GetType() == OpenUrlAction::TYPE_ID);
		passed = passed && (action->GetType() == 0x00716);
		passed = passed && (strcmp(action->GetReadableType(), "Open URL Action") == 0);

		delete action;

		mPassed = passed;
		return passed;
	}
};

// Test Action BASE_TYPE
class TestActionBaseType : public TestCase
{
public:
	TestActionBaseType() : TestCase("Action BASE_TYPE constant") {}

	bool Run() override
	{
		bool passed = (Action::BASE_TYPE == 0x005);

		mPassed = passed;
		return passed;
	}
};

// Test Action AssetType enum
class TestActionAssetTypeEnum : public TestCase
{
public:
	TestActionAssetTypeEnum() : TestCase("Action AssetType enum") {}

	bool Run() override
	{
		bool passed = (Action::ASSET_NONE == 0);
		passed = passed && (Action::ASSET_AUDIO == 1);
		passed = passed && (Action::ASSET_VIDEO == 2);
		passed = passed && (Action::ASSET_IMAGE == 3);

		mPassed = passed;
		return passed;
	}
};

// Test ParameterAction function enum
class TestParameterActionFunctionEnum : public TestCase
{
public:
	TestParameterActionFunctionEnum() : TestCase("ParameterAction function enum") {}

	bool Run() override
	{
		bool passed = (ParameterAction::FUNCTION_SET == 0);
		passed = passed && (ParameterAction::FUNCTION_INCREASE == 1);
		passed = passed && (ParameterAction::FUNCTION_DECREASE == 2);
		passed = passed && (ParameterAction::FUNCTION_SCALE == 3);
		passed = passed && (ParameterAction::FUNCTION_RANDOM == 4);
		passed = passed && (ParameterAction::FUNCTION_FEEDBACK == 5);
		passed = passed && (ParameterAction::FUNCTION_MULTIFEEDBACK == 6);
		passed = passed && (ParameterAction::FUNCTION_NUMFUNCTIONS == 7);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ActionsTest : public Test
{
public:
	ActionsTest() : Test("Graph::Actions Tests") {}

	void Setup() override
	{
		AddTest(*new TestPlayAudioAction());
		AddTest(*new TestStopAudioAction());
		AddTest(*new TestPauseAudioAction());
		AddTest(*new TestSeekAudioAction());
		AddTest(*new TestShowImageAction());
		AddTest(*new TestHideImageAction());
		AddTest(*new TestShowTextAction());
		AddTest(*new TestHideTextAction());
		AddTest(*new TestCommandAction());
		AddTest(*new TestPlayVideoAction());
		AddTest(*new TestStopVideoAction());
		AddTest(*new TestParameterAction());
		AddTest(*new TestClearButtonsAction());
		AddTest(*new TestSetBackgroundColorAction());
		AddTest(*new TestOpenUrlAction());
		AddTest(*new TestActionBaseType());
		AddTest(*new TestActionAssetTypeEnum());
		AddTest(*new TestParameterActionFunctionEnum());
	}
};

Test* GetActionsTest()
{
	static ActionsTest test;
	return &test;
}
