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

// Test ByteArray default construction
class TestByteArrayConstruction : public TestCase
{
public:
	TestByteArrayConstruction() : TestCase("ByteArray default construction") {}

	bool Run() override
	{
		ByteArray arr;

		bool passed = (arr.Size() == 0);
		passed = passed && arr.IsEmpty();

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray construction with data
class TestByteArrayConstructionWithData : public TestCase
{
public:
	TestByteArrayConstructionWithData() : TestCase("ByteArray construction with data") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		bool passed = (arr.Size() == 5);
		passed = passed && (arr.GetByte(0) == 0x01);
		passed = passed && (arr.GetByte(4) == 0x05);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Add
class TestByteArrayAdd : public TestCase
{
public:
	TestByteArrayAdd() : TestCase("ByteArray Add") {}

	bool Run() override
	{
		ByteArray arr;

		uint8 data1[] = {0x01, 0x02, 0x03};
		arr.Add(data1, 3);

		bool passed = (arr.Size() == 3);

		uint8 data2[] = {0x04, 0x05};
		arr.Add(data2, 2);

		passed = passed && (arr.Size() == 5);
		passed = passed && (arr.GetByte(3) == 0x04);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray FromString
class TestByteArrayFromString : public TestCase
{
public:
	TestByteArrayFromString() : TestCase("ByteArray FromString") {}

	bool Run() override
	{
		ByteArray arr;
		String text("Hello");
		arr.FromString(text);

		bool passed = (arr.Size() == 5);
		passed = passed && (arr.GetByte(0) == 'H');
		passed = passed && (arr.GetByte(4) == 'o');

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Left
class TestByteArrayLeft : public TestCase
{
public:
	TestByteArrayLeft() : TestCase("ByteArray Left") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		ByteArray left = arr.Left(3);

		bool passed = (left.Size() == 3);
		passed = passed && (left.GetByte(0) == 0x01);
		passed = passed && (left.GetByte(2) == 0x03);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Mid
class TestByteArrayMid : public TestCase
{
public:
	TestByteArrayMid() : TestCase("ByteArray Mid") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		ByteArray mid = arr.Mid(1, 3);

		bool passed = (mid.Size() == 3);
		passed = passed && (mid.GetByte(0) == 0x02);
		passed = passed && (mid.GetByte(2) == 0x04);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Remove
class TestByteArrayRemove : public TestCase
{
public:
	TestByteArrayRemove() : TestCase("ByteArray Remove") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		ByteArray arr(data, 5);

		arr.Remove(1, 2);  // Remove bytes at index 1 and 2

		bool passed = (arr.Size() == 3);
		passed = passed && (arr.GetByte(0) == 0x01);
		passed = passed && (arr.GetByte(1) == 0x04);
		passed = passed && (arr.GetByte(2) == 0x05);

		mPassed = passed;
		return passed;
	}
};

// Test ByteArray Data
class TestByteArrayData : public TestCase
{
public:
	TestByteArrayData() : TestCase("ByteArray Data") {}

	bool Run() override
	{
		uint8 data[] = {0x01, 0x02, 0x03};
		ByteArray arr(data, 3);

		unsigned char* ptr = arr.Data();

		bool passed = (ptr != nullptr);
		passed = passed && (ptr[0] == 0x01);
		passed = passed && (ptr[1] == 0x02);
		passed = passed && (ptr[2] == 0x03);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ByteArrayTest : public Test
{
public:
	ByteArrayTest() : Test("Core::ByteArray Tests") {}

	void Setup() override
	{
		AddTest(*new TestByteArrayConstruction());
		AddTest(*new TestByteArrayConstructionWithData());
		AddTest(*new TestByteArrayAdd());
		AddTest(*new TestByteArrayFromString());
		AddTest(*new TestByteArrayLeft());
		AddTest(*new TestByteArrayMid());
		AddTest(*new TestByteArrayRemove());
		AddTest(*new TestByteArrayData());
	}
};

Test* GetByteArrayTest()
{
	static ByteArrayTest test;
	return &test;
}
