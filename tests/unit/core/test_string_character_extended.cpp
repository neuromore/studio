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

// Test StringCharacter lowercase letters
class TestStringCharacterLowercase : public TestCase
{
public:
	TestStringCharacterLowercase() : TestCase("StringCharacter lowercase letters") {}

	bool Run() override
	{
		StringCharacter chA('a', 0);
		StringCharacter chZ('z', 0);

		bool passed = (chA.AsUTF32() == 97);  // ASCII 'a'
		passed = passed && (chZ.AsUTF32() == 122);  // ASCII 'z'
		passed = passed && chA.IsValid();
		passed = passed && chZ.IsValid();

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter digit characters
class TestStringCharacterDigits : public TestCase
{
public:
	TestStringCharacterDigits() : TestCase("StringCharacter digit characters") {}

	bool Run() override
	{
		StringCharacter ch0('0', 0);
		StringCharacter ch9('9', 0);

		bool passed = (ch0.AsUTF32() == 48);  // ASCII '0'
		passed = passed && (ch9.AsUTF32() == 57);  // ASCII '9'

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter whitespace comparison
class TestStringCharacterWhitespace : public TestCase
{
public:
	TestStringCharacterWhitespace() : TestCase("StringCharacter whitespace comparison") {}

	bool Run() override
	{
		StringCharacter sp = StringCharacter::space;
		StringCharacter tb = StringCharacter::tab;

		bool passed = (sp.AsUTF32() == 32);  // Space
		passed = passed && (tb.AsUTF32() == 9);  // Tab
		passed = passed && (sp != tb);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter assignment operator
class TestStringCharacterAssignment : public TestCase
{
public:
	TestStringCharacterAssignment() : TestCase("StringCharacter assignment operator") {}

	bool Run() override
	{
		StringCharacter ch1('X', 10);
		StringCharacter ch2;

		ch2 = ch1;

		bool passed = (ch2.AsUTF32() == 'X');
		passed = passed && (ch2.GetIndex() == 10);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter self-equality
class TestStringCharacterSelfEquality : public TestCase
{
public:
	TestStringCharacterSelfEquality() : TestCase("StringCharacter self-equality") {}

	bool Run() override
	{
		StringCharacter ch('A', 0);

		bool passed = (ch == ch);
		passed = passed && !(ch != ch);
		passed = passed && !(ch < ch);
		passed = passed && (ch <= ch);
		passed = passed && !(ch > ch);
		passed = passed && (ch >= ch);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter ordering of all alphabet
class TestStringCharacterAlphabetOrder : public TestCase
{
public:
	TestStringCharacterAlphabetOrder() : TestCase("StringCharacter alphabet order") {}

	bool Run() override
	{
		bool passed = true;

		for (char c = 'A'; c < 'Z'; c++)
		{
			StringCharacter ch1(c, 0);
			StringCharacter ch2((char)(c + 1), 0);
			if (!(ch1 < ch2))
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter ordering lowercase
class TestStringCharacterLowercaseOrder : public TestCase
{
public:
	TestStringCharacterLowercaseOrder() : TestCase("StringCharacter lowercase order") {}

	bool Run() override
	{
		bool passed = true;

		for (char c = 'a'; c < 'z'; c++)
		{
			StringCharacter ch1(c, 0);
			StringCharacter ch2((char)(c + 1), 0);
			if (!(ch1 < ch2))
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter ordering digits
class TestStringCharacterDigitOrder : public TestCase
{
public:
	TestStringCharacterDigitOrder() : TestCase("StringCharacter digit order") {}

	bool Run() override
	{
		bool passed = true;

		for (char c = '0'; c < '9'; c++)
		{
			StringCharacter ch1(c, 0);
			StringCharacter ch2((char)(c + 1), 0);
			if (!(ch1 < ch2))
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter UTF32 round-trip
class TestStringCharacterUTF32RoundTrip : public TestCase
{
public:
	TestStringCharacterUTF32RoundTrip() : TestCase("StringCharacter UTF32 round-trip") {}

	bool Run() override
	{
		uint32 values[] = {0x41, 0x61, 0x30, 0x20, 0x40, 0x5A};
		bool passed = true;

		for (int i = 0; i < 6; i++)
		{
			StringCharacter ch = StringCharacter::FromUTF32(values[i], 0);
			if (ch.AsUTF32() != values[i])
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter punctuation
class TestStringCharacterPunctuation : public TestCase
{
public:
	TestStringCharacterPunctuation() : TestCase("StringCharacter punctuation") {}

	bool Run() override
	{
		bool passed = (StringCharacter::dot.AsUTF32() == '.');
		passed = passed && (StringCharacter::comma.AsUTF32() == ',');
		passed = passed && (StringCharacter::colon.AsUTF32() == ':');
		passed = passed && (StringCharacter::semiColon.AsUTF32() == ';');
		passed = passed && (StringCharacter::dash.AsUTF32() == '-');
		passed = passed && (StringCharacter::asterisk.AsUTF32() == '*');

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter quotes and slashes
class TestStringCharacterQuotesSlashes : public TestCase
{
public:
	TestStringCharacterQuotesSlashes() : TestCase("StringCharacter quotes and slashes") {}

	bool Run() override
	{
		bool passed = (StringCharacter::doubleQuote.AsUTF32() == '"');
		passed = passed && (StringCharacter::forwardSlash.AsUTF32() == '/');
		passed = passed && (StringCharacter::backSlash.AsUTF32() == '\\');

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter UTF8 bytes for ASCII
class TestStringCharacterUTF8BytesASCII : public TestCase
{
public:
	TestStringCharacterUTF8BytesASCII() : TestCase("StringCharacter UTF8 bytes ASCII") {}

	bool Run() override
	{
		bool passed = true;

		// All ASCII characters should require 1 byte
		for (char c = 'A'; c <= 'Z'; c++)
		{
			StringCharacter ch(c, 0);
			if (ch.CalcNumRequiredUTF8Bytes() != 1)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter index range
class TestStringCharacterIndexRange : public TestCase
{
public:
	TestStringCharacterIndexRange() : TestCase("StringCharacter index range") {}

	bool Run() override
	{
		StringCharacter ch('A', 0);

		ch.SetIndex(0);
		bool passed = (ch.GetIndex() == 0);

		ch.SetIndex(1000);
		passed = passed && (ch.GetIndex() == 1000);

		ch.SetIndex(0xFFFFFFFF);
		passed = passed && (ch.GetIndex() == 0xFFFFFFFF);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter special ASCII
class TestStringCharacterSpecialASCII : public TestCase
{
public:
	TestStringCharacterSpecialASCII() : TestCase("StringCharacter special ASCII") {}

	bool Run() override
	{
		StringCharacter chAt('@', 0);
		StringCharacter chHash('#', 0);
		StringCharacter chAmp('&', 0);
		StringCharacter chAst('*', 0);

		bool passed = (chAt.AsUTF32() == 64);
		passed = passed && (chHash.AsUTF32() == 35);
		passed = passed && (chAmp.AsUTF32() == 38);
		passed = passed && (chAst.AsUTF32() == 42);

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter newline
class TestStringCharacterNewline : public TestCase
{
public:
	TestStringCharacterNewline() : TestCase("StringCharacter newline") {}

	bool Run() override
	{
		bool passed = (StringCharacter::endLine.AsUTF32() == '\n');

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter forwardSlash and backSlash
class TestStringCharacterSlashes : public TestCase
{
public:
	TestStringCharacterSlashes() : TestCase("StringCharacter slashes") {}

	bool Run() override
	{
		bool passed = (StringCharacter::forwardSlash.AsUTF32() == '/');
		passed = passed && (StringCharacter::backSlash.AsUTF32() == '\\');

		mPassed = passed;
		return passed;
	}
};

// Test StringCharacter UTF8 from ASCII string
class TestStringCharacterUTF8FromString : public TestCase
{
public:
	TestStringCharacterUTF8FromString() : TestCase("StringCharacter UTF8 from string") {}

	bool Run() override
	{
		const char* str = "ABCDE";
		bool passed = true;

		for (int i = 0; i < 5; i++)
		{
			StringCharacter ch = StringCharacter::FromUTF8(str + i, i);
			if (ch.AsUTF32() != str[i])
				passed = false;
			if (ch.GetIndex() != (uint32)i)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class StringCharacterExtendedTest : public Test
{
public:
	StringCharacterExtendedTest() : Test("Core::StringCharacter Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestStringCharacterLowercase());
		AddTest(*new TestStringCharacterDigits());
		AddTest(*new TestStringCharacterWhitespace());
		AddTest(*new TestStringCharacterAssignment());
		AddTest(*new TestStringCharacterSelfEquality());
		AddTest(*new TestStringCharacterAlphabetOrder());
		AddTest(*new TestStringCharacterLowercaseOrder());
		AddTest(*new TestStringCharacterDigitOrder());
		AddTest(*new TestStringCharacterUTF32RoundTrip());
		AddTest(*new TestStringCharacterPunctuation());
		AddTest(*new TestStringCharacterQuotesSlashes());
		AddTest(*new TestStringCharacterUTF8BytesASCII());
		AddTest(*new TestStringCharacterIndexRange());
		AddTest(*new TestStringCharacterSpecialASCII());
		AddTest(*new TestStringCharacterNewline());
		AddTest(*new TestStringCharacterSlashes());
		AddTest(*new TestStringCharacterUTF8FromString());
	}
};

Test* GetStringCharacterExtendedTest()
{
	static StringCharacterExtendedTest test;
	return &test;
}
