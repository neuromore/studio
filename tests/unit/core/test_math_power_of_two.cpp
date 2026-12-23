/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Math power of two tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test NextPowerOfTwo with 1
class TestMathNextPow2One : public TestCase
{
public:
	TestMathNextPow2One() : TestCase("Math NextPowerOfTwo 1") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(1);
		bool passed = (result == 1);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 2
class TestMathNextPow2Two : public TestCase
{
public:
	TestMathNextPow2Two() : TestCase("Math NextPowerOfTwo 2") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(2);
		bool passed = (result == 2);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 3
class TestMathNextPow2Three : public TestCase
{
public:
	TestMathNextPow2Three() : TestCase("Math NextPowerOfTwo 3") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(3);
		bool passed = (result == 4);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 5
class TestMathNextPow2Five : public TestCase
{
public:
	TestMathNextPow2Five() : TestCase("Math NextPowerOfTwo 5") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(5);
		bool passed = (result == 8);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 8
class TestMathNextPow2Eight : public TestCase
{
public:
	TestMathNextPow2Eight() : TestCase("Math NextPowerOfTwo 8") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(8);
		bool passed = (result == 8);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 9
class TestMathNextPow2Nine : public TestCase
{
public:
	TestMathNextPow2Nine() : TestCase("Math NextPowerOfTwo 9") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(9);
		bool passed = (result == 16);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 15
class TestMathNextPow2Fifteen : public TestCase
{
public:
	TestMathNextPow2Fifteen() : TestCase("Math NextPowerOfTwo 15") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(15);
		bool passed = (result == 16);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 16
class TestMathNextPow2Sixteen : public TestCase
{
public:
	TestMathNextPow2Sixteen() : TestCase("Math NextPowerOfTwo 16") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(16);
		bool passed = (result == 16);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 17
class TestMathNextPow2Seventeen : public TestCase
{
public:
	TestMathNextPow2Seventeen() : TestCase("Math NextPowerOfTwo 17") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(17);
		bool passed = (result == 32);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 100
class TestMathNextPow2Hundred : public TestCase
{
public:
	TestMathNextPow2Hundred() : TestCase("Math NextPowerOfTwo 100") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(100);
		bool passed = (result == 128);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 128
class TestMathNextPow2_128 : public TestCase
{
public:
	TestMathNextPow2_128() : TestCase("Math NextPowerOfTwo 128") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(128);
		bool passed = (result == 128);
		mPassed = passed;
		return passed;
	}
};

// Test NextPowerOfTwo with 1000
class TestMathNextPow2_1000 : public TestCase
{
public:
	TestMathNextPow2_1000() : TestCase("Math NextPowerOfTwo 1000") {}

	bool Run() override
	{
		uint32 result = Math::NextPowerOfTwo(1000);
		bool passed = (result == 1024);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class MathPowerOfTwoTest : public Test
{
public:
	MathPowerOfTwoTest() : Test("Core::Math PowerOfTwo") {}

	void Setup() override
	{
		AddTest(*new TestMathNextPow2One());
		AddTest(*new TestMathNextPow2Two());
		AddTest(*new TestMathNextPow2Three());
		AddTest(*new TestMathNextPow2Five());
		AddTest(*new TestMathNextPow2Eight());
		AddTest(*new TestMathNextPow2Nine());
		AddTest(*new TestMathNextPow2Fifteen());
		AddTest(*new TestMathNextPow2Sixteen());
		AddTest(*new TestMathNextPow2Seventeen());
		AddTest(*new TestMathNextPow2Hundred());
		AddTest(*new TestMathNextPow2_128());
		AddTest(*new TestMathNextPow2_1000());
	}
};

Test* GetMathPowerOfTwoTest()
{
	static MathPowerOfTwoTest test;
	return &test;
}
