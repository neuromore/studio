/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Time operations tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Time.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test time from seconds constructor
class TestTimeFromSecondsConstructor : public TestCase
{
public:
	TestTimeFromSecondsConstructor() : TestCase("Time from seconds constructor") {}

	bool Run() override
	{
		Time t(1.5);
		double secs = t.InSeconds();

		bool passed = (std::fabs(secs - 1.5) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test time in milliseconds
class TestTimeInMilliseconds : public TestCase
{
public:
	TestTimeInMilliseconds() : TestCase("Time in milliseconds") {}

	bool Run() override
	{
		Time t(2.5);
		double ms = t.InMilliseconds();

		bool passed = (std::fabs(ms - 2500.0) < 10.0);
		mPassed = passed;
		return passed;
	}
};

// Test time addition
class TestTimeAddition : public TestCase
{
public:
	TestTimeAddition() : TestCase("Time addition") {}

	bool Run() override
	{
		Time t1(1.0);
		Time t2(2.0);
		Time result = t1 + t2;

		bool passed = (std::fabs(result.InSeconds() - 3.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test time subtraction
class TestTimeSubtraction : public TestCase
{
public:
	TestTimeSubtraction() : TestCase("Time subtraction") {}

	bool Run() override
	{
		Time t1(5.0);
		Time t2(2.0);
		Time result = t1 - t2;

		bool passed = (std::fabs(result.InSeconds() - 3.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test time comparison
class TestTimeComparison : public TestCase
{
public:
	TestTimeComparison() : TestCase("Time comparison") {}

	bool Run() override
	{
		Time t1(1.0);
		Time t2(2.0);
		Time t3(1.0);

		bool passed = (t1 < t2);
		passed = passed && (t2 > t1);
		passed = passed && (t1 == t3);
		passed = passed && (t1 != t2);

		mPassed = passed;
		return passed;
	}
};

// Test time default
class TestTimeDefault : public TestCase
{
public:
	TestTimeDefault() : TestCase("Time default") {}

	bool Run() override
	{
		Time t;
		bool passed = (t.InSeconds() == 0.0);
		mPassed = passed;
		return passed;
	}
};

// Test time in minutes
class TestTimeInMinutes : public TestCase
{
public:
	TestTimeInMinutes() : TestCase("Time in minutes") {}

	bool Run() override
	{
		Time t(120.0);  // 2 minutes
		double mins = t.InMinutes();

		bool passed = (std::fabs(mins - 2.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test time in hours
class TestTimeInHours : public TestCase
{
public:
	TestTimeInHours() : TestCase("Time in hours") {}

	bool Run() override
	{
		Time t(7200.0);  // 2 hours
		double hours = t.InHours();

		bool passed = (std::fabs(hours - 2.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test time compound addition
class TestTimeCompoundAdd : public TestCase
{
public:
	TestTimeCompoundAdd() : TestCase("Time compound add") {}

	bool Run() override
	{
		Time t1(1.0);
		Time t2(2.0);
		t1 += t2;

		bool passed = (std::fabs(t1.InSeconds() - 3.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test time compound subtraction
class TestTimeCompoundSub : public TestCase
{
public:
	TestTimeCompoundSub() : TestCase("Time compound sub") {}

	bool Run() override
	{
		Time t1(5.0);
		Time t2(2.0);
		t1 -= t2;

		bool passed = (std::fabs(t1.InSeconds() - 3.0) < 0.01);
		mPassed = passed;
		return passed;
	}
};

// Test time in microseconds
class TestTimeInMicroseconds : public TestCase
{
public:
	TestTimeInMicroseconds() : TestCase("Time in microseconds") {}

	bool Run() override
	{
		Time t(0.001);  // 1 millisecond = 1000 microseconds
		double us = t.InMicroseconds();

		bool passed = (std::fabs(us - 1000.0) < 100.0);
		mPassed = passed;
		return passed;
	}
};

// Test time copy
class TestTimeCopy : public TestCase
{
public:
	TestTimeCopy() : TestCase("Time copy") {}

	bool Run() override
	{
		Time t1(3.5);
		Time t2(t1);

		bool passed = (t1 == t2);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class TimeOperationsTest : public Test
{
public:
	TimeOperationsTest() : Test("Core::Time Operations") {}

	void Setup() override
	{
		AddTest(*new TestTimeFromSecondsConstructor());
		AddTest(*new TestTimeInMilliseconds());
		AddTest(*new TestTimeAddition());
		AddTest(*new TestTimeSubtraction());
		AddTest(*new TestTimeComparison());
		AddTest(*new TestTimeDefault());
		AddTest(*new TestTimeInMinutes());
		AddTest(*new TestTimeInHours());
		AddTest(*new TestTimeCompoundAdd());
		AddTest(*new TestTimeCompoundSub());
		AddTest(*new TestTimeInMicroseconds());
		AddTest(*new TestTimeCopy());
	}
};

Test* GetTimeOperationsTest()
{
	static TimeOperationsTest test;
	return &test;
}
