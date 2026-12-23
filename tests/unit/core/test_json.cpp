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

// Test Json construction
class TestJsonConstruction : public TestCase
{
public:
	TestJsonConstruction() : TestCase("Json construction") {}

	bool Run() override
	{
		Json json;
		// Should be able to create empty json
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test Json Parse simple object
class TestJsonParseSimple : public TestCase
{
public:
	TestJsonParseSimple() : TestCase("Json parse simple object") {}

	bool Run() override
	{
		Json json;
		bool parseResult = json.Parse("{\"name\": \"test\", \"value\": 42}");

		bool passed = parseResult;

		mPassed = passed;
		return passed;
	}
};

// Test Json Find item
class TestJsonFind : public TestCase
{
public:
	TestJsonFind() : TestCase("Json Find item") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"name\": \"test\", \"value\": 42}");

		Json::Item nameItem = json.Find("name");
		Json::Item valueItem = json.Find("value");

		bool passed = !nameItem.IsNull();
		passed = passed && !valueItem.IsNull();

		mPassed = passed;
		return passed;
	}
};

// Test Json string value
class TestJsonStringValue : public TestCase
{
public:
	TestJsonStringValue() : TestCase("Json string value") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"name\": \"hello world\"}");

		Json::Item item = json.Find("name");
		bool passed = item.IsString();
		passed = passed && (strcmp(item.GetString(), "hello world") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json int value
class TestJsonIntValue : public TestCase
{
public:
	TestJsonIntValue() : TestCase("Json int value") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"count\": 123}");

		Json::Item item = json.Find("count");
		bool passed = item.IsInt();
		passed = passed && (item.GetInt() == 123);

		mPassed = passed;
		return passed;
	}
};

// Test Json double value
class TestJsonDoubleValue : public TestCase
{
public:
	TestJsonDoubleValue() : TestCase("Json double value") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"pi\": 3.14159}");

		Json::Item item = json.Find("pi");
		bool passed = item.IsNumber();
		passed = passed && (Math::AbsD(item.GetDouble() - 3.14159) < 0.0001);

		mPassed = passed;
		return passed;
	}
};

// Test Json bool value
class TestJsonBoolValue : public TestCase
{
public:
	TestJsonBoolValue() : TestCase("Json bool value") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"enabled\": true, \"disabled\": false}");

		Json::Item enabled = json.Find("enabled");
		Json::Item disabled = json.Find("disabled");

		bool passed = enabled.IsBool() && enabled.GetBool() == true;
		passed = passed && disabled.IsBool() && disabled.GetBool() == false;

		mPassed = passed;
		return passed;
	}
};

// Test Json null value
class TestJsonNullValue : public TestCase
{
public:
	TestJsonNullValue() : TestCase("Json null value") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"empty\": null}");

		Json::Item item = json.Find("empty");
		bool passed = item.IsNull();

		mPassed = passed;
		return passed;
	}
};

// Test Json nested object
class TestJsonNestedObject : public TestCase
{
public:
	TestJsonNestedObject() : TestCase("Json nested object") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"outer\": {\"inner\": \"value\"}}");

		Json::Item outer = json.Find("outer");
		bool passed = outer.IsObject();

		Json::Item inner = outer.Find("inner");
		passed = passed && !inner.IsNull();
		passed = passed && (strcmp(inner.GetString(), "value") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json array
class TestJsonArray : public TestCase
{
public:
	TestJsonArray() : TestCase("Json array") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"numbers\": [1, 2, 3, 4, 5]}");

		Json::Item arr = json.Find("numbers");
		bool passed = arr.IsArray();
		passed = passed && (arr.Size() == 5);
		passed = passed && (arr[0].GetInt() == 1);
		passed = passed && (arr[4].GetInt() == 5);

		mPassed = passed;
		return passed;
	}
};

// Test Json WriteToString
class TestJsonWriteToString : public TestCase
{
public:
	TestJsonWriteToString() : TestCase("Json WriteToString") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"key\": \"value\"}");

		String output;
		json.WriteToString(output, false);

		bool passed = output.Contains("key");
		passed = passed && output.Contains("value");

		mPassed = passed;
		return passed;
	}
};

// Test Json Clear
class TestJsonClear : public TestCase
{
public:
	TestJsonClear() : TestCase("Json Clear") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"key\": \"value\"}");

		Json::Item item = json.Find("key");
		bool hadKey = !item.IsNull();

		json.Clear();
		Json::Item afterClear = json.Find("key");

		bool passed = hadKey && afterClear.IsNull();

		mPassed = passed;
		return passed;
	}
};

// Test Json parse invalid
class TestJsonParseInvalid : public TestCase
{
public:
	TestJsonParseInvalid() : TestCase("Json parse invalid") {}

	bool Run() override
	{
		Json json;
		bool result = json.Parse("not valid json {{{");

		// Should return false for invalid json
		bool passed = !result;

		mPassed = passed;
		return passed;
	}
};

// Test Json parse empty
class TestJsonParseEmpty : public TestCase
{
public:
	TestJsonParseEmpty() : TestCase("Json parse empty object") {}

	bool Run() override
	{
		Json json;
		bool result = json.Parse("{}");

		bool passed = result;

		mPassed = passed;
		return passed;
	}
};

// Test Json GetRootItem
class TestJsonGetRootItem : public TestCase
{
public:
	TestJsonGetRootItem() : TestCase("Json GetRootItem") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"root\": true}");

		Json::Item root = json.GetRootItem();
		bool passed = root.IsObject();

		mPassed = passed;
		return passed;
	}
};

// Test Json AddObject
class TestJsonAddObject : public TestCase
{
public:
	TestJsonAddObject() : TestCase("Json AddObject") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		Json::Item obj = root.AddObject("newObject");

		bool passed = !obj.IsNull();

		// Verify we can find it
		Json::Item found = json.Find("newObject");
		passed = passed && !found.IsNull();

		mPassed = passed;
		return passed;
	}
};

// Test Json AddInt
class TestJsonAddInt : public TestCase
{
public:
	TestJsonAddInt() : TestCase("Json AddInt") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		root.AddInt("myInt", 42);

		Json::Item found = json.Find("myInt");
		bool passed = !found.IsNull();
		passed = passed && (found.GetInt() == 42);

		mPassed = passed;
		return passed;
	}
};

// Test Json AddDouble
class TestJsonAddDouble : public TestCase
{
public:
	TestJsonAddDouble() : TestCase("Json AddDouble") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		root.AddDouble("myDouble", 3.14);

		Json::Item found = json.Find("myDouble");
		bool passed = !found.IsNull();
		passed = passed && (Math::AbsD(found.GetDouble() - 3.14) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Json AddString
class TestJsonAddString : public TestCase
{
public:
	TestJsonAddString() : TestCase("Json AddString") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		root.AddString("myString", "hello");

		Json::Item found = json.Find("myString");
		bool passed = !found.IsNull();
		passed = passed && (strcmp(found.GetString(), "hello") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json AddBool
class TestJsonAddBool : public TestCase
{
public:
	TestJsonAddBool() : TestCase("Json AddBool") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		root.AddBool("myBool", true);

		Json::Item found = json.Find("myBool");
		bool passed = !found.IsNull();
		passed = passed && found.GetBool() == true;

		mPassed = passed;
		return passed;
	}
};

// Test Json AddArray
class TestJsonAddArray : public TestCase
{
public:
	TestJsonAddArray() : TestCase("Json AddArray") {}

	bool Run() override
	{
		Json json;
		json.Parse("{}");

		Json::Item root = json.GetRootItem();
		Json::Item arr = root.AddArray("myArray");

		bool passed = !arr.IsNull();

		Json::Item found = json.Find("myArray");
		passed = passed && found.IsArray();

		mPassed = passed;
		return passed;
	}
};

// Test Json copy constructor
class TestJsonCopy : public TestCase
{
public:
	TestJsonCopy() : TestCase("Json copy constructor") {}

	bool Run() override
	{
		Json json1;
		json1.Parse("{\"key\": \"value\"}");

		Json json2(json1);

		Json::Item item = json2.Find("key");
		bool passed = !item.IsNull();
		passed = passed && (strcmp(item.GetString(), "value") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Json assignment operator
class TestJsonAssignment : public TestCase
{
public:
	TestJsonAssignment() : TestCase("Json assignment operator") {}

	bool Run() override
	{
		Json json1;
		json1.Parse("{\"original\": true}");

		Json json2;
		json2 = json1;

		Json::Item item = json2.Find("original");
		bool passed = !item.IsNull();
		passed = passed && item.GetBool() == true;

		mPassed = passed;
		return passed;
	}
};

// Test Json SetInt
class TestJsonSetInt : public TestCase
{
public:
	TestJsonSetInt() : TestCase("Json SetInt") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"count\": 10}");

		Json::Item item = json.Find("count");
		item.SetInt(20);

		bool passed = (item.GetInt() == 20);

		mPassed = passed;
		return passed;
	}
};

// Test Json SetDouble
class TestJsonSetDouble : public TestCase
{
public:
	TestJsonSetDouble() : TestCase("Json SetDouble") {}

	bool Run() override
	{
		Json json;
		json.Parse("{\"value\": 1.0}");

		Json::Item item = json.Find("value");
		item.SetDouble(2.5);

		bool passed = (Math::AbsD(item.GetDouble() - 2.5) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class JsonTest : public Test
{
public:
	JsonTest() : Test("Core::Json Tests") {}

	void Setup() override
	{
		AddTest(*new TestJsonConstruction());
		AddTest(*new TestJsonParseSimple());
		AddTest(*new TestJsonFind());
		AddTest(*new TestJsonStringValue());
		AddTest(*new TestJsonIntValue());
		AddTest(*new TestJsonDoubleValue());
		AddTest(*new TestJsonBoolValue());
		AddTest(*new TestJsonNullValue());
		AddTest(*new TestJsonNestedObject());
		AddTest(*new TestJsonArray());
		AddTest(*new TestJsonWriteToString());
		AddTest(*new TestJsonClear());
		AddTest(*new TestJsonParseInvalid());
		AddTest(*new TestJsonParseEmpty());
		AddTest(*new TestJsonGetRootItem());
		AddTest(*new TestJsonAddObject());
		AddTest(*new TestJsonAddInt());
		AddTest(*new TestJsonAddDouble());
		AddTest(*new TestJsonAddString());
		AddTest(*new TestJsonAddBool());
		AddTest(*new TestJsonAddArray());
		AddTest(*new TestJsonCopy());
		AddTest(*new TestJsonAssignment());
		AddTest(*new TestJsonSetInt());
		AddTest(*new TestJsonSetDouble());
	}
};

Test* GetJsonTest()
{
	static JsonTest test;
	return &test;
}
