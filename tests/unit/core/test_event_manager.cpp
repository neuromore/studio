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
#include <Engine/Core/EventManager.h>
#include <Engine/Core/EventHandler.h>

using namespace Core;

// Mock EventHandler to track event calls
class MockEventHandler : public EventHandler
{
public:
	MockEventHandler() : EventHandler(),
		mProgressStartCalled(false),
		mProgressEndCalled(false),
		mProgressValue(0.0f),
		mProgressText(""),
		mPrepareSessionCalled(false),
		mStartSessionCalled(false),
		mStopSessionCalled(false)
	{}

	void Reset()
	{
		mProgressStartCalled = false;
		mProgressEndCalled = false;
		mProgressValue = 0.0f;
		mProgressText = "";
		mPrepareSessionCalled = false;
		mStartSessionCalled = false;
		mStopSessionCalled = false;
	}

	void OnProgressStart(bool showProgressText, bool showProgressValue, bool showSubProgressText, bool showSubProgressValue) override
	{
		mProgressStartCalled = true;
	}

	void OnProgressEnd() override
	{
		mProgressEndCalled = true;
	}

	void OnProgressValue(float percentage) override
	{
		mProgressValue = percentage;
	}

	void OnProgressText(const char* text) override
	{
		mProgressText = text;
	}

	void OnPrepareSession() override
	{
		mPrepareSessionCalled = true;
	}

	void OnStartSession() override
	{
		mStartSessionCalled = true;
	}

	void OnStopSession() override
	{
		mStopSessionCalled = true;
	}

	bool mProgressStartCalled;
	bool mProgressEndCalled;
	float mProgressValue;
	const char* mProgressText;
	bool mPrepareSessionCalled;
	bool mStartSessionCalled;
	bool mStopSessionCalled;
};

// Test EventManager construction
// Note: In debug builds, EventManager adds an EventLogger handler automatically
class TestEventManagerConstruction : public TestCase
{
public:
	TestEventManagerConstruction() : TestCase("EventManager construction") {}

	bool Run() override
	{
		EventManager manager;

		// In release builds, should have 0 handlers
		// In debug builds (CORE_DEBUG), should have 1 handler (EventLogger)
#ifdef CORE_DEBUG
		bool passed = (manager.GetNumEventHandlers() == 1);
#else
		bool passed = (manager.GetNumEventHandlers() == 0);
#endif

		mPassed = passed;
		return passed;
	}
};

// Test adding event handler
class TestEventManagerAddHandler : public TestCase
{
public:
	TestEventManagerAddHandler() : TestCase("EventManager add handler") {}

	bool Run() override
	{
		EventManager manager;
		uint32 initialCount = manager.GetNumEventHandlers();
		MockEventHandler* handler = new MockEventHandler();

		manager.AddEventHandler(handler);

		bool passed = (manager.GetNumEventHandlers() == initialCount + 1);
		passed = passed && (manager.GetEventHandler(initialCount) == handler);

		manager.RemoveEventHandler(handler, true);  // delete from memory

		mPassed = passed;
		return passed;
	}
};

// Test adding multiple handlers
class TestEventManagerMultipleHandlers : public TestCase
{
public:
	TestEventManagerMultipleHandlers() : TestCase("EventManager multiple handlers") {}

	bool Run() override
	{
		EventManager manager;
		uint32 initialCount = manager.GetNumEventHandlers();
		MockEventHandler* handler1 = new MockEventHandler();
		MockEventHandler* handler2 = new MockEventHandler();
		MockEventHandler* handler3 = new MockEventHandler();

		manager.AddEventHandler(handler1);
		manager.AddEventHandler(handler2);
		manager.AddEventHandler(handler3);

		bool passed = (manager.GetNumEventHandlers() == initialCount + 3);

		manager.RemoveEventHandler(handler1, true);
		manager.RemoveEventHandler(handler2, true);
		manager.RemoveEventHandler(handler3, true);

		mPassed = passed;
		return passed;
	}
};

// Test removing event handler
class TestEventManagerRemoveHandler : public TestCase
{
public:
	TestEventManagerRemoveHandler() : TestCase("EventManager remove handler") {}

	bool Run() override
	{
		EventManager manager;
		uint32 initialCount = manager.GetNumEventHandlers();
		MockEventHandler* handler = new MockEventHandler();

		manager.AddEventHandler(handler);
		bool passed = (manager.GetNumEventHandlers() == initialCount + 1);

		manager.RemoveEventHandler(handler, true);
		passed = passed && (manager.GetNumEventHandlers() == initialCount);

		mPassed = passed;
		return passed;
	}
};

// Test removing handler by index
class TestEventManagerRemoveByIndex : public TestCase
{
public:
	TestEventManagerRemoveByIndex() : TestCase("EventManager remove by index") {}

	bool Run() override
	{
		EventManager manager;
		uint32 initialCount = manager.GetNumEventHandlers();
		MockEventHandler* handler1 = new MockEventHandler();
		MockEventHandler* handler2 = new MockEventHandler();

		manager.AddEventHandler(handler1);
		manager.AddEventHandler(handler2);

		bool passed = (manager.GetNumEventHandlers() == initialCount + 2);

		// Remove the first handler we added (at index initialCount)
		manager.RemoveEventHandler(initialCount, true);
		passed = passed && (manager.GetNumEventHandlers() == initialCount + 1);
		passed = passed && (manager.GetEventHandler(initialCount) == handler2);

		manager.RemoveEventHandler(initialCount, true);
		passed = passed && (manager.GetNumEventHandlers() == initialCount);

		mPassed = passed;
		return passed;
	}
};

// Test finding event handler index
class TestEventManagerFindIndex : public TestCase
{
public:
	TestEventManagerFindIndex() : TestCase("EventManager find handler index") {}

	bool Run() override
	{
		EventManager manager;
		uint32 initialCount = manager.GetNumEventHandlers();
		MockEventHandler* handler1 = new MockEventHandler();
		MockEventHandler* handler2 = new MockEventHandler();

		manager.AddEventHandler(handler1);
		manager.AddEventHandler(handler2);

		uint32 index1 = manager.FindEventHandlerIndex(handler1);
		uint32 index2 = manager.FindEventHandlerIndex(handler2);

		bool passed = (index1 == initialCount) && (index2 == initialCount + 1);

		manager.RemoveEventHandler(handler1, true);
		manager.RemoveEventHandler(handler2, true);

		mPassed = passed;
		return passed;
	}
};

// Test OnProgressStart event
class TestEventManagerProgressStart : public TestCase
{
public:
	TestEventManagerProgressStart() : TestCase("EventManager OnProgressStart") {}

	bool Run() override
	{
		EventManager manager;
		MockEventHandler* handler = new MockEventHandler();

		manager.AddEventHandler(handler);

		manager.OnProgressStart(true, true, true, true);

		bool passed = handler->mProgressStartCalled;
		// OnProgressStart also calls OnProgressValue(0.0f)
		passed = passed && (handler->mProgressValue == 0.0f);

		manager.RemoveEventHandler(handler, true);

		mPassed = passed;
		return passed;
	}
};

// Test OnProgressEnd event
class TestEventManagerProgressEnd : public TestCase
{
public:
	TestEventManagerProgressEnd() : TestCase("EventManager OnProgressEnd") {}

	bool Run() override
	{
		EventManager manager;
		MockEventHandler* handler = new MockEventHandler();

		manager.AddEventHandler(handler);

		manager.OnProgressEnd();

		bool passed = handler->mProgressEndCalled;
		// OnProgressEnd also calls OnProgressValue(100.0f)
		passed = passed && (handler->mProgressValue == 100.0f);

		manager.RemoveEventHandler(handler, true);

		mPassed = passed;
		return passed;
	}
};

// Test OnProgressValue event
class TestEventManagerProgressValue : public TestCase
{
public:
	TestEventManagerProgressValue() : TestCase("EventManager OnProgressValue") {}

	bool Run() override
	{
		EventManager manager;
		MockEventHandler* handler = new MockEventHandler();

		manager.AddEventHandler(handler);

		manager.OnProgressValue(50.0f);

		bool passed = (handler->mProgressValue == 50.0f);

		manager.RemoveEventHandler(handler, true);

		mPassed = passed;
		return passed;
	}
};

// Test OnProgressText event
class TestEventManagerProgressText : public TestCase
{
public:
	TestEventManagerProgressText() : TestCase("EventManager OnProgressText") {}

	bool Run() override
	{
		EventManager manager;
		MockEventHandler* handler = new MockEventHandler();

		manager.AddEventHandler(handler);

		manager.OnProgressText("Loading...");

		bool passed = (strcmp(handler->mProgressText, "Loading...") == 0);

		manager.RemoveEventHandler(handler, true);

		mPassed = passed;
		return passed;
	}
};

// Test session events
class TestEventManagerSessionEvents : public TestCase
{
public:
	TestEventManagerSessionEvents() : TestCase("EventManager session events") {}

	bool Run() override
	{
		EventManager manager;
		MockEventHandler* handler = new MockEventHandler();

		manager.AddEventHandler(handler);

		manager.OnPrepareSession();
		bool passed = handler->mPrepareSessionCalled;

		manager.OnStartSession();
		passed = passed && handler->mStartSessionCalled;

		manager.OnStopSession();
		passed = passed && handler->mStopSessionCalled;

		manager.RemoveEventHandler(handler, true);

		mPassed = passed;
		return passed;
	}
};

// Test events dispatched to multiple handlers
class TestEventManagerMultipleHandlerDispatch : public TestCase
{
public:
	TestEventManagerMultipleHandlerDispatch() : TestCase("EventManager multiple handler dispatch") {}

	bool Run() override
	{
		EventManager manager;
		MockEventHandler* handler1 = new MockEventHandler();
		MockEventHandler* handler2 = new MockEventHandler();

		manager.AddEventHandler(handler1);
		manager.AddEventHandler(handler2);

		manager.OnStartSession();

		bool passed = handler1->mStartSessionCalled && handler2->mStartSessionCalled;

		manager.RemoveEventHandler(handler1, true);
		manager.RemoveEventHandler(handler2, true);

		mPassed = passed;
		return passed;
	}
};

// Test EventHandler accept events flag
class TestEventHandlerAcceptFlag : public TestCase
{
public:
	TestEventHandlerAcceptFlag() : TestCase("EventHandler accept events flag") {}

	bool Run() override
	{
		MockEventHandler handler;

		// Default should accept events
		bool passed = handler.GetAcceptEvents();

		handler.SetAcceptEvents(false);
		passed = passed && !handler.GetAcceptEvents();

		handler.SetAcceptEvents(true);
		passed = passed && handler.GetAcceptEvents();

		mPassed = passed;
		return passed;
	}
};

// Test removing handler that doesn't exist
class TestEventManagerRemoveNonexistent : public TestCase
{
public:
	TestEventManagerRemoveNonexistent() : TestCase("EventManager remove nonexistent handler") {}

	bool Run() override
	{
		EventManager manager;
		MockEventHandler handler;  // not added to manager

		bool result = manager.RemoveEventHandler(&handler, false);

		// Should return false since handler wasn't in the manager
		bool passed = !result;

		mPassed = passed;
		return passed;
	}
};

// Test GetEventHandler returns correct handler
class TestEventManagerGetHandler : public TestCase
{
public:
	TestEventManagerGetHandler() : TestCase("EventManager GetEventHandler") {}

	bool Run() override
	{
		EventManager manager;
		uint32 initialCount = manager.GetNumEventHandlers();
		MockEventHandler* handler1 = new MockEventHandler();
		MockEventHandler* handler2 = new MockEventHandler();

		manager.AddEventHandler(handler1);
		manager.AddEventHandler(handler2);

		bool passed = (manager.GetEventHandler(initialCount) == handler1);
		passed = passed && (manager.GetEventHandler(initialCount + 1) == handler2);

		manager.RemoveEventHandler(handler1, true);
		manager.RemoveEventHandler(handler2, true);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class EventManagerTest : public Test
{
public:
	EventManagerTest() : Test("Core::EventManager Tests") {}

	void Setup() override
	{
		// Construction and basic operations
		AddTest(*new TestEventManagerConstruction());
		AddTest(*new TestEventManagerAddHandler());
		AddTest(*new TestEventManagerMultipleHandlers());
		AddTest(*new TestEventManagerRemoveHandler());
		AddTest(*new TestEventManagerRemoveByIndex());
		AddTest(*new TestEventManagerFindIndex());
		AddTest(*new TestEventManagerGetHandler());
		AddTest(*new TestEventManagerRemoveNonexistent());

		// Event dispatch tests
		AddTest(*new TestEventManagerProgressStart());
		AddTest(*new TestEventManagerProgressEnd());
		AddTest(*new TestEventManagerProgressValue());
		AddTest(*new TestEventManagerProgressText());
		AddTest(*new TestEventManagerSessionEvents());
		AddTest(*new TestEventManagerMultipleHandlerDispatch());

		// EventHandler tests
		AddTest(*new TestEventHandlerAcceptFlag());
	}
};

Test* GetEventManagerTest()
{
	static EventManagerTest test;
	return &test;
}
