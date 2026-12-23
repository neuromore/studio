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
#include <chrono>

using namespace Core;

// Thread handler for mutex testing
class MutexTestHandler : public ThreadHandler
{
public:
	MutexTestHandler(Mutex* mutex, int* counter, int increments)
		: mMutex(mutex), mCounter(counter), mIncrements(increments), mTerminated(false) {}

	void Execute() override
	{
		for (int i = 0; i < mIncrements && !mTerminated; i++)
		{
			mMutex->Lock();
			(*mCounter)++;
			mMutex->Unlock();
		}
		mIsFinished = true;
	}

	void Terminate() override
	{
		mTerminated = true;
	}

	Mutex* mMutex;
	int* mCounter;
	int mIncrements;
	bool mTerminated;
};

// Handler that holds lock for a bit
class SlowMutexHandler : public ThreadHandler
{
public:
	SlowMutexHandler(Mutex* mutex, int* value, int setTo)
		: mMutex(mutex), mValue(value), mSetTo(setTo), mTerminated(false) {}

	void Execute() override
	{
		mMutex->Lock();
		Thread::Sleep(50);  // Hold lock for a bit
		*mValue = mSetTo;
		mMutex->Unlock();
		mIsFinished = true;
	}

	void Terminate() override
	{
		mTerminated = true;
	}

	Mutex* mMutex;
	int* mValue;
	int mSetTo;
	bool mTerminated;
};

// Test Mutex with many lock/unlock cycles
class TestMutexManyCycles : public TestCase
{
public:
	TestMutexManyCycles() : TestCase("Mutex many lock/unlock cycles") {}

	bool Run() override
	{
		Mutex mutex;
		bool passed = true;

		for (int i = 0; i < 1000; i++)
		{
			mutex.Lock();
			mutex.Unlock();
		}

		mPassed = passed;
		return passed;
	}
};

// Test Mutex protecting counter with multiple threads
class TestMutexMultiThreadCounter : public TestCase
{
public:
	TestMutexMultiThreadCounter() : TestCase("Mutex multi-thread counter protection") {}

	bool Run() override
	{
		Mutex mutex;
		int counter = 0;

		MutexTestHandler* handler1 = new MutexTestHandler(&mutex, &counter, 100);
		MutexTestHandler* handler2 = new MutexTestHandler(&mutex, &counter, 100);
		MutexTestHandler* handler3 = new MutexTestHandler(&mutex, &counter, 100);

		Thread* thread1 = new Thread(handler1, "Counter1");
		Thread* thread2 = new Thread(handler2, "Counter2");
		Thread* thread3 = new Thread(handler3, "Counter3");

		thread1->Start();
		thread2->Start();
		thread3->Start();

		Thread::Sleep(300);

		thread1->Stop();
		thread2->Stop();
		thread3->Stop();

		// 3 threads * 100 increments = 300
		bool passed = (counter == 300);

		delete thread1;
		delete thread2;
		delete thread3;

		mPassed = passed;
		return passed;
	}
};

// Test Mutex TryLock in loop
class TestMutexTryLockLoop : public TestCase
{
public:
	TestMutexTryLockLoop() : TestCase("Mutex TryLock in loop") {}

	bool Run() override
	{
		Mutex mutex;
		bool passed = true;
		int successCount = 0;

		for (int i = 0; i < 100; i++)
		{
			if (mutex.TryLock())
			{
				successCount++;
				mutex.Unlock();
			}
		}

		// All TryLock attempts should succeed since we unlock each time
		passed = (successCount == 100);

		mPassed = passed;
		return passed;
	}
};

// Test Mutex with nested lock patterns
class TestMutexNestedPattern : public TestCase
{
public:
	TestMutexNestedPattern() : TestCase("Mutex nested pattern (different mutexes)") {}

	bool Run() override
	{
		Mutex mutex1;
		Mutex mutex2;

		// Lock both in order
		mutex1.Lock();
		mutex2.Lock();

		// Unlock in reverse order (proper nesting)
		mutex2.Unlock();
		mutex1.Unlock();

		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test Mutex array
class TestMutexArray : public TestCase
{
public:
	TestMutexArray() : TestCase("Mutex array operations") {}

	bool Run() override
	{
		const int NUM_MUTEXES = 10;
		Mutex mutexes[NUM_MUTEXES];
		bool passed = true;

		// Lock all
		for (int i = 0; i < NUM_MUTEXES; i++)
		{
			mutexes[i].Lock();
		}

		// Unlock all in reverse
		for (int i = NUM_MUTEXES - 1; i >= 0; i--)
		{
			mutexes[i].Unlock();
		}

		mPassed = passed;
		return passed;
	}
};

// Test Mutex with protected data structure
class TestMutexProtectedData : public TestCase
{
public:
	TestMutexProtectedData() : TestCase("Mutex protected data structure") {}

	bool Run() override
	{
		Mutex mutex;
		int data[10] = {0};
		bool passed = true;

		mutex.Lock();
		for (int i = 0; i < 10; i++)
		{
			data[i] = i * 10;
		}
		mutex.Unlock();

		// Verify data is correct
		for (int i = 0; i < 10; i++)
		{
			if (data[i] != i * 10)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Mutex alternating Lock/TryLock
class TestMutexAlternatingLock : public TestCase
{
public:
	TestMutexAlternatingLock() : TestCase("Mutex alternating Lock/TryLock") {}

	bool Run() override
	{
		Mutex mutex;
		bool passed = true;

		for (int i = 0; i < 20; i++)
		{
			if (i % 2 == 0)
			{
				mutex.Lock();
				mutex.Unlock();
			}
			else
			{
				bool locked = mutex.TryLock();
				if (!locked)
					passed = false;
				if (locked)
					mutex.Unlock();
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test Mutex multiple creation on heap
class TestMutexHeapCreation : public TestCase
{
public:
	TestMutexHeapCreation() : TestCase("Mutex heap creation/destruction") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 50; i++)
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

// Test Mutex with zero operations
class TestMutexZeroOperations : public TestCase
{
public:
	TestMutexZeroOperations() : TestCase("Mutex zero operations") {}

	bool Run() override
	{
		Mutex mutex;
		// Just create and destroy without any operations
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test Mutex TryLock consistency
class TestMutexTryLockConsistency : public TestCase
{
public:
	TestMutexTryLockConsistency() : TestCase("Mutex TryLock consistency") {}

	bool Run() override
	{
		Mutex mutex;
		bool passed = true;
		int successCount = 0;

		// Try lock should always succeed when mutex is free
		for (int i = 0; i < 50; i++)
		{
			bool result = mutex.TryLock();
			if (result)
			{
				successCount++;
				mutex.Unlock();
			}
		}

		passed = (successCount == 50);

		mPassed = passed;
		return passed;
	}
};

// Test Mutex with sequential waiting threads
class TestMutexSequentialThreads : public TestCase
{
public:
	TestMutexSequentialThreads() : TestCase("Mutex sequential thread access") {}

	bool Run() override
	{
		Mutex mutex;
		int value = 0;

		SlowMutexHandler* handler1 = new SlowMutexHandler(&mutex, &value, 1);
		SlowMutexHandler* handler2 = new SlowMutexHandler(&mutex, &value, 2);

		Thread* thread1 = new Thread(handler1, "Slow1");
		Thread* thread2 = new Thread(handler2, "Slow2");

		thread1->Start();
		Thread::Sleep(10);  // Start second thread while first holds lock
		thread2->Start();

		Thread::Sleep(200);  // Wait for both to complete

		thread1->Stop();
		thread2->Stop();

		// Value should be 1 or 2 depending on which finished last
		bool passed = (value == 1 || value == 2);

		delete thread1;
		delete thread2;

		mPassed = passed;
		return passed;
	}
};

// Test Mutex with many threads
class TestMutexManyThreads : public TestCase
{
public:
	TestMutexManyThreads() : TestCase("Mutex with many threads") {}

	bool Run() override
	{
		Mutex mutex;
		int counter = 0;
		const int NUM_THREADS = 5;
		const int INCREMENTS_PER_THREAD = 50;

		MutexTestHandler* handlers[NUM_THREADS];
		Thread* threads[NUM_THREADS];

		for (int i = 0; i < NUM_THREADS; i++)
		{
			handlers[i] = new MutexTestHandler(&mutex, &counter, INCREMENTS_PER_THREAD);
			threads[i] = new Thread(handlers[i], "ManyThread");
		}

		for (int i = 0; i < NUM_THREADS; i++)
		{
			threads[i]->Start();
		}

		Thread::Sleep(500);

		for (int i = 0; i < NUM_THREADS; i++)
		{
			threads[i]->Stop();
		}

		bool passed = (counter == NUM_THREADS * INCREMENTS_PER_THREAD);

		for (int i = 0; i < NUM_THREADS; i++)
		{
			delete threads[i];
		}

		mPassed = passed;
		return passed;
	}
};

// Test Mutex lock duration
class TestMutexLockDuration : public TestCase
{
public:
	TestMutexLockDuration() : TestCase("Mutex lock duration") {}

	bool Run() override
	{
		Mutex mutex;

		auto start = std::chrono::high_resolution_clock::now();
		mutex.Lock();
		Thread::Sleep(50);  // Hold lock for 50ms
		mutex.Unlock();
		auto end = std::chrono::high_resolution_clock::now();

		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

		// Should have taken at least 40ms
		bool passed = (duration >= 40);

		mPassed = passed;
		return passed;
	}
};

// Test Mutex pointer array
class TestMutexPointerArray : public TestCase
{
public:
	TestMutexPointerArray() : TestCase("Mutex pointer array") {}

	bool Run() override
	{
		const int NUM = 5;
		Mutex* mutexes[NUM];
		bool passed = true;

		// Create
		for (int i = 0; i < NUM; i++)
		{
			mutexes[i] = new Mutex();
		}

		// Lock all
		for (int i = 0; i < NUM; i++)
		{
			mutexes[i]->Lock();
		}

		// Unlock all
		for (int i = 0; i < NUM; i++)
		{
			mutexes[i]->Unlock();
		}

		// Destroy
		for (int i = 0; i < NUM; i++)
		{
			delete mutexes[i];
		}

		mPassed = passed;
		return passed;
	}
};

// Test Mutex with immediate unlock
class TestMutexImmediateUnlock : public TestCase
{
public:
	TestMutexImmediateUnlock() : TestCase("Mutex immediate unlock") {}

	bool Run() override
	{
		Mutex mutex;
		bool passed = true;

		for (int i = 0; i < 100; i++)
		{
			mutex.Lock();
			// Immediately unlock - no work in between
			mutex.Unlock();
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MutexExtendedTest : public Test
{
public:
	MutexExtendedTest() : Test("Core::Mutex Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestMutexManyCycles());
		AddTest(*new TestMutexMultiThreadCounter());
		AddTest(*new TestMutexTryLockLoop());
		AddTest(*new TestMutexNestedPattern());
		AddTest(*new TestMutexArray());
		AddTest(*new TestMutexProtectedData());
		AddTest(*new TestMutexAlternatingLock());
		AddTest(*new TestMutexHeapCreation());
		AddTest(*new TestMutexZeroOperations());
		AddTest(*new TestMutexTryLockConsistency());
		AddTest(*new TestMutexSequentialThreads());
		AddTest(*new TestMutexManyThreads());
		AddTest(*new TestMutexLockDuration());
		AddTest(*new TestMutexPointerArray());
		AddTest(*new TestMutexImmediateUnlock());
	}
};

Test* GetMutexExtendedTest()
{
	static MutexExtendedTest test;
	return &test;
}
