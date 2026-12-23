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

// Note: This test file uses Array<double> to avoid the delegation cycle
// warning in Array.h when using Array<int> with size constructor

#include <Engine/Core/Test.h>
#include <Engine/Core/String.h>

using namespace Core;

// Test Array copy constructor using String array
class TestArrayCopyConstructor : public TestCase
{
public:
	TestArrayCopyConstructor() : TestCase("Array copy constructor") {}

	bool Run() override
	{
		Array<String> original;
		original.Add("a");
		original.Add("b");
		original.Add("c");

		Array<String> copy(original);

		bool passed = (copy.Size() == 3);
		passed = passed && copy[0].IsEqual("a");
		passed = passed && copy[1].IsEqual("b");
		passed = passed && copy[2].IsEqual("c");

		mPassed = passed;
		return passed;
	}
};

// Test Array GetFirst and GetLast
class TestArrayFirstLast : public TestCase
{
public:
	TestArrayFirstLast() : TestCase("Array GetFirst and GetLast") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("first");
		arr.Add("middle");
		arr.Add("last");

		bool passed = arr.GetFirst().IsEqual("first");
		passed = passed && arr.GetLast().IsEqual("last");

		mPassed = passed;
		return passed;
	}
};

// Test Array Insert
class TestArrayInsert : public TestCase
{
public:
	TestArrayInsert() : TestCase("Array Insert") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("a");
		arr.Add("c");
		arr.Insert(1, "b");  // Insert "b" at index 1

		bool passed = (arr.Size() == 3);
		passed = passed && arr[0].IsEqual("a");
		passed = passed && arr[1].IsEqual("b");
		passed = passed && arr[2].IsEqual("c");

		mPassed = passed;
		return passed;
	}
};

// Test Array Find
class TestArrayFind : public TestCase
{
public:
	TestArrayFind() : TestCase("Array Find") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("hello");
		arr.Add("world");
		arr.Add("test");

		bool passed = (arr.Find("world") == 1);
		passed = passed && (arr.Find("test") == 2);
		passed = passed && (arr.Find("xyz") == CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test Array Contains
class TestArrayContains : public TestCase
{
public:
	TestArrayContains() : TestCase("Array Contains") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("hello");
		arr.Add("world");
		arr.Add("test");

		bool passed = arr.Contains("world");
		passed = passed && arr.Contains("hello");
		passed = passed && !arr.Contains("xyz");

		mPassed = passed;
		return passed;
	}
};

// Test Array RemoveByValue
class TestArrayRemoveByValue : public TestCase
{
public:
	TestArrayRemoveByValue() : TestCase("Array RemoveByValue") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("a");
		arr.Add("b");
		arr.Add("c");

		bool removed = arr.RemoveByValue("b");

		bool passed = removed;
		passed = passed && (arr.Size() == 2);
		passed = passed && !arr.Contains("b");

		// Try to remove non-existent value
		removed = arr.RemoveByValue("xyz");
		passed = passed && !removed;

		mPassed = passed;
		return passed;
	}
};

// Test Array RemoveFirst and RemoveLast
class TestArrayRemoveFirstLast : public TestCase
{
public:
	TestArrayRemoveFirstLast() : TestCase("Array RemoveFirst and RemoveLast") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("a");
		arr.Add("b");
		arr.Add("c");
		arr.Add("d");

		arr.RemoveFirst();
		bool passed = (arr.Size() == 3);
		passed = passed && arr[0].IsEqual("b");

		arr.RemoveLast();
		passed = passed && (arr.Size() == 2);
		passed = passed && arr.GetLast().IsEqual("c");

		mPassed = passed;
		return passed;
	}
};

// Test Array Clear
class TestArrayClear : public TestCase
{
public:
	TestArrayClear() : TestCase("Array Clear") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("a");
		arr.Add("b");
		arr.Add("c");

		arr.Clear();

		bool passed = arr.IsEmpty();
		passed = passed && (arr.Size() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test Array Resize
class TestArrayResize : public TestCase
{
public:
	TestArrayResize() : TestCase("Array Resize") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("a");
		arr.Add("b");

		arr.Resize(5);
		bool passed = (arr.Size() == 5);

		arr.Resize(3);
		passed = passed && (arr.Size() == 3);

		mPassed = passed;
		return passed;
	}
};

// Test Array Reserve
class TestArrayReserve : public TestCase
{
public:
	TestArrayReserve() : TestCase("Array Reserve") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Reserve(100);

		bool passed = (arr.GetMaxSize() >= 100);
		passed = passed && (arr.Size() == 0);

		arr.Add("test");
		passed = passed && (arr.Size() == 1);
		passed = passed && (arr.GetMaxSize() >= 100);

		mPassed = passed;
		return passed;
	}
};

// Test Array Set
class TestArraySet : public TestCase
{
public:
	TestArraySet() : TestCase("Array Set") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("a");
		arr.Add("b");
		arr.Add("c");

		arr.Set(1, "replaced");

		bool passed = arr[1].IsEqual("replaced");

		mPassed = passed;
		return passed;
	}
};

// Test Array SetAll
class TestArraySetAll : public TestCase
{
public:
	TestArraySetAll() : TestCase("Array SetAll") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("a");
		arr.Add("b");
		arr.Add("c");

		arr.SetAll("same");

		bool passed = arr[0].IsEqual("same");
		passed = passed && arr[1].IsEqual("same");
		passed = passed && arr[2].IsEqual("same");

		mPassed = passed;
		return passed;
	}
};

// Test Array Swap
class TestArraySwap : public TestCase
{
public:
	TestArraySwap() : TestCase("Array Swap") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("first");
		arr.Add("middle");
		arr.Add("last");

		arr.Swap(0, 2);

		bool passed = arr[0].IsEqual("last");
		passed = passed && arr[2].IsEqual("first");

		mPassed = passed;
		return passed;
	}
};

// Test Array IsValidIndex
class TestArrayIsValidIndex : public TestCase
{
public:
	TestArrayIsValidIndex() : TestCase("Array IsValidIndex") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("a");
		arr.Add("b");
		arr.Add("c");

		bool passed = arr.IsValidIndex(0);
		passed = passed && arr.IsValidIndex(2);
		passed = passed && !arr.IsValidIndex(3);
		passed = passed && !arr.IsValidIndex(100);

		mPassed = passed;
		return passed;
	}
};

// Test Array operator+=
class TestArrayOperatorPlusEquals : public TestCase
{
public:
	TestArrayOperatorPlusEquals() : TestCase("Array operator+=") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("a");
		arr += "b";
		arr += "c";

		bool passed = (arr.Size() == 3);
		passed = passed && arr[2].IsEqual("c");

		Array<String> arr2;
		arr2.Add("d");
		arr2.Add("e");

		arr += arr2;

		passed = passed && (arr.Size() == 5);
		passed = passed && arr[4].IsEqual("e");

		mPassed = passed;
		return passed;
	}
};

// Test Array operator==
class TestArrayOperatorEquals : public TestCase
{
public:
	TestArrayOperatorEquals() : TestCase("Array operator==") {}

	bool Run() override
	{
		Array<String> arr1;
		arr1.Add("a");
		arr1.Add("b");
		arr1.Add("c");

		Array<String> arr2;
		arr2.Add("a");
		arr2.Add("b");
		arr2.Add("c");

		Array<String> arr3;
		arr3.Add("a");
		arr3.Add("b");

		bool passed = (arr1 == arr2);
		passed = passed && !(arr1 == arr3);

		mPassed = passed;
		return passed;
	}
};

// Test Array copy assignment
class TestArrayCopyAssignment : public TestCase
{
public:
	TestArrayCopyAssignment() : TestCase("Array copy assignment") {}

	bool Run() override
	{
		Array<String> original;
		original.Add("x");
		original.Add("y");
		original.Add("z");

		Array<String> copy;
		copy = original;

		bool passed = (copy.Size() == 3);
		passed = passed && copy[0].IsEqual("x");
		passed = passed && copy[2].IsEqual("z");

		// Verify they are independent
		original[0] = "changed";
		passed = passed && copy[0].IsEqual("x");

		mPassed = passed;
		return passed;
	}
};

// Test Array AddEmpty
class TestArrayAddEmpty : public TestCase
{
public:
	TestArrayAddEmpty() : TestCase("Array AddEmpty") {}

	bool Run() override
	{
		Array<String> arr;
		String& ref = arr.AddEmpty();
		ref = "added";

		bool passed = (arr.Size() == 1);
		passed = passed && arr[0].IsEqual("added");

		mPassed = passed;
		return passed;
	}
};

// Test Array with multiple elements
class TestArrayMultipleElements : public TestCase
{
public:
	TestArrayMultipleElements() : TestCase("Array multiple elements") {}

	bool Run() override
	{
		Array<String> arr;
		for (int i = 0; i < 100; i++)
		{
			String s;
			s.FromInt(i);
			arr.Add(s);
		}

		bool passed = (arr.Size() == 100);
		passed = passed && arr[0].IsEqual("0");
		passed = passed && arr[50].IsEqual("50");
		passed = passed && arr[99].IsEqual("99");

		mPassed = passed;
		return passed;
	}
};

// Test Array Remove range
class TestArrayRemoveRange : public TestCase
{
public:
	TestArrayRemoveRange() : TestCase("Array Remove range") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("a");
		arr.Add("b");
		arr.Add("c");
		arr.Add("d");
		arr.Add("e");

		arr.Remove(1, 2);  // Remove 2 elements starting at index 1

		bool passed = (arr.Size() == 3);
		passed = passed && arr[0].IsEqual("a");
		passed = passed && arr[1].IsEqual("d");
		passed = passed && arr[2].IsEqual("e");

		mPassed = passed;
		return passed;
	}
};

// Test Array GetPtr
class TestArrayGetPtr : public TestCase
{
public:
	TestArrayGetPtr() : TestCase("Array GetPtr") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("hello");
		arr.Add("world");

		String* ptr = arr.GetPtr();

		bool passed = (ptr != nullptr);
		passed = passed && ptr[0].IsEqual("hello");
		passed = passed && ptr[1].IsEqual("world");

		mPassed = passed;
		return passed;
	}
};

// Test Array empty
class TestArrayEmpty : public TestCase
{
public:
	TestArrayEmpty() : TestCase("Array empty") {}

	bool Run() override
	{
		Array<String> arr;

		bool passed = arr.IsEmpty();
		passed = passed && (arr.Size() == 0);

		arr.Add("test");
		passed = passed && !arr.IsEmpty();

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ArrayExtendedTest : public Test
{
public:
	ArrayExtendedTest() : Test("Core::Array Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestArrayCopyConstructor());
		AddTest(*new TestArrayFirstLast());
		AddTest(*new TestArrayInsert());
		AddTest(*new TestArrayFind());
		AddTest(*new TestArrayContains());
		AddTest(*new TestArrayRemoveByValue());
		AddTest(*new TestArrayRemoveFirstLast());
		AddTest(*new TestArrayClear());
		AddTest(*new TestArrayResize());
		AddTest(*new TestArrayReserve());
		AddTest(*new TestArraySet());
		AddTest(*new TestArraySetAll());
		AddTest(*new TestArraySwap());
		AddTest(*new TestArrayIsValidIndex());
		AddTest(*new TestArrayOperatorPlusEquals());
		AddTest(*new TestArrayOperatorEquals());
		AddTest(*new TestArrayCopyAssignment());
		AddTest(*new TestArrayAddEmpty());
		AddTest(*new TestArrayMultipleElements());
		AddTest(*new TestArrayRemoveRange());
		AddTest(*new TestArrayGetPtr());
		AddTest(*new TestArrayEmpty());
	}
};

Test* GetArrayExtendedTest()
{
	static ArrayExtendedTest test;
	return &test;
}
