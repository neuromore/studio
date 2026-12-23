/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Array iteration tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Array.h>

using namespace Core;

// Test array for loop
class TestArrayForLoop : public TestCase
{
public:
	TestArrayForLoop() : TestCase("Array for loop") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 10; i++)
			arr.Add(i);

		int sum = 0;
		for (uint32 i = 0; i < arr.Size(); i++)
			sum += arr[i];

		bool passed = (sum == 45);  // 0+1+2+...+9 = 45
		mPassed = passed;
		return passed;
	}
};

// Test array size during iteration
class TestArraySizeDuringIteration : public TestCase
{
public:
	TestArraySizeDuringIteration() : TestCase("Array size during iteration") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 5; i++)
			arr.Add(i);

		bool passed = true;
		for (uint32 i = 0; i < arr.Size(); i++)
		{
			if (arr.Size() != 5)
				passed = false;
		}
		mPassed = passed;
		return passed;
	}
};

// Test array index access sequential
class TestArrayIndexSequential : public TestCase
{
public:
	TestArrayIndexSequential() : TestCase("Array index sequential") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 5; i++)
			arr.Add(i * 2);

		bool passed = (arr[0] == 0 && arr[1] == 2 && arr[2] == 4);
		mPassed = passed;
		return passed;
	}
};

// Test array reverse iteration
class TestArrayReverseIteration : public TestCase
{
public:
	TestArrayReverseIteration() : TestCase("Array reverse iteration") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 5; i++)
			arr.Add(i);

		int last = arr[arr.Size() - 1];
		bool passed = (last == 4);
		mPassed = passed;
		return passed;
	}
};

// Test array empty iteration
class TestArrayEmptyIteration : public TestCase
{
public:
	TestArrayEmptyIteration() : TestCase("Array empty iteration") {}

	bool Run() override
	{
		Array<int> arr;
		int count = 0;
		for (uint32 i = 0; i < arr.Size(); i++)
			count++;

		bool passed = (count == 0);
		mPassed = passed;
		return passed;
	}
};

// Test array single element
class TestArraySingleElement : public TestCase
{
public:
	TestArraySingleElement() : TestCase("Array single element") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(42);

		int sum = 0;
		for (uint32 i = 0; i < arr.Size(); i++)
			sum += arr[i];

		bool passed = (sum == 42);
		mPassed = passed;
		return passed;
	}
};

// Test array modify during iteration
class TestArrayModifyElement : public TestCase
{
public:
	TestArrayModifyElement() : TestCase("Array modify element") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 5; i++)
			arr.Add(i);

		for (uint32 i = 0; i < arr.Size(); i++)
			arr[i] *= 2;

		bool passed = (arr[2] == 4);  // 2 * 2 = 4
		mPassed = passed;
		return passed;
	}
};

// Test array first and last
class TestArrayFirstAndLast : public TestCase
{
public:
	TestArrayFirstAndLast() : TestCase("Array first and last") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(10);
		arr.Add(20);
		arr.Add(30);

		bool passed = (arr.GetFirst() == 10 && arr.GetLast() == 30);
		mPassed = passed;
		return passed;
	}
};

// Test array sum all elements
class TestArraySumAll : public TestCase
{
public:
	TestArraySumAll() : TestCase("Array sum all") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);
		arr.Add(3);
		arr.Add(4);
		arr.Add(5);

		int sum = 0;
		for (uint32 i = 0; i < arr.Size(); i++)
			sum += arr[i];

		bool passed = (sum == 15);
		mPassed = passed;
		return passed;
	}
};

// Test array find max
class TestArrayFindMax : public TestCase
{
public:
	TestArrayFindMax() : TestCase("Array find max") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(5);
		arr.Add(2);
		arr.Add(8);
		arr.Add(1);
		arr.Add(6);

		int maxVal = arr[0];
		for (uint32 i = 1; i < arr.Size(); i++)
		{
			if (arr[i] > maxVal)
				maxVal = arr[i];
		}

		bool passed = (maxVal == 8);
		mPassed = passed;
		return passed;
	}
};

// Test array find min
class TestArrayFindMin : public TestCase
{
public:
	TestArrayFindMin() : TestCase("Array find min") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(5);
		arr.Add(2);
		arr.Add(8);
		arr.Add(1);
		arr.Add(6);

		int minVal = arr[0];
		for (uint32 i = 1; i < arr.Size(); i++)
		{
			if (arr[i] < minVal)
				minVal = arr[i];
		}

		bool passed = (minVal == 1);
		mPassed = passed;
		return passed;
	}
};

// Test array count elements
class TestArrayCountElements : public TestCase
{
public:
	TestArrayCountElements() : TestCase("Array count elements") {}

	bool Run() override
	{
		Array<int> arr;
		for (int i = 0; i < 100; i++)
			arr.Add(i);

		uint32 count = 0;
		for (uint32 i = 0; i < arr.Size(); i++)
			count++;

		bool passed = (count == 100);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class ArrayIterationTest : public Test
{
public:
	ArrayIterationTest() : Test("Core::Array Iteration") {}

	void Setup() override
	{
		AddTest(*new TestArrayForLoop());
		AddTest(*new TestArraySizeDuringIteration());
		AddTest(*new TestArrayIndexSequential());
		AddTest(*new TestArrayReverseIteration());
		AddTest(*new TestArrayEmptyIteration());
		AddTest(*new TestArraySingleElement());
		AddTest(*new TestArrayModifyElement());
		AddTest(*new TestArrayFirstAndLast());
		AddTest(*new TestArraySumAll());
		AddTest(*new TestArrayFindMax());
		AddTest(*new TestArrayFindMin());
		AddTest(*new TestArrayCountElements());
	}
};

Test* GetArrayIterationTest()
{
	static ArrayIterationTest test;
	return &test;
}
