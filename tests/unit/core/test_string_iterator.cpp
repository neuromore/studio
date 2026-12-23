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

// Test StringIterator construction from String
class TestStringIteratorConstruction : public TestCase
{
public:
	TestStringIteratorConstruction() : TestCase("StringIterator construction from String") {}

	bool Run() override
	{
		String str("Hello");
		StringIterator iter(str);

		bool passed = (iter.GetIndex() == 0);
		passed = passed && (!iter.HasReachedEnd());

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator GetLength
class TestStringIteratorGetLength : public TestCase
{
public:
	TestStringIteratorGetLength() : TestCase("StringIterator GetLength") {}

	bool Run() override
	{
		String str("Hello");
		StringIterator iter(str);

		bool passed = (iter.GetLength() == 5);

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator GetNextCharacter
class TestStringIteratorGetNextCharacter : public TestCase
{
public:
	TestStringIteratorGetNextCharacter() : TestCase("StringIterator GetNextCharacter") {}

	bool Run() override
	{
		String str("ABC");
		StringIterator iter(str);

		StringCharacter ch1 = iter.GetNextCharacter();
		bool passed = (ch1.AsUTF32() == 'A');

		StringCharacter ch2 = iter.GetNextCharacter();
		passed = passed && (ch2.AsUTF32() == 'B');

		StringCharacter ch3 = iter.GetNextCharacter();
		passed = passed && (ch3.AsUTF32() == 'C');

		passed = passed && (iter.HasReachedEnd());

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator GetCurrentCharacter
class TestStringIteratorGetCurrentCharacter : public TestCase
{
public:
	TestStringIteratorGetCurrentCharacter() : TestCase("StringIterator GetCurrentCharacter") {}

	bool Run() override
	{
		String str("Test");
		StringIterator iter(str);

		StringCharacter ch = iter.GetCurrentCharacter();
		bool passed = (ch.AsUTF32() == 'T');

		// Current character shouldn't advance the iterator
		ch = iter.GetCurrentCharacter();
		passed = passed && (ch.AsUTF32() == 'T');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator Rewind
class TestStringIteratorRewind : public TestCase
{
public:
	TestStringIteratorRewind() : TestCase("StringIterator Rewind") {}

	bool Run() override
	{
		String str("ABC");
		StringIterator iter(str);

		iter.GetNextCharacter();  // A
		iter.GetNextCharacter();  // B
		iter.GetNextCharacter();  // C

		bool passed = (iter.HasReachedEnd());

		iter.Rewind();
		passed = passed && (!iter.HasReachedEnd());
		passed = passed && (iter.GetIndex() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator SetIndexToEnd
class TestStringIteratorSetIndexToEnd : public TestCase
{
public:
	TestStringIteratorSetIndexToEnd() : TestCase("StringIterator SetIndexToEnd") {}

	bool Run() override
	{
		String str("ABC");
		StringIterator iter(str);

		iter.SetIndexToEnd();

		bool passed = (iter.HasReachedEnd());

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator CalcNumCharacters
class TestStringIteratorCalcNumCharacters : public TestCase
{
public:
	TestStringIteratorCalcNumCharacters() : TestCase("StringIterator CalcNumCharacters") {}

	bool Run() override
	{
		String str("Hello World");
		StringIterator iter(str);

		uint32 numChars = iter.CalcNumCharacters();

		bool passed = (numChars == 11);

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator GetCharacter by index
class TestStringIteratorGetCharacterByIndex : public TestCase
{
public:
	TestStringIteratorGetCharacterByIndex() : TestCase("StringIterator GetCharacter by index") {}

	bool Run() override
	{
		String str("ABCDE");
		StringIterator iter(str);

		StringCharacter ch0 = iter.GetCharacter(0);
		bool passed = (ch0.AsUTF32() == 'A');

		StringCharacter ch2 = iter.GetCharacter(2);
		passed = passed && (ch2.AsUTF32() == 'C');

		StringCharacter ch4 = iter.GetCharacter(4);
		passed = passed && (ch4.AsUTF32() == 'E');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator ForwardToNextCharacter
class TestStringIteratorForward : public TestCase
{
public:
	TestStringIteratorForward() : TestCase("StringIterator ForwardToNextCharacter") {}

	bool Run() override
	{
		String str("ABC");
		StringIterator iter(str);

		bool passed = (iter.GetCurrentCharacter().AsUTF32() == 'A');

		iter.ForwardToNextCharacter();
		passed = passed && (iter.GetCurrentCharacter().AsUTF32() == 'B');

		iter.ForwardToNextCharacter();
		passed = passed && (iter.GetCurrentCharacter().AsUTF32() == 'C');

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator empty string
class TestStringIteratorEmptyString : public TestCase
{
public:
	TestStringIteratorEmptyString() : TestCase("StringIterator empty string") {}

	bool Run() override
	{
		String str("");
		StringIterator iter(str);

		bool passed = (iter.GetLength() == 0);
		passed = passed && (iter.HasReachedEnd());

		mPassed = passed;
		return passed;
	}
};

// Test StringIterator SetIndexToCharacter
class TestStringIteratorSetIndexToCharacter : public TestCase
{
public:
	TestStringIteratorSetIndexToCharacter() : TestCase("StringIterator SetIndexToCharacter") {}

	bool Run() override
	{
		String str("ABCDE");
		StringIterator iter(str);

		iter.SetIndexToCharacter(2);
		StringCharacter ch = iter.GetCurrentCharacter();

		bool passed = (ch.AsUTF32() == 'C');

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StringIteratorTest : public Test
{
public:
	StringIteratorTest() : Test("Core::StringIterator Tests") {}

	void Setup() override
	{
		AddTest(*new TestStringIteratorConstruction());
		AddTest(*new TestStringIteratorGetLength());
		AddTest(*new TestStringIteratorGetNextCharacter());
		AddTest(*new TestStringIteratorGetCurrentCharacter());
		AddTest(*new TestStringIteratorRewind());
		AddTest(*new TestStringIteratorSetIndexToEnd());
		AddTest(*new TestStringIteratorCalcNumCharacters());
		AddTest(*new TestStringIteratorGetCharacterByIndex());
		AddTest(*new TestStringIteratorForward());
		AddTest(*new TestStringIteratorEmptyString());
		AddTest(*new TestStringIteratorSetIndexToCharacter());
	}
};

Test* GetStringIteratorTest()
{
	static StringIteratorTest test;
	return &test;
}
