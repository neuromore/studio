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
#include <Engine/Core/Time.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Time addition operator
class TestTimeAddition : public TestCase
{
public:
	TestTimeAddition() : TestCase("Time addition") {}

	bool Run() override
	{
		Time t1(1.0);
		Time t2(2.5);
		Time result = t1 + t2;

		bool passed = Math::AbsD(result.InSeconds() - 3.5) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time subtraction operator
class TestTimeSubtraction : public TestCase
{
public:
	TestTimeSubtraction() : TestCase("Time subtraction") {}

	bool Run() override
	{
		Time t1(5.0);
		Time t2(2.0);
		Time result = t1 - t2;

		bool passed = Math::AbsD(result.InSeconds() - 3.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time multiplication operator
class TestTimeMultiplication : public TestCase
{
public:
	TestTimeMultiplication() : TestCase("Time multiplication") {}

	bool Run() override
	{
		Time t(2.0);
		Time result = t * 3;

		bool passed = Math::AbsD(result.InSeconds() - 6.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time += operator
class TestTimeAddAssign : public TestCase
{
public:
	TestTimeAddAssign() : TestCase("Time +=") {}

	bool Run() override
	{
		Time t1(1.0);
		Time t2(0.5);
		t1 += t2;

		bool passed = Math::AbsD(t1.InSeconds() - 1.5) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time -= operator
class TestTimeSubAssign : public TestCase
{
public:
	TestTimeSubAssign() : TestCase("Time -=") {}

	bool Run() override
	{
		Time t1(3.0);
		Time t2(1.0);
		t1 -= t2;

		bool passed = Math::AbsD(t1.InSeconds() - 2.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time *= operator
class TestTimeMulAssign : public TestCase
{
public:
	TestTimeMulAssign() : TestCase("Time *=") {}

	bool Run() override
	{
		Time t(2.0);
		t *= 4;

		bool passed = Math::AbsD(t.InSeconds() - 8.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time == operator
class TestTimeEqual : public TestCase
{
public:
	TestTimeEqual() : TestCase("Time ==") {}

	bool Run() override
	{
		Time t1(1.5);
		Time t2(1.5);
		Time t3(2.0);

		bool passed = (t1 == t2) && !(t1 == t3);

		mPassed = passed;
		return passed;
	}
};

// Test Time != operator
class TestTimeNotEqual : public TestCase
{
public:
	TestTimeNotEqual() : TestCase("Time !=") {}

	bool Run() override
	{
		Time t1(1.5);
		Time t2(2.0);
		Time t3(1.5);

		bool passed = (t1 != t2) && !(t1 != t3);

		mPassed = passed;
		return passed;
	}
};

// Test Time < operator
class TestTimeLess : public TestCase
{
public:
	TestTimeLess() : TestCase("Time <") {}

	bool Run() override
	{
		Time t1(1.0);
		Time t2(2.0);

		bool passed = (t1 < t2) && !(t2 < t1);

		mPassed = passed;
		return passed;
	}
};

// Test Time > operator
class TestTimeGreater : public TestCase
{
public:
	TestTimeGreater() : TestCase("Time >") {}

	bool Run() override
	{
		Time t1(3.0);
		Time t2(1.0);

		bool passed = (t1 > t2) && !(t2 > t1);

		mPassed = passed;
		return passed;
	}
};

// Test Time <= operator
class TestTimeLessEqual : public TestCase
{
public:
	TestTimeLessEqual() : TestCase("Time <=") {}

	bool Run() override
	{
		Time t1(1.0);
		Time t2(2.0);
		Time t3(2.0);

		bool passed = (t1 <= t2) && (t2 <= t3);

		mPassed = passed;
		return passed;
	}
};

// Test Time >= operator
class TestTimeGreaterEqual : public TestCase
{
public:
	TestTimeGreaterEqual() : TestCase("Time >=") {}

	bool Run() override
	{
		Time t1(3.0);
		Time t2(2.0);
		Time t3(2.0);

		bool passed = (t1 >= t2) && (t2 >= t3);

		mPassed = passed;
		return passed;
	}
};

// Test Time InMicroseconds
class TestTimeInMicroseconds : public TestCase
{
public:
	TestTimeInMicroseconds() : TestCase("Time InMicroseconds") {}

	bool Run() override
	{
		Time t(1.0);
		double us = t.InMicroseconds();

		bool passed = Math::AbsD(us - 1000000.0) < 1.0;

		mPassed = passed;
		return passed;
	}
};

// Test Time InMilliseconds
class TestTimeInMilliseconds : public TestCase
{
public:
	TestTimeInMilliseconds() : TestCase("Time InMilliseconds") {}

	bool Run() override
	{
		Time t(1.0);
		double ms = t.InMilliseconds();

		bool passed = Math::AbsD(ms - 1000.0) < 0.001;

		mPassed = passed;
		return passed;
	}
};

// Test Time InMinutes
class TestTimeInMinutes : public TestCase
{
public:
	TestTimeInMinutes() : TestCase("Time InMinutes") {}

	bool Run() override
	{
		Time t(120.0);
		double minutes = t.InMinutes();

		bool passed = Math::AbsD(minutes - 2.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time InHours
class TestTimeInHours : public TestCase
{
public:
	TestTimeInHours() : TestCase("Time InHours") {}

	bool Run() override
	{
		Time t(7200.0);
		double hours = t.InHours();

		bool passed = Math::AbsD(hours - 2.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time InDays
class TestTimeInDays : public TestCase
{
public:
	TestTimeInDays() : TestCase("Time InDays") {}

	bool Run() override
	{
		Time t(86400.0);  // 24 hours
		double days = t.InDays();

		bool passed = Math::AbsD(days - 1.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time Clamp
class TestTimeClamp : public TestCase
{
public:
	TestTimeClamp() : TestCase("Time Clamp") {}

	bool Run() override
	{
		Time t(5.0);
		Time minTime(2.0);
		Time maxTime(4.0);
		Time clamped = t.Clamp(minTime, maxTime);

		bool passed = Math::AbsD(clamped.InSeconds() - 4.0) < 0.0001;

		// Test lower bound
		Time tLow(1.0);
		Time clampedLow = tLow.Clamp(minTime, maxTime);
		passed = passed && Math::AbsD(clampedLow.InSeconds() - 2.0) < 0.0001;

		// Test within range
		Time tMid(3.0);
		Time clampedMid = tMid.Clamp(minTime, maxTime);
		passed = passed && Math::AbsD(clampedMid.InSeconds() - 3.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time copy constructor
class TestTimeCopyConstructor : public TestCase
{
public:
	TestTimeCopyConstructor() : TestCase("Time copy constructor") {}

	bool Run() override
	{
		Time t1(3.5);
		Time t2(t1);

		bool passed = Math::AbsD(t2.InSeconds() - 3.5) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time assignment from int
class TestTimeAssignInt : public TestCase
{
public:
	TestTimeAssignInt() : TestCase("Time assign int") {}

	bool Run() override
	{
		Time t;
		t = 5;

		bool passed = Math::AbsD(t.InSeconds() - 5.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time assignment from uint64
class TestTimeAssignUint64 : public TestCase
{
public:
	TestTimeAssignUint64() : TestCase("Time assign uint64") {}

	bool Run() override
	{
		Time t;
		t = (uint64)10;

		bool passed = Math::AbsD(t.InSeconds() - 10.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time assignment from double
class TestTimeAssignDouble : public TestCase
{
public:
	TestTimeAssignDouble() : TestCase("Time assign double") {}

	bool Run() override
	{
		Time t;
		t = 2.5;

		bool passed = Math::AbsD(t.InSeconds() - 2.5) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time compare with double
class TestTimeCompareDouble : public TestCase
{
public:
	TestTimeCompareDouble() : TestCase("Time compare double") {}

	bool Run() override
	{
		Time t(2.0);

		bool passed = (t == 2.0);
		passed = passed && (t != 3.0);
		passed = passed && (t < 3.0);
		passed = passed && (t > 1.0);
		passed = passed && (t <= 2.0);
		passed = passed && (t >= 2.0);

		mPassed = passed;
		return passed;
	}
};

// Test Time from seconds and nanoseconds
class TestTimeSecondsNanoseconds : public TestCase
{
public:
	TestTimeSecondsNanoseconds() : TestCase("Time seconds/nanoseconds") {}

	bool Run() override
	{
		Time t(1, 500000000);  // 1.5 seconds

		bool passed = Math::AbsD(t.InSeconds() - 1.5) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Test Time default constructor
class TestTimeDefaultConstructor : public TestCase
{
public:
	TestTimeDefaultConstructor() : TestCase("Time default constructor") {}

	bool Run() override
	{
		Time t;

		bool passed = Math::AbsD(t.InSeconds() - 0.0) < 0.0001;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class TimeExtendedTest : public Test
{
public:
	TimeExtendedTest() : Test("Core::Time Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestTimeAddition());
		AddTest(*new TestTimeSubtraction());
		AddTest(*new TestTimeMultiplication());
		AddTest(*new TestTimeAddAssign());
		AddTest(*new TestTimeSubAssign());
		AddTest(*new TestTimeMulAssign());
		AddTest(*new TestTimeEqual());
		AddTest(*new TestTimeNotEqual());
		AddTest(*new TestTimeLess());
		AddTest(*new TestTimeGreater());
		AddTest(*new TestTimeLessEqual());
		AddTest(*new TestTimeGreaterEqual());
		AddTest(*new TestTimeInMicroseconds());
		AddTest(*new TestTimeInMilliseconds());
		AddTest(*new TestTimeInMinutes());
		AddTest(*new TestTimeInHours());
		AddTest(*new TestTimeInDays());
		AddTest(*new TestTimeClamp());
		AddTest(*new TestTimeCopyConstructor());
		AddTest(*new TestTimeAssignInt());
		AddTest(*new TestTimeAssignUint64());
		AddTest(*new TestTimeAssignDouble());
		AddTest(*new TestTimeCompareDouble());
		AddTest(*new TestTimeSecondsNanoseconds());
		AddTest(*new TestTimeDefaultConstructor());
	}
};

Test* GetTimeExtendedTest()
{
	static TimeExtendedTest test;
	return &test;
}
