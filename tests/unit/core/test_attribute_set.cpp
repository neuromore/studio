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
#include <Engine/Core/AttributeSet.h>
#include <Engine/Core/AttributeBool.h>
#include <Engine/Core/AttributeFloat.h>
#include <Engine/Core/AttributeInt32.h>
#include <Engine/Core/AttributeString.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test AttributeSet default construction
class TestAttributeSetConstruction : public TestCase
{
public:
	TestAttributeSetConstruction() : TestCase("AttributeSet default construction") {}

	bool Run() override
	{
		AttributeSet set;

		bool passed = (set.GetNumAttributes() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet RegisterAttribute
class TestAttributeSetRegisterAttribute : public TestCase
{
public:
	TestAttributeSetRegisterAttribute() : TestCase("AttributeSet RegisterAttribute") {}

	bool Run() override
	{
		AttributeSet set;

		AttributeSettings* settings = set.RegisterAttribute("Test Attr", "testAttr", "Test description", ATTRIBUTE_INTERFACETYPE_FLOATSPINNER);

		bool passed = (settings != nullptr);
		passed = passed && (set.GetNumAttributes() == 1);
		passed = passed && (String(settings->GetName()) == "Test Attr");
		passed = passed && (String(settings->GetInternalName()) == "testAttr");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet AddAttribute
class TestAttributeSetAddAttribute : public TestCase
{
public:
	TestAttributeSetAddAttribute() : TestCase("AttributeSet AddAttribute") {}

	bool Run() override
	{
		AttributeSet set;

		AttributeSettings* settings = new AttributeSettings("myAttr");
		settings->SetName("My Attribute");
		AttributeFloat* value = AttributeFloat::Create(42.0);

		set.AddAttribute(settings, value);

		bool passed = (set.GetNumAttributes() == 1);
		passed = passed && (set.GetAttribute(0) == settings);
		passed = passed && (set.GetAttributeValue(0) == value);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet FindAttributeIndexByInternalName
class TestAttributeSetFindByInternalName : public TestCase
{
public:
	TestAttributeSetFindByInternalName() : TestCase("AttributeSet FindByInternalName") {}

	bool Run() override
	{
		AttributeSet set;

		set.RegisterAttribute("Attr1", "attr1", "", ATTRIBUTE_INTERFACETYPE_FLOATSPINNER);
		set.RegisterAttribute("Attr2", "attr2", "", ATTRIBUTE_INTERFACETYPE_INTSPINNER);
		set.RegisterAttribute("Attr3", "attr3", "", ATTRIBUTE_INTERFACETYPE_CHECKBOX);

		uint32 index1 = set.FindAttributeIndexByInternalName("attr1");
		uint32 index2 = set.FindAttributeIndexByInternalName("attr2");
		uint32 index3 = set.FindAttributeIndexByInternalName("attr3");
		uint32 indexNotFound = set.FindAttributeIndexByInternalName("notfound");

		bool passed = (index1 == 0);
		passed = passed && (index2 == 1);
		passed = passed && (index3 == 2);
		passed = passed && (indexNotFound == CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet HasAttributeWithInternalName
class TestAttributeSetHasAttribute : public TestCase
{
public:
	TestAttributeSetHasAttribute() : TestCase("AttributeSet HasAttributeWithInternalName") {}

	bool Run() override
	{
		AttributeSet set;

		set.RegisterAttribute("Test", "testAttr", "", ATTRIBUTE_INTERFACETYPE_FLOATSPINNER);

		bool passed = set.HasAttributeWithInternalName("testAttr");
		passed = passed && (!set.HasAttributeWithInternalName("notFound"));

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet SetBoolAttribute/GetBoolAttribute
class TestAttributeSetBool : public TestCase
{
public:
	TestAttributeSetBool() : TestCase("AttributeSet Bool attribute") {}

	bool Run() override
	{
		AttributeSet set;

		set.SetBoolAttribute("boolAttr", true, true);

		bool passed = set.GetBoolAttributeByName("boolAttr", false);

		set.SetBoolAttribute("boolAttr", false, true);
		passed = passed && (!set.GetBoolAttributeByName("boolAttr", true));

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet SetInt32Attribute/GetInt32Attribute
class TestAttributeSetInt32 : public TestCase
{
public:
	TestAttributeSetInt32() : TestCase("AttributeSet Int32 attribute") {}

	bool Run() override
	{
		AttributeSet set;

		set.SetInt32Attribute("intAttr", 42, true);

		bool passed = (set.GetInt32AttributeByName("intAttr", 0) == 42);

		set.SetInt32Attribute("intAttr", -100, true);
		passed = passed && (set.GetInt32AttributeByName("intAttr", 0) == -100);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet SetFloatAttribute/GetFloatAttribute
class TestAttributeSetFloat : public TestCase
{
public:
	TestAttributeSetFloat() : TestCase("AttributeSet Float attribute") {}

	bool Run() override
	{
		AttributeSet set;

		set.SetFloatAttribute("floatAttr", 3.14159, true);

		bool passed = (Math::AbsD(set.GetFloatAttributeByName("floatAttr", 0.0) - 3.14159) < 0.00001);

		set.SetFloatAttribute("floatAttr", -2.5, true);
		passed = passed && (Math::AbsD(set.GetFloatAttributeByName("floatAttr", 0.0) - (-2.5)) < 0.00001);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet SetStringAttribute/GetStringAttribute
class TestAttributeSetString : public TestCase
{
public:
	TestAttributeSetString() : TestCase("AttributeSet String attribute") {}

	bool Run() override
	{
		AttributeSet set;

		set.SetStringAttribute("strAttr", "Hello", true);

		bool passed = (String(set.GetStringAttributeByName("strAttr", "")) == "Hello");

		set.SetStringAttribute("strAttr", "World", true);
		passed = passed && (String(set.GetStringAttributeByName("strAttr", "")) == "World");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet RemoveAllAttributes
class TestAttributeSetRemoveAll : public TestCase
{
public:
	TestAttributeSetRemoveAll() : TestCase("AttributeSet RemoveAllAttributes") {}

	bool Run() override
	{
		AttributeSet set;

		set.RegisterAttribute("Attr1", "attr1", "", ATTRIBUTE_INTERFACETYPE_FLOATSPINNER);
		set.RegisterAttribute("Attr2", "attr2", "", ATTRIBUTE_INTERFACETYPE_INTSPINNER);

		bool passed = (set.GetNumAttributes() == 2);

		set.RemoveAllAttributes();

		passed = passed && (set.GetNumAttributes() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet EnableAllAttributes
class TestAttributeSetEnableAll : public TestCase
{
public:
	TestAttributeSetEnableAll() : TestCase("AttributeSet EnableAllAttributes") {}

	bool Run() override
	{
		AttributeSet set;

		set.RegisterAttribute("Attr1", "attr1", "", ATTRIBUTE_INTERFACETYPE_FLOATSPINNER);
		set.RegisterAttribute("Attr2", "attr2", "", ATTRIBUTE_INTERFACETYPE_INTSPINNER);

		set.DisableAttribute(0);
		set.DisableAttribute(1);

		bool passed = (!set.IsAttributeEnabled(0));
		passed = passed && (!set.IsAttributeEnabled(1));

		set.EnableAllAttributes();

		passed = passed && set.IsAttributeEnabled(0);
		passed = passed && set.IsAttributeEnabled(1);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSet GetByIndex
class TestAttributeSetByIndex : public TestCase
{
public:
	TestAttributeSetByIndex() : TestCase("AttributeSet GetByIndex") {}

	bool Run() override
	{
		AttributeSet set;

		// Use SetAttribute by name first (which properly creates the attribute values)
		set.SetBoolAttribute("boolAttr", false, true);
		set.SetInt32Attribute("intAttr", 0, true);
		set.SetFloatAttribute("floatAttr", 0.0, true);

		// Now use ByIndex setters
		set.SetBoolAttributeByIndex(0, true, false);
		set.SetInt32AttributeByIndex(1, 99, false);
		set.SetFloatAttributeByIndex(2, 1.5, false);

		bool passed = set.GetBoolAttribute(0, false);
		passed = passed && (set.GetInt32Attribute(1, 0) == 99);
		passed = passed && (Math::AbsD(set.GetFloatAttribute(2, 0.0) - 1.5) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AttributeSetTest : public Test
{
public:
	AttributeSetTest() : Test("Core::AttributeSet Tests") {}

	void Setup() override
	{
		AddTest(*new TestAttributeSetConstruction());
		AddTest(*new TestAttributeSetRegisterAttribute());
		AddTest(*new TestAttributeSetAddAttribute());
		AddTest(*new TestAttributeSetFindByInternalName());
		AddTest(*new TestAttributeSetHasAttribute());
		AddTest(*new TestAttributeSetBool());
		AddTest(*new TestAttributeSetInt32());
		AddTest(*new TestAttributeSetFloat());
		AddTest(*new TestAttributeSetString());
		AddTest(*new TestAttributeSetRemoveAll());
		AddTest(*new TestAttributeSetEnableAll());
		AddTest(*new TestAttributeSetByIndex());
	}
};

Test* GetAttributeSetTest()
{
	static AttributeSetTest test;
	return &test;
}
