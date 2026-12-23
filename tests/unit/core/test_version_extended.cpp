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
#include <Engine/Core/Version.h>

using namespace Core;

// Test Version with large major version
class TestVersionLargeMajor : public TestCase
{
public:
	TestVersionLargeMajor() : TestCase("Version large major") {}

	bool Run() override
	{
		Version v(100, 0, 0);

		bool passed = (v.GetMajor() == 100);
		passed = passed && (v.GetMinor() == 0);
		passed = passed && (v.GetPatch() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Version with large minor version
class TestVersionLargeMinor : public TestCase
{
public:
	TestVersionLargeMinor() : TestCase("Version large minor") {}

	bool Run() override
	{
		Version v(1, 999, 0);

		bool passed = (v.GetMajor() == 1);
		passed = passed && (v.GetMinor() == 999);
		passed = passed && (v.GetPatch() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Version with large patch version
class TestVersionLargePatch : public TestCase
{
public:
	TestVersionLargePatch() : TestCase("Version large patch") {}

	bool Run() override
	{
		Version v(1, 0, 99999);

		bool passed = (v.GetMajor() == 1);
		passed = passed && (v.GetMinor() == 0);
		passed = passed && (v.GetPatch() == 99999);

		mPassed = passed;
		return passed;
	}
};

// Test Version equality same version
class TestVersionEqualitySame : public TestCase
{
public:
	TestVersionEqualitySame() : TestCase("Version equality same version") {}

	bool Run() override
	{
		Version v1(2, 5, 10);
		Version v2(2, 5, 10);

		bool passed = (v1 == v2);
		passed = passed && !(v1 != v2);

		mPassed = passed;
		return passed;
	}
};

// Test Version inequality different major
class TestVersionInequalityMajor : public TestCase
{
public:
	TestVersionInequalityMajor() : TestCase("Version inequality different major") {}

	bool Run() override
	{
		Version v1(1, 5, 10);
		Version v2(2, 5, 10);

		bool passed = (v1 != v2);
		passed = passed && !(v1 == v2);

		mPassed = passed;
		return passed;
	}
};

// Test Version inequality different minor
class TestVersionInequalityMinor : public TestCase
{
public:
	TestVersionInequalityMinor() : TestCase("Version inequality different minor") {}

	bool Run() override
	{
		Version v1(1, 5, 10);
		Version v2(1, 6, 10);

		bool passed = (v1 != v2);
		passed = passed && !(v1 == v2);

		mPassed = passed;
		return passed;
	}
};

// Test Version inequality different patch
class TestVersionInequalityPatch : public TestCase
{
public:
	TestVersionInequalityPatch() : TestCase("Version inequality different patch") {}

	bool Run() override
	{
		Version v1(1, 5, 10);
		Version v2(1, 5, 11);

		bool passed = (v1 != v2);
		passed = passed && !(v1 == v2);

		mPassed = passed;
		return passed;
	}
};

// Test Version less than major comparison
class TestVersionLessThanMajor : public TestCase
{
public:
	TestVersionLessThanMajor() : TestCase("Version less than major comparison") {}

	bool Run() override
	{
		Version v1(1, 9, 9);
		Version v2(2, 0, 0);

		bool passed = (v1 < v2);
		passed = passed && !(v2 < v1);

		mPassed = passed;
		return passed;
	}
};

// Test Version less than minor comparison
class TestVersionLessThanMinor : public TestCase
{
public:
	TestVersionLessThanMinor() : TestCase("Version less than minor comparison") {}

	bool Run() override
	{
		Version v1(1, 5, 9);
		Version v2(1, 6, 0);

		bool passed = (v1 < v2);
		passed = passed && !(v2 < v1);

		mPassed = passed;
		return passed;
	}
};

// Test Version less than patch comparison
class TestVersionLessThanPatch : public TestCase
{
public:
	TestVersionLessThanPatch() : TestCase("Version less than patch comparison") {}

	bool Run() override
	{
		Version v1(1, 5, 10);
		Version v2(1, 5, 11);

		bool passed = (v1 < v2);
		passed = passed && !(v2 < v1);

		mPassed = passed;
		return passed;
	}
};

// Test Version less than equal same version
class TestVersionLessThanEqualSame : public TestCase
{
public:
	TestVersionLessThanEqualSame() : TestCase("Version less than equal same version") {}

	bool Run() override
	{
		Version v1(1, 5, 10);
		Version v2(1, 5, 10);

		bool passed = (v1 <= v2);
		passed = passed && (v2 <= v1);

		mPassed = passed;
		return passed;
	}
};

// Test Version less than equal different versions
class TestVersionLessThanEqualDifferent : public TestCase
{
public:
	TestVersionLessThanEqualDifferent() : TestCase("Version less than equal different versions") {}

	bool Run() override
	{
		Version v1(1, 5, 10);
		Version v2(1, 5, 11);

		bool passed = (v1 <= v2);
		passed = passed && !(v2 <= v1);

		mPassed = passed;
		return passed;
	}
};

// Test Version not less than when greater
class TestVersionNotLessThanWhenGreater : public TestCase
{
public:
	TestVersionNotLessThanWhenGreater() : TestCase("Version not less than when greater") {}

	bool Run() override
	{
		Version v1(2, 0, 0);
		Version v2(1, 9, 9);

		bool passed = !(v1 < v2);
		passed = passed && !(v1 <= v2);
		passed = passed && (v2 < v1);
		passed = passed && (v2 <= v1);

		mPassed = passed;
		return passed;
	}
};

// Test Version not less than when equal
class TestVersionNotLessThanWhenEqual : public TestCase
{
public:
	TestVersionNotLessThanWhenEqual() : TestCase("Version not less than when equal") {}

	bool Run() override
	{
		Version v1(1, 5, 10);
		Version v2(1, 5, 10);

		bool passed = !(v1 < v2);
		passed = passed && (v1 <= v2);

		mPassed = passed;
		return passed;
	}
};

// Test Version AsString not empty
class TestVersionAsStringNotEmpty : public TestCase
{
public:
	TestVersionAsStringNotEmpty() : TestCase("Version AsString not empty") {}

	bool Run() override
	{
		Version v(1, 7, 5);

		String str = v.AsString();

		bool passed = (str.GetLength() > 0);

		mPassed = passed;
		return passed;
	}
};

// Test Version zero version
class TestVersionZeroVersion : public TestCase
{
public:
	TestVersionZeroVersion() : TestCase("Version zero version") {}

	bool Run() override
	{
		Version v(0, 0, 0);

		bool passed = (v.GetMajor() == 0);
		passed = passed && (v.GetMinor() == 0);
		passed = passed && (v.GetPatch() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Version zero less than non-zero
class TestVersionZeroLessThan : public TestCase
{
public:
	TestVersionZeroLessThan() : TestCase("Version zero less than non-zero") {}

	bool Run() override
	{
		Version v1(0, 0, 0);
		Version v2(0, 0, 1);

		bool passed = (v1 < v2);
		passed = passed && (v1 <= v2);

		mPassed = passed;
		return passed;
	}
};

// Test Version transitivity
class TestVersionTransitivity : public TestCase
{
public:
	TestVersionTransitivity() : TestCase("Version transitivity") {}

	bool Run() override
	{
		Version v1(1, 0, 0);
		Version v2(1, 5, 0);
		Version v3(2, 0, 0);

		// If v1 < v2 and v2 < v3, then v1 < v3
		bool passed = (v1 < v2);
		passed = passed && (v2 < v3);
		passed = passed && (v1 < v3);

		mPassed = passed;
		return passed;
	}
};

// Test Version default equality
class TestVersionDefaultEquality : public TestCase
{
public:
	TestVersionDefaultEquality() : TestCase("Version default equality") {}

	bool Run() override
	{
		Version v1;
		Version v2;

		bool passed = (v1 == v2);
		passed = passed && (v1 <= v2);
		passed = passed && !(v1 < v2);

		mPassed = passed;
		return passed;
	}
};

// Test Version semantic versioning comparison
class TestVersionSemanticComparison : public TestCase
{
public:
	TestVersionSemanticComparison() : TestCase("Version semantic versioning comparison") {}

	bool Run() override
	{
		// Test common version upgrade scenarios
		Version v1_0_0(1, 0, 0);
		Version v1_0_1(1, 0, 1);  // Patch release
		Version v1_1_0(1, 1, 0);  // Minor release
		Version v2_0_0(2, 0, 0);  // Major release

		bool passed = (v1_0_0 < v1_0_1);
		passed = passed && (v1_0_1 < v1_1_0);
		passed = passed && (v1_1_0 < v2_0_0);
		passed = passed && (v1_0_0 < v2_0_0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class VersionExtendedTest : public Test
{
public:
	VersionExtendedTest() : Test("Core::Version Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestVersionLargeMajor());
		AddTest(*new TestVersionLargeMinor());
		AddTest(*new TestVersionLargePatch());
		AddTest(*new TestVersionEqualitySame());
		AddTest(*new TestVersionInequalityMajor());
		AddTest(*new TestVersionInequalityMinor());
		AddTest(*new TestVersionInequalityPatch());
		AddTest(*new TestVersionLessThanMajor());
		AddTest(*new TestVersionLessThanMinor());
		AddTest(*new TestVersionLessThanPatch());
		AddTest(*new TestVersionLessThanEqualSame());
		AddTest(*new TestVersionLessThanEqualDifferent());
		AddTest(*new TestVersionNotLessThanWhenGreater());
		AddTest(*new TestVersionNotLessThanWhenEqual());
		AddTest(*new TestVersionAsStringNotEmpty());
		AddTest(*new TestVersionZeroVersion());
		AddTest(*new TestVersionZeroLessThan());
		AddTest(*new TestVersionTransitivity());
		AddTest(*new TestVersionDefaultEquality());
		AddTest(*new TestVersionSemanticComparison());
	}
};

Test* GetVersionExtendedTest()
{
	static VersionExtendedTest test;
	return &test;
}
