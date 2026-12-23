/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Time arithmetic tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Time.h>
#include <cmath>

using namespace Core;

// Test time creation zero
class TestTimeCreationZero : public TestCase
{
public:
	TestTimeCreationZero() : TestCase("Time creation zero") {}

	bool Run() override
	{
		Time time(0.0);
		bool passed = (std::fabs(time.InSeconds()) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test time creation positive
class TestTimeCreationPositive : public TestCase
{
public:
	TestTimeCreationPositive() : TestCase("Time creation positive") {}

	bool Run() override
	{
		Time time(1.5);
		bool passed = (std::fabs(time.InSeconds() - 1.5) < 0.001);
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
		Time time1(1.0);
		Time time2(2.0);
		Time result = time1 + time2;
		bool passed = (std::fabs(result.InSeconds() - 3.0) < 0.001);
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
		Time time1(5.0);
		Time time2(2.0);
		Time result = time1 - time2;
		bool passed = (std::fabs(result.InSeconds() - 3.0) < 0.001);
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
		Time time(1.0);
		double ms = time.InMilliseconds();
		bool passed = (std::fabs(ms - 1000.0) < 1.0);
		mPassed = passed;
		return passed;
	}
};

// Test time compare equal
class TestTimeCompareEqual : public TestCase
{
public:
	TestTimeCompareEqual() : TestCase("Time compare equal") {}

	bool Run() override
	{
		Time time1(1.0);
		Time time2(1.0);
		bool passed = (time1 == time2);
		mPassed = passed;
		return passed;
	}
};

// Test time compare not equal
class TestTimeCompareNotEqual : public TestCase
{
public:
	TestTimeCompareNotEqual() : TestCase("Time compare not equal") {}

	bool Run() override
	{
		Time time1(1.0);
		Time time2(2.0);
		bool passed = (time1 != time2);
		mPassed = passed;
		return passed;
	}
};

// Test time compare less
class TestTimeCompareLess : public TestCase
{
public:
	TestTimeCompareLess() : TestCase("Time compare less") {}

	bool Run() override
	{
		Time time1(1.0);
		Time time2(2.0);
		bool passed = (time1 < time2);
		mPassed = passed;
		return passed;
	}
};

// Test time compare greater
class TestTimeCompareGreater : public TestCase
{
public:
	TestTimeCompareGreater() : TestCase("Time compare greater") {}

	bool Run() override
	{
		Time time1(2.0);
		Time time2(1.0);
		bool passed = (time1 > time2);
		mPassed = passed;
		return passed;
	}
};

// Test time add assign
class TestTimeAddAssign : public TestCase
{
public:
	TestTimeAddAssign() : TestCase("Time add assign") {}

	bool Run() override
	{
		Time time(1.0);
		time += Time(2.0);
		bool passed = (std::fabs(time.InSeconds() - 3.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test time subtract assign
class TestTimeSubtractAssign : public TestCase
{
public:
	TestTimeSubtractAssign() : TestCase("Time subtract assign") {}

	bool Run() override
	{
		Time time(5.0);
		time -= Time(2.0);
		bool passed = (std::fabs(time.InSeconds() - 3.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test time fractional seconds
class TestTimeFractionalSeconds : public TestCase
{
public:
	TestTimeFractionalSeconds() : TestCase("Time fractional seconds") {}

	bool Run() override
	{
		Time time(0.5);
		bool passed = (std::fabs(time.InSeconds() - 0.5) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class TimeArithmeticTest : public Test
{
public:
	TimeArithmeticTest() : Test("Core::Time Arithmetic") {}

	void Setup() override
	{
		AddTest(*new TestTimeCreationZero());
		AddTest(*new TestTimeCreationPositive());
		AddTest(*new TestTimeAddition());
		AddTest(*new TestTimeSubtraction());
		AddTest(*new TestTimeInMilliseconds());
		AddTest(*new TestTimeCompareEqual());
		AddTest(*new TestTimeCompareNotEqual());
		AddTest(*new TestTimeCompareLess());
		AddTest(*new TestTimeCompareGreater());
		AddTest(*new TestTimeAddAssign());
		AddTest(*new TestTimeSubtractAssign());
		AddTest(*new TestTimeFractionalSeconds());
	}
};

Test* GetTimeArithmeticTest()
{
	static TimeArithmeticTest test;
	return &test;
}
