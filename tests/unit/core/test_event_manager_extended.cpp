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

// Mock EventHandler for extended testing
class ExtendedMockHandler : public EventHandler
{
public:
	ExtendedMockHandler() : EventHandler(),
		mStartSessionCount(0),
		mStopSessionCount(0),
		mPrepareSessionCount(0),
		mProgressStartCount(0),
		mProgressEndCount(0)
	{}

	void OnPrepareSession() override { mPrepareSessionCount++; }
	void OnStartSession() override { mStartSessionCount++; }
	void OnStopSession() override { mStopSessionCount++; }
	void OnProgressStart(bool, bool, bool, bool) override { mProgressStartCount++; }
	void OnProgressEnd() override { mProgressEndCount++; }

	int mStartSessionCount;
	int mStopSessionCount;
	int mPrepareSessionCount;
	int mProgressStartCount;
	int mProgressEndCount;
};

// Test EventManager event counts
class TestEventManagerEventCounts : public TestCase
{
public:
	TestEventManagerEventCounts() : TestCase("EventManager event counts") {}

	bool Run() override
	{
		EventManager manager;
		ExtendedMockHandler* handler = new ExtendedMockHandler();

		manager.AddEventHandler(handler);

		manager.OnStartSession();
		manager.OnStartSession();
		manager.OnStartSession();

		bool passed = (handler->mStartSessionCount == 3);

		manager.OnStopSession();
		manager.OnStopSession();

		passed = passed && (handler->mStopSessionCount == 2);

		manager.RemoveEventHandler(handler, true);

		mPassed = passed;
		return passed;
	}
};

// Test EventManager all events sequence
class TestEventManagerEventSequence : public TestCase
{
public:
	TestEventManagerEventSequence() : TestCase("EventManager event sequence") {}

	bool Run() override
	{
		EventManager manager;
		ExtendedMockHandler* handler = new ExtendedMockHandler();

		manager.AddEventHandler(handler);

		manager.OnProgressStart(true, true, true, true);
		manager.OnPrepareSession();
		manager.OnStartSession();
		manager.OnStopSession();
		manager.OnProgressEnd();

		bool passed = (handler->mProgressStartCount == 1);
		passed = passed && (handler->mPrepareSessionCount == 1);
		passed = passed && (handler->mStartSessionCount == 1);
		passed = passed && (handler->mStopSessionCount == 1);
		passed = passed && (handler->mProgressEndCount == 1);

		manager.RemoveEventHandler(handler, true);

		mPassed = passed;
		return passed;
	}
};

// Test EventManager empty manager operations
// Note: In debug mode, EventManager starts with EventLogger, so check relative counts
class TestEventManagerEmptyOperations : public TestCase
{
public:
	TestEventManagerEmptyOperations() : TestCase("EventManager empty operations") {}

	bool Run() override
	{
		EventManager manager;
		uint32 initialCount = manager.GetNumEventHandlers();

		// Should not crash even without user handlers
		manager.OnStartSession();
		manager.OnStopSession();
		manager.OnProgressStart(true, true, true, true);
		manager.OnProgressEnd();

		// Handler count should not have changed
		bool passed = (manager.GetNumEventHandlers() == initialCount);

		mPassed = passed;
		return passed;
	}
};

// Test EventManager handler independence
class TestEventManagerHandlerIndependence : public TestCase
{
public:
	TestEventManagerHandlerIndependence() : TestCase("EventManager handler independence") {}

	bool Run() override
	{
		EventManager manager;
		ExtendedMockHandler* handler1 = new ExtendedMockHandler();
		ExtendedMockHandler* handler2 = new ExtendedMockHandler();

		manager.AddEventHandler(handler1);
		manager.AddEventHandler(handler2);

		manager.OnStartSession();

		bool passed = (handler1->mStartSessionCount == 1);
		passed = passed && (handler2->mStartSessionCount == 1);

		// Remove one handler
		manager.RemoveEventHandler(handler1, true);

		manager.OnStartSession();

		// handler2 should get another event
		passed = passed && (handler2->mStartSessionCount == 2);

		manager.RemoveEventHandler(handler2, true);

		mPassed = passed;
		return passed;
	}
};

// Test EventManager find nonexistent handler
class TestEventManagerFindNonexistent : public TestCase
{
public:
	TestEventManagerFindNonexistent() : TestCase("EventManager find nonexistent handler") {}

	bool Run() override
	{
		EventManager manager;
		ExtendedMockHandler handler;  // Not added to manager

		uint32 index = manager.FindEventHandlerIndex(&handler);

		bool passed = (index == CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test EventManager multiple add/remove cycles
class TestEventManagerAddRemoveCycles : public TestCase
{
public:
	TestEventManagerAddRemoveCycles() : TestCase("EventManager add/remove cycles") {}

	bool Run() override
	{
		EventManager manager;
		uint32 initialCount = manager.GetNumEventHandlers();
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ExtendedMockHandler* handler = new ExtendedMockHandler();
			manager.AddEventHandler(handler);
			if (manager.GetNumEventHandlers() != initialCount + 1)
				passed = false;
			manager.RemoveEventHandler(handler, true);
			if (manager.GetNumEventHandlers() != initialCount)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test EventHandler default accept state
class TestEventHandlerDefaultAccept : public TestCase
{
public:
	TestEventHandlerDefaultAccept() : TestCase("EventHandler default accept state") {}

	bool Run() override
	{
		ExtendedMockHandler handler;

		bool passed = handler.GetAcceptEvents();

		mPassed = passed;
		return passed;
	}
};

// Test EventHandler toggle accept
class TestEventHandlerToggleAccept : public TestCase
{
public:
	TestEventHandlerToggleAccept() : TestCase("EventHandler toggle accept") {}

	bool Run() override
	{
		ExtendedMockHandler handler;

		bool passed = true;
		for (int i = 0; i < 5; i++)
		{
			handler.SetAcceptEvents(false);
			if (handler.GetAcceptEvents())
				passed = false;
			handler.SetAcceptEvents(true);
			if (!handler.GetAcceptEvents())
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test EventManager large number of handlers
class TestEventManagerManyHandlers : public TestCase
{
public:
	TestEventManagerManyHandlers() : TestCase("EventManager many handlers") {}

	bool Run() override
	{
		EventManager manager;
		uint32 initialCount = manager.GetNumEventHandlers();
		const int NUM_HANDLERS = 50;
		ExtendedMockHandler* handlers[NUM_HANDLERS];

		for (int i = 0; i < NUM_HANDLERS; i++)
		{
			handlers[i] = new ExtendedMockHandler();
			manager.AddEventHandler(handlers[i]);
		}

		bool passed = (manager.GetNumEventHandlers() == initialCount + NUM_HANDLERS);

		manager.OnStartSession();

		for (int i = 0; i < NUM_HANDLERS; i++)
		{
			if (handlers[i]->mStartSessionCount != 1)
				passed = false;
		}

		for (int i = NUM_HANDLERS - 1; i >= 0; i--)
		{
			manager.RemoveEventHandler(handlers[i], true);
		}

		passed = passed && (manager.GetNumEventHandlers() == initialCount);

		mPassed = passed;
		return passed;
	}
};

// Test EventManager remove from middle
class TestEventManagerRemoveFromMiddle : public TestCase
{
public:
	TestEventManagerRemoveFromMiddle() : TestCase("EventManager remove from middle") {}

	bool Run() override
	{
		EventManager manager;
		uint32 initialCount = manager.GetNumEventHandlers();
		ExtendedMockHandler* handler1 = new ExtendedMockHandler();
		ExtendedMockHandler* handler2 = new ExtendedMockHandler();
		ExtendedMockHandler* handler3 = new ExtendedMockHandler();

		manager.AddEventHandler(handler1);
		manager.AddEventHandler(handler2);
		manager.AddEventHandler(handler3);

		// Remove middle handler
		manager.RemoveEventHandler(handler2, true);

		bool passed = (manager.GetNumEventHandlers() == initialCount + 2);
		passed = passed && (manager.GetEventHandler(initialCount) == handler1);
		passed = passed && (manager.GetEventHandler(initialCount + 1) == handler3);

		manager.RemoveEventHandler(handler1, true);
		manager.RemoveEventHandler(handler3, true);

		mPassed = passed;
		return passed;
	}
};

// Test EventManager progress value range
class TestEventManagerProgressValueRange : public TestCase
{
public:
	TestEventManagerProgressValueRange() : TestCase("EventManager progress value range") {}

	bool Run() override
	{
		EventManager manager;

		// Just testing that these don't crash with various values
		manager.OnProgressValue(0.0f);
		manager.OnProgressValue(50.0f);
		manager.OnProgressValue(100.0f);
		manager.OnProgressValue(-10.0f);
		manager.OnProgressValue(200.0f);

		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class EventManagerExtendedTest : public Test
{
public:
	EventManagerExtendedTest() : Test("Core::EventManager Extended Tests") {}

	void Setup() override
	{
		// Removed TestEventManagerAddSameTwice - EventManager enforces handler uniqueness via assertion
		AddTest(*new TestEventManagerEventCounts());
		AddTest(*new TestEventManagerEventSequence());
		AddTest(*new TestEventManagerEmptyOperations());
		AddTest(*new TestEventManagerHandlerIndependence());
		AddTest(*new TestEventManagerFindNonexistent());
		AddTest(*new TestEventManagerAddRemoveCycles());
		AddTest(*new TestEventHandlerDefaultAccept());
		AddTest(*new TestEventHandlerToggleAccept());
		AddTest(*new TestEventManagerManyHandlers());
		AddTest(*new TestEventManagerRemoveFromMiddle());
		AddTest(*new TestEventManagerProgressValueRange());
	}
};

Test* GetEventManagerExtendedTest()
{
	static EventManagerExtendedTest test;
	return &test;
}
