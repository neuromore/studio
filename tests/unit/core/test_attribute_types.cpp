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
#include <Engine/Core/AttributeBool.h>
#include <Engine/Core/AttributeFloat.h>
#include <Engine/Core/AttributeInt32.h>
#include <Engine/Core/AttributeString.h>
#include <Engine/Core/AttributeColor.h>
#include <Engine/Core/Math.h>

using namespace Core;

//=============================================================================
// AttributeBool Tests
//=============================================================================

class TestAttributeBoolConstruction : public TestCase
{
public:
	TestAttributeBoolConstruction() : TestCase("AttributeBool default construction") {}

	bool Run() override
	{
		AttributeBool attr;

		bool passed = (attr.GetValue() == false);
		passed = passed && (attr.GetType() == AttributeBool::TYPE_ID);
		passed = passed && (String(attr.GetTypeString()) == "Bool");

		mPassed = passed;
		return passed;
	}
};

class TestAttributeBoolConstructionWithValue : public TestCase
{
public:
	TestAttributeBoolConstructionWithValue() : TestCase("AttributeBool construction with value") {}

	bool Run() override
	{
		AttributeBool attrTrue(true);
		AttributeBool attrFalse(false);

		bool passed = (attrTrue.GetValue() == true);
		passed = passed && (attrFalse.GetValue() == false);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeBoolSetValue : public TestCase
{
public:
	TestAttributeBoolSetValue() : TestCase("AttributeBool SetValue") {}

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

class TestAttributeBoolClone : public TestCase
{
public:
	TestAttributeBoolClone() : TestCase("AttributeBool Clone") {}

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

		String strTrue, strFalse;
		attrTrue.ConvertToString(strTrue);
		attrFalse.ConvertToString(strFalse);

		bool passed = (strTrue == "1");
		passed = passed && (strFalse == "0");

		mPassed = passed;
		return passed;
	}
};

//=============================================================================
// AttributeFloat Tests
//=============================================================================

class TestAttributeFloatConstruction : public TestCase
{
public:
	TestAttributeFloatConstruction() : TestCase("AttributeFloat default construction") {}

	bool Run() override
	{
		AttributeFloat attr;

		bool passed = (Math::AbsD(attr.GetValue() - 0.0) < 0.001);
		passed = passed && (attr.GetType() == AttributeFloat::TYPE_ID);
		passed = passed && (String(attr.GetTypeString()) == "Float");

		mPassed = passed;
		return passed;
	}
};

class TestAttributeFloatConstructionWithValue : public TestCase
{
public:
	TestAttributeFloatConstructionWithValue() : TestCase("AttributeFloat construction with value") {}

	bool Run() override
	{
		AttributeFloat attr(3.14159);

		bool passed = (Math::AbsD(attr.GetValue() - 3.14159) < 0.00001);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeFloatSetValue : public TestCase
{
public:
	TestAttributeFloatSetValue() : TestCase("AttributeFloat SetValue") {}

	bool Run() override
	{
		AttributeFloat attr;

		attr.SetValue(42.5);
		bool passed = (Math::AbsD(attr.GetValue() - 42.5) < 0.001);

		attr.SetValue(-100.25);
		passed = passed && (Math::AbsD(attr.GetValue() - (-100.25)) < 0.001);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeFloatClone : public TestCase
{
public:
	TestAttributeFloatClone() : TestCase("AttributeFloat Clone") {}

	bool Run() override
	{
		AttributeFloat attr(123.456);
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeFloat::TYPE_ID);
		passed = passed && (Math::AbsD(static_cast<AttributeFloat*>(clone)->GetValue() - 123.456) < 0.001);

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

		bool passed = attr.InitFromString("3.14");
		passed = passed && (Math::AbsD(attr.GetValue() - 3.14) < 0.001);

		passed = passed && attr.InitFromString("-42.5");
		passed = passed && (Math::AbsD(attr.GetValue() - (-42.5)) < 0.001);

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
		AttributeFloat attr(3.14);

		String str;
		attr.ConvertToString(str);

		bool passed = (str.GetLength() > 0);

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
	TestAttributeInt32Construction() : TestCase("AttributeInt32 default construction") {}

	bool Run() override
	{
		AttributeInt32 attr;

		bool passed = (attr.GetValue() == 0);
		passed = passed && (attr.GetType() == AttributeInt32::TYPE_ID);
		passed = passed && (String(attr.GetTypeString()) == "Int32");

		mPassed = passed;
		return passed;
	}
};

class TestAttributeInt32ConstructionWithValue : public TestCase
{
public:
	TestAttributeInt32ConstructionWithValue() : TestCase("AttributeInt32 construction with value") {}

	bool Run() override
	{
		AttributeInt32 attr(12345);

		bool passed = (attr.GetValue() == 12345);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeInt32SetValue : public TestCase
{
public:
	TestAttributeInt32SetValue() : TestCase("AttributeInt32 SetValue") {}

	bool Run() override
	{
		AttributeInt32 attr;

		attr.SetValue(42);
		bool passed = (attr.GetValue() == 42);

		attr.SetValue(-100);
		passed = passed && (attr.GetValue() == -100);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeInt32Clone : public TestCase
{
public:
	TestAttributeInt32Clone() : TestCase("AttributeInt32 Clone") {}

	bool Run() override
	{
		AttributeInt32 attr(999);
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeInt32::TYPE_ID);
		passed = passed && (static_cast<AttributeInt32*>(clone)->GetValue() == 999);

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

		bool passed = attr.InitFromString("42");
		passed = passed && (attr.GetValue() == 42);

		passed = passed && attr.InitFromString("-123");
		passed = passed && (attr.GetValue() == -123);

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
		AttributeInt32 attr(42);

		String str;
		attr.ConvertToString(str);

		bool passed = (str == "42");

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
	TestAttributeStringConstruction() : TestCase("AttributeString default construction") {}

	bool Run() override
	{
		AttributeString attr;

		bool passed = (String(attr.GetValue()) == "");
		passed = passed && (attr.GetType() == AttributeString::TYPE_ID);
		passed = passed && (String(attr.GetTypeString()) == "String");

		mPassed = passed;
		return passed;
	}
};

class TestAttributeStringConstructionWithValue : public TestCase
{
public:
	TestAttributeStringConstructionWithValue() : TestCase("AttributeString construction with value") {}

	bool Run() override
	{
		AttributeString attr1("Hello");
		String str("World");
		AttributeString attr2(str);

		bool passed = (String(attr1.GetValue()) == "Hello");
		passed = passed && (String(attr2.GetValue()) == "World");

		mPassed = passed;
		return passed;
	}
};

class TestAttributeStringSetValue : public TestCase
{
public:
	TestAttributeStringSetValue() : TestCase("AttributeString SetValue") {}

	bool Run() override
	{
		AttributeString attr;

		attr.SetValue("Test");
		bool passed = (String(attr.GetValue()) == "Test");

		attr.SetValue("Another Value");
		passed = passed && (String(attr.GetValue()) == "Another Value");

		mPassed = passed;
		return passed;
	}
};

class TestAttributeStringClone : public TestCase
{
public:
	TestAttributeStringClone() : TestCase("AttributeString Clone") {}

	bool Run() override
	{
		AttributeString attr("CloneMe");
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeString::TYPE_ID);
		passed = passed && (String(static_cast<AttributeString*>(clone)->GetValue()) == "CloneMe");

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

		bool passed = attr.InitFromString("InitTest");
		passed = passed && (String(attr.GetValue()) == "InitTest");

		mPassed = passed;
		return passed;
	}
};

class TestAttributeStringConvertToString : public TestCase
{
public:
	TestAttributeStringConvertToString() : TestCase("AttributeString ConvertToString") {}

	bool Run() override
	{
		AttributeString attr("ConvertTest");

		String str;
		attr.ConvertToString(str);

		bool passed = (str == "ConvertTest");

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
	TestAttributeColorConstruction() : TestCase("AttributeColor default construction") {}

	bool Run() override
	{
		AttributeColor attr;

		Color color = attr.GetValue();
		bool passed = (attr.GetType() == AttributeColor::TYPE_ID);
		passed = passed && (String(attr.GetTypeString()) == "Color");

		mPassed = passed;
		return passed;
	}
};

class TestAttributeColorConstructionWithValue : public TestCase
{
public:
	TestAttributeColorConstructionWithValue() : TestCase("AttributeColor construction with value") {}

	bool Run() override
	{
		Color testColor(1.0f, 0.5f, 0.25f, 1.0f);
		AttributeColor attr(testColor);

		Color result = attr.GetValue();
		bool passed = (Math::Abs(result.r - 1.0f) < 0.001f);
		passed = passed && (Math::Abs(result.g - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(result.b - 0.25f) < 0.001f);
		passed = passed && (Math::Abs(result.a - 1.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeColorSetValue : public TestCase
{
public:
	TestAttributeColorSetValue() : TestCase("AttributeColor SetValue") {}

	bool Run() override
	{
		AttributeColor attr;
		Color testColor(0.1f, 0.2f, 0.3f, 0.4f);

		attr.SetValue(testColor);
		Color result = attr.GetValue();

		bool passed = (Math::Abs(result.r - 0.1f) < 0.001f);
		passed = passed && (Math::Abs(result.g - 0.2f) < 0.001f);
		passed = passed && (Math::Abs(result.b - 0.3f) < 0.001f);
		passed = passed && (Math::Abs(result.a - 0.4f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

class TestAttributeColorClone : public TestCase
{
public:
	TestAttributeColorClone() : TestCase("AttributeColor Clone") {}

	bool Run() override
	{
		Color testColor(0.5f, 0.6f, 0.7f, 0.8f);
		AttributeColor attr(testColor);
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeColor::TYPE_ID);

		Color result = static_cast<AttributeColor*>(clone)->GetValue();
		passed = passed && (Math::Abs(result.r - 0.5f) < 0.001f);
		passed = passed && (Math::Abs(result.g - 0.6f) < 0.001f);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AttributeTypesTest : public Test
{
public:
	AttributeTypesTest() : Test("Core::AttributeTypes Tests") {}

	void Setup() override
	{
		// AttributeBool tests
		AddTest(*new TestAttributeBoolConstruction());
		AddTest(*new TestAttributeBoolConstructionWithValue());
		AddTest(*new TestAttributeBoolSetValue());
		AddTest(*new TestAttributeBoolClone());
		AddTest(*new TestAttributeBoolInitFromString());
		AddTest(*new TestAttributeBoolConvertToString());

		// AttributeFloat tests
		AddTest(*new TestAttributeFloatConstruction());
		AddTest(*new TestAttributeFloatConstructionWithValue());
		AddTest(*new TestAttributeFloatSetValue());
		AddTest(*new TestAttributeFloatClone());
		AddTest(*new TestAttributeFloatInitFromString());
		AddTest(*new TestAttributeFloatConvertToString());

		// AttributeInt32 tests
		AddTest(*new TestAttributeInt32Construction());
		AddTest(*new TestAttributeInt32ConstructionWithValue());
		AddTest(*new TestAttributeInt32SetValue());
		AddTest(*new TestAttributeInt32Clone());
		AddTest(*new TestAttributeInt32InitFromString());
		AddTest(*new TestAttributeInt32ConvertToString());

		// AttributeString tests
		AddTest(*new TestAttributeStringConstruction());
		AddTest(*new TestAttributeStringConstructionWithValue());
		AddTest(*new TestAttributeStringSetValue());
		AddTest(*new TestAttributeStringClone());
		AddTest(*new TestAttributeStringInitFromString());
		AddTest(*new TestAttributeStringConvertToString());

		// AttributeColor tests
		AddTest(*new TestAttributeColorConstruction());
		AddTest(*new TestAttributeColorConstructionWithValue());
		AddTest(*new TestAttributeColorSetValue());
		AddTest(*new TestAttributeColorClone());
	}
};

Test* GetAttributeTypesTest()
{
	static AttributeTypesTest test;
	return &test;
}
