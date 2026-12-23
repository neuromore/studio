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
#include <Engine/Core/AttributeSettings.h>
#include <Engine/Core/AttributeFloat.h>
#include <Engine/Core/AttributeInt32.h>

using namespace Core;

// Test AttributeSettings default construction
class TestAttributeSettingsConstruction : public TestCase
{
public:
	TestAttributeSettingsConstruction() : TestCase("AttributeSettings default construction") {}

	bool Run() override
	{
		AttributeSettings settings;

		bool passed = settings.IsEnabled();  // Should be enabled by default
		passed = passed && settings.IsVisible();  // Should be visible by default

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings construction with internal name
class TestAttributeSettingsConstructionWithName : public TestCase
{
public:
	TestAttributeSettingsConstructionWithName() : TestCase("AttributeSettings construction with name") {}

	bool Run() override
	{
		AttributeSettings settings("testInternal");

		bool passed = (String(settings.GetInternalName()) == "testInternal");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings SetName/GetName
class TestAttributeSettingsName : public TestCase
{
public:
	TestAttributeSettingsName() : TestCase("AttributeSettings SetName/GetName") {}

	bool Run() override
	{
		AttributeSettings settings;

		settings.SetName("Test Name");

		bool passed = (String(settings.GetName()) == "Test Name");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings SetInternalName/GetInternalName
class TestAttributeSettingsInternalName : public TestCase
{
public:
	TestAttributeSettingsInternalName() : TestCase("AttributeSettings SetInternalName/GetInternalName") {}

	bool Run() override
	{
		AttributeSettings settings;

		settings.SetInternalName("internalName");

		bool passed = (String(settings.GetInternalName()) == "internalName");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings SetDescription/GetDescription
class TestAttributeSettingsDescription : public TestCase
{
public:
	TestAttributeSettingsDescription() : TestCase("AttributeSettings SetDescription/GetDescription") {}

	bool Run() override
	{
		AttributeSettings settings;

		settings.SetDescription("A test description");

		bool passed = (String(settings.GetDescription()) == "A test description");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings SetInterfaceType/GetInterfaceType
class TestAttributeSettingsInterfaceType : public TestCase
{
public:
	TestAttributeSettingsInterfaceType() : TestCase("AttributeSettings SetInterfaceType/GetInterfaceType") {}

	bool Run() override
	{
		AttributeSettings settings;

		settings.SetInterfaceType(ATTRIBUTE_INTERFACETYPE_FLOATSPINNER);
		bool passed = (settings.GetInterfaceType() == ATTRIBUTE_INTERFACETYPE_FLOATSPINNER);

		settings.SetInterfaceType(ATTRIBUTE_INTERFACETYPE_CHECKBOX);
		passed = passed && (settings.GetInterfaceType() == ATTRIBUTE_INTERFACETYPE_CHECKBOX);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings Enable/Disable
class TestAttributeSettingsEnableDisable : public TestCase
{
public:
	TestAttributeSettingsEnableDisable() : TestCase("AttributeSettings Enable/Disable") {}

	bool Run() override
	{
		AttributeSettings settings;

		bool passed = settings.IsEnabled();

		settings.Disable();
		passed = passed && (!settings.IsEnabled());

		settings.Enable();
		passed = passed && (settings.IsEnabled());

		settings.SetIsEnabled(false);
		passed = passed && (!settings.IsEnabled());

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings SetVisible
class TestAttributeSettingsVisible : public TestCase
{
public:
	TestAttributeSettingsVisible() : TestCase("AttributeSettings SetVisible") {}

	bool Run() override
	{
		AttributeSettings settings;

		bool passed = settings.IsVisible();

		settings.SetVisible(false);
		passed = passed && (!settings.IsVisible());

		settings.SetVisible(true);
		passed = passed && (settings.IsVisible());

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings ComboValues
class TestAttributeSettingsComboValues : public TestCase
{
public:
	TestAttributeSettingsComboValues() : TestCase("AttributeSettings ComboValues") {}

	bool Run() override
	{
		AttributeSettings settings;

		settings.AddComboValue("Option1");
		settings.AddComboValue("Option2");
		settings.AddComboValue("Option3");

		bool passed = (settings.GetNumComboValues() == 3);
		passed = passed && (String(settings.GetComboValue(0)) == "Option1");
		passed = passed && (String(settings.GetComboValue(1)) == "Option2");
		passed = passed && (String(settings.GetComboValue(2)) == "Option3");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings SetComboValue
class TestAttributeSettingsSetComboValue : public TestCase
{
public:
	TestAttributeSettingsSetComboValue() : TestCase("AttributeSettings SetComboValue") {}

	bool Run() override
	{
		AttributeSettings settings;

		settings.ResizeComboValues(3);
		settings.SetComboValue(0, "First");
		settings.SetComboValue(1, "Second");
		settings.SetComboValue(2, "Third");

		bool passed = (String(settings.GetComboValue(0)) == "First");
		passed = passed && (String(settings.GetComboValue(1)) == "Second");
		passed = passed && (String(settings.GetComboValue(2)) == "Third");

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings DefaultValue
class TestAttributeSettingsDefaultValue : public TestCase
{
public:
	TestAttributeSettingsDefaultValue() : TestCase("AttributeSettings DefaultValue") {}

	bool Run() override
	{
		AttributeSettings settings;

		AttributeFloat* defaultVal = AttributeFloat::Create(3.14);
		settings.SetDefaultValue(defaultVal);

		Attribute* result = settings.GetDefaultValue();
		bool passed = (result != nullptr);
		passed = passed && (result->GetType() == AttributeFloat::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings MinMaxValue
class TestAttributeSettingsMinMaxValue : public TestCase
{
public:
	TestAttributeSettingsMinMaxValue() : TestCase("AttributeSettings MinMaxValue") {}

	bool Run() override
	{
		AttributeSettings settings;

		AttributeFloat* minVal = AttributeFloat::Create(0.0);
		AttributeFloat* maxVal = AttributeFloat::Create(100.0);
		settings.SetMinValue(minVal);
		settings.SetMaxValue(maxVal);

		bool passed = (settings.GetMinValue() != nullptr);
		passed = passed && (settings.GetMaxValue() != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeSettings Clone
class TestAttributeSettingsClone : public TestCase
{
public:
	TestAttributeSettingsClone() : TestCase("AttributeSettings Clone") {}

	bool Run() override
	{
		AttributeSettings settings;
		settings.SetName("CloneName");
		settings.SetInternalName("cloneInternal");
		settings.SetDescription("Clone description");
		settings.SetInterfaceType(ATTRIBUTE_INTERFACETYPE_INTSPINNER);

		AttributeSettings* clone = settings.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (String(clone->GetName()) == "CloneName");
		passed = passed && (String(clone->GetInternalName()) == "cloneInternal");
		passed = passed && (String(clone->GetDescription()) == "Clone description");
		passed = passed && (clone->GetInterfaceType() == ATTRIBUTE_INTERFACETYPE_INTSPINNER);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AttributeSettingsTest : public Test
{
public:
	AttributeSettingsTest() : Test("Core::AttributeSettings Tests") {}

	void Setup() override
	{
		AddTest(*new TestAttributeSettingsConstruction());
		AddTest(*new TestAttributeSettingsConstructionWithName());
		AddTest(*new TestAttributeSettingsName());
		AddTest(*new TestAttributeSettingsInternalName());
		AddTest(*new TestAttributeSettingsDescription());
		AddTest(*new TestAttributeSettingsInterfaceType());
		AddTest(*new TestAttributeSettingsEnableDisable());
		AddTest(*new TestAttributeSettingsVisible());
		AddTest(*new TestAttributeSettingsComboValues());
		AddTest(*new TestAttributeSettingsSetComboValue());
		AddTest(*new TestAttributeSettingsDefaultValue());
		AddTest(*new TestAttributeSettingsMinMaxValue());
		AddTest(*new TestAttributeSettingsClone());
	}
};

Test* GetAttributeSettingsTest()
{
	static AttributeSettingsTest test;
	return &test;
}
