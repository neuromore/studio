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

// Test default construction
class TestTimeDefaultConstruction : public TestCase
{
public:
	TestTimeDefaultConstruction() : TestCase("Time default construction") {}

	bool Run() override
	{
		Time t;

		// Default constructed time should be zero
		bool passed = (t.InSeconds() == 0.0 &&
		               t.InMilliseconds() == 0.0 &&
		               t.InMicroseconds() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test construction from double (seconds)
class TestTimeDoubleConstruction : public TestCase
{
public:
	TestTimeDoubleConstruction() : TestCase("Time construction from double") {}

	bool Run() override
	{
		Time t(5.5);

		// Should represent 5.5 seconds
		bool passed = (Math::AbsD(t.InSeconds() - 5.5) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test construction from seconds and nanoseconds
class TestTimeSecondsNanosecondsConstruction : public TestCase
{
public:
	TestTimeSecondsNanosecondsConstruction() : TestCase("Time construction from seconds+nanoseconds") {}

	bool Run() override
	{
		Time t(10, 500000000); // 10.5 seconds

		// Should represent 10.5 seconds
		bool passed = (Math::AbsD(t.InSeconds() - 10.5) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test copy construction
class TestTimeCopyConstruction : public TestCase
{
public:
	TestTimeCopyConstruction() : TestCase("Time copy construction") {}

	bool Run() override
	{
		Time t1(7.25);
		Time t2(t1);

		bool passed = (t2.InSeconds() == t1.InSeconds());

		mPassed = passed;
		return passed;
	}
};

// Test Now() static method
class TestTimeNow : public TestCase
{
public:
	TestTimeNow() : TestCase("Time::Now()") {}

	bool Run() override
	{
		Time t1 = Time::Now();
		Time t2 = Time::Now();

		// Second time should be >= first time
		bool passed = (t2.InMicroseconds() >= t1.InMicroseconds());

		mPassed = passed;
		return passed;
	}
};

// Test InMilliseconds conversion
class TestTimeInMilliseconds : public TestCase
{
public:
	TestTimeInMilliseconds() : TestCase("Time::InMilliseconds()") {}

	bool Run() override
	{
		Time t(2.5); // 2.5 seconds

		// Should be 2500 milliseconds
		bool passed = (Math::AbsD(t.InMilliseconds() - 2500.0) < 0.1);

		mPassed = passed;
		return passed;
	}
};

// Test InMicroseconds conversion
class TestTimeInMicroseconds : public TestCase
{
public:
	TestTimeInMicroseconds() : TestCase("Time::InMicroseconds()") {}

	bool Run() override
	{
		Time t(0.001); // 1 millisecond

		// Should be 1000 microseconds
		bool passed = (t.InMicroseconds() >= 999 && t.InMicroseconds() <= 1001);

		mPassed = passed;
		return passed;
	}
};

// Test InMinutes conversion
class TestTimeInMinutes : public TestCase
{
public:
	TestTimeInMinutes() : TestCase("Time::InMinutes()") {}

	bool Run() override
	{
		Time t(120.0); // 2 minutes

		bool passed = (Math::AbsD(t.InMinutes() - 2.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test InHours conversion
class TestTimeInHours : public TestCase
{
public:
	TestTimeInHours() : TestCase("Time::InHours()") {}

	bool Run() override
	{
		Time t(7200.0); // 2 hours

		bool passed = (Math::AbsD(t.InHours() - 2.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test InDays conversion
class TestTimeInDays : public TestCase
{
public:
	TestTimeInDays() : TestCase("Time::InDays()") {}

	bool Run() override
	{
		Time t(86400.0); // 1 day

		bool passed = (Math::AbsD(t.InDays() - 1.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test assignment operator
class TestTimeAssignment : public TestCase
{
public:
	TestTimeAssignment() : TestCase("Time assignment operator") {}

	bool Run() override
	{
		Time t1(3.5);
		Time t2;
		t2 = t1;

		bool passed = (t2.InSeconds() == t1.InSeconds());

		mPassed = passed;
		return passed;
	}
};

// Test addition operator
class TestTimeAddition : public TestCase
{
public:
	TestTimeAddition() : TestCase("Time addition operator") {}

	bool Run() override
	{
		Time t1(2.0);
		Time t2(3.0);
		Time t3 = t1 + t2;

		bool passed = (Math::AbsD(t3.InSeconds() - 5.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test subtraction operator
class TestTimeSubtraction : public TestCase
{
public:
	TestTimeSubtraction() : TestCase("Time subtraction operator") {}

	bool Run() override
	{
		Time t1(5.0);
		Time t2(2.0);
		Time t3 = t1 - t2;

		bool passed = (Math::AbsD(t3.InSeconds() - 3.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test multiplication operator
class TestTimeMultiplication : public TestCase
{
public:
	TestTimeMultiplication() : TestCase("Time multiplication operator") {}

	bool Run() override
	{
		Time t1(2.5);
		Time t2 = t1 * 3;  // operator* takes uint32

		bool passed = (Math::AbsD(t2.InSeconds() - 7.5) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test += operator
class TestTimeAddAssign : public TestCase
{
public:
	TestTimeAddAssign() : TestCase("Time += operator") {}

	bool Run() override
	{
		Time t1(2.0);
		Time t2(3.0);
		t1 += t2;

		bool passed = (Math::AbsD(t1.InSeconds() - 5.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test -= operator
class TestTimeSubtractAssign : public TestCase
{
public:
	TestTimeSubtractAssign() : TestCase("Time -= operator") {}

	bool Run() override
	{
		Time t1(5.0);
		Time t2(2.0);
		t1 -= t2;

		bool passed = (Math::AbsD(t1.InSeconds() - 3.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test *= operator
class TestTimeMultiplyAssign : public TestCase
{
public:
	TestTimeMultiplyAssign() : TestCase("Time *= operator") {}

	bool Run() override
	{
		Time t(2.5);
		t *= 3;  // operator*= takes uint32

		bool passed = (Math::AbsD(t.InSeconds() - 7.5) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test equality operator
class TestTimeEquality : public TestCase
{
public:
	TestTimeEquality() : TestCase("Time == operator") {}

	bool Run() override
	{
		Time t1(5.0);
		Time t2(5.0);
		Time t3(3.0);

		bool passed = (t1 == t2) && !(t1 == t3);

		mPassed = passed;
		return passed;
	}
};

// Test inequality operator
class TestTimeInequality : public TestCase
{
public:
	TestTimeInequality() : TestCase("Time != operator") {}

	bool Run() override
	{
		Time t1(5.0);
		Time t2(3.0);
		Time t3(5.0);

		bool passed = (t1 != t2) && !(t1 != t3);

		mPassed = passed;
		return passed;
	}
};

// Test less-than operator
class TestTimeLessThan : public TestCase
{
public:
	TestTimeLessThan() : TestCase("Time < operator") {}

	bool Run() override
	{
		Time t1(2.0);
		Time t2(5.0);
		Time t3(2.0);

		bool passed = (t1 < t2) && !(t2 < t1) && !(t1 < t3);

		mPassed = passed;
		return passed;
	}
};

// Test greater-than operator
class TestTimeGreaterThan : public TestCase
{
public:
	TestTimeGreaterThan() : TestCase("Time > operator") {}

	bool Run() override
	{
		Time t1(5.0);
		Time t2(2.0);
		Time t3(5.0);

		bool passed = (t1 > t2) && !(t2 > t1) && !(t1 > t3);

		mPassed = passed;
		return passed;
	}
};

// Test less-than-or-equal operator
class TestTimeLessEqual : public TestCase
{
public:
	TestTimeLessEqual() : TestCase("Time <= operator") {}

	bool Run() override
	{
		Time t1(2.0);
		Time t2(5.0);
		Time t3(2.0);

		bool passed = (t1 <= t2) && (t1 <= t3) && !(t2 <= t1);

		mPassed = passed;
		return passed;
	}
};

// Test greater-than-or-equal operator
class TestTimeGreaterEqual : public TestCase
{
public:
	TestTimeGreaterEqual() : TestCase("Time >= operator") {}

	bool Run() override
	{
		Time t1(5.0);
		Time t2(2.0);
		Time t3(5.0);

		bool passed = (t1 >= t2) && (t1 >= t3) && !(t2 >= t1);

		mPassed = passed;
		return passed;
	}
};

// Test Clamp utility
class TestTimeClamp : public TestCase
{
public:
	TestTimeClamp() : TestCase("Time::Clamp()") {}

	bool Run() override
	{
		Time t(10.0);
		Time minTime(2.0);
		Time maxTime(8.0);

		Time clamped = t.Clamp(minTime, maxTime);  // Clamp returns new Time

		// Should be clamped to 8.0
		bool passed = (Math::AbsD(clamped.InSeconds() - 8.0) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test zero time edge case
class TestTimeZero : public TestCase
{
public:
	TestTimeZero() : TestCase("Time zero value") {}

	bool Run() override
	{
		Time t(0.0);

		bool passed = (t.InSeconds() == 0.0 &&
		               t.InMilliseconds() == 0.0 &&
		               t.InMicroseconds() == 0 &&
		               t.InMinutes() == 0.0 &&
		               t.InHours() == 0.0 &&
		               t.InDays() == 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test precision with small values
class TestTimeSmallValues : public TestCase
{
public:
	TestTimeSmallValues() : TestCase("Time small value precision") {}

	bool Run() override
	{
		Time t(0.000001); // 1 microsecond

		// Should maintain precision at microsecond level
		bool passed = (t.InMicroseconds() >= 0 && t.InMicroseconds() <= 2);

		mPassed = passed;
		return passed;
	}
};

// Test precision with large values
class TestTimeLargeValues : public TestCase
{
public:
	TestTimeLargeValues() : TestCase("Time large value handling") {}

	bool Run() override
	{
		Time t(86400.0 * 365.0); // 1 year in seconds

		// Should handle large values without overflow
		bool passed = (Math::AbsD(t.InDays() - 365.0) < 0.1);

		mPassed = passed;
		return passed;
	}
};

// Test arithmetic with mixed precision
class TestTimeMixedPrecision : public TestCase
{
public:
	TestTimeMixedPrecision() : TestCase("Time mixed precision arithmetic") {}

	bool Run() override
	{
		Time t1(1.123456);
		Time t2(2.654321);
		Time t3 = t1 + t2;

		// Should maintain reasonable precision
		bool passed = (Math::AbsD(t3.InSeconds() - 3.777777) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test subtraction resulting in negative (should handle gracefully)
class TestTimeNegativeResult : public TestCase
{
public:
	TestTimeNegativeResult() : TestCase("Time subtraction with negative result") {}

	bool Run() override
	{
		Time t1(2.0);
		Time t2(5.0);
		Time t3 = t1 - t2;

		// Implementation may clamp to zero or allow negative
		// Just verify it doesn't crash and produces a valid result
		bool passed = Math::IsValidNumberD(t3.InSeconds());

		mPassed = passed;
		return passed;
	}
};

// Main test class
class TimeTest : public Test
{
public:
	TimeTest() : Test("Core::Time Tests") {}

	void Setup() override
	{
		// Construction tests
		AddTest(*new TestTimeDefaultConstruction());
		AddTest(*new TestTimeDoubleConstruction());
		AddTest(*new TestTimeSecondsNanosecondsConstruction());
		AddTest(*new TestTimeCopyConstruction());

		// Static methods
		AddTest(*new TestTimeNow());

		// Conversion tests
		AddTest(*new TestTimeInMilliseconds());
		AddTest(*new TestTimeInMicroseconds());
		AddTest(*new TestTimeInMinutes());
		AddTest(*new TestTimeInHours());
		AddTest(*new TestTimeInDays());

		// Assignment and arithmetic operators
		AddTest(*new TestTimeAssignment());
		AddTest(*new TestTimeAddition());
		AddTest(*new TestTimeSubtraction());
		AddTest(*new TestTimeMultiplication());
		AddTest(*new TestTimeAddAssign());
		AddTest(*new TestTimeSubtractAssign());
		AddTest(*new TestTimeMultiplyAssign());

		// Comparison operators
		AddTest(*new TestTimeEquality());
		AddTest(*new TestTimeInequality());
		AddTest(*new TestTimeLessThan());
		AddTest(*new TestTimeGreaterThan());
		AddTest(*new TestTimeLessEqual());
		AddTest(*new TestTimeGreaterEqual());

		// Utility methods
		AddTest(*new TestTimeClamp());

		// Edge cases
		AddTest(*new TestTimeZero());
		AddTest(*new TestTimeSmallValues());
		AddTest(*new TestTimeLargeValues());
		AddTest(*new TestTimeMixedPrecision());
		AddTest(*new TestTimeNegativeResult());
	}
};

Test* GetTimeTest()
{
	static TimeTest test;
	return &test;
}
