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
#include <Engine/Core/Mutex.h>
#include <Engine/Core/Thread.h>
#include <Engine/Core/ThreadHandler.h>

using namespace Core;

// Test Mutex construction
class TestMutexConstruction : public TestCase
{
public:
	TestMutexConstruction() : TestCase("Mutex construction") {}

	bool Run() override
	{
		Mutex mutex;
		// If we get here without crashing, construction succeeded
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test Mutex Lock and Unlock
class TestMutexLockUnlock : public TestCase
{
public:
	TestMutexLockUnlock() : TestCase("Mutex Lock and Unlock") {}

	bool Run() override
	{
		Mutex mutex;

		mutex.Lock();
		// Critical section
		mutex.Unlock();

		// If we get here without deadlocking, it worked
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test Mutex TryLock success
class TestMutexTryLockSuccess : public TestCase
{
public:
	TestMutexTryLockSuccess() : TestCase("Mutex TryLock success") {}

	bool Run() override
	{
		Mutex mutex;

		bool locked = mutex.TryLock();
		bool passed = locked;  // Should succeed since no one else has lock

		if (locked)
			mutex.Unlock();

		mPassed = passed;
		return passed;
	}
};

// Test Mutex multiple Lock/Unlock cycles
class TestMutexMultipleCycles : public TestCase
{
public:
	TestMutexMultipleCycles() : TestCase("Mutex multiple Lock/Unlock cycles") {}

	bool Run() override
	{
		Mutex mutex;
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			mutex.Lock();
			mutex.Unlock();
		}

		mPassed = passed;
		return passed;
	}
};

// Test Mutex protection of shared data
class TestMutexSharedDataProtection : public TestCase
{
public:
	TestMutexSharedDataProtection() : TestCase("Mutex shared data protection") {}

	bool Run() override
	{
		Mutex mutex;
		int sharedCounter = 0;

		// Simulate protected access
		mutex.Lock();
		for (int i = 0; i < 1000; i++)
		{
			sharedCounter++;
		}
		mutex.Unlock();

		bool passed = (sharedCounter == 1000);

		mPassed = passed;
		return passed;
	}
};

// Test Mutex TryLock multiple times
class TestMutexTryLockMultiple : public TestCase
{
public:
	TestMutexTryLockMultiple() : TestCase("Mutex TryLock multiple times") {}

	bool Run() override
	{
		Mutex mutex;
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			bool locked = mutex.TryLock();
			if (!locked)
				passed = false;
			if (locked)
				mutex.Unlock();
		}

		mPassed = passed;
		return passed;
	}
};

// Test Mutex construction/destruction in loop
class TestMutexCreateDestroy : public TestCase
{
public:
	TestMutexCreateDestroy() : TestCase("Mutex rapid create/destroy") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 100; i++)
		{
			Mutex* mutex = new Mutex();
			mutex->Lock();
			mutex->Unlock();
			delete mutex;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Mutex with dynamic allocation
class TestMutexDynamicAllocation : public TestCase
{
public:
	TestMutexDynamicAllocation() : TestCase("Mutex dynamic allocation") {}

	bool Run() override
	{
		Mutex* mutex = new Mutex();

		mutex->Lock();
		// Protected region
		mutex->Unlock();

		bool passed = true;

		delete mutex;

		mPassed = passed;
		return passed;
	}
};

// Test Mutex TryLock then Lock
class TestMutexTryLockThenLock : public TestCase
{
public:
	TestMutexTryLockThenLock() : TestCase("Mutex TryLock then Lock") {}

	bool Run() override
	{
		Mutex mutex;

		bool tryResult = mutex.TryLock();
		bool passed = tryResult;

		if (tryResult)
			mutex.Unlock();

		// Now use regular lock
		mutex.Lock();
		mutex.Unlock();

		mPassed = passed;
		return passed;
	}
};

// Test multiple Mutex objects
class TestMultipleMutexObjects : public TestCase
{
public:
	TestMultipleMutexObjects() : TestCase("Multiple Mutex objects") {}

	bool Run() override
	{
		Mutex mutex1;
		Mutex mutex2;
		Mutex mutex3;

		// Lock all
		mutex1.Lock();
		mutex2.Lock();
		mutex3.Lock();

		// Unlock in reverse order
		mutex3.Unlock();
		mutex2.Unlock();
		mutex1.Unlock();

		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MutexTest : public Test
{
public:
	MutexTest() : Test("Core::Mutex Tests") {}

	void Setup() override
	{
		AddTest(*new TestMutexConstruction());
		AddTest(*new TestMutexLockUnlock());
		AddTest(*new TestMutexTryLockSuccess());
		AddTest(*new TestMutexMultipleCycles());
		AddTest(*new TestMutexSharedDataProtection());
		AddTest(*new TestMutexTryLockMultiple());
		AddTest(*new TestMutexCreateDestroy());
		AddTest(*new TestMutexDynamicAllocation());
		AddTest(*new TestMutexTryLockThenLock());
		AddTest(*new TestMultipleMutexObjects());
	}
};

Test* GetMutexTest()
{
	static MutexTest test;
	return &test;
}
