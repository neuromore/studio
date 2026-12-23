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

// Test AttributeFloat negative values
class TestAttributeFloatNegative : public TestCase
{
public:
	TestAttributeFloatNegative() : TestCase("AttributeFloat negative values") {}

	bool Run() override
	{
		AttributeFloat attr(-123.456);

		bool passed = (Math::AbsD(attr.GetValue() + 123.456) < 0.0001);

		attr.SetValue(-0.001);
		passed = passed && (Math::AbsD(attr.GetValue() + 0.001) < 0.00001);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFloat zero
class TestAttributeFloatZero : public TestCase
{
public:
	TestAttributeFloatZero() : TestCase("AttributeFloat zero") {}

	bool Run() override
	{
		AttributeFloat attr(0.0);

		bool passed = (Math::AbsD(attr.GetValue()) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFloat very small values
class TestAttributeFloatVerySmall : public TestCase
{
public:
	TestAttributeFloatVerySmall() : TestCase("AttributeFloat very small values") {}

	bool Run() override
	{
		AttributeFloat attr(0.000001);

		bool passed = (Math::AbsD(attr.GetValue() - 0.000001) < 0.0000001);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFloat very large values
class TestAttributeFloatVeryLarge : public TestCase
{
public:
	TestAttributeFloatVeryLarge() : TestCase("AttributeFloat very large values") {}

	bool Run() override
	{
		AttributeFloat attr(999999.999);

		bool passed = (Math::AbsD(attr.GetValue() - 999999.999) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeInt32 boundary values
class TestAttributeInt32Boundaries : public TestCase
{
public:
	TestAttributeInt32Boundaries() : TestCase("AttributeInt32 boundary values") {}

	bool Run() override
	{
		AttributeInt32 attr;

		attr.SetValue(2147483647);  // INT32_MAX
		bool passed = (attr.GetValue() == 2147483647);

		attr.SetValue(-2147483647 - 1);  // INT32_MIN
		passed = passed && (attr.GetValue() == -2147483647 - 1);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeInt32 zero
class TestAttributeInt32Zero : public TestCase
{
public:
	TestAttributeInt32Zero() : TestCase("AttributeInt32 zero") {}

	bool Run() override
	{
		AttributeInt32 attr(0);

		bool passed = (attr.GetValue() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeString empty
class TestAttributeStringEmpty : public TestCase
{
public:
	TestAttributeStringEmpty() : TestCase("AttributeString empty") {}

	bool Run() override
	{
		AttributeString attr("");

		bool passed = (strlen(attr.GetValue()) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeString long string
class TestAttributeStringLong : public TestCase
{
public:
	TestAttributeStringLong() : TestCase("AttributeString long string") {}

	bool Run() override
	{
		const char* longStr = "This is a very long string that tests the AttributeString class's ability to handle longer text values without any issues.";
		AttributeString attr(longStr);

		bool passed = (strcmp(attr.GetValue(), longStr) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeString with special characters
class TestAttributeStringSpecialChars : public TestCase
{
public:
	TestAttributeStringSpecialChars() : TestCase("AttributeString special characters") {}

	bool Run() override
	{
		AttributeString attr("!@#$%^&*()_+-={}[]|\\:\";<>?,./");

		bool passed = (strcmp(attr.GetValue(), "!@#$%^&*()_+-={}[]|\\:\";<>?,./") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeColor from components
class TestAttributeColorComponents : public TestCase
{
public:
	TestAttributeColorComponents() : TestCase("AttributeColor from components") {}

	bool Run() override
	{
		Color color(0.0, 0.5, 1.0, 0.75);
		AttributeColor attr(color);

		Color val = attr.GetValue();
		bool passed = (Math::AbsD(val.r - 0.0) < 0.001);
		passed = passed && (Math::AbsD(val.g - 0.5) < 0.001);
		passed = passed && (Math::AbsD(val.b - 1.0) < 0.001);
		passed = passed && (Math::AbsD(val.a - 0.75) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeColor black
class TestAttributeColorBlack : public TestCase
{
public:
	TestAttributeColorBlack() : TestCase("AttributeColor black") {}

	bool Run() override
	{
		Color black(0.0, 0.0, 0.0, 1.0);
		AttributeColor attr(black);

		Color val = attr.GetValue();
		bool passed = (Math::AbsD(val.r) < 0.001);
		passed = passed && (Math::AbsD(val.g) < 0.001);
		passed = passed && (Math::AbsD(val.b) < 0.001);
		passed = passed && (Math::AbsD(val.a - 1.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeColor white
class TestAttributeColorWhite : public TestCase
{
public:
	TestAttributeColorWhite() : TestCase("AttributeColor white") {}

	bool Run() override
	{
		Color white(1.0, 1.0, 1.0, 1.0);
		AttributeColor attr(white);

		Color val = attr.GetValue();
		bool passed = (Math::AbsD(val.r - 1.0) < 0.001);
		passed = passed && (Math::AbsD(val.g - 1.0) < 0.001);
		passed = passed && (Math::AbsD(val.b - 1.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFloat clone independence
class TestAttributeFloatCloneIndependence : public TestCase
{
public:
	TestAttributeFloatCloneIndependence() : TestCase("AttributeFloat clone independence") {}

	bool Run() override
	{
		AttributeFloat attr(100.0);
		Attribute* clone = attr.Clone();

		attr.SetValue(200.0);

		AttributeFloat* floatClone = static_cast<AttributeFloat*>(clone);
		bool passed = (Math::AbsD(floatClone->GetValue() - 100.0) < 0.0001);
		passed = passed && (Math::AbsD(attr.GetValue() - 200.0) < 0.0001);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeInt32 clone independence
class TestAttributeInt32CloneIndependence : public TestCase
{
public:
	TestAttributeInt32CloneIndependence() : TestCase("AttributeInt32 clone independence") {}

	bool Run() override
	{
		AttributeInt32 attr(50);
		Attribute* clone = attr.Clone();

		attr.SetValue(100);

		AttributeInt32* intClone = static_cast<AttributeInt32*>(clone);
		bool passed = (intClone->GetValue() == 50);
		passed = passed && (attr.GetValue() == 100);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeString clone independence
class TestAttributeStringCloneIndependence : public TestCase
{
public:
	TestAttributeStringCloneIndependence() : TestCase("AttributeString clone independence") {}

	bool Run() override
	{
		AttributeString attr("Original");
		Attribute* clone = attr.Clone();

		attr.SetValue("Modified");

		AttributeString* strClone = static_cast<AttributeString*>(clone);
		bool passed = (strcmp(strClone->GetValue(), "Original") == 0);
		passed = passed && (strcmp(attr.GetValue(), "Modified") == 0);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeBool clone independence
class TestAttributeBoolCloneIndependence : public TestCase
{
public:
	TestAttributeBoolCloneIndependence() : TestCase("AttributeBool clone independence") {}

	bool Run() override
	{
		AttributeBool attr(true);
		Attribute* clone = attr.Clone();

		attr.SetValue(false);

		AttributeBool* boolClone = static_cast<AttributeBool*>(clone);
		bool passed = (boolClone->GetValue() == true);
		passed = passed && (attr.GetValue() == false);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

// Test AttributeFloat InitFromString edge cases
class TestAttributeFloatInitFromStringEdge : public TestCase
{
public:
	TestAttributeFloatInitFromStringEdge() : TestCase("AttributeFloat InitFromString edge cases") {}

	bool Run() override
	{
		AttributeFloat attr;

		// Negative
		bool passed = attr.InitFromString("-123.456");
		passed = passed && (Math::AbsD(attr.GetValue() + 123.456) < 0.001);

		// Zero
		passed = passed && attr.InitFromString("0");
		passed = passed && (Math::AbsD(attr.GetValue()) < 0.0001);

		// Leading zeros
		passed = passed && attr.InitFromString("00123.456");
		passed = passed && (Math::AbsD(attr.GetValue() - 123.456) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeInt32 InitFromString edge cases
class TestAttributeInt32InitFromStringEdge : public TestCase
{
public:
	TestAttributeInt32InitFromStringEdge() : TestCase("AttributeInt32 InitFromString edge cases") {}

	bool Run() override
	{
		AttributeInt32 attr;

		// Zero
		bool passed = attr.InitFromString("0");
		passed = passed && (attr.GetValue() == 0);

		// Leading zeros
		passed = passed && attr.InitFromString("00123");
		passed = passed && (attr.GetValue() == 123);

		// Positive with sign
		passed = passed && attr.InitFromString("+456");
		passed = passed && (attr.GetValue() == 456);

		mPassed = passed;
		return passed;
	}
};

// Test type string consistency
class TestAttributeTypeStringConsistency : public TestCase
{
public:
	TestAttributeTypeStringConsistency() : TestCase("Attribute type string consistency") {}

	bool Run() override
	{
		AttributeFloat floatAttr;
		AttributeInt32 intAttr;
		AttributeBool boolAttr;
		AttributeString strAttr;
		AttributeColor colorAttr;

		bool passed = (strlen(floatAttr.GetTypeString()) > 0);
		passed = passed && (strlen(intAttr.GetTypeString()) > 0);
		passed = passed && (strlen(boolAttr.GetTypeString()) > 0);
		passed = passed && (strlen(strAttr.GetTypeString()) > 0);
		passed = passed && (strlen(colorAttr.GetTypeString()) > 0);

		mPassed = passed;
		return passed;
	}
};

// Test AttributeColor clone
class TestAttributeColorClone : public TestCase
{
public:
	TestAttributeColorClone() : TestCase("AttributeColor clone") {}

	bool Run() override
	{
		Color color(0.25, 0.5, 0.75, 1.0);
		AttributeColor attr(color);
		Attribute* clone = attr.Clone();

		bool passed = (clone != nullptr);
		passed = passed && (clone->GetType() == AttributeColor::TYPE_ID);

		AttributeColor* colorClone = static_cast<AttributeColor*>(clone);
		Color clonedVal = colorClone->GetValue();
		passed = passed && (Math::AbsD(clonedVal.r - 0.25) < 0.001);
		passed = passed && (Math::AbsD(clonedVal.g - 0.5) < 0.001);
		passed = passed && (Math::AbsD(clonedVal.b - 0.75) < 0.001);

		delete clone;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class AttributesExtendedTest : public Test
{
public:
	AttributesExtendedTest() : Test("Core::Attributes Extended Tests") {}

	void Setup() override
	{
		// AttributeFloat extended tests
		AddTest(*new TestAttributeFloatNegative());
		AddTest(*new TestAttributeFloatZero());
		AddTest(*new TestAttributeFloatVerySmall());
		AddTest(*new TestAttributeFloatVeryLarge());
		AddTest(*new TestAttributeFloatCloneIndependence());
		AddTest(*new TestAttributeFloatInitFromStringEdge());

		// AttributeInt32 extended tests
		AddTest(*new TestAttributeInt32Boundaries());
		AddTest(*new TestAttributeInt32Zero());
		AddTest(*new TestAttributeInt32CloneIndependence());
		AddTest(*new TestAttributeInt32InitFromStringEdge());

		// AttributeString extended tests
		AddTest(*new TestAttributeStringEmpty());
		AddTest(*new TestAttributeStringLong());
		AddTest(*new TestAttributeStringSpecialChars());
		AddTest(*new TestAttributeStringCloneIndependence());

		// AttributeBool extended tests
		AddTest(*new TestAttributeBoolCloneIndependence());

		// AttributeColor extended tests
		AddTest(*new TestAttributeColorComponents());
		AddTest(*new TestAttributeColorBlack());
		AddTest(*new TestAttributeColorWhite());
		AddTest(*new TestAttributeColorClone());

		// General attribute tests
		AddTest(*new TestAttributeTypeStringConsistency());
	}
};

Test* GetAttributesExtendedTest()
{
	static AttributesExtendedTest test;
	return &test;
}
