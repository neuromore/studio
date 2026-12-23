/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Array operations and edge case tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Array.h>
#include <Engine/Core/String.h>

using namespace Core;

// Test array with many elements
class TestArrayManyElements : public TestCase
{
public:
	TestArrayManyElements() : TestCase("Array many elements") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 1000; i++)
			arr.Add(i);

		bool passed = (arr.Size() == 1000);
		passed = passed && (arr[0] == 0);
		passed = passed && (arr[999] == 999);

		mPassed = passed;
		return passed;
	}
};

// Test array resize larger
class TestArrayResizeLarger : public TestCase
{
public:
	TestArrayResizeLarger() : TestCase("Array resize larger") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);
		arr.Add(3);

		arr.Resize(10);

		bool passed = (arr.Size() == 10);
		passed = passed && (arr[0] == 1);
		passed = passed && (arr[1] == 2);
		passed = passed && (arr[2] == 3);

		mPassed = passed;
		return passed;
	}
};

// Test array resize smaller
class TestArrayResizeSmaller : public TestCase
{
public:
	TestArrayResizeSmaller() : TestCase("Array resize smaller") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 10; i++)
			arr.Add(i);

		arr.Resize(5);

		bool passed = (arr.Size() == 5);
		passed = passed && (arr[4] == 4);

		mPassed = passed;
		return passed;
	}
};

// Test array find
class TestArrayFind : public TestCase
{
public:
	TestArrayFind() : TestCase("Array find") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(10);
		arr.Add(20);
		arr.Add(30);
		arr.Add(40);
		arr.Add(50);

		uint32 idx = arr.Find(30);
		bool passed = (idx == 2);

		idx = arr.Find(999);
		passed = passed && (idx == CORE_INVALIDINDEX32);

		mPassed = passed;
		return passed;
	}
};

// Test array contains
class TestArrayContains : public TestCase
{
public:
	TestArrayContains() : TestCase("Array contains") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);
		arr.Add(3);

		bool passed = arr.Contains(2);
		passed = passed && !arr.Contains(99);

		mPassed = passed;
		return passed;
	}
};

// Test array remove
class TestArrayRemoveElement : public TestCase
{
public:
	TestArrayRemoveElement() : TestCase("Array remove element") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);
		arr.Add(3);
		arr.Add(4);
		arr.Add(5);

		arr.Remove(2);  // Remove index 2 (value 3)

		bool passed = (arr.Size() == 4);
		passed = passed && (arr[2] == 4);
		passed = passed && !arr.Contains(3);

		mPassed = passed;
		return passed;
	}
};

// Test array insert
class TestArrayInsert : public TestCase
{
public:
	TestArrayInsert() : TestCase("Array insert") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);
		arr.Add(4);
		arr.Add(5);

		arr.Insert(2, 3);  // Insert 3 at index 2

		bool passed = (arr.Size() == 5);
		passed = passed && (arr[2] == 3);
		passed = passed && (arr[3] == 4);

		mPassed = passed;
		return passed;
	}
};

// Test array copy constructor
class TestArrayCopy : public TestCase
{
public:
	TestArrayCopy() : TestCase("Array copy") {}

	bool Run() override
	{
		Array<int> arr1;
		arr1.Add(1);
		arr1.Add(2);
		arr1.Add(3);

		Array<int> arr2(arr1);

		bool passed = (arr2.Size() == 3);
		passed = passed && (arr2[0] == 1);
		passed = passed && (arr2[2] == 3);

		// Modify arr1, arr2 should be unchanged
		arr1[0] = 999;
		passed = passed && (arr2[0] == 1);

		mPassed = passed;
		return passed;
	}
};

// Test array assignment
class TestArrayAssignment : public TestCase
{
public:
	TestArrayAssignment() : TestCase("Array assignment") {}

	bool Run() override
	{
		Array<int> arr1;
		arr1.Add(1);
		arr1.Add(2);
		arr1.Add(3);

		Array<int> arr2;
		arr2 = arr1;

		bool passed = (arr2.Size() == 3);
		passed = passed && (arr2[1] == 2);

		mPassed = passed;
		return passed;
	}
};

// Test array clear
class TestArrayClearAll : public TestCase
{
public:
	TestArrayClearAll() : TestCase("Array clear") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 100; i++)
			arr.Add(i);

		arr.Clear();

		bool passed = (arr.Size() == 0);
		passed = passed && arr.IsEmpty();

		mPassed = passed;
		return passed;
	}
};

// Test array with strings
class TestArrayStrings : public TestCase
{
public:
	TestArrayStrings() : TestCase("Array of strings") {}

	bool Run() override
	{
		Array<String> arr;
		arr.Add("Hello");
		arr.Add("World");
		arr.Add("Test");

		bool passed = (arr.Size() == 3);
		passed = passed && arr[0].IsEqual("Hello");
		passed = passed && arr[2].IsEqual("Test");

		mPassed = passed;
		return passed;
	}
};

// Test array GetFirst/GetLast
class TestArrayFirstLast : public TestCase
{
public:
	TestArrayFirstLast() : TestCase("Array first/last") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(10);
		arr.Add(20);
		arr.Add(30);

		bool passed = (arr.GetFirst() == 10);
		passed = passed && (arr.GetLast() == 30);

		mPassed = passed;
		return passed;
	}
};

// Test array swap
class TestArraySwap : public TestCase
{
public:
	TestArraySwap() : TestCase("Array swap elements") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);
		arr.Add(3);

		arr.Swap(0, 2);

		bool passed = (arr[0] == 3);
		passed = passed && (arr[2] == 1);
		passed = passed && (arr[1] == 2);

		mPassed = passed;
		return passed;
	}
};

// Test array reserve
class TestArrayReserve : public TestCase
{
public:
	TestArrayReserve() : TestCase("Array reserve") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Reserve(100);

		bool passed = (arr.Size() == 0);  // Size should still be 0

		for (int i = 0; i < 50; i++)
			arr.Add(i);

		passed = passed && (arr.Size() == 50);

		mPassed = passed;
		return passed;
	}
};

// Test array shrink
class TestArrayShrink : public TestCase
{
public:
	TestArrayShrink() : TestCase("Array shrink") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Reserve(1000);

		for (int i = 0; i < 10; i++)
			arr.Add(i);

		arr.Shrink();

		bool passed = (arr.Size() == 10);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ArrayOperationsTest : public Test
{
public:
	ArrayOperationsTest() : Test("Core::Array Operations") {}

	void Setup() override
	{
		AddTest(*new TestArrayManyElements());
		AddTest(*new TestArrayResizeLarger());
		AddTest(*new TestArrayResizeSmaller());
		AddTest(*new TestArrayFind());
		AddTest(*new TestArrayContains());
		AddTest(*new TestArrayRemoveElement());
		AddTest(*new TestArrayInsert());
		AddTest(*new TestArrayCopy());
		AddTest(*new TestArrayAssignment());
		AddTest(*new TestArrayClearAll());
		AddTest(*new TestArrayStrings());
		AddTest(*new TestArrayFirstLast());
		AddTest(*new TestArraySwap());
		AddTest(*new TestArrayReserve());
		AddTest(*new TestArrayShrink());
	}
};

Test* GetArrayOperationsTest()
{
	static ArrayOperationsTest test;
	return &test;
}
