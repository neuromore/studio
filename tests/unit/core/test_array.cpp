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

// include required headers
#include <Engine/Core/Test.h>
#include <Engine/Core/Array.h>
#include <cmath>

using namespace Core;

// Test Array construction and basic operations
class TestArrayConstruction : public TestCase
{
public:
	TestArrayConstruction() : TestCase("Array construction") {}

	bool Run() override
	{
		Array<int> arr;

		if (!arr.IsEmpty())
		{
			mPassed = false;
			return false;
		}

		if (arr.Size() != 0)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Array Add
class TestArrayAdd : public TestCase
{
public:
	TestArrayAdd() : TestCase("Array Add") {}

	bool Run() override
	{
		Array<int> arr;

		arr.Add(1);
		arr.Add(2);
		arr.Add(3);

		if (arr.Size() != 3)
		{
			mPassed = false;
			return false;
		}

		if (arr[0] != 1 || arr[1] != 2 || arr[2] != 3)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Array Remove
class TestArrayRemove : public TestCase
{
public:
	TestArrayRemove() : TestCase("Array Remove") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);
		arr.Add(3);

		arr.Remove(1); // Remove element at index 1 (value 2)

		if (arr.Size() != 2)
		{
			mPassed = false;
			return false;
		}

		if (arr[0] != 1 || arr[1] != 3)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Array Clear
class TestArrayClear : public TestCase
{
public:
	TestArrayClear() : TestCase("Array Clear") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);
		arr.Add(3);

		arr.Clear();

		if (!arr.IsEmpty())
		{
			mPassed = false;
			return false;
		}

		if (arr.Size() != 0)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Array Find and Contains
class TestArrayFindContains : public TestCase
{
public:
	TestArrayFindContains() : TestCase("Array Find and Contains") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(10);
		arr.Add(20);
		arr.Add(30);

		// Test Find
		uint32 index = arr.Find(20);
		if (index != 1)
		{
			mPassed = false;
			return false;
		}

		// Test Contains
		if (!arr.Contains(30))
		{
			mPassed = false;
			return false;
		}

		if (arr.Contains(40))
		{
			mPassed = false;
			return false;
		}

		// Test Find non-existent
		if (arr.Find(999) != CORE_INVALIDINDEX32)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Array Resize
class TestArrayResize : public TestCase
{
public:
	TestArrayResize() : TestCase("Array Resize") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(1);
		arr.Add(2);

		arr.Resize(5);

		if (arr.Size() != 5)
		{
			mPassed = false;
			return false;
		}

		// First 2 elements should still be there
		if (arr[0] != 1 || arr[1] != 2)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Array Reserve
class TestArrayReserve : public TestCase
{
public:
	TestArrayReserve() : TestCase("Array Reserve") {}

	bool Run() override
	{
		Array<int> arr;

		arr.Reserve(100);

		// Size should still be 0
		if (arr.Size() != 0)
		{
			mPassed = false;
			return false;
		}

		// Max size should be at least 100
		if (arr.GetMaxSize() < 100)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Array RemoveByValue
class TestArrayRemoveByValue : public TestCase
{
public:
	TestArrayRemoveByValue() : TestCase("Array RemoveByValue") {}

	bool Run() override
	{
		Array<int> arr;
		arr.Add(10);
		arr.Add(20);
		arr.Add(30);

		bool removed = arr.RemoveByValue(20);

		if (!removed)
		{
			mPassed = false;
			return false;
		}

		if (arr.Size() != 2)
		{
			mPassed = false;
			return false;
		}

		if (arr.Contains(20))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test Array with doubles (DSP use case)
class TestArrayDoubles : public TestCase
{
public:
	TestArrayDoubles() : TestCase("Array with doubles") {}

	bool Run() override
	{
		Array<double> arr;
		arr.Add(1.5);
		arr.Add(2.5);
		arr.Add(3.5);

		if (arr.Size() != 3)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(arr[0] - 1.5) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(arr[1] - 2.5) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class ArrayTest : public Test
{
public:
	ArrayTest() : Test("Core::Array Tests") {}

	void Setup() override
	{
		AddTest(*new TestArrayConstruction());
		AddTest(*new TestArrayAdd());
		AddTest(*new TestArrayRemove());
		AddTest(*new TestArrayClear());
		AddTest(*new TestArrayFindContains());
		AddTest(*new TestArrayResize());
		AddTest(*new TestArrayReserve());
		AddTest(*new TestArrayRemoveByValue());
		AddTest(*new TestArrayDoubles());
	}
};

// Global instance to register the test
static ArrayTest g_arrayTest;

// Export function for test runner
Test* GetArrayTest()
{
	return &g_arrayTest;
}
