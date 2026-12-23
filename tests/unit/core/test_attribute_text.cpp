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
#include <Engine/Core/AttributeText.h>

using namespace Core;

// Test AttributeText default construction
class TestAttributeTextConstruction : public TestCase
{
public:
	TestAttributeTextConstruction() : TestCase("AttributeText default construction") {}

	bool Run() override
	{
		AttributeText attr;

		bool passed = (String(attr.GetValue()) == "");
		passed = passed && (attr.GetType() == AttributeText::TYPE_ID);
		passed = passed && (String(attr.GetTypeString()) == "Text");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeText construction with value
class TestAttributeTextConstructionWithValue : public TestCase
{
public:
	TestAttributeTextConstructionWithValue() : TestCase("AttributeText construction with value") {}

	bool Run() override
	{
		AttributeText attr1("Hello World");
		String str("Multi\nLine\nText");
		AttributeText attr2(str);

		bool passed = (String(attr1.GetValue()) == "Hello World");
		passed = passed && (String(attr2.GetValue()) == "Multi\nLine\nText");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeText SetValue
class TestAttributeTextSetValue : public TestCase
{
public:
	TestAttributeTextSetValue() : TestCase("AttributeText SetValue") {}

	bool Run() override
	{
		AttributeText attr;

		attr.SetValue("Test Text");
		bool passed = (String(attr.GetValue()) == "Test Text");

		attr.SetValue("Another\nMultiline\nText");
		passed = passed && (String(attr.GetValue()) == "Another\nMultiline\nText");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeText Clone
class TestAttributeTextClone : public TestCase
{
public:
	TestAttributeTextClone() : TestCase("AttributeText Clone") {}

	bool Run() override
	{
		AttributeText attr("Clone This Text");
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeText::TYPE_ID);
		passed = passed && (String(static_cast<AttributeText*>(clone)->GetValue()) == "Clone This Text");

		delete clone;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeText InitFromString
class TestAttributeTextInitFromString : public TestCase
{
public:
	TestAttributeTextInitFromString() : TestCase("AttributeText InitFromString") {}

	bool Run() override
	{
		AttributeText attr;

		bool passed = attr.InitFromString("Init Test");
		passed = passed && (String(attr.GetValue()) == "Init Test");

		passed = passed && attr.InitFromString("Line1\nLine2\nLine3");
		passed = passed && (String(attr.GetValue()) == "Line1\nLine2\nLine3");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeText ConvertToString
class TestAttributeTextConvertToString : public TestCase
{
public:
	TestAttributeTextConvertToString() : TestCase("AttributeText ConvertToString") {}

	bool Run() override
	{
		AttributeText attr("Convert Test");

		String str;
		attr.ConvertToString(str);

		bool passed = (str == "Convert Test");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeText InitFrom
class TestAttributeTextInitFrom : public TestCase
{
public:
	TestAttributeTextInitFrom() : TestCase("AttributeText InitFrom") {}

	bool Run() override
	{
		AttributeText attr1("Source Text");
		AttributeText attr2;

		bool passed = attr2.InitFrom(&attr1);
		passed = passed && (String(attr2.GetValue()) == "Source Text");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeText with large text
class TestAttributeTextLargeText : public TestCase
{
public:
	TestAttributeTextLargeText() : TestCase("AttributeText large text") {}

	bool Run() override
	{
		String largeText;
		for (int i = 0; i < 100; i++)
		{
			largeText += "Line ";
			largeText += String(i);
			largeText += "\n";
		}

		AttributeText attr(largeText);

		bool passed = (String(attr.GetValue()) == largeText);
		passed = passed && (attr.GetValue()[0] == 'L');

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AttributeTextTest : public Test
{
public:
	AttributeTextTest() : Test("Core::AttributeText Tests") {}

	void Setup() override
	{
		AddTest(*new TestAttributeTextConstruction());
		AddTest(*new TestAttributeTextConstructionWithValue());
		AddTest(*new TestAttributeTextSetValue());
		AddTest(*new TestAttributeTextClone());
		AddTest(*new TestAttributeTextInitFromString());
		AddTest(*new TestAttributeTextConvertToString());
		AddTest(*new TestAttributeTextInitFrom());
		AddTest(*new TestAttributeTextLargeText());
	}
};

Test* GetAttributeTextTest()
{
	static AttributeTextTest test;
	return &test;
}
