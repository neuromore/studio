/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** String operations and edge case tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/String.h>
#include <cmath>

using namespace Core;

// Test string concatenation
class TestStringConcat : public TestCase
{
public:
	TestStringConcat() : TestCase("String concatenation") {}

	bool Run() override
	{
		String s1("Hello");
		String s2(" World");
		String s3 = s1 + s2;

		bool passed = s3.IsEqual("Hello World");
		mPassed = passed;
		return passed;
	}
};

// Test string append
class TestStringAppend : public TestCase
{
public:
	TestStringAppend() : TestCase("String append") {}

	bool Run() override
	{
		String s("Hello");
		s += " World";

		bool passed = s.IsEqual("Hello World");
		mPassed = passed;
		return passed;
	}
};

// Test string find substring
class TestStringFindSub : public TestCase
{
public:
	TestStringFindSub() : TestCase("String find substring") {}

	bool Run() override
	{
		String s("Hello World Hello");

		uint32 idx = s.Find("World");
		bool passed = (idx == 6);

		idx = s.Find("Hello");
		passed = passed && (idx == 0);

		idx = s.Find("Foo");
		passed = passed && (idx == CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test string replace
class TestStringReplaceOps : public TestCase
{
public:
	TestStringReplaceOps() : TestCase("String replace") {}

	bool Run() override
	{
		String s("Hello World");
		s.Replace("World", "Test");

		bool passed = s.IsEqual("Hello Test");
		mPassed = passed;
		return passed;
	}
};

// Test string to upper/lower
class TestStringCaseOps : public TestCase
{
public:
	TestStringCaseOps() : TestCase("String case conversion") {}

	bool Run() override
	{
		String s("Hello World");
		s.ToUpper();
		bool passed = s.IsEqual("HELLO WORLD");

		s = "Hello World";
		s.ToLower();
		passed = passed && s.IsEqual("hello world");

		mPassed = passed;
		return passed;
	}
};

// Test string trim
class TestStringTrimOps : public TestCase
{
public:
	TestStringTrimOps() : TestCase("String trim") {}

	bool Run() override
	{
		String s("  Hello World  ");
		s.Trim();

		bool passed = s.IsEqual("Hello World");
		mPassed = passed;
		return passed;
	}
};

// Test string contains
class TestStringContainsOps : public TestCase
{
public:
	TestStringContainsOps() : TestCase("String contains") {}

	bool Run() override
	{
		String s("Hello World Test");

		bool passed = s.Contains("World");
		passed = passed && s.Contains("Hello");
		passed = passed && s.Contains("Test");
		passed = passed && !s.Contains("Foo");

		mPassed = passed;
		return passed;
	}
};

// Test string empty
class TestStringEmptyOps : public TestCase
{
public:
	TestStringEmptyOps() : TestCase("String empty") {}

	bool Run() override
	{
		String s;
		bool passed = s.IsEmpty();

		s = "Hello";
		passed = passed && !s.IsEmpty();

		s.Clear();
		passed = passed && s.IsEmpty();

		mPassed = passed;
		return passed;
	}
};

// Test string comparison
class TestStringCompareOps : public TestCase
{
public:
	TestStringCompareOps() : TestCase("String comparison") {}

	bool Run() override
	{
		String s1("Hello");
		String s2("Hello");
		String s3("World");

		bool passed = s1.IsEqual(s2);
		passed = passed && !s1.IsEqual(s3);
		passed = passed && (s1 == s2);
		passed = passed && (s1 != s3);

		mPassed = passed;
		return passed;
	}
};

// Test string from number
class TestStringFromNumber : public TestCase
{
public:
	TestStringFromNumber() : TestCase("String from number") {}

	bool Run() override
	{
		String s(42);
		bool passed = s.Contains("42");

		String s2(-123);
		passed = passed && s2.Contains("-123");

		mPassed = passed;
		return passed;
	}
};

// Test string to int
class TestStringToIntOps : public TestCase
{
public:
	TestStringToIntOps() : TestCase("String to int") {}

	bool Run() override
	{
		String s("42");
		int val = s.ToInt();

		bool passed = (val == 42);

		s = "-123";
		val = s.ToInt();
		passed = passed && (val == -123);

		mPassed = passed;
		return passed;
	}
};

// Test string length
class TestStringLengthOps : public TestCase
{
public:
	TestStringLengthOps() : TestCase("String length") {}

	bool Run() override
	{
		String s("Hello");
		bool passed = (s.GetLength() == 5);

		s = "";
		passed = passed && (s.GetLength() == 0);

		s = "Test String";
		passed = passed && (s.GetLength() == 11);

		mPassed = passed;
		return passed;
	}
};

// Test case insensitive comparison
class TestStringCaseInsensitive : public TestCase
{
public:
	TestStringCaseInsensitive() : TestCase("Case insensitive comparison") {}

	bool Run() override
	{
		String s("Hello");

		bool passed = s.IsEqualNoCase("hello");
		passed = passed && s.IsEqualNoCase("HELLO");
		passed = passed && s.IsEqualNoCase("HeLLo");
		passed = passed && !s.IsEqualNoCase("World");

		mPassed = passed;
		return passed;
	}
};

// Test string to double
class TestStringToDouble : public TestCase
{
public:
	TestStringToDouble() : TestCase("String to double") {}

	bool Run() override
	{
		String s("3.14159");
		double val = s.ToDouble();

		bool passed = (std::fabs(val - 3.14159) < 0.0001);

		s = "-2.5";
		val = s.ToDouble();
		passed = passed && (std::fabs(val - (-2.5)) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test multiple replaces
class TestStringMultiReplace : public TestCase
{
public:
	TestStringMultiReplace() : TestCase("String multiple replace") {}

	bool Run() override
	{
		String s("aaa bbb aaa");
		s.Replace("aaa", "x");

		bool passed = s.IsEqual("x bbb x");
		mPassed = passed;
		return passed;
	}
};

// Main test class
class StringOperationsTest : public Test
{
public:
	StringOperationsTest() : Test("Core::String Operations") {}

	void Setup() override
	{
		AddTest(*new TestStringConcat());
		AddTest(*new TestStringAppend());
		AddTest(*new TestStringFindSub());
		AddTest(*new TestStringReplaceOps());
		AddTest(*new TestStringCaseOps());
		AddTest(*new TestStringTrimOps());
		AddTest(*new TestStringContainsOps());
		AddTest(*new TestStringEmptyOps());
		AddTest(*new TestStringCompareOps());
		AddTest(*new TestStringFromNumber());
		AddTest(*new TestStringToIntOps());
		AddTest(*new TestStringLengthOps());
		AddTest(*new TestStringCaseInsensitive());
		AddTest(*new TestStringToDouble());
		AddTest(*new TestStringMultiReplace());
	}
};

Test* GetStringOperationsTest()
{
	static StringOperationsTest test;
	return &test;
}
