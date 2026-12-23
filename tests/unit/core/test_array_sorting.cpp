/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Array sorting tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Array.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test array sort ascending
class TestArraySortAsc : public TestCase
{
public:
	TestArraySortAsc() : TestCase("Array sort ascending") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(5);
		arr.Add(2);
		arr.Add(8);
		arr.Add(1);
		arr.Add(9);

		arr.Sort();

		bool passed = (arr[0] <= arr[1] && arr[1] <= arr[2] && arr[2] <= arr[3] && arr[3] <= arr[4]);
		mPassed = passed;
		return passed;
	}
};

// Test array sort empty
class TestArraySortEmpty : public TestCase
{
public:
	TestArraySortEmpty() : TestCase("Array sort empty") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Sort();

		bool passed = (arr.Size() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test array sort single
class TestArraySortSingle : public TestCase
{
public:
	TestArraySortSingle() : TestCase("Array sort single") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(42);
		arr.Sort();

		bool passed = (arr.Size() == 1 && arr[0] == 42);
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

		uint32 idx = arr.Find(20);
		bool passed = (idx == 1);
		mPassed = passed;
		return passed;
	}
};

// Test array find not found
class TestArrayFindNotFound : public TestCase
{
public:
	TestArrayFindNotFound() : TestCase("Array find not found") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(10);
		arr.Add(20);
		arr.Add(30);

		uint32 idx = arr.Find(99);
		bool passed = (idx == CORE_INVALIDINDEX32);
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

// Test array remove by value
class TestArrayRemoveByValue : public TestCase
{
public:
	TestArrayRemoveByValue() : TestCase("Array remove by value") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);
		arr.Add(3);

		bool removed = arr.RemoveByValue(2);

		bool passed = removed && (arr.Size() == 2);
		passed = passed && !arr.Contains(2);
		mPassed = passed;
		return passed;
	}
};

// Test array remove first
class TestArrayRemoveFirst : public TestCase
{
public:
	TestArrayRemoveFirst() : TestCase("Array remove first") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);
		arr.Add(3);

		arr.RemoveFirst();

		bool passed = (arr.Size() == 2);
		passed = passed && (arr[0] == 2);
		mPassed = passed;
		return passed;
	}
};

// Test array get first
class TestArrayGetFirst : public TestCase
{
public:
	TestArrayGetFirst() : TestCase("Array get first") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(10);
		arr.Add(20);
		arr.Add(30);

		bool passed = (arr.GetFirst() == 10);
		mPassed = passed;
		return passed;
	}
};

// Test array get last
class TestArrayGetLast : public TestCase
{
public:
	TestArrayGetLast() : TestCase("Array get last") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(10);
		arr.Add(20);
		arr.Add(30);

		bool passed = (arr.GetLast() == 30);
		mPassed = passed;
		return passed;
	}
};

// Test array is sorted
class TestArrayIsSorted : public TestCase
{
public:
	TestArrayIsSorted() : TestCase("Array is sorted") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(3);
		arr.Add(1);
		arr.Add(2);

		arr.Sort();

		bool passed = true;
		for (uint32 i = 1; i < arr.Size() && passed; i++)
		{
			if (arr[i] < arr[i - 1])
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test array sort large
class TestArraySortLarge : public TestCase
{
public:
	TestArraySortLarge() : TestCase("Array sort large") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 100; i >= 0; i--)
			arr.Add(i);

		arr.Sort();

		bool passed = (arr[0] == 0 && arr[100] == 100);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class ArraySortingTest : public Test
{
public:
	ArraySortingTest() : Test("Core::Array Sorting") {}

	void Setup() override
	{
		AddTest(*new TestArraySortAsc());
		AddTest(*new TestArraySortEmpty());
		AddTest(*new TestArraySortSingle());
		AddTest(*new TestArrayFind());
		AddTest(*new TestArrayFindNotFound());
		AddTest(*new TestArrayContains());
		AddTest(*new TestArrayRemoveByValue());
		AddTest(*new TestArrayRemoveFirst());
		AddTest(*new TestArrayGetFirst());
		AddTest(*new TestArrayGetLast());
		AddTest(*new TestArrayIsSorted());
		AddTest(*new TestArraySortLarge());
	}
};

Test* GetArraySortingTest()
{
	static ArraySortingTest test;
	return &test;
}
