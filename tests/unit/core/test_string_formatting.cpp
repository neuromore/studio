/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** String formatting tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/String.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <cstring>

using namespace Core;

// Test string format int
class TestStringFormatInt : public TestCase
{
public:
	TestStringFormatInt() : TestCase("String format int") {}

	bool Run() override
	{
		String s;
		s.Format("%d", 42);

		bool passed = (strcmp(s.AsChar(), "42") == 0);
		mPassed = passed;
		return passed;
	}
};

// Test string format float
class TestStringFormatFloat : public TestCase
{
public:
	TestStringFormatFloat() : TestCase("String format float") {}

	bool Run() override
	{
		String s;
		s.Format("%.2f", 3.14);

		bool passed = (strncmp(s.AsChar(), "3.14", 4) == 0);
		mPassed = passed;
		return passed;
	}
};

// Test string format string
class TestStringFormatString : public TestCase
{
public:
	TestStringFormatString() : TestCase("String format string") {}

	bool Run() override
	{
		String s;
		s.Format("%s world", "hello");

		bool passed = (strcmp(s.AsChar(), "hello world") == 0);
		mPassed = passed;
		return passed;
	}
};

// Test string format mixed
class TestStringFormatMixed : public TestCase
{
public:
	TestStringFormatMixed() : TestCase("String format mixed") {}

	bool Run() override
	{
		String s;
		s.Format("%s: %d (%.1f%%)", "Progress", 75, 75.0);

		bool passed = (s.GetLength() > 10);
		mPassed = passed;
		return passed;
	}
};

// Test string to upper
class TestStringToUpper : public TestCase
{
public:
	TestStringToUpper() : TestCase("String to upper") {}

	bool Run() override
	{
		String s("hello");
		s.ToUpper();

		bool passed = (strcmp(s.AsChar(), "HELLO") == 0);
		mPassed = passed;
		return passed;
	}
};

// Test string to lower
class TestStringToLower : public TestCase
{
public:
	TestStringToLower() : TestCase("String to lower") {}

	bool Run() override
	{
		String s("HELLO");
		s.ToLower();

		bool passed = (strcmp(s.AsChar(), "hello") == 0);
		mPassed = passed;
		return passed;
	}
};

// Test string trim
class TestStringTrim : public TestCase
{
public:
	TestStringTrim() : TestCase("String trim") {}

	bool Run() override
	{
		String s("  hello  ");
		s.Trim();

		bool passed = (strcmp(s.AsChar(), "hello") == 0);
		mPassed = passed;
		return passed;
	}
};

// Test string trim left
class TestStringTrimLeft : public TestCase
{
public:
	TestStringTrimLeft() : TestCase("String trim left") {}

	bool Run() override
	{
		String s("   hello");
		s.TrimLeft();

		bool passed = (strcmp(s.AsChar(), "hello") == 0);
		mPassed = passed;
		return passed;
	}
};

// Test string trim right
class TestStringTrimRight : public TestCase
{
public:
	TestStringTrimRight() : TestCase("String trim right") {}

	bool Run() override
	{
		String s("hello   ");
		s.TrimRight();

		bool passed = (strcmp(s.AsChar(), "hello") == 0);
		mPassed = passed;
		return passed;
	}
};

// Test string replace
class TestStringReplace : public TestCase
{
public:
	TestStringReplace() : TestCase("String replace") {}

	bool Run() override
	{
		String s("hello world");
		s.Replace("world", "there");

		bool passed = (strcmp(s.AsChar(), "hello there") == 0);
		mPassed = passed;
		return passed;
	}
};

// Test string contains
class TestStringContains : public TestCase
{
public:
	TestStringContains() : TestCase("String contains") {}

	bool Run() override
	{
		String s("hello world");

		bool passed = s.Contains("world");
		passed = passed && !s.Contains("xyz");
		mPassed = passed;
		return passed;
	}
};

// Test string find
class TestStringFind : public TestCase
{
public:
	TestStringFind() : TestCase("String find") {}

	bool Run() override
	{
		String s("hello world");

		uint32 idx = s.Find("world");
		bool passed = (idx != CORE_INVALIDINDEX32);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class StringFormattingTest : public Test
{
public:
	StringFormattingTest() : Test("Core::String Formatting") {}

	void Setup() override
	{
		AddTest(*new TestStringFormatInt());
		AddTest(*new TestStringFormatFloat());
		AddTest(*new TestStringFormatString());
		AddTest(*new TestStringFormatMixed());
		AddTest(*new TestStringToUpper());
		AddTest(*new TestStringToLower());
		AddTest(*new TestStringTrim());
		AddTest(*new TestStringTrimLeft());
		AddTest(*new TestStringTrimRight());
		AddTest(*new TestStringReplace());
		AddTest(*new TestStringContains());
		AddTest(*new TestStringFind());
	}
};

Test* GetStringFormattingTest()
{
	static StringFormattingTest test;
	return &test;
}
