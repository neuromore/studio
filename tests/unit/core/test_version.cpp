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

// Test Version default construction
class TestVersionConstruction : public TestCase
{
public:
	TestVersionConstruction() : TestCase("Version default construction") {}

	bool Run() override
	{
		Version v;

		// Default values should be 0
		bool passed = (v.GetMajor() == 0);
		passed = passed && (v.GetMinor() == 0);
		passed = passed && (v.GetPatch() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Version construction with values
class TestVersionConstructionWithValues : public TestCase
{
public:
	TestVersionConstructionWithValues() : TestCase("Version construction with values") {}

	bool Run() override
	{
		Version v(1, 7, 5);

		bool passed = (v.GetMajor() == 1);
		passed = passed && (v.GetMinor() == 7);
		passed = passed && (v.GetPatch() == 5);

		mPassed = passed;
		return passed;
	}
};

// Test Version equality operator
class TestVersionEquality : public TestCase
{
public:
	TestVersionEquality() : TestCase("Version equality operator") {}

	bool Run() override
	{
		Version v1(1, 2, 3);
		Version v2(1, 2, 3);
		Version v3(1, 2, 4);

		bool passed = (v1 == v2);
		passed = passed && !(v1 == v3);

		mPassed = passed;
		return passed;
	}
};

// Test Version inequality operator
class TestVersionInequality : public TestCase
{
public:
	TestVersionInequality() : TestCase("Version inequality operator") {}

	bool Run() override
	{
		Version v1(1, 2, 3);
		Version v2(1, 2, 3);
		Version v3(1, 2, 4);

		bool passed = !(v1 != v2);
		passed = passed && (v1 != v3);

		mPassed = passed;
		return passed;
	}
};

// Test Version less-than operator
class TestVersionLessThan : public TestCase
{
public:
	TestVersionLessThan() : TestCase("Version less-than operator") {}

	bool Run() override
	{
		Version v1(1, 0, 0);
		Version v2(2, 0, 0);
		Version v3(1, 1, 0);
		Version v4(1, 0, 1);

		bool passed = (v1 < v2);
		passed = passed && (v1 < v3);
		passed = passed && (v1 < v4);
		passed = passed && !(v2 < v1);

		mPassed = passed;
		return passed;
	}
};

// Test Version less-than-or-equal operator
class TestVersionLessThanOrEqual : public TestCase
{
public:
	TestVersionLessThanOrEqual() : TestCase("Version less-than-or-equal operator") {}

	bool Run() override
	{
		Version v1(1, 0, 0);
		Version v2(1, 0, 0);
		Version v3(2, 0, 0);

		bool passed = (v1 <= v2);
		passed = passed && (v1 <= v3);
		passed = passed && !(v3 <= v1);

		mPassed = passed;
		return passed;
	}
};

// Test Version AsString
class TestVersionAsString : public TestCase
{
public:
	TestVersionAsString() : TestCase("Version AsString") {}

	bool Run() override
	{
		Version v(1, 7, 5);

		String str = v.AsString();
		bool passed = (str.GetLength() > 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class VersionTest : public Test
{
public:
	VersionTest() : Test("Core::Version Tests") {}

	void Setup() override
	{
		AddTest(*new TestVersionConstruction());
		AddTest(*new TestVersionConstructionWithValues());
		AddTest(*new TestVersionEquality());
		AddTest(*new TestVersionInequality());
		AddTest(*new TestVersionLessThan());
		AddTest(*new TestVersionLessThanOrEqual());
		AddTest(*new TestVersionAsString());
	}
};

Test* GetVersionTest()
{
	static VersionTest test;
	return &test;
}
