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

// Test MemoryFile seek to beginning
class TestMemoryFileSeekBeginning : public TestCase
{
public:
	TestMemoryFileSeekBeginning() : TestCase("MemoryFile seek to beginning") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint8 data[] = {0x01, 0x02, 0x03, 0x04, 0x05};
		file.Write(data, 5);

		file.Seek(0);
		uint8 newData[] = {0xAA};
		file.Write(newData, 1);

		uint8* result = file.GetData();

		bool passed = (result[0] == 0xAA);
		passed = passed && (result[1] == 0x02);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile seek to end
class TestMemoryFileSeekEnd : public TestCase
{
public:
	TestMemoryFileSeekEnd() : TestCase("MemoryFile seek to end") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint8 data[] = {0x01, 0x02, 0x03};
		file.Write(data, 3);

		file.Seek(3);
		uint8 newData[] = {0x04, 0x05};
		file.Write(newData, 2);

		bool passed = (file.GetSize() == 5);

		uint8* result = file.GetData();
		passed = passed && (result[3] == 0x04);
		passed = passed && (result[4] == 0x05);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile write single byte
class TestMemoryFileWriteSingleByte : public TestCase
{
public:
	TestMemoryFileWriteSingleByte() : TestCase("MemoryFile write single byte") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint8 byte = 0x42;
		file.Write(&byte, 1);

		bool passed = (file.GetSize() == 1);
		passed = passed && (file.GetData()[0] == 0x42);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile multiple open/close cycles
class TestMemoryFileMultipleOpenClose : public TestCase
{
public:
	TestMemoryFileMultipleOpenClose() : TestCase("MemoryFile multiple open/close cycles") {}

	bool Run() override
	{
		MemoryFile file;

		bool passed = true;
		for (int i = 0; i < 5; i++)
		{
			file.Open();
			uint8 data = (uint8)i;
			file.Write(&data, 1);
			file.Close();
		}

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile write very large data
class TestMemoryFileVeryLargeWrite : public TestCase
{
public:
	TestMemoryFileVeryLargeWrite() : TestCase("MemoryFile very large write") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		// Write 10KB of data
		const uint32 size = 10240;
		uint8* data = new uint8[size];
		for (uint32 i = 0; i < size; i++)
			data[i] = (uint8)(i & 0xFF);

		file.Write(data, size);

		bool passed = (file.GetSize() == size);

		uint8* result = file.GetData();
		passed = passed && (result[0] == 0x00);
		passed = passed && (result[1000] == (uint8)(1000 & 0xFF));

		delete[] data;
		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile sequential small writes
class TestMemoryFileSequentialSmallWrites : public TestCase
{
public:
	TestMemoryFileSequentialSmallWrites() : TestCase("MemoryFile sequential small writes") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		for (int i = 0; i < 100; i++)
		{
			uint8 data = (uint8)i;
			file.Write(&data, 1);
		}

		bool passed = (file.GetSize() == 100);

		uint8* result = file.GetData();
		passed = passed && (result[0] == 0);
		passed = passed && (result[50] == 50);
		passed = passed && (result[99] == 99);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile seek and overwrite middle
class TestMemoryFileSeekOverwriteMiddle : public TestCase
{
public:
	TestMemoryFileSeekOverwriteMiddle() : TestCase("MemoryFile seek and overwrite middle") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint8 data[] = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
		file.Write(data, 10);

		file.Seek(4);
		uint8 newData[] = {0xFF, 0xFF};
		file.Write(newData, 2);

		uint8* result = file.GetData();

		bool passed = (result[0] == 0x00);
		passed = passed && (result[3] == 0x00);
		passed = passed && (result[4] == 0xFF);
		passed = passed && (result[5] == 0xFF);
		passed = passed && (result[6] == 0x00);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile write binary pattern
class TestMemoryFileWriteBinaryPattern : public TestCase
{
public:
	TestMemoryFileWriteBinaryPattern() : TestCase("MemoryFile write binary pattern") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint8 data[] = {0x00, 0xFF, 0x00, 0xFF, 0x00, 0xFF};
		file.Write(data, 6);

		bool passed = (file.GetSize() == 6);

		uint8* result = file.GetData();
		passed = passed && (result[0] == 0x00);
		passed = passed && (result[1] == 0xFF);
		passed = passed && (result[2] == 0x00);
		passed = passed && (result[3] == 0xFF);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile write all zero bytes
class TestMemoryFileWriteAllZeros : public TestCase
{
public:
	TestMemoryFileWriteAllZeros() : TestCase("MemoryFile write all zeros") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		const uint32 size = 256;
		uint8 data[size];
		for (uint32 i = 0; i < size; i++)
			data[i] = 0x00;

		file.Write(data, size);

		bool passed = (file.GetSize() == size);

		uint8* result = file.GetData();
		for (uint32 i = 0; i < size && passed; i++)
			passed = passed && (result[i] == 0x00);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile write all max bytes
class TestMemoryFileWriteAllMax : public TestCase
{
public:
	TestMemoryFileWriteAllMax() : TestCase("MemoryFile write all max bytes") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		const uint32 size = 256;
		uint8 data[size];
		for (uint32 i = 0; i < size; i++)
			data[i] = 0xFF;

		file.Write(data, size);

		bool passed = (file.GetSize() == size);

		uint8* result = file.GetData();
		for (uint32 i = 0; i < size && passed; i++)
			passed = passed && (result[i] == 0xFF);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile write increasing sequence
class TestMemoryFileWriteIncreasingSequence : public TestCase
{
public:
	TestMemoryFileWriteIncreasingSequence() : TestCase("MemoryFile write increasing sequence") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		const uint32 size = 256;
		uint8 data[size];
		for (uint32 i = 0; i < size; i++)
			data[i] = (uint8)i;

		file.Write(data, size);

		bool passed = (file.GetSize() == size);

		uint8* result = file.GetData();
		for (uint32 i = 0; i < size && passed; i++)
			passed = passed && (result[i] == (uint8)i);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile write decreasing sequence
class TestMemoryFileWriteDecreasingSequence : public TestCase
{
public:
	TestMemoryFileWriteDecreasingSequence() : TestCase("MemoryFile write decreasing sequence") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		const uint32 size = 256;
		uint8 data[size];
		for (uint32 i = 0; i < size; i++)
			data[i] = (uint8)(255 - i);

		file.Write(data, size);

		bool passed = (file.GetSize() == size);

		uint8* result = file.GetData();
		passed = passed && (result[0] == 0xFF);
		passed = passed && (result[255] == 0x00);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile GetData before write
class TestMemoryFileGetDataBeforeWrite : public TestCase
{
public:
	TestMemoryFileGetDataBeforeWrite() : TestCase("MemoryFile GetData before write") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint8* data = file.GetData();

		bool passed = true;  // Just checking it doesn't crash

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile GetSize before write
class TestMemoryFileGetSizeBeforeWrite : public TestCase
{
public:
	TestMemoryFileGetSizeBeforeWrite() : TestCase("MemoryFile GetSize before write") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint32 size = file.GetSize();

		bool passed = (size == 0);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile write word-aligned data
class TestMemoryFileWriteWordAligned : public TestCase
{
public:
	TestMemoryFileWriteWordAligned() : TestCase("MemoryFile write word-aligned data") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		// Write 4-byte aligned data
		uint32 data[] = {0x12345678, 0xDEADBEEF, 0xCAFEBABE};
		file.Write(data, sizeof(data));

		bool passed = (file.GetSize() == 12);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile write text data
class TestMemoryFileWriteTextData : public TestCase
{
public:
	TestMemoryFileWriteTextData() : TestCase("MemoryFile write text data") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		const char* text = "Hello, World!";
		file.Write(text, 13);

		bool passed = (file.GetSize() == 13);

		uint8* result = file.GetData();
		passed = passed && (result[0] == 'H');
		passed = passed && (result[12] == '!');

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Test MemoryFile multiple seeks
class TestMemoryFileMultipleSeeks : public TestCase
{
public:
	TestMemoryFileMultipleSeeks() : TestCase("MemoryFile multiple seeks") {}

	bool Run() override
	{
		MemoryFile file;
		file.Open();

		uint8 data[] = {0x00, 0x00, 0x00, 0x00, 0x00};
		file.Write(data, 5);

		file.Seek(0);
		uint8 d1 = 0x01;
		file.Write(&d1, 1);

		file.Seek(2);
		uint8 d2 = 0x02;
		file.Write(&d2, 1);

		file.Seek(4);
		uint8 d3 = 0x03;
		file.Write(&d3, 1);

		uint8* result = file.GetData();

		bool passed = (result[0] == 0x01);
		passed = passed && (result[1] == 0x00);
		passed = passed && (result[2] == 0x02);
		passed = passed && (result[3] == 0x00);
		passed = passed && (result[4] == 0x03);

		file.Close();

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MemoryFileExtendedTest : public Test
{
public:
	MemoryFileExtendedTest() : Test("Core::MemoryFile Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestMemoryFileSeekBeginning());
		AddTest(*new TestMemoryFileSeekEnd());
		AddTest(*new TestMemoryFileWriteSingleByte());
		AddTest(*new TestMemoryFileMultipleOpenClose());
		AddTest(*new TestMemoryFileVeryLargeWrite());
		AddTest(*new TestMemoryFileSequentialSmallWrites());
		AddTest(*new TestMemoryFileSeekOverwriteMiddle());
		AddTest(*new TestMemoryFileWriteBinaryPattern());
		AddTest(*new TestMemoryFileWriteAllZeros());
		AddTest(*new TestMemoryFileWriteAllMax());
		AddTest(*new TestMemoryFileWriteIncreasingSequence());
		AddTest(*new TestMemoryFileWriteDecreasingSequence());
		AddTest(*new TestMemoryFileGetDataBeforeWrite());
		AddTest(*new TestMemoryFileGetSizeBeforeWrite());
		AddTest(*new TestMemoryFileWriteWordAligned());
		AddTest(*new TestMemoryFileWriteTextData());
		AddTest(*new TestMemoryFileMultipleSeeks());
	}
};

Test* GetMemoryFileExtendedTest()
{
	static MemoryFileExtendedTest test;
	return &test;
}
