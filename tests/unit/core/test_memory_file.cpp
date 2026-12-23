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
#include <Engine/Core/MemoryFile.h>

using namespace Core;

// Test MemoryFile default construction
class TestMemoryFileConstruction : public TestCase
{
public:
	TestMemoryFileConstruction() : TestCase("MemoryFile default construction") {}

	bool Run() override
	{
		MemoryFile file;

		bool passed = (file.GetSize() == 0);
		passed = passed && (file.GetData() == nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile Open/Close
class TestMemoryFileOpenClose : public TestCase
{
public:
	TestMemoryFileOpenClose() : TestCase("MemoryFile Open/Close") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();
		file.Close();

		// Just checking it doesn't crash
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile Write
class TestMemoryFileWrite : public TestCase
{
public:
	TestMemoryFileWrite() : TestCase("MemoryFile Write") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		const char* data = "Hello";
		file.Write(data, 5);

		bool passed = (file.GetSize() == 5);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile GetData
class TestMemoryFileGetData : public TestCase
{
public:
	TestMemoryFileGetData() : TestCase("MemoryFile GetData") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint8 data[] = {0x01, 0x02, 0x03, 0x04};
		file.Write(data, 4);

		uint8* result = file.GetData();

		bool passed = (result != nullptr);
		passed = passed && (result[0] == 0x01);
		passed = passed && (result[3] == 0x04);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile Multiple Writes
class TestMemoryFileMultipleWrites : public TestCase
{
public:
	TestMemoryFileMultipleWrites() : TestCase("MemoryFile multiple writes") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint8 data1[] = {0x01, 0x02};
		file.Write(data1, 2);

		uint8 data2[] = {0x03, 0x04, 0x05};
		file.Write(data2, 3);

		bool passed = (file.GetSize() == 5);

		uint8* result = file.GetData();
		passed = passed && (result[0] == 0x01);
		passed = passed && (result[2] == 0x03);
		passed = passed && (result[4] == 0x05);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile Seek
class TestMemoryFileSeek : public TestCase
{
public:
	TestMemoryFileSeek() : TestCase("MemoryFile Seek") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		file.Write(data, 5);

		// Seek back and overwrite
		file.Seek(2);
		uint8 newData[] = {0xAA, 0xBB};
		file.Write(newData, 2);

		uint8* result = file.GetData();

		bool passed = (result[0] == 0x01);
		passed = passed && (result[1] == 0x02);
		passed = passed && (result[2] == 0xAA);
		passed = passed && (result[3] == 0xBB);
		passed = passed && (result[4] == 0x05);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile Large Write
class TestMemoryFileLargeWrite : public TestCase
{
public:
	TestMemoryFileLargeWrite() : TestCase("MemoryFile large write") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		// Write 1KB of data
		const uint32 size = 1024;
		uint8 data[size];
		for (uint32 i = 0; i < size; i++)
			data[i] = (uint8)(i & 0xFF);

		file.Write(data, size);

		bool passed = (file.GetSize() == size);

		uint8* result = file.GetData();
		passed = passed && (result[0] == 0x00);
		passed = passed && (result[255] == 0xFF);
		passed = passed && (result[256] == 0x00);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MemoryFileTest : public Test
{
public:
	MemoryFileTest() : Test("Core::MemoryFile Tests") {}

	void Setup() override
	{
		AddTest(*new TestMemoryFileConstruction());
		AddTest(*new TestMemoryFileOpenClose());
		AddTest(*new TestMemoryFileWrite());
		AddTest(*new TestMemoryFileGetData());
		AddTest(*new TestMemoryFileMultipleWrites());
		AddTest(*new TestMemoryFileSeek());
		AddTest(*new TestMemoryFileLargeWrite());
	}
};

Test* GetMemoryFileTest()
{
	static MemoryFileTest test;
	return &test;
}
