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
#include <Engine/Core/Json.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test Json parse array of objects
class TestJsonParseArrayOfObjects : public TestCase
{
public:
	TestJsonParseArrayOfObjects() : TestCase("Json parse array of objects") {}

	bool Run() override
	{
		Json json;
		bool result = json.Parse("{\"items\": [{\"id\": 1}, {\"id\": 2}, {\"id\": 3}]}");

		bool passed = result;

		Json::Item items = json.Find("items");
		passed = passed && items.IsArray();
		passed = passed && (items.Size() == 3);
		passed = passed && (items[0].Find("id").GetInt() == 1);
		passed = passed && (items[2].Find("id").GetInt() == 3);

		mPassed = passed;
		return passed;
	}
};

// Test Json parse deeply nested
class TestJsonParseDeeplyNested : public TestCase
{
public:
	TestJsonParseDeeplyNested() : TestCase("Json parse deeply nested") {}

	bool Run() override
	{
		Json json;
		bool result = json.Parse("{\"a\": {\"b\": {\"c\": {\"d\": \"deep\"}}}}");

		bool passed = result;

		Json::Item a = json.Find("a");
		Json::Item b = a.Find("b");
		Json::Item c = b.Find("c");
		Json::Item d = c.Find("d");

		passed = passed && (strcmp(d.GetString(), "deep") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json parse empty array
class TestJsonParseEmptyArray : public TestCase
{
public:
	TestJsonParseEmptyArray() : TestCase("Json parse empty array") {}

	bool Run() override
	{
		Json json;
		bool result = json.Parse("{\"arr\": []}");

		bool passed = result;

		Json::Item arr = json.Find("arr");
		passed = passed && arr.IsArray();
		passed = passed && (arr.Size() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json parse negative int
class TestJsonParseNegativeInt : public TestCase
{
public:
	TestJsonParseNegativeInt() : TestCase("Json parse negative int") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"value\": -42}");

		Json::Item item = json.Find("value");
		bool passed = (item.GetInt() == -42);

		mPassed = passed;
		return passed;
	}
};

// Test Json parse negative double
class TestJsonParseNegativeDouble : public TestCase
{
public:
	TestJsonParseNegativeDouble() : TestCase("Json parse negative double") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"value\": -3.14159}");

		Json::Item item = json.Find("value");
		bool passed = (Math::AbsD(item.GetDouble() + 3.14159) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Json parse scientific notation
class TestJsonParseScientificNotation : public TestCase
{
public:
	TestJsonParseScientificNotation() : TestCase("Json parse scientific notation") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"value\": 1.5e10}");

		Json::Item item = json.Find("value");
		bool passed = (Math::AbsD(item.GetDouble() - 1.5e10) < 1e6);

		mPassed = passed;
		return passed;
	}
};

// Test Json parse zero
class TestJsonParseZero : public TestCase
{
public:
	TestJsonParseZero() : TestCase("Json parse zero") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"intZero\": 0, \"doubleZero\": 0.0}");

		Json::Item intItem = json.Find("intZero");
		Json::Item doubleItem = json.Find("doubleZero");

		bool passed = (intItem.GetInt() == 0);
		passed = passed && (Math::AbsD(doubleItem.GetDouble()) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Json parse escaped string
class TestJsonParseEscapedString : public TestCase
{
public:
	TestJsonParseEscapedString() : TestCase("Json parse escaped string") {}

	bool Run() override
	{
		Json json;
		bool result = json.Parse("{\"text\": \"hello\\nworld\"}");

		bool passed = result;

		Json::Item item = json.Find("text");
		passed = passed && item.IsString();

		mPassed = passed;
		return passed;
	}
};

// Test Json parse unicode string
class TestJsonParseUnicodeString : public TestCase
{
public:
	TestJsonParseUnicodeString() : TestCase("Json parse unicode string") {}

	bool Run() override
	{
		Json json;
		bool result = json.Parse("{\"text\": \"\\u0041\\u0042\\u0043\"}");

		bool passed = result;

		Json::Item item = json.Find("text");
		passed = passed && item.IsString();
		passed = passed && (strcmp(item.GetString(), "ABC") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json add int to array
class TestJsonAddIntToArray : public TestCase
{
public:
	TestJsonAddIntToArray() : TestCase("Json add int to array") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		Json::Item arr = root.AddArray("numbers");
		arr.AddInt(1);
		arr.AddInt(2);
		arr.AddInt(3);

		Json::Item found = json.Find("numbers");
		bool passed = (found.Size() == 3);
		passed = passed && (found[0].GetInt() == 1);
		passed = passed && (found[2].GetInt() == 3);

		mPassed = passed;
		return passed;
	}
};

// Test Json add double to array
class TestJsonAddDoubleToArray : public TestCase
{
public:
	TestJsonAddDoubleToArray() : TestCase("Json add double to array") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		Json::Item arr = root.AddArray("values");
		arr.AddDouble(1.1);
		arr.AddDouble(2.2);

		Json::Item found = json.Find("values");
		bool passed = (found.Size() == 2);
		passed = passed && (Math::AbsD(found[0].GetDouble() - 1.1) < 0.01);

		mPassed = passed;
		return passed;
	}
};

// Test Json add string to array
class TestJsonAddStringToArray : public TestCase
{
public:
	TestJsonAddStringToArray() : TestCase("Json add string to array") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		Json::Item arr = root.AddArray("strings");
		arr.AddString("hello");
		arr.AddString("world");

		Json::Item found = json.Find("strings");
		bool passed = (found.Size() == 2);
		passed = passed && (strcmp(found[0].GetString(), "hello") == 0);
		passed = passed && (strcmp(found[1].GetString(), "world") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json add bool to array
class TestJsonAddBoolToArray : public TestCase
{
public:
	TestJsonAddBoolToArray() : TestCase("Json add bool to array") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		Json::Item arr = root.AddArray("bools");
		arr.AddBool(true);
		arr.AddBool(false);
		arr.AddBool(true);

		Json::Item found = json.Find("bools");
		bool passed = (found.Size() == 3);
		passed = passed && (found[0].GetBool() == true);
		passed = passed && (found[1].GetBool() == false);
		passed = passed && (found[2].GetBool() == true);

		mPassed = passed;
		return passed;
	}
};

// Test Json add object to array
class TestJsonAddObjectToArray : public TestCase
{
public:
	TestJsonAddObjectToArray() : TestCase("Json add object to array") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		Json::Item arr = root.AddArray("objects");
		Json::Item obj1 = arr.AddObject();
		obj1.AddInt("id", 1);
		Json::Item obj2 = arr.AddObject();
		obj2.AddInt("id", 2);

		Json::Item found = json.Find("objects");
		bool passed = (found.Size() == 2);
		passed = passed && (found[0].Find("id").GetInt() == 1);
		passed = passed && (found[1].Find("id").GetInt() == 2);

		mPassed = passed;
		return passed;
	}
};

// Test Json SetBool
class TestJsonSetBool : public TestCase
{
public:
	TestJsonSetBool() : TestCase("Json SetBool") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"flag\": false}");

		Json::Item item = json.Find("flag");
		item.SetBool(true);

		bool passed = (item.GetBool() == true);

		mPassed = passed;
		return passed;
	}
};

// Test Json SetString
class TestJsonSetString : public TestCase
{
public:
	TestJsonSetString() : TestCase("Json SetString") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"text\": \"old\"}");

		Json::Item item = json.Find("text");
		item.SetString("new");

		bool passed = (strcmp(item.GetString(), "new") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json find non-existent
class TestJsonFindNonExistent : public TestCase
{
public:
	TestJsonFindNonExistent() : TestCase("Json find non-existent") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"key\": \"value\"}");

		Json::Item item = json.Find("nonexistent");
		bool passed = item.IsNull();

		mPassed = passed;
		return passed;
	}
};

// Test Json IsNumber vs IsInt vs IsDouble
class TestJsonNumberTypes : public TestCase
{
public:
	TestJsonNumberTypes() : TestCase("Json number types") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"int\": 42, \"double\": 3.14}");

		Json::Item intItem = json.Find("int");
		Json::Item doubleItem = json.Find("double");

		bool passed = intItem.IsNumber();
		passed = passed && intItem.IsInt();
		passed = passed && doubleItem.IsNumber();
		passed = passed && doubleItem.IsDouble();

		mPassed = passed;
		return passed;
	}
};

// Test Json ToString
class TestJsonToString : public TestCase
{
public:
	TestJsonToString() : TestCase("Json ToString") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"key\": \"value\"}");

		String str = json.ToString(false);

		bool passed = (str.GetLength() > 0);
		passed = passed && str.Contains("key");
		passed = passed && str.Contains("value");

		mPassed = passed;
		return passed;
	}
};

// Test Json parse large int
class TestJsonParseLargeInt : public TestCase
{
public:
	TestJsonParseLargeInt() : TestCase("Json parse large int") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"value\": 2147483647}");

		Json::Item item = json.Find("value");
		bool passed = (item.GetInt() == 2147483647);

		mPassed = passed;
		return passed;
	}
};

// Test Json parse mixed array
class TestJsonParseMixedArray : public TestCase
{
public:
	TestJsonParseMixedArray() : TestCase("Json parse mixed array") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"mixed\": [1, \"two\", true, null]}");

		Json::Item arr = json.Find("mixed");
		bool passed = (arr.Size() == 4);
		passed = passed && arr[0].IsInt();
		passed = passed && arr[1].IsString();
		passed = passed && arr[2].IsBool();
		passed = passed && arr[3].IsNull();

		mPassed = passed;
		return passed;
	}
};

// Test Json nested add
class TestJsonNestedAdd : public TestCase
{
public:
	TestJsonNestedAdd() : TestCase("Json nested add") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		Json::Item level1 = root.AddObject("level1");
		Json::Item level2 = level1.AddObject("level2");
		level2.AddString("value", "deep");

		Json::Item found = json.Find("level1");
		Json::Item l2 = found.Find("level2");
		Json::Item val = l2.Find("value");

		bool passed = (strcmp(val.GetString(), "deep") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json pretty print
class TestJsonPrettyPrint : public TestCase
{
public:
	TestJsonPrettyPrint() : TestCase("Json pretty print") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"key\": \"value\"}");

		String pretty = json.ToString(true);
		String compact = json.ToString(false);

		// Pretty should be longer due to formatting
		bool passed = (pretty.GetLength() >= compact.GetLength());

		mPassed = passed;
		return passed;
	}
};

// Test Json GetName
class TestJsonGetName : public TestCase
{
public:
	TestJsonGetName() : TestCase("Json GetName") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"myKey\": \"myValue\"}");

		Json::Item item = json.Find("myKey");
		const char* name = item.GetName();

		bool passed = (strcmp(name, "myKey") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json parse empty string
class TestJsonParseEmptyString : public TestCase
{
public:
	TestJsonParseEmptyString() : TestCase("Json parse empty string") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"empty\": \"\"}");

		Json::Item item = json.Find("empty");
		bool passed = item.IsString();
		passed = passed && (strcmp(item.GetString(), "") == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class JsonExtendedTest : public Test
{
public:
	JsonExtendedTest() : Test("Core::Json Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestJsonParseArrayOfObjects());
		AddTest(*new TestJsonParseDeeplyNested());
		AddTest(*new TestJsonParseEmptyArray());
		AddTest(*new TestJsonParseNegativeInt());
		AddTest(*new TestJsonParseNegativeDouble());
		AddTest(*new TestJsonParseScientificNotation());
		AddTest(*new TestJsonParseZero());
		AddTest(*new TestJsonParseEscapedString());
		AddTest(*new TestJsonParseUnicodeString());
		AddTest(*new TestJsonAddIntToArray());
		AddTest(*new TestJsonAddDoubleToArray());
		AddTest(*new TestJsonAddStringToArray());
		AddTest(*new TestJsonAddBoolToArray());
		AddTest(*new TestJsonAddObjectToArray());
		AddTest(*new TestJsonSetBool());
		AddTest(*new TestJsonSetString());
		AddTest(*new TestJsonFindNonExistent());
		AddTest(*new TestJsonNumberTypes());
		AddTest(*new TestJsonToString());
		AddTest(*new TestJsonParseLargeInt());
		AddTest(*new TestJsonParseMixedArray());
		AddTest(*new TestJsonNestedAdd());
		AddTest(*new TestJsonPrettyPrint());
		AddTest(*new TestJsonGetName());
		AddTest(*new TestJsonParseEmptyString());
	}
};

Test* GetJsonExtendedTest()
{
	static JsonExtendedTest test;
	return &test;
}
