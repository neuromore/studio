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
#include <Engine/Core/EventHandler.h>

using namespace Core;

// Test class that inherits from EventHandler
class TestEventHandlerClass : public EventHandler
{
public:
	TestEventHandlerClass() : EventHandler(), mProgressStartCalled(false), mProgressEndCalled(false) {}

	void OnProgressStart(bool showProgressText, bool showProgressValue, bool showSubProgressText, bool showSubProgressValue) override
	{
		mProgressStartCalled = true;
	}

	void OnProgressEnd() override
	{
		mProgressEndCalled = true;
	}

	bool mProgressStartCalled;
	bool mProgressEndCalled;
};

// Test EventHandler default construction
class TestEventHandlerConstruction : public TestCase
{
public:
	TestEventHandlerConstruction() : TestCase("EventHandler default construction") {}

	bool Run() override
	{
		TestEventHandlerClass handler;

		// By default, accept events should be enabled
		bool passed = (handler.GetAcceptEvents() == true);

		mPassed = passed;
		return passed;
	}
};

// Test EventHandler SetAcceptEvents
class TestEventHandlerSetAcceptEvents : public TestCase
{
public:
	TestEventHandlerSetAcceptEvents() : TestCase("EventHandler SetAcceptEvents") {}

	bool Run() override
	{
		TestEventHandlerClass handler;

		handler.SetAcceptEvents(false);
		bool passed = (handler.GetAcceptEvents() == false);

		handler.SetAcceptEvents(true);
		passed = passed && (handler.GetAcceptEvents() == true);

		handler.SetAcceptEvents();  // Default param is true
		passed = passed && (handler.GetAcceptEvents() == true);

		mPassed = passed;
		return passed;
	}
};

// Test EventHandler toggle accept events
class TestEventHandlerToggle : public TestCase
{
public:
	TestEventHandlerToggle() : TestCase("EventHandler toggle accept events") {}

	bool Run() override
	{
		TestEventHandlerClass handler;

		bool passed = (handler.GetAcceptEvents() == true);

		handler.SetAcceptEvents(false);
		passed = passed && (handler.GetAcceptEvents() == false);

		handler.SetAcceptEvents(true);
		passed = passed && (handler.GetAcceptEvents() == true);

		mPassed = passed;
		return passed;
	}
};

// Test EventHandler callbacks can be called
class TestEventHandlerCallbacks : public TestCase
{
public:
	TestEventHandlerCallbacks() : TestCase("EventHandler callbacks") {}

	bool Run() override
	{
		TestEventHandlerClass handler;

		bool passed = (!handler.mProgressStartCalled);
		passed = passed && (!handler.mProgressEndCalled);

		handler.OnProgressStart(true, true, true, true);
		passed = passed && (handler.mProgressStartCalled);

		handler.OnProgressEnd();
		passed = passed && (handler.mProgressEndCalled);

		mPassed = passed;
		return passed;
	}
};

// Test multiple EventHandler instances
class TestEventHandlerMultipleInstances : public TestCase
{
public:
	TestEventHandlerMultipleInstances() : TestCase("EventHandler multiple instances") {}

	bool Run() override
	{
		TestEventHandlerClass handler1;
		TestEventHandlerClass handler2;

		// Each instance should have independent state
		handler1.SetAcceptEvents(false);
		handler2.SetAcceptEvents(true);

		bool passed = (handler1.GetAcceptEvents() == false);
		passed = passed && (handler2.GetAcceptEvents() == true);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class EventHandlerTest : public Test
{
public:
	EventHandlerTest() : Test("Core::EventHandler Tests") {}

	void Setup() override
	{
		AddTest(*new TestEventHandlerConstruction());
		AddTest(*new TestEventHandlerSetAcceptEvents());
		AddTest(*new TestEventHandlerToggle());
		AddTest(*new TestEventHandlerCallbacks());
		AddTest(*new TestEventHandlerMultipleInstances());
	}
};

Test* GetEventHandlerTest()
{
	static EventHandlerTest test;
	return &test;
}
