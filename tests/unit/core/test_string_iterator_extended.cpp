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
#include <Engine/Core/StringIterator.h>
#include <Engine/Core/String.h>

using namespace Core;

// Test StringIterator iterate entire string
class TestStringIteratorIterateEntire : public TestCase
{
public:
	TestStringIteratorIterateEntire() : TestCase("StringIterator iterate entire string") {}

	bool Run() override
	{
		String str("HELLO");
		StringIterator iter(str);

		const char expected[] = {'H', 'E', 'L', 'L', 'O'};
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			StringCharacter ch = iter.GetNextCharacter();
			if (ch.AsUTF32() != expected[i])
				passed = false;
		}

		passed = passed && iter.HasReachedEnd();

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator GetPreviousCharacter
class TestStringIteratorGetPreviousCharacter : public TestCase
{
public:
	TestStringIteratorGetPreviousCharacter() : TestCase("StringIterator GetPreviousCharacter") {}

	bool Run() override
	{
		String str("ABC");
		StringIterator iter(str);

		iter.SetIndexToEnd();
		iter.ReverseToPreviousCharacter();

		StringCharacter ch = iter.GetCurrentCharacter();
		bool passed = (ch.AsUTF32() == 'C');

		iter.ReverseToPreviousCharacter();
		ch = iter.GetCurrentCharacter();
		passed = passed && (ch.AsUTF32() == 'B');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator single character string
class TestStringIteratorSingleChar : public TestCase
{
public:
	TestStringIteratorSingleChar() : TestCase("StringIterator single character string") {}

	bool Run() override
	{
		String str("X");
		StringIterator iter(str);

		bool passed = (iter.GetLength() == 1);
		passed = passed && (!iter.HasReachedEnd());

		StringCharacter ch = iter.GetNextCharacter();
		passed = passed && (ch.AsUTF32() == 'X');
		passed = passed && (iter.HasReachedEnd());

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator numbers
class TestStringIteratorNumbers : public TestCase
{
public:
	TestStringIteratorNumbers() : TestCase("StringIterator numbers") {}

	bool Run() override
	{
		String str("12345");
		StringIterator iter(str);

		bool passed = (iter.GetLength() == 5);

		StringCharacter ch = iter.GetNextCharacter();
		passed = passed && (ch.AsUTF32() == '1');

		ch = iter.GetCharacter(4);
		passed = passed && (ch.AsUTF32() == '5');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator special characters
class TestStringIteratorSpecialChars : public TestCase
{
public:
	TestStringIteratorSpecialChars() : TestCase("StringIterator special characters") {}

	bool Run() override
	{
		String str("!@#$%");
		StringIterator iter(str);

		bool passed = (iter.GetLength() == 5);

		StringCharacter ch = iter.GetNextCharacter();
		passed = passed && (ch.AsUTF32() == '!');

		ch = iter.GetCharacter(4);
		passed = passed && (ch.AsUTF32() == '%');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator mixed content
class TestStringIteratorMixedContent : public TestCase
{
public:
	TestStringIteratorMixedContent() : TestCase("StringIterator mixed content") {}

	bool Run() override
	{
		String str("A1!b2@");
		StringIterator iter(str);

		bool passed = (iter.GetLength() == 6);

		passed = passed && (iter.GetCharacter(0).AsUTF32() == 'A');
		passed = passed && (iter.GetCharacter(1).AsUTF32() == '1');
		passed = passed && (iter.GetCharacter(2).AsUTF32() == '!');
		passed = passed && (iter.GetCharacter(3).AsUTF32() == 'b');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator multiple rewinds
class TestStringIteratorMultipleRewinds : public TestCase
{
public:
	TestStringIteratorMultipleRewinds() : TestCase("StringIterator multiple rewinds") {}

	bool Run() override
	{
		String str("ABC");
		StringIterator iter(str);

		bool passed = true;

		for (int round = 0; round < 3; round++)
		{
			iter.GetNextCharacter();  // A
			iter.GetNextCharacter();  // B
			iter.GetNextCharacter();  // C
			passed = passed && iter.HasReachedEnd();
			iter.Rewind();
			passed = passed && (iter.GetIndex() == 0);
		}

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator set index to various positions
class TestStringIteratorSetIndexVariety : public TestCase
{
public:
	TestStringIteratorSetIndexVariety() : TestCase("StringIterator set index variety") {}

	bool Run() override
	{
		String str("ABCDEFGHIJ");
		StringIterator iter(str);

		iter.SetIndexToCharacter(0);
		bool passed = (iter.GetCurrentCharacter().AsUTF32() == 'A');

		iter.SetIndexToCharacter(5);
		passed = passed && (iter.GetCurrentCharacter().AsUTF32() == 'F');

		iter.SetIndexToCharacter(9);
		passed = passed && (iter.GetCurrentCharacter().AsUTF32() == 'J');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator forward/backward navigation
class TestStringIteratorForwardBackward : public TestCase
{
public:
	TestStringIteratorForwardBackward() : TestCase("StringIterator forward/backward navigation") {}

	bool Run() override
	{
		String str("ABCDE");
		StringIterator iter(str);

		iter.ForwardToNextCharacter();  // Now at B
		iter.ForwardToNextCharacter();  // Now at C
		bool passed = (iter.GetCurrentCharacter().AsUTF32() == 'C');

		iter.ReverseToPreviousCharacter();  // Now at B
		passed = passed && (iter.GetCurrentCharacter().AsUTF32() == 'B');

		iter.ReverseToPreviousCharacter();  // Now at A
		passed = passed && (iter.GetCurrentCharacter().AsUTF32() == 'A');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator calc characters on various strings
class TestStringIteratorCalcCharsVariety : public TestCase
{
public:
	TestStringIteratorCalcCharsVariety() : TestCase("StringIterator calc characters variety") {}

	bool Run() override
	{
		bool passed = true;

		String str1("A");
		StringIterator iter1(str1);
		passed = passed && (iter1.CalcNumCharacters() == 1);

		String str2("ABCDEFGHIJ");
		StringIterator iter2(str2);
		passed = passed && (iter2.CalcNumCharacters() == 10);

		String str3("");
		StringIterator iter3(str3);
		passed = passed && (iter3.CalcNumCharacters() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator with spaces
class TestStringIteratorWithSpaces : public TestCase
{
public:
	TestStringIteratorWithSpaces() : TestCase("StringIterator with spaces") {}

	bool Run() override
	{
		String str("A B C");
		StringIterator iter(str);

		bool passed = (iter.GetLength() == 5);
		passed = passed && (iter.GetCharacter(0).AsUTF32() == 'A');
		passed = passed && (iter.GetCharacter(1).AsUTF32() == ' ');
		passed = passed && (iter.GetCharacter(2).AsUTF32() == 'B');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator with tabs
class TestStringIteratorWithTabs : public TestCase
{
public:
	TestStringIteratorWithTabs() : TestCase("StringIterator with tabs") {}

	bool Run() override
	{
		String str("A\tB");
		StringIterator iter(str);

		bool passed = (iter.GetLength() == 3);
		passed = passed && (iter.GetCharacter(0).AsUTF32() == 'A');
		passed = passed && (iter.GetCharacter(1).AsUTF32() == '\t');
		passed = passed && (iter.GetCharacter(2).AsUTF32() == 'B');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator index after operations
class TestStringIteratorIndexTracking : public TestCase
{
public:
	TestStringIteratorIndexTracking() : TestCase("StringIterator index tracking") {}

	bool Run() override
	{
		String str("ABCDE");
		StringIterator iter(str);

		bool passed = (iter.GetIndex() == 0);

		iter.GetNextCharacter();
		passed = passed && (iter.GetIndex() == 1);

		iter.GetNextCharacter();
		passed = passed && (iter.GetIndex() == 2);

		iter.Rewind();
		passed = passed && (iter.GetIndex() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator lowercase letters
class TestStringIteratorLowercase : public TestCase
{
public:
	TestStringIteratorLowercase() : TestCase("StringIterator lowercase letters") {}

	bool Run() override
	{
		String str("abcde");
		StringIterator iter(str);

		bool passed = (iter.GetCharacter(0).AsUTF32() == 'a');
		passed = passed && (iter.GetCharacter(4).AsUTF32() == 'e');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator long string
class TestStringIteratorLongString : public TestCase
{
public:
	TestStringIteratorLongString() : TestCase("StringIterator long string") {}

	bool Run() override
	{
		String str("The quick brown fox jumps over the lazy dog");
		StringIterator iter(str);

		bool passed = (iter.CalcNumCharacters() == 43);
		passed = passed && (iter.GetCharacter(0).AsUTF32() == 'T');
		passed = passed && (iter.GetCharacter(42).AsUTF32() == 'g');

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StringIteratorExtendedTest : public Test
{
public:
	StringIteratorExtendedTest() : Test("Core::StringIterator Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestStringIteratorIterateEntire());
		AddTest(*new TestStringIteratorGetPreviousCharacter());
		AddTest(*new TestStringIteratorSingleChar());
		AddTest(*new TestStringIteratorNumbers());
		AddTest(*new TestStringIteratorSpecialChars());
		AddTest(*new TestStringIteratorMixedContent());
		AddTest(*new TestStringIteratorMultipleRewinds());
		AddTest(*new TestStringIteratorSetIndexVariety());
		AddTest(*new TestStringIteratorForwardBackward());
		AddTest(*new TestStringIteratorCalcCharsVariety());
		AddTest(*new TestStringIteratorWithSpaces());
		AddTest(*new TestStringIteratorWithTabs());
		AddTest(*new TestStringIteratorIndexTracking());
		AddTest(*new TestStringIteratorLowercase());
		AddTest(*new TestStringIteratorLongString());
	}
};

Test* GetStringIteratorExtendedTest()
{
	static StringIteratorExtendedTest test;
	return &test;
}
