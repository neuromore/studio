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
#include <Engine/Core/Thread.h>
#include <Engine/Core/ThreadHandler.h>
#include <Engine/Core/Mutex.h>
#include <chrono>

using namespace Core;

// Simple thread handler for testing
class SimpleThreadHandler : public ThreadHandler
{
public:
	SimpleThreadHandler() : mExecuteCount(0), mTerminated(false) {}

	void Execute() override
	{
		while (!mTerminated)
		{
			mExecuteCount++;
			Thread::Sleep(10);
			if (mExecuteCount >= 5)
				break;
		}
		mIsFinished = true;
	}

	void Terminate() override
	{
		mTerminated = true;
	}

	int mExecuteCount;
	bool mTerminated;
};

// Thread handler that increments a shared counter
class CounterThreadHandler : public ThreadHandler
{
public:
	CounterThreadHandler(int* counter, Mutex* mutex)
		: mCounter(counter), mMutex(mutex), mTerminated(false) {}

	void Execute() override
	{
		for (int i = 0; i < 100 && !mTerminated; i++)
		{
			if (mMutex)
				mMutex->Lock();
			(*mCounter)++;
			if (mMutex)
				mMutex->Unlock();
		}
		mIsFinished = true;
	}

	void Terminate() override
	{
		mTerminated = true;
	}

	int* mCounter;
	Mutex* mMutex;
	bool mTerminated;
};

// Test Thread construction
class TestThreadConstruction : public TestCase
{
public:
	TestThreadConstruction() : TestCase("Thread construction") {}

	bool Run() override
	{
		SimpleThreadHandler* handler = new SimpleThreadHandler();
		Thread* thread = new Thread(handler, "TestThread");

		bool passed = (thread != nullptr);

		// Note: Thread destructor deletes the handler, so we don't delete handler
		delete thread;

		mPassed = passed;
		return passed;
	}
};

// Test Thread Start and Stop
class TestThreadStartAndStop : public TestCase
{
public:
	TestThreadStartAndStop() : TestCase("Thread Start and Stop") {}

	bool Run() override
	{
		SimpleThreadHandler* handler = new SimpleThreadHandler();
		Thread* thread = new Thread(handler, "TestThread");

		thread->Start();
		// Wait a bit for thread to run, then stop it
		Thread::Sleep(100);
		thread->Stop();

		bool passed = handler->IsFinished() || handler->mTerminated;
		passed = passed && (handler->mExecuteCount >= 1);

		delete thread;  // Deletes handler too

		mPassed = passed;
		return passed;
	}
};

// Test Thread Stop
class TestThreadStop : public TestCase
{
public:
	TestThreadStop() : TestCase("Thread Stop") {}

	bool Run() override
	{
		SimpleThreadHandler* handler = new SimpleThreadHandler();
		Thread* thread = new Thread(handler, "TestThread");

		thread->Start();
		Thread::Sleep(20);  // Let thread run briefly
		thread->Stop();

		bool passed = handler->mTerminated;

		delete thread;  // Deletes handler too

		mPassed = passed;
		return passed;
	}
};

// Test Thread Sleep
class TestThreadSleep : public TestCase
{
public:
	TestThreadSleep() : TestCase("Thread Sleep") {}

	bool Run() override
	{
		// Simple timing test - sleep for 50ms
		auto start = std::chrono::high_resolution_clock::now();
		Thread::Sleep(50);
		auto end = std::chrono::high_resolution_clock::now();

		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

		// Should have slept for at least 40ms (allowing some tolerance)
		bool passed = (duration >= 40);

		mPassed = passed;
		return passed;
	}
};

// Test ThreadHandler IsFinished
class TestThreadHandlerIsFinished : public TestCase
{
public:
	TestThreadHandlerIsFinished() : TestCase("ThreadHandler IsFinished") {}

	bool Run() override
	{
		SimpleThreadHandler* handler = new SimpleThreadHandler();

		// Should not be finished initially
		bool passed = !handler->IsFinished();

		Thread* thread = new Thread(handler, "TestThread");
		thread->Start();
		// Let it run and finish naturally (our SimpleThreadHandler finishes after 5 iterations)
		Thread::Sleep(200);
		// Stop properly handles joining
		thread->Stop();

		// Should be finished or terminated after stop
		passed = passed && (handler->IsFinished() || handler->mTerminated);

		delete thread;  // Deletes handler too

		mPassed = passed;
		return passed;
	}
};

// Test multiple threads with mutex
class TestMultipleThreadsWithMutex : public TestCase
{
public:
	TestMultipleThreadsWithMutex() : TestCase("Multiple threads with mutex") {}

	bool Run() override
	{
		int counter = 0;
		Mutex mutex;

		CounterThreadHandler* handler1 = new CounterThreadHandler(&counter, &mutex);
		CounterThreadHandler* handler2 = new CounterThreadHandler(&counter, &mutex);

		Thread* thread1 = new Thread(handler1, "CounterThread1");
		Thread* thread2 = new Thread(handler2, "CounterThread2");

		thread1->Start();
		thread2->Start();

		// Wait for threads to finish their work
		Thread::Sleep(200);

		// Stop properly handles joining
		thread1->Stop();
		thread2->Stop();

		// Both threads should have incremented 100 times each
		bool passed = (counter == 200);

		delete thread1;  // Deletes handler1 too
		delete thread2;  // Deletes handler2 too

		mPassed = passed;
		return passed;
	}
};

// Test thread with empty name
class TestThreadEmptyName : public TestCase
{
public:
	TestThreadEmptyName() : TestCase("Thread with empty name") {}

	bool Run() override
	{
		SimpleThreadHandler* handler = new SimpleThreadHandler();
		Thread* thread = new Thread(handler, "");

		bool passed = (thread != nullptr);

		thread->Start();
		Thread::Sleep(200);  // Let thread run
		thread->Stop();

		passed = passed && (handler->IsFinished() || handler->mTerminated);

		delete thread;  // Deletes handler too

		mPassed = passed;
		return passed;
	}
};

// Test Thread Sleep with zero
class TestThreadSleepZero : public TestCase
{
public:
	TestThreadSleepZero() : TestCase("Thread Sleep zero") {}

	bool Run() override
	{
		// Sleep for 0 should not block significantly
		auto start = std::chrono::high_resolution_clock::now();
		Thread::Sleep(0);
		auto end = std::chrono::high_resolution_clock::now();

		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

		// Should return very quickly
		bool passed = (duration < 50);

		mPassed = passed;
		return passed;
	}
};

// Test ThreadHandler base functionality
class TestThreadHandlerBase : public TestCase
{
public:
	TestThreadHandlerBase() : TestCase("ThreadHandler base functionality") {}

	bool Run() override
	{
		SimpleThreadHandler handler;

		// mIsFinished should be initialized to false
		bool passed = !handler.IsFinished();

		mPassed = passed;
		return passed;
	}
};

// Test thread rapid creation and destruction
class TestThreadRapidCreateDestroy : public TestCase
{
public:
	TestThreadRapidCreateDestroy() : TestCase("Thread rapid creation/destruction") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			SimpleThreadHandler* handler = new SimpleThreadHandler();
			Thread* thread = new Thread(handler, "RapidThread");

			thread->Start();
			Thread::Sleep(5);
			thread->Stop();

			if (!handler->mTerminated)
				passed = false;

			delete thread;  // Deletes handler too
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ThreadTest : public Test
{
public:
	ThreadTest() : Test("Core::Thread Tests") {}

	void Setup() override
	{
		AddTest(*new TestThreadConstruction());
		AddTest(*new TestThreadStartAndStop());
		AddTest(*new TestThreadStop());
		AddTest(*new TestThreadSleep());
		AddTest(*new TestThreadHandlerIsFinished());
		AddTest(*new TestMultipleThreadsWithMutex());
		AddTest(*new TestThreadEmptyName());
		AddTest(*new TestThreadSleepZero());
		AddTest(*new TestThreadHandlerBase());
		AddTest(*new TestThreadRapidCreateDestroy());
	}
};

Test* GetThreadTest()
{
	static ThreadTest test;
	return &test;
}
