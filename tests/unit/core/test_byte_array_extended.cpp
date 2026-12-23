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
#include <Engine/Core/ByteArray.h>

using namespace Core;

// Test ByteArray Left with full size
class TestByteArrayLeftFullSize : public TestCase
{
public:
	TestByteArrayLeftFullSize() : TestCase("ByteArray Left full size") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		ByteArray left = arr.Left(5);

		bool passed = (left.Size() == 5);
		passed = passed && (left.GetByte(0) == 0x01);
		passed = passed && (left.GetByte(4) == 0x05);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Left with zero size
class TestByteArrayLeftZero : public TestCase
{
public:
	TestByteArrayLeftZero() : TestCase("ByteArray Left zero size") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		ByteArray left = arr.Left(0);

		bool passed = (left.Size() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Left with one byte
class TestByteArrayLeftOne : public TestCase
{
public:
	TestByteArrayLeftOne() : TestCase("ByteArray Left one byte") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		ByteArray left = arr.Left(1);

		bool passed = (left.Size() == 1);
		passed = passed && (left.GetByte(0) == 0x01);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Mid at start
class TestByteArrayMidStart : public TestCase
{
public:
	TestByteArrayMidStart() : TestCase("ByteArray Mid at start") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		ByteArray mid = arr.Mid(0, 3);

		bool passed = (mid.Size() == 3);
		passed = passed && (mid.GetByte(0) == 0x01);
		passed = passed && (mid.GetByte(2) == 0x03);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Mid at end
class TestByteArrayMidEnd : public TestCase
{
public:
	TestByteArrayMidEnd() : TestCase("ByteArray Mid at end") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		ByteArray mid = arr.Mid(2, 3);

		bool passed = (mid.Size() == 3);
		passed = passed && (mid.GetByte(0) == 0x03);
		passed = passed && (mid.GetByte(2) == 0x05);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Mid single byte
class TestByteArrayMidSingle : public TestCase
{
public:
	TestByteArrayMidSingle() : TestCase("ByteArray Mid single byte") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		ByteArray mid = arr.Mid(2, 1);

		bool passed = (mid.Size() == 1);
		passed = passed && (mid.GetByte(0) == 0x03);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Remove at start
class TestByteArrayRemoveStart : public TestCase
{
public:
	TestByteArrayRemoveStart() : TestCase("ByteArray Remove at start") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		arr.Remove(0, 2);

		bool passed = (arr.Size() == 3);
		passed = passed && (arr.GetByte(0) == 0x03);
		passed = passed && (arr.GetByte(2) == 0x05);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Remove at end
class TestByteArrayRemoveEnd : public TestCase
{
public:
	TestByteArrayRemoveEnd() : TestCase("ByteArray Remove at end") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		arr.Remove(3, 2);

		bool passed = (arr.Size() == 3);
		passed = passed && (arr.GetByte(0) == 0x01);
		passed = passed && (arr.GetByte(2) == 0x03);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Remove single byte
class TestByteArrayRemoveSingle : public TestCase
{
public:
	TestByteArrayRemoveSingle() : TestCase("ByteArray Remove single byte") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		arr.Remove(2, 1);

		bool passed = (arr.Size() == 4);
		passed = passed && (arr.GetByte(0) == 0x01);
		passed = passed && (arr.GetByte(1) == 0x02);
		passed = passed && (arr.GetByte(2) == 0x04);
		passed = passed && (arr.GetByte(3) == 0x05);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Add multiple times
class TestByteArrayAddMultiple : public TestCase
{
public:
	TestByteArrayAddMultiple() : TestCase("ByteArray Add multiple times") {}

	bool Run() override
	{
		ByteArray arr;

		uint8 data1[] = {0x01};
		uint8 data2[] = {0x02};
		uint8 data3[] = {0x03};

		arr.Add(data1, 1);
		arr.Add(data2, 1);
		arr.Add(data3, 1);

		bool passed = (arr.Size() == 3);
		passed = passed && (arr.GetByte(0) == 0x01);
		passed = passed && (arr.GetByte(1) == 0x02);
		passed = passed && (arr.GetByte(2) == 0x03);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray FromString empty
class TestByteArrayFromStringEmpty : public TestCase
{
public:
	TestByteArrayFromStringEmpty() : TestCase("ByteArray FromString empty") {}

	bool Run() override
	{
		ByteArray arr;
		String text("");
		arr.FromString(text);

		bool passed = (arr.Size() == 0);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray FromString single char
class TestByteArrayFromStringSingleChar : public TestCase
{
public:
	TestByteArrayFromStringSingleChar() : TestCase("ByteArray FromString single char") {}

	bool Run() override
	{
		ByteArray arr;
		String text("A");
		arr.FromString(text);

		bool passed = (arr.Size() == 1);
		passed = passed && (arr.GetByte(0) == 'A');

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray with binary data
class TestByteArrayBinaryData : public TestCase
{
public:
	TestByteArrayBinaryData() : TestCase("ByteArray binary data") {}

	bool Run() override
	{
		uint8 data[] = {0x00, 0xFF, 0x7F, 0x80, 0x01};
		ByteArray arr(data, 5);

		bool passed = (arr.Size() == 5);
		passed = passed && (arr.GetByte(0) == 0x00);
		passed = passed && (arr.GetByte(1) == 0xFF);
		passed = passed && (arr.GetByte(2) == 0x7F);
		passed = passed && (arr.GetByte(3) == 0x80);
		passed = passed && (arr.GetByte(4) == 0x01);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray large allocation
class TestByteArrayLargeAllocation : public TestCase
{
public:
	TestByteArrayLargeAllocation() : TestCase("ByteArray large allocation") {}

	bool Run() override
	{
		const uint32 size = 10000;
		uint8* data = new uint8[size];
		for (uint32 i = 0; i < size; i++)
			data[i] = (uint8)(i & 0xFF);

		ByteArray arr(data, size);

		bool passed = (arr.Size() == size);
		passed = passed && (arr.GetByte(0) == 0x00);
		passed = passed && (arr.GetByte(255) == 0xFF);
		passed = passed && (arr.GetByte(256) == 0x00);

		delete[] data;

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Data pointer validity
class TestByteArrayDataPointer : public TestCase
{
public:
	TestByteArrayDataPointer() : TestCase("ByteArray Data pointer validity") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03};
		ByteArray arr(data, 3);

		unsigned char* ptr1 = arr.Data();

		// Add more data
		uint8 moreData[] = {0x04, 0x05};
		arr.Add(moreData, 2);

		unsigned char* ptr2 = arr.Data();

		bool passed = (arr.Size() == 5);
		passed = passed && (ptr2[0] == 0x01);
		passed = passed && (ptr2[4] == 0x05);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray sequential Mid operations
class TestByteArraySequentialMid : public TestCase
{
public:
	TestByteArraySequentialMid() : TestCase("ByteArray sequential Mid operations") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A};
		ByteArray arr(data, 10);

		ByteArray mid1 = arr.Mid(0, 3);
		ByteArray mid2 = arr.Mid(3, 3);
		ByteArray mid3 = arr.Mid(6, 4);

		bool passed = (mid1.Size() == 3 && mid1.GetByte(0) == 0x01);
		passed = passed && (mid2.Size() == 3 && mid2.GetByte(0) == 0x04);
		passed = passed && (mid3.Size() == 4 && mid3.GetByte(0) == 0x07);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray copy behavior
class TestByteArrayCopyBehavior : public TestCase
{
public:
	TestByteArrayCopyBehavior() : TestCase("ByteArray copy behavior") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03};
		ByteArray arr1(data, 3);
		ByteArray arr2 = arr1.Left(3);

		// Modify arr1
		uint8 moreData[] = {0x04};
		arr1.Add(moreData, 1);

		bool passed = (arr1.Size() == 4);
		passed = passed && (arr2.Size() == 3);  // arr2 should be unchanged

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray all zeros
class TestByteArrayAllZeros : public TestCase
{
public:
	TestByteArrayAllZeros() : TestCase("ByteArray all zeros") {}

	bool Run() override
	{
		uint8 data[] = {0x00, 0x00, 0x00, 0x00, 0x00};
		ByteArray arr(data, 5);

		bool passed = (arr.Size() == 5);
		for (uint32 i = 0; i < 5; i++)
			passed = passed && (arr.GetByte(i) == 0x00);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray all max values
class TestByteArrayAllMax : public TestCase
{
public:
	TestByteArrayAllMax() : TestCase("ByteArray all max values") {}

	bool Run() override
	{
		uint8 data[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF};
		ByteArray arr(data, 5);

		bool passed = (arr.Size() == 5);
		for (uint32 i = 0; i < 5; i++)
			passed = passed && (arr.GetByte(i) == 0xFF);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray alternating pattern
class TestByteArrayAlternatingPattern : public TestCase
{
public:
	TestByteArrayAlternatingPattern() : TestCase("ByteArray alternating pattern") {}

	bool Run() override
	{
		uint8 data[] = {0xAA, 0x55, 0xAA, 0x55, 0xAA};
		ByteArray arr(data, 5);

		bool passed = (arr.Size() == 5);
		passed = passed && (arr.GetByte(0) == 0xAA);
		passed = passed && (arr.GetByte(1) == 0x55);
		passed = passed && (arr.GetByte(2) == 0xAA);
		passed = passed && (arr.GetByte(3) == 0x55);
		passed = passed && (arr.GetByte(4) == 0xAA);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ByteArrayExtendedTest : public Test
{
public:
	ByteArrayExtendedTest() : Test("Core::ByteArray Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestByteArrayLeftFullSize());
		AddTest(*new TestByteArrayLeftZero());
		AddTest(*new TestByteArrayLeftOne());
		AddTest(*new TestByteArrayMidStart());
		AddTest(*new TestByteArrayMidEnd());
		AddTest(*new TestByteArrayMidSingle());
		AddTest(*new TestByteArrayRemoveStart());
		AddTest(*new TestByteArrayRemoveEnd());
		AddTest(*new TestByteArrayRemoveSingle());
		AddTest(*new TestByteArrayAddMultiple());
		AddTest(*new TestByteArrayFromStringEmpty());
		AddTest(*new TestByteArrayFromStringSingleChar());
		AddTest(*new TestByteArrayBinaryData());
		AddTest(*new TestByteArrayLargeAllocation());
		AddTest(*new TestByteArrayDataPointer());
		AddTest(*new TestByteArraySequentialMid());
		AddTest(*new TestByteArrayCopyBehavior());
		AddTest(*new TestByteArrayAllZeros());
		AddTest(*new TestByteArrayAllMax());
		AddTest(*new TestByteArrayAlternatingPattern());
	}
};

Test* GetByteArrayExtendedTest()
{
	static ByteArrayExtendedTest test;
	return &test;
}
