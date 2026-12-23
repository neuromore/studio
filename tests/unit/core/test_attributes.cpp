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
#include <Engine/Core/Attribute.h>
#include <Engine/Core/AttributeFloat.h>
#include <Engine/Core/AttributeInt32.h>
#include <Engine/Core/AttributeBool.h>
#include <Engine/Core/AttributeString.h>
#include <Engine/Core/AttributeColor.h>
#include <Engine/Core/Math.h>

using namespace Core;

//=============================================================================
// AttributeFloat Tests
//=============================================================================

class TestAttributeFloatConstruction : public TestCase
{
public:
	TestAttributeFloatConstruction() : TestCase("AttributeFloat construction") {}

	bool Run() override
	{
		AttributeFloat attr1;
		AttributeFloat attr2(3.14);

		bool passed = (Math::AbsD(attr1.GetValue() - 0.0) < 0.0001);
		passed = passed && (Math::AbsD(attr2.GetValue() - 3.14) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeFloatSetGet : public TestCase
{
public:
	TestAttributeFloatSetGet() : TestCase("AttributeFloat set/get value") {}

	bool Run() override
	{
		AttributeFloat attr;
		attr.SetValue(2.718);

		bool passed = (Math::AbsD(attr.GetValue() - 2.718) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeFloatType : public TestCase
{
public:
	TestAttributeFloatType() : TestCase("AttributeFloat type info") {}

	bool Run() override
	{
		AttributeFloat attr;

		bool passed = (attr.GetType() == AttributeFloat::TYPE_ID);
		passed = passed && (strcmp(attr.GetTypeString(), "Float") == 0);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeFloatClone : public TestCase
{
public:
	TestAttributeFloatClone() : TestCase("AttributeFloat clone") {}

	bool Run() override
	{
		AttributeFloat attr(42.5);
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeFloat::TYPE_ID);
		passed = passed && (Math::AbsD(static_cast<AttributeFloat*>(clone)->GetValue() - 42.5) < 0.0001);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

class TestAttributeFloatInitFromString : public TestCase
{
public:
	TestAttributeFloatInitFromString() : TestCase("AttributeFloat InitFromString") {}

	bool Run() override
	{
		AttributeFloat attr;

		bool passed = attr.InitFromString("123.456");
		passed = passed && (Math::AbsD(attr.GetValue() - 123.456) < 0.001);

		// Test invalid string
		AttributeFloat attr2;
		passed = passed && !attr2.InitFromString("not a number");

		mPassed = passed;
		return passed;
	}
};

class TestAttributeFloatConvertToString : public TestCase
{
public:
	TestAttributeFloatConvertToString() : TestCase("AttributeFloat ConvertToString") {}

	bool Run() override
	{
		AttributeFloat attr(5.5);
		String str;

		bool passed = attr.ConvertToString(str);
		passed = passed && (str.ToDouble() == 5.5);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeFloatInitFrom : public TestCase
{
public:
	TestAttributeFloatInitFrom() : TestCase("AttributeFloat InitFrom") {}

	bool Run() override
	{
		AttributeFloat attr1(100.0);
		AttributeFloat attr2;

		bool passed = attr2.InitFrom(&attr1);
		passed = passed && (Math::AbsD(attr2.GetValue() - 100.0) < 0.0001);

		// Test init from wrong type
		AttributeInt32 intAttr(50);
		passed = passed && !attr2.InitFrom(&intAttr);

		mPassed = passed;
		return passed;
	}
};

//=============================================================================
// AttributeInt32 Tests
//=============================================================================

class TestAttributeInt32Construction : public TestCase
{
public:
	TestAttributeInt32Construction() : TestCase("AttributeInt32 construction") {}

	bool Run() override
	{
		AttributeInt32 attr1;
		AttributeInt32 attr2(42);

		bool passed = (attr1.GetValue() == 0);
		passed = passed && (attr2.GetValue() == 42);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeInt32SetGet : public TestCase
{
public:
	TestAttributeInt32SetGet() : TestCase("AttributeInt32 set/get value") {}

	bool Run() override
	{
		AttributeInt32 attr;
		attr.SetValue(100);

		bool passed = (attr.GetValue() == 100);

		// Test negative values
		attr.SetValue(-50);
		passed = passed && (attr.GetValue() == -50);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeInt32Type : public TestCase
{
public:
	TestAttributeInt32Type() : TestCase("AttributeInt32 type info") {}

	bool Run() override
	{
		AttributeInt32 attr;

		bool passed = (attr.GetType() == AttributeInt32::TYPE_ID);
		passed = passed && (strcmp(attr.GetTypeString(), "Int32") == 0);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeInt32Clone : public TestCase
{
public:
	TestAttributeInt32Clone() : TestCase("AttributeInt32 clone") {}

	bool Run() override
	{
		AttributeInt32 attr(-123);
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeInt32::TYPE_ID);
		passed = passed && (static_cast<AttributeInt32*>(clone)->GetValue() == -123);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

class TestAttributeInt32InitFromString : public TestCase
{
public:
	TestAttributeInt32InitFromString() : TestCase("AttributeInt32 InitFromString") {}

	bool Run() override
	{
		AttributeInt32 attr;

		bool passed = attr.InitFromString("12345");
		passed = passed && (attr.GetValue() == 12345);

		// Test negative
		passed = passed && attr.InitFromString("-999");
		passed = passed && (attr.GetValue() == -999);

		// Test invalid string
		AttributeInt32 attr2;
		passed = passed && !attr2.InitFromString("not an int");

		mPassed = passed;
		return passed;
	}
};

class TestAttributeInt32ConvertToString : public TestCase
{
public:
	TestAttributeInt32ConvertToString() : TestCase("AttributeInt32 ConvertToString") {}

	bool Run() override
	{
		AttributeInt32 attr(789);
		String str;

		bool passed = attr.ConvertToString(str);
		passed = passed && (str.ToInt() == 789);

		mPassed = passed;
		return passed;
	}
};

//=============================================================================
// AttributeBool Tests
//=============================================================================

class TestAttributeBoolConstruction : public TestCase
{
public:
	TestAttributeBoolConstruction() : TestCase("AttributeBool construction") {}

	bool Run() override
	{
		AttributeBool attr1;
		AttributeBool attr2(true);
		AttributeBool attr3(false);

		bool passed = (attr1.GetValue() == false);
		passed = passed && (attr2.GetValue() == true);
		passed = passed && (attr3.GetValue() == false);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeBoolSetGet : public TestCase
{
public:
	TestAttributeBoolSetGet() : TestCase("AttributeBool set/get value") {}

	bool Run() override
	{
		AttributeBool attr;
		attr.SetValue(true);

		bool passed = (attr.GetValue() == true);

		attr.SetValue(false);
		passed = passed && (attr.GetValue() == false);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeBoolType : public TestCase
{
public:
	TestAttributeBoolType() : TestCase("AttributeBool type info") {}

	bool Run() override
	{
		AttributeBool attr;

		bool passed = (attr.GetType() == AttributeBool::TYPE_ID);
		passed = passed && (strcmp(attr.GetTypeString(), "Bool") == 0);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeBoolClone : public TestCase
{
public:
	TestAttributeBoolClone() : TestCase("AttributeBool clone") {}

	bool Run() override
	{
		AttributeBool attr(true);
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeBool::TYPE_ID);
		passed = passed && (static_cast<AttributeBool*>(clone)->GetValue() == true);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

class TestAttributeBoolInitFromString : public TestCase
{
public:
	TestAttributeBoolInitFromString() : TestCase("AttributeBool InitFromString") {}

	bool Run() override
	{
		AttributeBool attr;

		bool passed = attr.InitFromString("1");
		passed = passed && (attr.GetValue() == true);

		passed = passed && attr.InitFromString("0");
		passed = passed && (attr.GetValue() == false);

		passed = passed && attr.InitFromString("true");
		passed = passed && (attr.GetValue() == true);

		passed = passed && attr.InitFromString("false");
		passed = passed && (attr.GetValue() == false);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeBoolConvertToString : public TestCase
{
public:
	TestAttributeBoolConvertToString() : TestCase("AttributeBool ConvertToString") {}

	bool Run() override
	{
		AttributeBool attrTrue(true);
		AttributeBool attrFalse(false);
		String str;

		bool passed = attrTrue.ConvertToString(str);
		passed = passed && (str.Compare("1") == 0);

		passed = passed && attrFalse.ConvertToString(str);
		passed = passed && (str.Compare("0") == 0);

		mPassed = passed;
		return passed;
	}
};

//=============================================================================
// AttributeString Tests
//=============================================================================

class TestAttributeStringConstruction : public TestCase
{
public:
	TestAttributeStringConstruction() : TestCase("AttributeString construction") {}

	bool Run() override
	{
		AttributeString attr1;
		AttributeString attr2("Hello World");

		bool passed = (strlen(attr1.GetValue()) == 0);  // empty string
		passed = passed && (strcmp(attr2.GetValue(), "Hello World") == 0);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeStringSetGet : public TestCase
{
public:
	TestAttributeStringSetGet() : TestCase("AttributeString set/get value") {}

	bool Run() override
	{
		AttributeString attr;
		attr.SetValue("Test String");

		bool passed = (strcmp(attr.GetValue(), "Test String") == 0);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeStringType : public TestCase
{
public:
	TestAttributeStringType() : TestCase("AttributeString type info") {}

	bool Run() override
	{
		AttributeString attr;

		bool passed = (attr.GetType() == AttributeString::TYPE_ID);
		passed = passed && (strcmp(attr.GetTypeString(), "String") == 0);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeStringClone : public TestCase
{
public:
	TestAttributeStringClone() : TestCase("AttributeString clone") {}

	bool Run() override
	{
		AttributeString attr("Clone Test");
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeString::TYPE_ID);
		passed = passed && (strcmp(static_cast<AttributeString*>(clone)->GetValue(), "Clone Test") == 0);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

class TestAttributeStringInitFromString : public TestCase
{
public:
	TestAttributeStringInitFromString() : TestCase("AttributeString InitFromString") {}

	bool Run() override
	{
		AttributeString attr;

		bool passed = attr.InitFromString("Init String");
		passed = passed && (strcmp(attr.GetValue(), "Init String") == 0);

		mPassed = passed;
		return passed;
	}
};

//=============================================================================
// AttributeColor Tests
//=============================================================================

class TestAttributeColorConstruction : public TestCase
{
public:
	TestAttributeColorConstruction() : TestCase("AttributeColor construction") {}

	bool Run() override
	{
		AttributeColor attr1;
		Color color(1.0, 0.5, 0.25, 1.0);
		AttributeColor attr2(color);

		bool passed = true;  // Default color verification is complex

		Color val = attr2.GetValue();
		passed = passed && (Math::AbsD(val.r - 1.0) < 0.001);
		passed = passed && (Math::AbsD(val.g - 0.5) < 0.001);
		passed = passed && (Math::AbsD(val.b - 0.25) < 0.001);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeColorSetGet : public TestCase
{
public:
	TestAttributeColorSetGet() : TestCase("AttributeColor set/get value") {}

	bool Run() override
	{
		AttributeColor attr;
		Color color(0.8, 0.6, 0.4, 0.2);
		attr.SetValue(color);

		Color val = attr.GetValue();
		bool passed = (Math::AbsD(val.r - 0.8) < 0.001);
		passed = passed && (Math::AbsD(val.g - 0.6) < 0.001);
		passed = passed && (Math::AbsD(val.b - 0.4) < 0.001);
		passed = passed && (Math::AbsD(val.a - 0.2) < 0.001);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeColorType : public TestCase
{
public:
	TestAttributeColorType() : TestCase("AttributeColor type info") {}

	bool Run() override
	{
		AttributeColor attr;

		bool passed = (attr.GetType() == AttributeColor::TYPE_ID);
		passed = passed && (strcmp(attr.GetTypeString(), "Color") == 0);

		mPassed = passed;
		return passed;
	}
};

//=============================================================================
// Type ID Uniqueness Tests
//=============================================================================

class TestAttributeTypeIdsUnique : public TestCase
{
public:
	TestAttributeTypeIdsUnique() : TestCase("Attribute type IDs unique") {}

	bool Run() override
	{
		// Verify all attribute types have unique TYPE_IDs
		bool passed = (AttributeFloat::TYPE_ID != AttributeInt32::TYPE_ID);
		passed = passed && (AttributeFloat::TYPE_ID != AttributeBool::TYPE_ID);
		passed = passed && (AttributeFloat::TYPE_ID != AttributeString::TYPE_ID);
		passed = passed && (AttributeFloat::TYPE_ID != AttributeColor::TYPE_ID);
		passed = passed && (AttributeInt32::TYPE_ID != AttributeBool::TYPE_ID);
		passed = passed && (AttributeInt32::TYPE_ID != AttributeString::TYPE_ID);
		passed = passed && (AttributeInt32::TYPE_ID != AttributeColor::TYPE_ID);
		passed = passed && (AttributeBool::TYPE_ID != AttributeString::TYPE_ID);
		passed = passed && (AttributeBool::TYPE_ID != AttributeColor::TYPE_ID);
		passed = passed && (AttributeString::TYPE_ID != AttributeColor::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

//=============================================================================
// Main Test Class
//=============================================================================

class AttributesTest : public Test
{
public:
	AttributesTest() : Test("Core::Attributes Tests") {}

	void Setup() override
	{
		// AttributeFloat tests
		AddTest(*new TestAttributeFloatConstruction());
		AddTest(*new TestAttributeFloatSetGet());
		AddTest(*new TestAttributeFloatType());
		AddTest(*new TestAttributeFloatClone());
		AddTest(*new TestAttributeFloatInitFromString());
		AddTest(*new TestAttributeFloatConvertToString());
		AddTest(*new TestAttributeFloatInitFrom());

		// AttributeInt32 tests
		AddTest(*new TestAttributeInt32Construction());
		AddTest(*new TestAttributeInt32SetGet());
		AddTest(*new TestAttributeInt32Type());
		AddTest(*new TestAttributeInt32Clone());
		AddTest(*new TestAttributeInt32InitFromString());
		AddTest(*new TestAttributeInt32ConvertToString());

		// AttributeBool tests
		AddTest(*new TestAttributeBoolConstruction());
		AddTest(*new TestAttributeBoolSetGet());
		AddTest(*new TestAttributeBoolType());
		AddTest(*new TestAttributeBoolClone());
		AddTest(*new TestAttributeBoolInitFromString());
		AddTest(*new TestAttributeBoolConvertToString());

		// AttributeString tests
		AddTest(*new TestAttributeStringConstruction());
		AddTest(*new TestAttributeStringSetGet());
		AddTest(*new TestAttributeStringType());
		AddTest(*new TestAttributeStringClone());
		AddTest(*new TestAttributeStringInitFromString());

		// AttributeColor tests
		AddTest(*new TestAttributeColorConstruction());
		AddTest(*new TestAttributeColorSetGet());
		AddTest(*new TestAttributeColorType());

		// Type ID tests
		AddTest(*new TestAttributeTypeIdsUnique());
	}
};

Test* GetAttributesTest()
{
	static AttributesTest test;
	return &test;
}
