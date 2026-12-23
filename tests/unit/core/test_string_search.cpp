/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** String search tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/String.h>

using namespace Core;

// Test string find substring at start
class TestStringFindAtStart : public TestCase
{
public:
	TestStringFindAtStart() : TestCase("String find at start") {}

	bool Run() override
	{
		String str("Hello World");
		uint32 idx = str.Find("Hello");
		bool passed = (idx == 0);
		mPassed = passed;
		return passed;
	}
};

// Test string find substring in middle
class TestStringFindMiddle : public TestCase
{
public:
	TestStringFindMiddle() : TestCase("String find middle") {}

	bool Run() override
	{
		String str("Hello World");
		uint32 idx = str.Find("World");
		bool passed = (idx == 6);
		mPassed = passed;
		return passed;
	}
};

// Test string find not found
class TestStringFindNotFound : public TestCase
{
public:
	TestStringFindNotFound() : TestCase("String find not found") {}

	bool Run() override
	{
		String str("Hello World");
		uint32 idx = str.Find("xyz");
		bool passed = (idx == CORE_INVALIDINDEX32);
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
		String str("Hello World");
		bool passed = str.Contains("lo Wo");
		mPassed = passed;
		return passed;
	}
};

// Test string contains at start
class TestStringContainsStart : public TestCase
{
public:
	TestStringContainsStart() : TestCase("String contains start") {}

	bool Run() override
	{
		String str("Hello World");
		bool passed = str.Contains("Hello");
		mPassed = passed;
		return passed;
	}
};

// Test string contains at end
class TestStringContainsEnd : public TestCase
{
public:
	TestStringContainsEnd() : TestCase("String contains end") {}

	bool Run() override
	{
		String str("Hello World");
		bool passed = str.Contains("World");
		mPassed = passed;
		return passed;
	}
};

// Test string not contains
class TestStringNotContains : public TestCase
{
public:
	TestStringNotContains() : TestCase("String not contains") {}

	bool Run() override
	{
		String str("Hello World");
		bool passed = !str.Contains("xyz");
		mPassed = passed;
		return passed;
	}
};

// Test string is empty
class TestStringIsEmpty : public TestCase
{
public:
	TestStringIsEmpty() : TestCase("String is empty") {}

	bool Run() override
	{
		String str;
		bool passed = str.IsEmpty();
		mPassed = passed;
		return passed;
	}
};

// Test string is not empty
class TestStringIsNotEmpty : public TestCase
{
public:
	TestStringIsNotEmpty() : TestCase("String is not empty") {}

	bool Run() override
	{
		String str("Test");
		bool passed = !str.IsEmpty();
		mPassed = passed;
		return passed;
	}
};

// Test string length
class TestStringLength : public TestCase
{
public:
	TestStringLength() : TestCase("String length") {}

	bool Run() override
	{
		String str("Hello");
		bool passed = (str.GetLength() == 5);
		mPassed = passed;
		return passed;
	}
};

// Test string compare equal
class TestStringCompareEqual : public TestCase
{
public:
	TestStringCompareEqual() : TestCase("String compare equal") {}

	bool Run() override
	{
		String str1("Test");
		String str2("Test");
		bool passed = (str1 == str2);
		mPassed = passed;
		return passed;
	}
};

// Test string compare not equal
class TestStringCompareNotEqual : public TestCase
{
public:
	TestStringCompareNotEqual() : TestCase("String compare not equal") {}

	bool Run() override
	{
		String str1("Test1");
		String str2("Test2");
		bool passed = (str1 != str2);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class StringSearchTest : public Test
{
public:
	StringSearchTest() : Test("Core::String Search") {}

	void Setup() override
	{
		AddTest(*new TestStringFindAtStart());
		AddTest(*new TestStringFindMiddle());
		AddTest(*new TestStringFindNotFound());
		AddTest(*new TestStringContains());
		AddTest(*new TestStringContainsStart());
		AddTest(*new TestStringContainsEnd());
		AddTest(*new TestStringNotContains());
		AddTest(*new TestStringIsEmpty());
		AddTest(*new TestStringIsNotEmpty());
		AddTest(*new TestStringLength());
		AddTest(*new TestStringCompareEqual());
		AddTest(*new TestStringCompareNotEqual());
	}
};

Test* GetStringSearchTest()
{
	static StringSearchTest test;
	return &test;
}
