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
#include <Engine/Core/EventSource.h>

using namespace Core;

// Test class that inherits from EventSource
class TestEventSourceClass : public EventSource
{
public:
	TestEventSourceClass() : EventSource() {}
};

// Test EventSource default construction
class TestEventSourceConstruction : public TestCase
{
public:
	TestEventSourceConstruction() : TestCase("EventSource default construction") {}

	bool Run() override
	{
		TestEventSourceClass source;

		// By default, emit events should be enabled
		bool passed = (source.GetEmitEvents() == true);

		mPassed = passed;
		return passed;
	}
};

// Test EventSource SetEmitEvents
class TestEventSourceSetEmitEvents : public TestCase
{
public:
	TestEventSourceSetEmitEvents() : TestCase("EventSource SetEmitEvents") {}

	bool Run() override
	{
		TestEventSourceClass source;

		source.SetEmitEvents(false);
		bool passed = (source.GetEmitEvents() == false);

		source.SetEmitEvents(true);
		passed = passed && (source.GetEmitEvents() == true);

		source.SetEmitEvents();  // Default param is true
		passed = passed && (source.GetEmitEvents() == true);

		mPassed = passed;
		return passed;
	}
};

// Test EventSource toggle emit events
class TestEventSourceToggle : public TestCase
{
public:
	TestEventSourceToggle() : TestCase("EventSource toggle emit events") {}

	bool Run() override
	{
		TestEventSourceClass source;

		bool passed = (source.GetEmitEvents() == true);

		source.SetEmitEvents(false);
		passed = passed && (source.GetEmitEvents() == false);

		source.SetEmitEvents(true);
		passed = passed && (source.GetEmitEvents() == true);

		source.SetEmitEvents(false);
		passed = passed && (source.GetEmitEvents() == false);

		mPassed = passed;
		return passed;
	}
};

// Test multiple EventSource instances
class TestEventSourceMultipleInstances : public TestCase
{
public:
	TestEventSourceMultipleInstances() : TestCase("EventSource multiple instances") {}

	bool Run() override
	{
		TestEventSourceClass source1;
		TestEventSourceClass source2;

		// Each instance should have independent state
		source1.SetEmitEvents(false);
		source2.SetEmitEvents(true);

		bool passed = (source1.GetEmitEvents() == false);
		passed = passed && (source2.GetEmitEvents() == true);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class EventSourceTest : public Test
{
public:
	EventSourceTest() : Test("Core::EventSource Tests") {}

	void Setup() override
	{
		AddTest(*new TestEventSourceConstruction());
		AddTest(*new TestEventSourceSetEmitEvents());
		AddTest(*new TestEventSourceToggle());
		AddTest(*new TestEventSourceMultipleInstances());
	}
};

Test* GetEventSourceTest()
{
	static EventSourceTest test;
	return &test;
}
