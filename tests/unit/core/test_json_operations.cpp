/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** JSON operations and edge case tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Json.h>
#include <Engine/Core/String.h>
#include <cmath>

using namespace Core;

// Test JSON parser creation
class TestJSONParserCreate : public TestCase
{
public:
	TestJSONParserCreate() : TestCase("JSON parser creation") {}

	bool Run() override
	{
		Json json;
		bool passed = true;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse simple object
class TestJSONParseSimple : public TestCase
{
public:
	TestJSONParseSimple() : TestCase("JSON parse simple") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("{\"name\":\"test\"}");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse array
class TestJSONParseArray : public TestCase
{
public:
	TestJSONParseArray() : TestCase("JSON parse array") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("[1, 2, 3, 4, 5]");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse nested
class TestJSONParseNested : public TestCase
{
public:
	TestJSONParseNested() : TestCase("JSON parse nested") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("{\"outer\":{\"inner\":123}}");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse number
class TestJSONParseNumber : public TestCase
{
public:
	TestJSONParseNumber() : TestCase("JSON parse number") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("{\"value\":42}");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse float
class TestJSONParseFloat : public TestCase
{
public:
	TestJSONParseFloat() : TestCase("JSON parse float") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("{\"pi\":3.14159}");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse boolean
class TestJSONParseBool : public TestCase
{
public:
	TestJSONParseBool() : TestCase("JSON parse boolean") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("{\"enabled\":true,\"disabled\":false}");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse null
class TestJSONParseNull : public TestCase
{
public:
	TestJSONParseNull() : TestCase("JSON parse null") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("{\"value\":null}");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse string with escapes
class TestJSONParseEscapes : public TestCase
{
public:
	TestJSONParseEscapes() : TestCase("JSON parse escapes") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("{\"text\":\"hello\\nworld\"}");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse empty object
class TestJSONParseEmpty : public TestCase
{
public:
	TestJSONParseEmpty() : TestCase("JSON parse empty") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("{}");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse empty array
class TestJSONParseEmptyArray : public TestCase
{
public:
	TestJSONParseEmptyArray() : TestCase("JSON parse empty array") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("[]");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Test JSON parse complex
class TestJSONParseComplex : public TestCase
{
public:
	TestJSONParseComplex() : TestCase("JSON parse complex") {}

	bool Run() override
	{
		Json json;
		bool parsed = json.Parse("{\"name\":\"test\",\"values\":[1,2,3],\"nested\":{\"a\":1,\"b\":2}}");

		bool passed = parsed;
		mPassed = passed;
		return passed;
	}
};

// Main test class
class JSONOperationsTest : public Test
{
public:
	JSONOperationsTest() : Test("Core::JSON Operations") {}

	void Setup() override
	{
		AddTest(*new TestJSONParserCreate());
		AddTest(*new TestJSONParseSimple());
		AddTest(*new TestJSONParseArray());
		AddTest(*new TestJSONParseNested());
		AddTest(*new TestJSONParseNumber());
		AddTest(*new TestJSONParseFloat());
		AddTest(*new TestJSONParseBool());
		AddTest(*new TestJSONParseNull());
		AddTest(*new TestJSONParseEscapes());
		AddTest(*new TestJSONParseEmpty());
		AddTest(*new TestJSONParseEmptyArray());
		AddTest(*new TestJSONParseComplex());
	}
};

Test* GetJSONOperationsTest()
{
	static JSONOperationsTest test;
	return &test;
}
