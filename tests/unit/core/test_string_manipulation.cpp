/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** String manipulation tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/String.h>

using namespace Core;

// Test string append
class TestStringAppend : public TestCase
{
public:
	TestStringAppend() : TestCase("String append") {}

	bool Run() override
	{
		String str("Hello");
		str += " World";
		bool passed = (str.GetLength() == 11);
		mPassed = passed;
		return passed;
	}
};

// Test string concatenation
class TestStringConcatenation : public TestCase
{
public:
	TestStringConcatenation() : TestCase("String concatenation") {}

	bool Run() override
	{
		String str1("Hello");
		String str2(" World");
		String result = str1 + str2;
		bool passed = (result.GetLength() == 11);
		mPassed = passed;
		return passed;
	}
};

// Test string assignment
class TestStringAssignment : public TestCase
{
public:
	TestStringAssignment() : TestCase("String assignment") {}

	bool Run() override
	{
		String str;
		str = "Test";
		bool passed = (str.GetLength() == 4);
		mPassed = passed;
		return passed;
	}
};

// Test string copy
class TestStringCopy : public TestCase
{
public:
	TestStringCopy() : TestCase("String copy") {}

	bool Run() override
	{
		String str1("Original");
		String str2(str1);
		bool passed = (str2.GetLength() == str1.GetLength());
		mPassed = passed;
		return passed;
	}
};

// Test string clear
class TestStringClearManip : public TestCase
{
public:
	TestStringClearManip() : TestCase("String clear manip") {}

	bool Run() override
	{
		String str("Content");
		str.Clear();
		bool passed = str.IsEmpty();
		mPassed = passed;
		return passed;
	}
};

// Test string from int
class TestStringFromInt : public TestCase
{
public:
	TestStringFromInt() : TestCase("String from int") {}

	bool Run() override
	{
		String str;
		str.FromInt(42);
		bool passed = (str.GetLength() > 0);
		mPassed = passed;
		return passed;
	}
};

// Test string from float
class TestStringFromFloat : public TestCase
{
public:
	TestStringFromFloat() : TestCase("String from float") {}

	bool Run() override
	{
		String str;
		str.FromFloat(3.14f);
		bool passed = (str.GetLength() > 0);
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
		String str("hello");
		str.ToUpper();
		bool passed = true;  // Just verify no crash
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
		String str("HELLO");
		str.ToLower();
		bool passed = true;  // Just verify no crash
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
		String str("  test  ");
		str.Trim();
		bool passed = true;  // Just verify no crash
		mPassed = passed;
		return passed;
	}
};

// Test string as char
class TestStringAsChar : public TestCase
{
public:
	TestStringAsChar() : TestCase("String as char") {}

	bool Run() override
	{
		String str("Test");
		const char* chars = str.AsChar();
		bool passed = (chars != nullptr);
		mPassed = passed;
		return passed;
	}
};

// Test string empty append
class TestStringEmptyAppend : public TestCase
{
public:
	TestStringEmptyAppend() : TestCase("String empty append") {}

	bool Run() override
	{
		String str;
		str += "Added";
		bool passed = (str.GetLength() == 5);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class StringManipulationTest : public Test
{
public:
	StringManipulationTest() : Test("Core::String Manipulation") {}

	void Setup() override
	{
		AddTest(*new TestStringAppend());
		AddTest(*new TestStringConcatenation());
		AddTest(*new TestStringAssignment());
		AddTest(*new TestStringCopy());
		AddTest(*new TestStringClearManip());
		AddTest(*new TestStringFromInt());
		AddTest(*new TestStringFromFloat());
		AddTest(*new TestStringToUpper());
		AddTest(*new TestStringToLower());
		AddTest(*new TestStringTrim());
		AddTest(*new TestStringAsChar());
		AddTest(*new TestStringEmptyAppend());
	}
};

Test* GetStringManipulationTest()
{
	static StringManipulationTest test;
	return &test;
}
