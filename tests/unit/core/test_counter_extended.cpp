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
#include <Engine/Core/Counter.h>

using namespace Core;

// Test Counter construction
class TestCounterConstruction : public TestCase
{
public:
	TestCounterConstruction() : TestCase("Counter construction") {}

	bool Run() override
	{
		Counter counter;
		bool passed = true;  // Just verify construction doesn't crash

		mPassed = passed;
		return passed;
	}
};

// Test Counter Next
class TestCounterNext : public TestCase
{
public:
	TestCounterNext() : TestCase("Counter Next") {}

	bool Run() override
	{
		Counter counter;
		uint32 first = counter.Next();
		uint32 second = counter.Next();

		bool passed = (second == first + 1);

		mPassed = passed;
		return passed;
	}
};

// Test Counter sequential
class TestCounterSequential : public TestCase
{
public:
	TestCounterSequential() : TestCase("Counter sequential") {}

	bool Run() override
	{
		Counter counter;

		bool passed = true;
		uint32 prev = counter.Next();
		for (int i = 0; i < 100; i++)
		{
			uint32 curr = counter.Next();
			passed = passed && (curr == prev + 1);
			prev = curr;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Counter large count
class TestCounterLargeCount : public TestCase
{
public:
	TestCounterLargeCount() : TestCase("Counter large count") {}

	bool Run() override
	{
		Counter counter;

		bool passed = true;
		uint32 first = counter.Next();
		for (int i = 0; i < 10000; i++)
		{
			counter.Next();
		}
		uint32 last = counter.Next();

		passed = (last == first + 10001);

		mPassed = passed;
		return passed;
	}
};

// Test multiple Counters independent
class TestCounterMultipleIndependent : public TestCase
{
public:
	TestCounterMultipleIndependent() : TestCase("Counter multiple independent") {}

	bool Run() override
	{
		Counter counter1;
		Counter counter2;

		uint32 c1_first = counter1.Next();
		uint32 c2_first = counter2.Next();

		// Advance counter1 more than counter2
		for (int i = 0; i < 10; i++)
			counter1.Next();

		for (int i = 0; i < 5; i++)
			counter2.Next();

		uint32 c1_curr = counter1.Next();
		uint32 c2_curr = counter2.Next();

		bool passed = (c1_curr == c1_first + 11);
		passed = passed && (c2_curr == c2_first + 6);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CounterExtendedTest : public Test
{
public:
	CounterExtendedTest() : Test("Core::Counter Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestCounterConstruction());
		AddTest(*new TestCounterNext());
		AddTest(*new TestCounterSequential());
		AddTest(*new TestCounterLargeCount());
		AddTest(*new TestCounterMultipleIndependent());
	}
};

Test* GetCounterExtendedTest()
{
	static CounterExtendedTest test;
	return &test;
}
