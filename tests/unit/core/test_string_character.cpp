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
#include <Engine/Core/StringCharacter.h>

using namespace Core;

// Test StringCharacter default construction
class TestStringCharacterConstruction : public TestCase
{
public:
	TestStringCharacterConstruction() : TestCase("StringCharacter default construction") {}

	bool Run() override
	{
		StringCharacter ch;

		bool passed = (ch.AsUTF32() == 0);
		passed = passed && (!ch.IsValid());

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter construction from char
class TestStringCharacterFromChar : public TestCase
{
public:
	TestStringCharacterFromChar() : TestCase("StringCharacter from char") {}

	bool Run() override
	{
		StringCharacter ch('A', 0);

		bool passed = (ch.AsUTF32() == 65);  // ASCII 'A' = 65
		passed = passed && ch.IsValid();

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter construction from UTF32
class TestStringCharacterFromUTF32 : public TestCase
{
public:
	TestStringCharacterFromUTF32() : TestCase("StringCharacter from UTF32") {}

	bool Run() override
	{
		StringCharacter ch = StringCharacter::FromUTF32(0x0041, 0);  // 'A'

		bool passed = (ch.AsUTF32() == 0x0041);
		passed = passed && ch.IsValid();

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter construction from UTF8
class TestStringCharacterFromUTF8 : public TestCase
{
public:
	TestStringCharacterFromUTF8() : TestCase("StringCharacter from UTF8") {}

	bool Run() override
	{
		const char* utf8 = "B";
		StringCharacter ch = StringCharacter::FromUTF8(utf8, 0);

		bool passed = (ch.AsUTF32() == 66);  // ASCII 'B' = 66
		passed = passed && ch.IsValid();

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter copy construction
class TestStringCharacterCopy : public TestCase
{
public:
	TestStringCharacterCopy() : TestCase("StringCharacter copy construction") {}

	bool Run() override
	{
		StringCharacter ch1('X', 5);
		StringCharacter ch2(ch1);

		bool passed = (ch2.AsUTF32() == 88);  // ASCII 'X' = 88
		passed = passed && (ch2.GetIndex() == 5);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter equality operator
class TestStringCharacterEquality : public TestCase
{
public:
	TestStringCharacterEquality() : TestCase("StringCharacter equality") {}

	bool Run() override
	{
		StringCharacter ch1('A', 0);
		StringCharacter ch2('A', 1);
		StringCharacter ch3('B', 0);

		bool passed = (ch1 == ch2);  // Same character, different index
		passed = passed && !(ch1 == ch3);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter inequality operator
class TestStringCharacterInequality : public TestCase
{
public:
	TestStringCharacterInequality() : TestCase("StringCharacter inequality") {}

	bool Run() override
	{
		StringCharacter ch1('A', 0);
		StringCharacter ch2('B', 0);

		bool passed = (ch1 != ch2);
		passed = passed && !(ch1 != ch1);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter comparison operators
class TestStringCharacterComparison : public TestCase
{
public:
	TestStringCharacterComparison() : TestCase("StringCharacter comparison") {}

	bool Run() override
	{
		StringCharacter chA('A', 0);
		StringCharacter chB('B', 0);
		StringCharacter chC('C', 0);

		bool passed = (chA < chB);
		passed = passed && (chB < chC);
		passed = passed && (chC > chB);
		passed = passed && (chA <= chB);
		passed = passed && (chA <= chA);
		passed = passed && (chC >= chB);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter SetIndex/GetIndex
class TestStringCharacterIndex : public TestCase
{
public:
	TestStringCharacterIndex() : TestCase("StringCharacter SetIndex/GetIndex") {}

	bool Run() override
	{
		StringCharacter ch('A', 0);

		ch.SetIndex(42);

		bool passed = (ch.GetIndex() == 42);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter CalcNumRequiredUTF8Bytes
class TestStringCharacterUTF8Bytes : public TestCase
{
public:
	TestStringCharacterUTF8Bytes() : TestCase("StringCharacter CalcNumRequiredUTF8Bytes") {}

	bool Run() override
	{
		// ASCII character (1 byte)
		StringCharacter ch1('A', 0);
		bool passed = (ch1.CalcNumRequiredUTF8Bytes() == 1);

		// 2-byte UTF8 character (code point 0x00C0 - 0x07FF)
		StringCharacter ch2 = StringCharacter::FromUTF32(0x00E9, 0);  // 'é' - 2 bytes
		passed = passed && (ch2.CalcNumRequiredUTF8Bytes() == 2);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter static constants
class TestStringCharacterConstants : public TestCase
{
public:
	TestStringCharacterConstants() : TestCase("StringCharacter static constants") {}

	bool Run() override
	{
		bool passed = (StringCharacter::space.AsUTF32() == 32);
		passed = passed && (StringCharacter::tab.AsUTF32() == 9);
		passed = passed && (StringCharacter::dot.AsUTF32() == 46);
		passed = passed && (StringCharacter::comma.AsUTF32() == 44);
		passed = passed && (StringCharacter::colon.AsUTF32() == 58);
		passed = passed && (StringCharacter::dash.AsUTF32() == 45);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StringCharacterTest : public Test
{
public:
	StringCharacterTest() : Test("Core::StringCharacter Tests") {}

	void Setup() override
	{
		AddTest(*new TestStringCharacterConstruction());
		AddTest(*new TestStringCharacterFromChar());
		AddTest(*new TestStringCharacterFromUTF32());
		AddTest(*new TestStringCharacterFromUTF8());
		AddTest(*new TestStringCharacterCopy());
		AddTest(*new TestStringCharacterEquality());
		AddTest(*new TestStringCharacterInequality());
		AddTest(*new TestStringCharacterComparison());
		AddTest(*new TestStringCharacterIndex());
		AddTest(*new TestStringCharacterUTF8Bytes());
		AddTest(*new TestStringCharacterConstants());
	}
};

Test* GetStringCharacterTest()
{
	static StringCharacterTest test;
	return &test;
}
