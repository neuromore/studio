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
		// First call should return 0 or 1 depending on implementation
		uint32 first = counter.Next();
		bool passed = (first == 0 || first == 1);

		mPassed = passed;
		return passed;
	}
};

// Test Counter sequential values
class TestCounterSequential : public TestCase
{
public:
	TestCounterSequential() : TestCase("Counter sequential values") {}

	bool Run() override
	{
		Counter counter;
		uint32 first = counter.Next();
		uint32 second = counter.Next();
		uint32 third = counter.Next();

		bool passed = (second == first + 1);
		passed = passed && (third == second + 1);

		mPassed = passed;
		return passed;
	}
};

// Test Counter multiple calls
class TestCounterMultipleCalls : public TestCase
{
public:
	TestCounterMultipleCalls() : TestCase("Counter multiple calls") {}

	bool Run() override
	{
		Counter counter;
		uint32 values[10];

		for (int i = 0; i < 10; i++)
		{
			values[i] = counter.Next();
		}

		bool passed = true;
		for (int i = 1; i < 10; i++)
		{
			if (values[i] != values[i-1] + 1)
			{
				passed = false;
				break;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test Counter values are unique
class TestCounterUnique : public TestCase
{
public:
	TestCounterUnique() : TestCase("Counter values unique") {}

	bool Run() override
	{
		Counter counter;
		const int count = 100;
		uint32 values[count];

		for (int i = 0; i < count; i++)
		{
			values[i] = counter.Next();
		}

		// Check all values are unique
		bool passed = true;
		for (int i = 0; i < count && passed; i++)
		{
			for (int j = i + 1; j < count && passed; j++)
			{
				if (values[i] == values[j])
				{
					passed = false;
				}
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test multiple Counter instances
class TestCounterMultipleInstances : public TestCase
{
public:
	TestCounterMultipleInstances() : TestCase("Multiple Counter instances") {}

	bool Run() override
	{
		Counter counter1;
		Counter counter2;

		uint32 c1_first = counter1.Next();
		uint32 c2_first = counter2.Next();

		// Each counter should have its own sequence
		uint32 c1_second = counter1.Next();
		uint32 c2_second = counter2.Next();

		bool passed = (c1_second == c1_first + 1);
		passed = passed && (c2_second == c2_first + 1);

		mPassed = passed;
		return passed;
	}
};

// Test Counter large number of calls
class TestCounterLargeCount : public TestCase
{
public:
	TestCounterLargeCount() : TestCase("Counter large count") {}

	bool Run() override
	{
		Counter counter;
		uint32 first = counter.Next();

		// Call many times
		for (int i = 0; i < 1000; i++)
		{
			counter.Next();
		}

		uint32 last = counter.Next();
		bool passed = (last == first + 1001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class CounterTest : public Test
{
public:
	CounterTest() : Test("Core::Counter Tests") {}

	void Setup() override
	{
		AddTest(*new TestCounterConstruction());
		AddTest(*new TestCounterSequential());
		AddTest(*new TestCounterMultipleCalls());
		AddTest(*new TestCounterUnique());
		AddTest(*new TestCounterMultipleInstances());
		AddTest(*new TestCounterLargeCount());
	}
};

Test* GetCounterTest()
{
	static CounterTest test;
	return &test;
}
