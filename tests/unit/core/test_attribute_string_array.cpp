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
#include <Engine/Core/AttributeStringArray.h>

using namespace Core;

// Test AttributeStringArray default construction
class TestAttributeStringArrayConstruction : public TestCase
{
public:
	TestAttributeStringArrayConstruction() : TestCase("AttributeStringArray default construction") {}

	bool Run() override
	{
		AttributeStringArray attr;

		bool passed = (attr.GetNumStrings() == 0);
		passed = passed && (attr.GetType() == AttributeStringArray::TYPE_ID);
		passed = passed && (String(attr.GetTypeString()) == "StringArray");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray construction with array
class TestAttributeStringArrayConstructionWithArray : public TestCase
{
public:
	TestAttributeStringArrayConstructionWithArray() : TestCase("AttributeStringArray construction with array") {}

	bool Run() override
	{
		Array<String> values;
		values.Add("One");
		values.Add("Two");
		values.Add("Three");

		AttributeStringArray attr(values);

		bool passed = (attr.GetNumStrings() == 3);
		passed = passed && (attr.GetString(0) == "One");
		passed = passed && (attr.GetString(1) == "Two");
		passed = passed && (attr.GetString(2) == "Three");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray construction from string
class TestAttributeStringArrayConstructionFromString : public TestCase
{
public:
	TestAttributeStringArrayConstructionFromString() : TestCase("AttributeStringArray from string") {}

	bool Run() override
	{
		AttributeStringArray attr("Alpha,Beta,Gamma");

		bool passed = (attr.GetNumStrings() == 3);
		passed = passed && (attr.GetString(0) == "Alpha");
		passed = passed && (attr.GetString(1) == "Beta");
		passed = passed && (attr.GetString(2) == "Gamma");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray AddString
class TestAttributeStringArrayAddString : public TestCase
{
public:
	TestAttributeStringArrayAddString() : TestCase("AttributeStringArray AddString") {}

	bool Run() override
	{
		AttributeStringArray attr;

		attr.AddString("First");
		bool passed = (attr.GetNumStrings() == 1);
		passed = passed && (attr.GetString(0) == "First");

		attr.AddString("Second");
		passed = passed && (attr.GetNumStrings() == 2);
		passed = passed && (attr.GetString(1) == "Second");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray Clear
class TestAttributeStringArrayClear : public TestCase
{
public:
	TestAttributeStringArrayClear() : TestCase("AttributeStringArray Clear") {}

	bool Run() override
	{
		AttributeStringArray attr("One,Two,Three");

		bool passed = (attr.GetNumStrings() == 3);

		attr.Clear();

		passed = passed && (attr.GetNumStrings() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray Clone
class TestAttributeStringArrayClone : public TestCase
{
public:
	TestAttributeStringArrayClone() : TestCase("AttributeStringArray Clone") {}

	bool Run() override
	{
		AttributeStringArray attr("A,B,C");
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeStringArray::TYPE_ID);

		AttributeStringArray* clonedAttr = static_cast<AttributeStringArray*>(clone);
		passed = passed && (clonedAttr->GetNumStrings() == 3);
		passed = passed && (clonedAttr->GetString(0) == "A");

		delete clone;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray InitFromString
class TestAttributeStringArrayInitFromString : public TestCase
{
public:
	TestAttributeStringArrayInitFromString() : TestCase("AttributeStringArray InitFromString") {}

	bool Run() override
	{
		AttributeStringArray attr;

		bool passed = attr.InitFromString("X,Y,Z");
		passed = passed && (attr.GetNumStrings() == 3);
		passed = passed && (attr.GetString(0) == "X");
		passed = passed && (attr.GetString(2) == "Z");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray ConvertToString
class TestAttributeStringArrayConvertToString : public TestCase
{
public:
	TestAttributeStringArrayConvertToString() : TestCase("AttributeStringArray ConvertToString") {}

	bool Run() override
	{
		AttributeStringArray attr("Red,Green,Blue");

		String str;
		attr.ConvertToString(str);

		bool passed = (str == "Red,Green,Blue");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray Escape/Unescape
class TestAttributeStringArrayEscape : public TestCase
{
public:
	TestAttributeStringArrayEscape() : TestCase("AttributeStringArray Escape/Unescape") {}

	bool Run() override
	{
		// Test escape
		String escaped = AttributeStringArray::Escape("Hello,World");
		bool passed = (escaped == "Hello\\,World");

		// Test unescape
		String unescaped = AttributeStringArray::Unescape("Hello\\,World");
		passed = passed && (unescaped == "Hello,World");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray SetValue
class TestAttributeStringArraySetValue : public TestCase
{
public:
	TestAttributeStringArraySetValue() : TestCase("AttributeStringArray SetValue") {}

	bool Run() override
	{
		AttributeStringArray attr;

		Array<String> values;
		values.Add("Value1");
		values.Add("Value2");

		attr.SetValue(values);

		bool passed = (attr.GetNumStrings() == 2);
		passed = passed && (attr.GetString(0) == "Value1");
		passed = passed && (attr.GetString(1) == "Value2");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray InitFrom
class TestAttributeStringArrayInitFrom : public TestCase
{
public:
	TestAttributeStringArrayInitFrom() : TestCase("AttributeStringArray InitFrom") {}

	bool Run() override
	{
		AttributeStringArray attr1("Source1,Source2");
		AttributeStringArray attr2;

		bool passed = attr2.InitFrom(&attr1);
		passed = passed && (attr2.GetNumStrings() == 2);
		passed = passed && (attr2.GetString(0) == "Source1");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeStringArray AsString
class TestAttributeStringArrayAsString : public TestCase
{
public:
	TestAttributeStringArrayAsString() : TestCase("AttributeStringArray AsString") {}

	bool Run() override
	{
		AttributeStringArray attr("One,Two,Three");

		String str = attr.AsString();

		bool passed = (str == "One,Two,Three");

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AttributeStringArrayTest : public Test
{
public:
	AttributeStringArrayTest() : Test("Core::AttributeStringArray Tests") {}

	void Setup() override
	{
		AddTest(*new TestAttributeStringArrayConstruction());
		AddTest(*new TestAttributeStringArrayConstructionWithArray());
		AddTest(*new TestAttributeStringArrayConstructionFromString());
		AddTest(*new TestAttributeStringArrayAddString());
		AddTest(*new TestAttributeStringArrayClear());
		AddTest(*new TestAttributeStringArrayClone());
		AddTest(*new TestAttributeStringArrayInitFromString());
		AddTest(*new TestAttributeStringArrayConvertToString());
		AddTest(*new TestAttributeStringArrayEscape());
		AddTest(*new TestAttributeStringArraySetValue());
		AddTest(*new TestAttributeStringArrayInitFrom());
		AddTest(*new TestAttributeStringArrayAsString());
	}
};

Test* GetAttributeStringArrayTest()
{
	static AttributeStringArrayTest test;
	return &test;
}
