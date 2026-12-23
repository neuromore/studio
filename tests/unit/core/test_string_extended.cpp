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
#include <Engine/Core/String.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test String char constructor
class TestStringCharConstructor : public TestCase
{
public:
	TestStringCharConstructor() : TestCase("String char constructor") {}

	bool Run() override
	{
		String s('A');

		bool passed = !s.IsEmpty();
		passed = passed && (s.GetLength() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test String FromInt
class TestStringFromInt : public TestCase
{
public:
	TestStringFromInt() : TestCase("String FromInt") {}

	bool Run() override
	{
		String s;
		s.FromInt(42);

		bool passed = s.IsEqual("42");

		s.FromInt(-123);
		passed = passed && s.IsEqual("-123");

		s.FromInt(0);
		passed = passed && s.IsEqual("0");

		mPassed = passed;
		return passed;
	}
};

// Test String FromFloat
class TestStringFromFloat : public TestCase
{
public:
	TestStringFromFloat() : TestCase("String FromFloat") {}

	bool Run() override
	{
		String s;
		s.FromFloat(3.14f);

		bool passed = s.Contains("3.14");

		s.FromFloat(0.0f);
		passed = passed && s.Contains("0");

		mPassed = passed;
		return passed;
	}
};

// Test String FromBool
class TestStringFromBool : public TestCase
{
public:
	TestStringFromBool() : TestCase("String FromBool") {}

	bool Run() override
	{
		String s;
		s.FromBool(true);
		bool passed = (s.IsEqual("true") || s.IsEqual("1"));

		s.FromBool(false);
		passed = passed && (s.IsEqual("false") || s.IsEqual("0"));

		mPassed = passed;
		return passed;
	}
};

// Test String ToInt
class TestStringToInt : public TestCase
{
public:
	TestStringToInt() : TestCase("String ToInt") {}

	bool Run() override
	{
		String s("42");
		bool passed = (s.ToInt() == 42);

		s = "-123";
		passed = passed && (s.ToInt() == -123);

		s = "0";
		passed = passed && (s.ToInt() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test String ToFloat
class TestStringToFloat : public TestCase
{
public:
	TestStringToFloat() : TestCase("String ToFloat") {}

	bool Run() override
	{
		String s("3.14");
		bool passed = (Math::Abs(s.ToFloat() - 3.14f) < 0.01f);

		s = "0.0";
		passed = passed && (Math::Abs(s.ToFloat()) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test String ToDouble
class TestStringToDouble : public TestCase
{
public:
	TestStringToDouble() : TestCase("String ToDouble") {}

	bool Run() override
	{
		String s("3.14159");
		bool passed = (Math::AbsD(s.ToDouble() - 3.14159) < 0.00001);

		mPassed = passed;
		return passed;
	}
};

// Test String ToBool
class TestStringToBool : public TestCase
{
public:
	TestStringToBool() : TestCase("String ToBool") {}

	bool Run() override
	{
		String s("true");
		bool passed = s.ToBool();

		s = "false";
		passed = passed && !s.ToBool();

		s = "1";
		passed = passed && s.ToBool();

		s = "0";
		passed = passed && !s.ToBool();

		mPassed = passed;
		return passed;
	}
};

// Test String IsValidInt
class TestStringIsValidInt : public TestCase
{
public:
	TestStringIsValidInt() : TestCase("String IsValidInt") {}

	bool Run() override
	{
		String s("42");
		bool passed = s.IsValidInt();

		s = "-123";
		passed = passed && s.IsValidInt();

		s = "abc";
		passed = passed && !s.IsValidInt();

		s = "";
		passed = passed && !s.IsValidInt();

		mPassed = passed;
		return passed;
	}
};

// Test String IsValidFloat
class TestStringIsValidFloat : public TestCase
{
public:
	TestStringIsValidFloat() : TestCase("String IsValidFloat") {}

	bool Run() override
	{
		String s("3.14");
		bool passed = s.IsValidFloat();

		s = "-0.5";
		passed = passed && s.IsValidFloat();

		s = "abc";
		passed = passed && !s.IsValidFloat();

		mPassed = passed;
		return passed;
	}
};

// Test String Compare
class TestStringCompare : public TestCase
{
public:
	TestStringCompare() : TestCase("String Compare") {}

	bool Run() override
	{
		String s1("abc");
		String s2("abd");
		String s3("abc");

		bool passed = (s1.Compare("abc") == 0);
		passed = passed && (s1.Compare("abd") < 0);
		passed = passed && (s2.Compare("abc") > 0);

		mPassed = passed;
		return passed;
	}
};

// Test String CompareNoCase
class TestStringCompareNoCase : public TestCase
{
public:
	TestStringCompareNoCase() : TestCase("String CompareNoCase") {}

	bool Run() override
	{
		String s("Hello");

		bool passed = (s.CompareNoCase("hello") == 0);
		passed = passed && (s.CompareNoCase("HELLO") == 0);
		passed = passed && (s.CompareNoCase("HeLLo") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test String Find
class TestStringFind : public TestCase
{
public:
	TestStringFind() : TestCase("String Find") {}

	bool Run() override
	{
		String s("Hello World");

		bool passed = (s.Find("World") != CORE_INVALIDINDEX32);
		passed = passed && (s.Find("Hello") == 0);
		passed = passed && (s.Find("xyz") == CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test String Contains
class TestStringContains : public TestCase
{
public:
	TestStringContains() : TestCase("String Contains") {}

	bool Run() override
	{
		String s("Hello World");

		bool passed = s.Contains("World");
		passed = passed && s.Contains("Hello");
		passed = passed && s.Contains("lo Wo");
		passed = passed && !s.Contains("xyz");

		mPassed = passed;
		return passed;
	}
};

// Test String CalcNumWords
class TestStringCalcNumWords : public TestCase
{
public:
	TestStringCalcNumWords() : TestCase("String CalcNumWords") {}

	bool Run() override
	{
		String s("Hello World");
		bool passed = (s.CalcNumWords() == 2);

		s = "One Two Three Four";
		passed = passed && (s.CalcNumWords() == 4);

		s = "Single";
		passed = passed && (s.CalcNumWords() == 1);

		mPassed = passed;
		return passed;
	}
};

// Test String ExtractWord
class TestStringExtractWord : public TestCase
{
public:
	TestStringExtractWord() : TestCase("String ExtractWord") {}

	bool Run() override
	{
		String s("Hello World");

		String word = s.ExtractWord(0);
		bool passed = word.IsEqual("Hello");

		word = s.ExtractWord(1);
		passed = passed && word.IsEqual("World");

		mPassed = passed;
		return passed;
	}
};

// Test String Split
class TestStringSplit : public TestCase
{
public:
	TestStringSplit() : TestCase("String Split") {}

	bool Run() override
	{
		String s("a;b;c");
		Array<String> parts = s.Split();

		bool passed = (parts.Size() == 3);
		passed = passed && parts[0].IsEqual("a");
		passed = passed && parts[1].IsEqual("b");
		passed = passed && parts[2].IsEqual("c");

		mPassed = passed;
		return passed;
	}
};

// Test String Replace
class TestStringReplace : public TestCase
{
public:
	TestStringReplace() : TestCase("String Replace") {}

	bool Run() override
	{
		String s("Hello World");
		s.Replace("World", "Universe");

		bool passed = s.IsEqual("Hello Universe");

		s = "aaa";
		s.Replace("a", "bb");
		passed = passed && s.IsEqual("bbbbbb");

		mPassed = passed;
		return passed;
	}
};

// Test String Trim
class TestStringTrim : public TestCase
{
public:
	TestStringTrim() : TestCase("String Trim") {}

	bool Run() override
	{
		String s("  Hello  ");
		s.Trim();

		bool passed = s.IsEqual("Hello");

		s = "   ";
		s.Trim();
		passed = passed && s.IsEmpty();

		mPassed = passed;
		return passed;
	}
};

// Test String TrimLeft
class TestStringTrimLeft : public TestCase
{
public:
	TestStringTrimLeft() : TestCase("String TrimLeft") {}

	bool Run() override
	{
		String s("  Hello");
		s.TrimLeft();

		bool passed = s.IsEqual("Hello");

		mPassed = passed;
		return passed;
	}
};

// Test String TrimRight
class TestStringTrimRight : public TestCase
{
public:
	TestStringTrimRight() : TestCase("String TrimRight") {}

	bool Run() override
	{
		String s("Hello  ");
		s.TrimRight();

		bool passed = s.IsEqual("Hello");

		mPassed = passed;
		return passed;
	}
};

// Test String GetFirst and GetLast
class TestStringFirstLast : public TestCase
{
public:
	TestStringFirstLast() : TestCase("String GetFirst and GetLast") {}

	bool Run() override
	{
		String s("Hello");

		bool passed = (s.GetFirst() == StringCharacter('H'));
		passed = passed && (s.GetLast() == StringCharacter('o'));

		mPassed = passed;
		return passed;
	}
};

// Test String CountNumChars
class TestStringCountNumChars : public TestCase
{
public:
	TestStringCountNumChars() : TestCase("String CountNumChars") {}

	bool Run() override
	{
		String s("Hello World");

		bool passed = (s.CountNumChars(StringCharacter('l')) == 3);
		passed = passed && (s.CountNumChars(StringCharacter('o')) == 2);
		passed = passed && (s.CountNumChars(StringCharacter('z')) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test String Clear
class TestStringClear : public TestCase
{
public:
	TestStringClear() : TestCase("String Clear") {}

	bool Run() override
	{
		String s("Hello");
		s.Clear();

		bool passed = s.IsEmpty();
		passed = passed && (s.GetLength() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test String Format
class TestStringFormat : public TestCase
{
public:
	TestStringFormat() : TestCase("String Format") {}

	bool Run() override
	{
		String s;
		s.Format("Hello %d", 42);

		bool passed = s.Contains("42");

		s.Format("%s %s", "Hello", "World");
		passed = passed && s.IsEqual("Hello World");

		mPassed = passed;
		return passed;
	}
};

// Test String copy constructor
class TestStringCopyConstructor : public TestCase
{
public:
	TestStringCopyConstructor() : TestCase("String copy constructor") {}

	bool Run() override
	{
		String original("Hello");
		String copy(original);

		bool passed = copy.IsEqual("Hello");
		passed = passed && (copy.GetLength() == 5);

		mPassed = passed;
		return passed;
	}
};

// Test String assignment
class TestStringAssignment : public TestCase
{
public:
	TestStringAssignment() : TestCase("String assignment") {}

	bool Run() override
	{
		String s1("Hello");
		String s2;
		s2 = s1;

		bool passed = s2.IsEqual("Hello");

		s2 = "World";
		passed = passed && s2.IsEqual("World");
		passed = passed && s1.IsEqual("Hello");

		mPassed = passed;
		return passed;
	}
};

// Test String int constructor
class TestStringIntConstructor : public TestCase
{
public:
	TestStringIntConstructor() : TestCase("String int constructor") {}

	bool Run() override
	{
		String s(42);

		bool passed = s.IsEqual("42");

		mPassed = passed;
		return passed;
	}
};

// Test String float constructor
class TestStringFloatConstructor : public TestCase
{
public:
	TestStringFloatConstructor() : TestCase("String float constructor") {}

	bool Run() override
	{
		String s(3.14f);

		bool passed = s.Contains("3.14");

		mPassed = passed;
		return passed;
	}
};

// Test String CalcLength static
class TestStringCalcLength : public TestCase
{
public:
	TestStringCalcLength() : TestCase("String CalcLength static") {}

	bool Run() override
	{
		bool passed = (String::CalcLength("Hello") == 5);
		passed = passed && (String::CalcLength("") == 0);
		passed = passed && (String::CalcLength("A") == 1);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StringExtendedTest : public Test
{
public:
	StringExtendedTest() : Test("Core::String Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestStringCharConstructor());
		AddTest(*new TestStringFromInt());
		AddTest(*new TestStringFromFloat());
		AddTest(*new TestStringFromBool());
		AddTest(*new TestStringToInt());
		AddTest(*new TestStringToFloat());
		AddTest(*new TestStringToDouble());
		AddTest(*new TestStringToBool());
		AddTest(*new TestStringIsValidInt());
		AddTest(*new TestStringIsValidFloat());
		AddTest(*new TestStringCompare());
		AddTest(*new TestStringCompareNoCase());
		AddTest(*new TestStringFind());
		AddTest(*new TestStringContains());
		AddTest(*new TestStringCalcNumWords());
		AddTest(*new TestStringExtractWord());
		AddTest(*new TestStringSplit());
		AddTest(*new TestStringReplace());
		AddTest(*new TestStringTrim());
		AddTest(*new TestStringTrimLeft());
		AddTest(*new TestStringTrimRight());
		AddTest(*new TestStringFirstLast());
		AddTest(*new TestStringCountNumChars());
		AddTest(*new TestStringClear());
		AddTest(*new TestStringFormat());
		AddTest(*new TestStringCopyConstructor());
		AddTest(*new TestStringAssignment());
		AddTest(*new TestStringIntConstructor());
		AddTest(*new TestStringFloatConstructor());
		AddTest(*new TestStringCalcLength());
	}
};

Test* GetStringExtendedTest()
{
	static StringExtendedTest test;
	return &test;
}
