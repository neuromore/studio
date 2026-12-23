/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Array capacity tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Array.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test array reserve
class TestArrayReserve : public TestCase
{
public:
	TestArrayReserve() : TestCase("Array reserve") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Reserve(100);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test array resize
class TestArrayResize : public TestCase
{
public:
	TestArrayResize() : TestCase("Array resize") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Resize(50);
		bool passed = (arr.Size() == 50);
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
		arr.Resize(100);
		arr.Resize(10);
		bool passed = (arr.Size() == 10);
		mPassed = passed;
		return passed;
	}
};

// Test array clear
class TestArrayClear : public TestCase
{
public:
	TestArrayClear() : TestCase("Array clear") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 10; i++)
			arr.Add(i);
		arr.Clear();
		bool passed = (arr.Size() == 0);
		mPassed = passed;
		return passed;
	}
};

// Test array is empty
class TestArrayIsEmpty : public TestCase
{
public:
	TestArrayIsEmpty() : TestCase("Array is empty") {}

	bool Run() override
	{
		Array<int> arr;
		bool passed = arr.IsEmpty();
		mPassed = passed;
		return passed;
	}
};

// Test array is not empty
class TestArrayIsNotEmpty : public TestCase
{
public:
	TestArrayIsNotEmpty() : TestCase("Array is not empty") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		bool passed = !arr.IsEmpty();
		mPassed = passed;
		return passed;
	}
};

// Test array first element
class TestArrayFirst : public TestCase
{
public:
	TestArrayFirst() : TestCase("Array first") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(5);
		arr.Add(10);
		arr.Add(15);
		bool passed = (arr.GetFirst() == 5);
		mPassed = passed;
		return passed;
	}
};

// Test array last element
class TestArrayLast : public TestCase
{
public:
	TestArrayLast() : TestCase("Array last") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(5);
		arr.Add(10);
		arr.Add(15);
		bool passed = (arr.GetLast() == 15);
		mPassed = passed;
		return passed;
	}
};

// Test array index access
class TestArrayIndexAccess : public TestCase
{
public:
	TestArrayIndexAccess() : TestCase("Array index access") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 5; i++)
			arr.Add(i * 10);
		bool passed = (arr[2] == 20);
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
		arr.Add(5);
		arr.Add(10);
		arr.Add(15);
		uint32 idx = arr.Find(10);
		bool passed = (idx == 1);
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
		arr.Add(5);
		arr.Add(10);
		arr.Add(15);
		bool passed = arr.Contains(10);
		mPassed = passed;
		return passed;
	}
};

// Test array not contains
class TestArrayNotContains : public TestCase
{
public:
	TestArrayNotContains() : TestCase("Array not contains") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(5);
		arr.Add(10);
		arr.Add(15);
		bool passed = !arr.Contains(20);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class ArrayCapacityTest : public Test
{
public:
	ArrayCapacityTest() : Test("Core::Array Capacity") {}

	void Setup() override
	{
		AddTest(*new TestArrayReserve());
		AddTest(*new TestArrayResize());
		AddTest(*new TestArrayShrink());
		AddTest(*new TestArrayClear());
		AddTest(*new TestArrayIsEmpty());
		AddTest(*new TestArrayIsNotEmpty());
		AddTest(*new TestArrayFirst());
		AddTest(*new TestArrayLast());
		AddTest(*new TestArrayIndexAccess());
		AddTest(*new TestArrayFind());
		AddTest(*new TestArrayContains());
		AddTest(*new TestArrayNotContains());
	}
};

Test* GetArrayCapacityTest()
{
	static ArrayCapacityTest test;
	return &test;
}
