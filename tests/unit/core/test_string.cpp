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

// include required headers
#include <Engine/Core/Test.h>
#include <Engine/Core/String.h>
#include <cmath>

using namespace Core;

// Test String construction
class TestStringConstruction : public TestCase
{
public:
	TestStringConstruction() : TestCase("String construction") {}

	bool Run() override
	{
		String empty;
		if (!empty.IsEmpty())
		{
			mPassed = false;
			return false;
		}

		String str("Hello");
		if (str.IsEmpty())
		{
			mPassed = false;
			return false;
		}

		if (str.GetLength() != 5)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test String comparison
class TestStringComparison : public TestCase
{
public:
	TestStringComparison() : TestCase("String comparison") {}

	bool Run() override
	{
		String str1("Hello");
		String str2("Hello");
		String str3("World");

		if (!str1.IsEqual("Hello"))
		{
			mPassed = false;
			return false;
		}

		if (str1.IsEqual("World"))
		{
			mPassed = false;
			return false;
		}

		// Case insensitive comparison
		if (!str1.IsEqualNoCase("hello"))
		{
			mPassed = false;
			return false;
		}

		if (!str1.IsEqualNoCase("HELLO"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test String concatenation
class TestStringConcatenation : public TestCase
{
public:
	TestStringConcatenation() : TestCase("String concatenation") {}

	bool Run() override
	{
		String str1("Hello");
		String str2("World");

		String result = str1 + String(" ") + str2;

		if (!result.IsEqual("Hello World"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test String Find and Contains
class TestStringFind : public TestCase
{
public:
	TestStringFind() : TestCase("String Find and Contains") {}

	bool Run() override
	{
		String str("Hello World");

		if (str.Find("World") != 6)
		{
			mPassed = false;
			return false;
		}

		if (str.Find("Hello") != 0)
		{
			mPassed = false;
			return false;
		}

		if (str.Find("Foo") != CORE_INVALIDINDEX32)
		{
			mPassed = false;
			return false;
		}

		if (!str.Contains("World"))
		{
			mPassed = false;
			return false;
		}

		if (str.Contains("Foo"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test String conversion to numbers
class TestStringToNumber : public TestCase
{
public:
	TestStringToNumber() : TestCase("String to number conversion") {}

	bool Run() override
	{
		String intStr("42");
		if (intStr.ToInt() != 42)
		{
			mPassed = false;
			return false;
		}

		String floatStr("3.14");
		if (std::fabs(floatStr.ToFloat() - 3.14f) > 0.01f)
		{
			mPassed = false;
			return false;
		}

		String doubleStr("2.71828");
		if (std::fabs(doubleStr.ToDouble() - 2.71828) > 0.00001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test String conversion from numbers
class TestStringFromNumber : public TestCase
{
public:
	TestStringFromNumber() : TestCase("String from number conversion") {}

	bool Run() override
	{
		String intStr(42);
		if (!intStr.Contains("42"))
		{
			mPassed = false;
			return false;
		}

		String floatStr(3.14f);
		if (!floatStr.Contains("3.14"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test String Clear
class TestStringClear : public TestCase
{
public:
	TestStringClear() : TestCase("String Clear") {}

	bool Run() override
	{
		String str("Hello");

		str.Clear(true);

		if (!str.IsEmpty())
		{
			mPassed = false;
			return false;
		}

		if (str.GetLength() != 0)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test String Trim
class TestStringTrim : public TestCase
{
public:
	TestStringTrim() : TestCase("String Trim") {}

	bool Run() override
	{
		String str("  Hello World  ");

		str.Trim();

		if (!str.IsEqual("Hello World"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test String Replace
class TestStringReplace : public TestCase
{
public:
	TestStringReplace() : TestCase("String Replace") {}

	bool Run() override
	{
		String str("Hello World");

		str.Replace("World", "Universe");

		if (!str.IsEqual("Hello Universe"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test String ToUpper and ToLower
class TestStringCase : public TestCase
{
public:
	TestStringCase() : TestCase("String case conversion") {}

	bool Run() override
	{
		String str("Hello World");

		str.ToUpper();

		if (!str.IsEqual("HELLO WORLD"))
		{
			mPassed = false;
			return false;
		}

		str.ToLower();

		if (!str.IsEqual("hello world"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class StringTest : public Test
{
public:
	StringTest() : Test("Core::String Tests") {}

	void Setup() override
	{
		AddTest(*new TestStringConstruction());
		AddTest(*new TestStringComparison());
		AddTest(*new TestStringConcatenation());
		AddTest(*new TestStringFind());
		AddTest(*new TestStringToNumber());
		AddTest(*new TestStringFromNumber());
		AddTest(*new TestStringClear());
		AddTest(*new TestStringTrim());
		AddTest(*new TestStringReplace());
		AddTest(*new TestStringCase());
	}
};

// Global instance to register the test
static StringTest g_stringTest;

// Export function for test runner
Test* GetStringTest()
{
	return &g_stringTest;
}
