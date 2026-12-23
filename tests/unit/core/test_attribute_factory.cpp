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
#include <Engine/Core/AttributeFactory.h>
#include <Engine/Core/AttributeBool.h>
#include <Engine/Core/AttributeFloat.h>
#include <Engine/Core/AttributeInt32.h>
#include <Engine/Core/AttributeString.h>
#include <Engine/Core/AttributeColor.h>
#include <Engine/Core/AttributeText.h>
#include <Engine/Core/AttributeStringArray.h>

using namespace Core;

// Test AttributeFactory CreateByType for Bool
class TestAttributeFactoryCreateBool : public TestCase
{
public:
	TestAttributeFactoryCreateBool() : TestCase("AttributeFactory CreateByType Bool") {}

	bool Run() override
	{
		AttributeFactory factory;

		Attribute* attr = factory.CreateByType(AttributeBool::TYPE_ID);

		bool passed = (attr != nullptr);
		passed = passed && (attr->GetType() == AttributeBool::TYPE_ID);

		delete attr;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByType for Float
class TestAttributeFactoryCreateFloat : public TestCase
{
public:
	TestAttributeFactoryCreateFloat() : TestCase("AttributeFactory CreateByType Float") {}

	bool Run() override
	{
		AttributeFactory factory;

		Attribute* attr = factory.CreateByType(AttributeFloat::TYPE_ID);

		bool passed = (attr != nullptr);
		passed = passed && (attr->GetType() == AttributeFloat::TYPE_ID);

		delete attr;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByType for Int32
class TestAttributeFactoryCreateInt32 : public TestCase
{
public:
	TestAttributeFactoryCreateInt32() : TestCase("AttributeFactory CreateByType Int32") {}

	bool Run() override
	{
		AttributeFactory factory;

		Attribute* attr = factory.CreateByType(AttributeInt32::TYPE_ID);

		bool passed = (attr != nullptr);
		passed = passed && (attr->GetType() == AttributeInt32::TYPE_ID);

		delete attr;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByType for String
class TestAttributeFactoryCreateString : public TestCase
{
public:
	TestAttributeFactoryCreateString() : TestCase("AttributeFactory CreateByType String") {}

	bool Run() override
	{
		AttributeFactory factory;

		Attribute* attr = factory.CreateByType(AttributeString::TYPE_ID);

		bool passed = (attr != nullptr);
		passed = passed && (attr->GetType() == AttributeString::TYPE_ID);

		delete attr;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByType for Color
class TestAttributeFactoryCreateColor : public TestCase
{
public:
	TestAttributeFactoryCreateColor() : TestCase("AttributeFactory CreateByType Color") {}

	bool Run() override
	{
		AttributeFactory factory;

		Attribute* attr = factory.CreateByType(AttributeColor::TYPE_ID);

		bool passed = (attr != nullptr);
		passed = passed && (attr->GetType() == AttributeColor::TYPE_ID);

		delete attr;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByType for Text
class TestAttributeFactoryCreateText : public TestCase
{
public:
	TestAttributeFactoryCreateText() : TestCase("AttributeFactory CreateByType Text") {}

	bool Run() override
	{
		AttributeFactory factory;

		Attribute* attr = factory.CreateByType(AttributeText::TYPE_ID);

		bool passed = (attr != nullptr);
		passed = passed && (attr->GetType() == AttributeText::TYPE_ID);

		delete attr;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByType for StringArray (not registered by default)
class TestAttributeFactoryCreateStringArray : public TestCase
{
public:
	TestAttributeFactoryCreateStringArray() : TestCase("AttributeFactory StringArray not registered") {}

	bool Run() override
	{
		AttributeFactory factory;

		// StringArray is NOT registered in the factory by default
		Attribute* attr = factory.CreateByType(AttributeStringArray::TYPE_ID);

		bool passed = (attr == nullptr);  // Should be null since not registered

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByTypeString for Bool
class TestAttributeFactoryCreateByTypeStringBool : public TestCase
{
public:
	TestAttributeFactoryCreateByTypeStringBool() : TestCase("AttributeFactory CreateByTypeString Bool") {}

	bool Run() override
	{
		AttributeFactory factory;

		Attribute* attr = factory.CreateByTypeString("Bool");

		bool passed = (attr != nullptr);
		passed = passed && (attr->GetType() == AttributeBool::TYPE_ID);

		delete attr;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByTypeString for Float
class TestAttributeFactoryCreateByTypeStringFloat : public TestCase
{
public:
	TestAttributeFactoryCreateByTypeStringFloat() : TestCase("AttributeFactory CreateByTypeString Float") {}

	bool Run() override
	{
		AttributeFactory factory;

		Attribute* attr = factory.CreateByTypeString("Float");

		bool passed = (attr != nullptr);
		passed = passed && (attr->GetType() == AttributeFloat::TYPE_ID);

		delete attr;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByTypeString for Int32
class TestAttributeFactoryCreateByTypeStringInt32 : public TestCase
{
public:
	TestAttributeFactoryCreateByTypeStringInt32() : TestCase("AttributeFactory CreateByTypeString Int32") {}

	bool Run() override
	{
		AttributeFactory factory;

		Attribute* attr = factory.CreateByTypeString("Int32");

		bool passed = (attr != nullptr);
		passed = passed && (attr->GetType() == AttributeInt32::TYPE_ID);

		delete attr;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByAttribute
class TestAttributeFactoryCreateByAttribute : public TestCase
{
public:
	TestAttributeFactoryCreateByAttribute() : TestCase("AttributeFactory CreateByAttribute") {}

	bool Run() override
	{
		AttributeFactory factory;
		AttributeBool sourceAttr(true);

		Attribute* attr = factory.CreateByAttribute(&sourceAttr);

		bool passed = (attr != nullptr);
		passed = passed && (attr->GetType() == AttributeBool::TYPE_ID);

		delete attr;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFactory CreateByType with invalid type
class TestAttributeFactoryCreateInvalid : public TestCase
{
public:
	TestAttributeFactoryCreateInvalid() : TestCase("AttributeFactory CreateByType invalid") {}

	bool Run() override
	{
		AttributeFactory factory;

		Attribute* attr = factory.CreateByType(0xFFFFFFFF);

		bool passed = (attr == nullptr);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AttributeFactoryTest : public Test
{
public:
	AttributeFactoryTest() : Test("Core::AttributeFactory Tests") {}

	void Setup() override
	{
		AddTest(*new TestAttributeFactoryCreateBool());
		AddTest(*new TestAttributeFactoryCreateFloat());
		AddTest(*new TestAttributeFactoryCreateInt32());
		AddTest(*new TestAttributeFactoryCreateString());
		AddTest(*new TestAttributeFactoryCreateColor());
		AddTest(*new TestAttributeFactoryCreateText());
		AddTest(*new TestAttributeFactoryCreateStringArray());
		AddTest(*new TestAttributeFactoryCreateByTypeStringBool());
		AddTest(*new TestAttributeFactoryCreateByTypeStringFloat());
		AddTest(*new TestAttributeFactoryCreateByTypeStringInt32());
		AddTest(*new TestAttributeFactoryCreateByAttribute());
		AddTest(*new TestAttributeFactoryCreateInvalid());
	}
};

Test* GetAttributeFactoryTest()
{
	static AttributeFactoryTest test;
	return &test;
}
