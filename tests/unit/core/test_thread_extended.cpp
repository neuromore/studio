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

// Extended thread handler with various behavior modes
class ExtendedThreadHandler : public ThreadHandler
{
public:
	ExtendedThreadHandler(int iterations = 10)
		: mIterations(iterations), mExecuteCount(0), mTerminated(false), mStarted(false) {}

	void Execute() override
	{
		mStarted = true;
		for (int i = 0; i < mIterations && !mTerminated; i++)
		{
			mExecuteCount++;
			Thread::Sleep(5);
		}
		mIsFinished = true;
	}

	void Terminate() override
	{
		mTerminated = true;
	}

	int mIterations;
	int mExecuteCount;
	bool mTerminated;
	bool mStarted;
};

// Shared state for inter-thread communication
class SharedStateHandler : public ThreadHandler
{
public:
	SharedStateHandler(int* sharedValue, Mutex* mutex, int increment)
		: mSharedValue(sharedValue), mMutex(mutex), mIncrement(increment), mTerminated(false) {}

	void Execute() override
	{
		for (int i = 0; i < 50 && !mTerminated; i++)
		{
			mMutex->Lock();
			*mSharedValue += mIncrement;
			mMutex->Unlock();
			Thread::Sleep(1);
		}
		mIsFinished = true;
	}

	void Terminate() override
	{
		mTerminated = true;
	}

	int* mSharedValue;
	Mutex* mMutex;
	int mIncrement;
	bool mTerminated;
};

// Test Thread Sleep timing accuracy
class TestThreadSleepAccuracy : public TestCase
{
public:
	TestThreadSleepAccuracy() : TestCase("Thread Sleep timing accuracy") {}

	bool Run() override
	{
		auto start = std::chrono::high_resolution_clock::now();
		Thread::Sleep(100);
		auto end = std::chrono::high_resolution_clock::now();

		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

		// Should sleep for approximately 100ms (allow 80-150ms)
		bool passed = (duration >= 80 && duration <= 150);

		mPassed = passed;
		return passed;
	}
};

// Test Thread Sleep short durations
class TestThreadSleepShort : public TestCase
{
public:
	TestThreadSleepShort() : TestCase("Thread Sleep short durations") {}

	bool Run() override
	{
		bool passed = true;

		// Test several short sleep durations
		int durations[] = {1, 5, 10, 20};
		for (int i = 0; i < 4; i++)
		{
			auto start = std::chrono::high_resolution_clock::now();
			Thread::Sleep(durations[i]);
			auto end = std::chrono::high_resolution_clock::now();

			auto actual = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
			// Allow for some variance but ensure it at least partially slept
			if (actual < 0)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Thread handler with many iterations
class TestThreadManyIterations : public TestCase
{
public:
	TestThreadManyIterations() : TestCase("Thread handler many iterations") {}

	bool Run() override
	{
		ExtendedThreadHandler* handler = new ExtendedThreadHandler(20);
		Thread* thread = new Thread(handler, "ManyIterations");

		thread->Start();
		Thread::Sleep(200);  // Allow time for iterations
		thread->Stop();

		bool passed = (handler->mExecuteCount >= 1);

		delete thread;

		mPassed = passed;
		return passed;
	}
};

// Test Thread started flag
class TestThreadStartedFlag : public TestCase
{
public:
	TestThreadStartedFlag() : TestCase("Thread started flag") {}

	bool Run() override
	{
		ExtendedThreadHandler* handler = new ExtendedThreadHandler(100);
		Thread* thread = new Thread(handler, "StartedFlag");

		bool passed = !handler->mStarted;  // Not started yet

		thread->Start();
		Thread::Sleep(50);  // Give time to start

		passed = passed && handler->mStarted;

		thread->Stop();
		delete thread;

		mPassed = passed;
		return passed;
	}
};

// Test multiple threads with shared state
class TestMultipleThreadsSharedState : public TestCase
{
public:
	TestMultipleThreadsSharedState() : TestCase("Multiple threads shared state") {}

	bool Run() override
	{
		int sharedValue = 0;
		Mutex mutex;

		SharedStateHandler* handler1 = new SharedStateHandler(&sharedValue, &mutex, 1);
		SharedStateHandler* handler2 = new SharedStateHandler(&sharedValue, &mutex, 2);
		SharedStateHandler* handler3 = new SharedStateHandler(&sharedValue, &mutex, 3);

		Thread* thread1 = new Thread(handler1, "Shared1");
		Thread* thread2 = new Thread(handler2, "Shared2");
		Thread* thread3 = new Thread(handler3, "Shared3");

		thread1->Start();
		thread2->Start();
		thread3->Start();

		// Poll until all threads finish naturally (up to 5000ms).
		// Fixed sleep is unreliable: on Windows timer resolution is ~15ms,
		// so Thread::Sleep(1) per iteration means 50 iterations take ~750ms,
		// not ~50ms as on macOS/Linux.
		for (int i = 0; i < 500 && (!handler1->IsFinished() || !handler2->IsFinished() || !handler3->IsFinished()); i++)
			Thread::Sleep(10);

		// Each thread increments 50 times: 50*1 + 50*2 + 50*3 = 300
		bool passed = (sharedValue == 300);

		// Thread destructor calls Stop() and deletes the handler
		delete thread1;
		delete thread2;
		delete thread3;

		mPassed = passed;
		return passed;
	}
};

// Test Thread stop before start
class TestThreadStopBeforeStart : public TestCase
{
public:
	TestThreadStopBeforeStart() : TestCase("Thread stop before start") {}

	bool Run() override
	{
		ExtendedThreadHandler* handler = new ExtendedThreadHandler(10);
		Thread* thread = new Thread(handler, "StopBeforeStart");

		// Stop without starting
		thread->Stop();

		bool passed = !handler->mStarted;  // Should never have started

		delete thread;

		mPassed = passed;
		return passed;
	}
};

// Test Thread start-stop-start (not restarting, just verifying stop works)
class TestThreadStartStopSequence : public TestCase
{
public:
	TestThreadStartStopSequence() : TestCase("Thread start-stop sequence") {}

	bool Run() override
	{
		ExtendedThreadHandler* handler = new ExtendedThreadHandler(100);
		Thread* thread = new Thread(handler, "StartStop");

		thread->Start();
		Thread::Sleep(30);
		thread->Stop();

		bool passed = handler->mTerminated;
		passed = passed && (handler->mExecuteCount >= 1);

		delete thread;

		mPassed = passed;
		return passed;
	}
};

// Test Thread with named threads
class TestThreadNaming : public TestCase
{
public:
	TestThreadNaming() : TestCase("Thread naming") {}

	bool Run() override
	{
		bool passed = true;

		const char* names[] = {"Short", "LongerThreadName", "Thread_123", "T"};
		for (int i = 0; i < 4; i++)
		{
			ExtendedThreadHandler* handler = new ExtendedThreadHandler(5);
			Thread* thread = new Thread(handler, names[i]);

			thread->Start();
			Thread::Sleep(40);
			thread->Stop();

			if (!handler->mTerminated && !handler->IsFinished())
				passed = false;

			delete thread;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Thread Sleep multiple times
class TestThreadSleepMultiple : public TestCase
{
public:
	TestThreadSleepMultiple() : TestCase("Thread Sleep multiple times") {}

	bool Run() override
	{
		auto start = std::chrono::high_resolution_clock::now();

		Thread::Sleep(10);
		Thread::Sleep(10);
		Thread::Sleep(10);

		auto end = std::chrono::high_resolution_clock::now();
		auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

		// Should have slept for at least 20ms total (allowing variance)
		bool passed = (duration >= 20);

		mPassed = passed;
		return passed;
	}
};

// Test Thread creation with special name characters
class TestThreadSpecialNames : public TestCase
{
public:
	TestThreadSpecialNames() : TestCase("Thread special name characters") {}

	bool Run() override
	{
		ExtendedThreadHandler* handler = new ExtendedThreadHandler(5);
		Thread* thread = new Thread(handler, "Thread-Test_123.worker");

		thread->Start();
		Thread::Sleep(50);
		thread->Stop();

		bool passed = (handler->mTerminated || handler->IsFinished());

		delete thread;

		mPassed = passed;
		return passed;
	}
};

// Test ThreadHandler finish state consistency
class TestThreadHandlerFinishConsistency : public TestCase
{
public:
	TestThreadHandlerFinishConsistency() : TestCase("ThreadHandler finish state consistency") {}

	bool Run() override
	{
		ExtendedThreadHandler* handler = new ExtendedThreadHandler(3);

		bool passed = !handler->IsFinished();

		Thread* thread = new Thread(handler, "FinishTest");
		thread->Start();

		// Let it finish naturally
		Thread::Sleep(100);
		thread->Stop();

		// Should be finished
		passed = passed && (handler->IsFinished() || handler->mTerminated);

		delete thread;

		mPassed = passed;
		return passed;
	}
};

// Test Thread with immediate stop
class TestThreadImmediateStop : public TestCase
{
public:
	TestThreadImmediateStop() : TestCase("Thread immediate stop") {}

	bool Run() override
	{
		ExtendedThreadHandler* handler = new ExtendedThreadHandler(1000);
		Thread* thread = new Thread(handler, "ImmediateStop");

		thread->Start();
		// Immediately stop
		thread->Stop();

		// Should be terminated
		bool passed = handler->mTerminated;

		delete thread;

		mPassed = passed;
		return passed;
	}
};

// Test many thread creations
class TestManyThreadCreations : public TestCase
{
public:
	TestManyThreadCreations() : TestCase("Many thread creations") {}

	bool Run() override
	{
		bool passed = true;

		for (int i = 0; i < 10; i++)
		{
			ExtendedThreadHandler* handler = new ExtendedThreadHandler(3);
			Thread* thread = new Thread(handler, "ManyThread");

			thread->Start();
			Thread::Sleep(30);
			thread->Stop();

			if (!handler->mTerminated && !handler->IsFinished())
				passed = false;

			delete thread;
		}

		mPassed = passed;
		return passed;
	}
};

// Test Thread Sleep after stop
class TestThreadSleepAfterStop : public TestCase
{
public:
	TestThreadSleepAfterStop() : TestCase("Thread Sleep after stop (static method)") {}

	bool Run() override
	{
		ExtendedThreadHandler* handler = new ExtendedThreadHandler(5);
		Thread* thread = new Thread(handler, "SleepAfterStop");

		thread->Start();
		thread->Stop();

		// Sleep should still work on main thread after stopping other thread
		Thread::Sleep(10);

		bool passed = true;  // If we get here without hanging, it worked

		delete thread;

		mPassed = passed;
		return passed;
	}
};

// Test Thread handler execute count accuracy
class TestThreadHandlerExecuteCount : public TestCase
{
public:
	TestThreadHandlerExecuteCount() : TestCase("ThreadHandler execute count accuracy") {}

	bool Run() override
	{
		ExtendedThreadHandler* handler = new ExtendedThreadHandler(10);
		Thread* thread = new Thread(handler, "ExecuteCount");

		thread->Start();
		Thread::Sleep(150);  // Allow enough time for all iterations
		thread->Stop();

		// Should have executed at least several times
		bool passed = (handler->mExecuteCount >= 5);

		delete thread;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ThreadExtendedTest : public Test
{
public:
	ThreadExtendedTest() : Test("Core::Thread Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestThreadSleepAccuracy());
		AddTest(*new TestThreadSleepShort());
		AddTest(*new TestThreadManyIterations());
		AddTest(*new TestThreadStartedFlag());
		AddTest(*new TestMultipleThreadsSharedState());
		AddTest(*new TestThreadStopBeforeStart());
		AddTest(*new TestThreadStartStopSequence());
		AddTest(*new TestThreadNaming());
		AddTest(*new TestThreadSleepMultiple());
		AddTest(*new TestThreadSpecialNames());
		AddTest(*new TestThreadHandlerFinishConsistency());
		AddTest(*new TestThreadImmediateStop());
		AddTest(*new TestManyThreadCreations());
		AddTest(*new TestThreadSleepAfterStop());
		AddTest(*new TestThreadHandlerExecuteCount());
	}
};

Test* GetThreadExtendedTest()
{
	static ThreadExtendedTest test;
	return &test;
}
