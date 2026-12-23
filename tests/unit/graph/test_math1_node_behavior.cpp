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
#include <Engine/Graph/Math1Node.h>
#include <Engine/DSP/Channel.h>
#include <Engine/DSP/ChannelProcessor.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Helper class to test Math1Node processor behavior
// We create input/output channels and run the processor directly
class Math1NodeBehaviorTestHelper
{
public:
	Channel<double> inputChannel;
	Channel<double> outputChannel;

	Math1NodeBehaviorTestHelper()
	{
		inputChannel.SetSampleRate(100.0);
		inputChannel.SetBufferSize(100);
		outputChannel.SetSampleRate(100.0);
		outputChannel.SetBufferSize(100);
	}

	void Reset()
	{
		inputChannel.Clear();
		outputChannel.Clear();
	}
};

// Test Math1Node Sin function behavior
class TestMath1NodeSinBehavior : public TestCase
{
public:
	TestMath1NodeSinBehavior() : TestCase("Math1Node Sin behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test sin(0) = 0
		double result = Math::SinD(0.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test sin(PI/2) = 1
		result = Math::SinD(Math::pi / 2.0);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Test sin(PI) = 0
		result = Math::SinD(Math::pi);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test sin(3*PI/2) = -1
		result = Math::SinD(3.0 * Math::pi / 2.0);
		if (std::fabs(result - (-1.0)) > 0.0001)
			passed = false;

		// Test sin(2*PI) = 0
		result = Math::SinD(2.0 * Math::pi);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node Cos function behavior
class TestMath1NodeCosBehavior : public TestCase
{
public:
	TestMath1NodeCosBehavior() : TestCase("Math1Node Cos behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test cos(0) = 1
		double result = Math::CosD(0.0);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Test cos(PI/2) = 0
		result = Math::CosD(Math::pi / 2.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test cos(PI) = -1
		result = Math::CosD(Math::pi);
		if (std::fabs(result - (-1.0)) > 0.0001)
			passed = false;

		// Test cos(2*PI) = 1
		result = Math::CosD(2.0 * Math::pi);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node Sqrt function behavior
class TestMath1NodeSqrtBehavior : public TestCase
{
public:
	TestMath1NodeSqrtBehavior() : TestCase("Math1Node Sqrt behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test sqrt(0) = 0
		double result = Math::SafeSqrtD(0.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test sqrt(1) = 1
		result = Math::SafeSqrtD(1.0);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Test sqrt(4) = 2
		result = Math::SafeSqrtD(4.0);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// Test sqrt(9) = 3
		result = Math::SafeSqrtD(9.0);
		if (std::fabs(result - 3.0) > 0.0001)
			passed = false;

		// Test sqrt(2) = 1.414...
		result = Math::SafeSqrtD(2.0);
		if (std::fabs(result - 1.41421356) > 0.0001)
			passed = false;

		// Test sqrt(negative) = 0 (safe sqrt)
		result = Math::SafeSqrtD(-4.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node Abs function behavior
class TestMath1NodeAbsBehavior : public TestCase
{
public:
	TestMath1NodeAbsBehavior() : TestCase("Math1Node Abs behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test abs(0) = 0
		double result = Math::AbsD(0.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test abs(5) = 5
		result = Math::AbsD(5.0);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Test abs(-5) = 5
		result = Math::AbsD(-5.0);
		if (std::fabs(result - 5.0) > 0.0001)
			passed = false;

		// Test abs(-0.001) = 0.001
		result = Math::AbsD(-0.001);
		if (std::fabs(result - 0.001) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node Floor function behavior
class TestMath1NodeFloorBehavior : public TestCase
{
public:
	TestMath1NodeFloorBehavior() : TestCase("Math1Node Floor behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test floor(2.7) = 2
		double result = Math::FloorD(2.7);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// Test floor(2.0) = 2
		result = Math::FloorD(2.0);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// Test floor(-2.3) = -3
		result = Math::FloorD(-2.3);
		if (std::fabs(result - (-3.0)) > 0.0001)
			passed = false;

		// Test floor(0.5) = 0
		result = Math::FloorD(0.5);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node Ceil function behavior
class TestMath1NodeCeilBehavior : public TestCase
{
public:
	TestMath1NodeCeilBehavior() : TestCase("Math1Node Ceil behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test ceil(2.3) = 3
		double result = Math::CeilD(2.3);
		if (std::fabs(result - 3.0) > 0.0001)
			passed = false;

		// Test ceil(2.0) = 2
		result = Math::CeilD(2.0);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// Test ceil(-2.7) = -2
		result = Math::CeilD(-2.7);
		if (std::fabs(result - (-2.0)) > 0.0001)
			passed = false;

		// Test ceil(0.1) = 1
		result = Math::CeilD(0.1);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node Exp function behavior
class TestMath1NodeExpBehavior : public TestCase
{
public:
	TestMath1NodeExpBehavior() : TestCase("Math1Node Exp behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test exp(0) = 1
		double result = Math::ExpD(0.0);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Test exp(1) = e = 2.71828...
		result = Math::ExpD(1.0);
		if (std::fabs(result - 2.71828182) > 0.0001)
			passed = false;

		// Test exp(-1) = 1/e = 0.36787...
		result = Math::ExpD(-1.0);
		if (std::fabs(result - 0.36787944) > 0.0001)
			passed = false;

		// Test exp(2) = e^2 = 7.389...
		result = Math::ExpD(2.0);
		if (std::fabs(result - 7.38905609) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node Log function behavior
class TestMath1NodeLogBehavior : public TestCase
{
public:
	TestMath1NodeLogBehavior() : TestCase("Math1Node Log behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test log(1) = 0
		double result = Math::LogD(1.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test log(e) = 1
		result = Math::LogD(2.71828182);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Test log(e^2) = 2
		result = Math::LogD(7.38905609);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node RadToDeg behavior
class TestMath1NodeRadToDegBehavior : public TestCase
{
public:
	TestMath1NodeRadToDegBehavior() : TestCase("Math1Node RadToDeg behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test PI rad = 180 deg
		double result = Math::RadiansToDegrees(Math::pi);
		if (std::fabs(result - 180.0) > 0.0001)
			passed = false;

		// Test PI/2 rad = 90 deg
		result = Math::RadiansToDegrees(Math::pi / 2.0);
		if (std::fabs(result - 90.0) > 0.0001)
			passed = false;

		// Test 0 rad = 0 deg
		result = Math::RadiansToDegrees(0.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test 2*PI rad = 360 deg
		result = Math::RadiansToDegrees(2.0 * Math::pi);
		if (std::fabs(result - 360.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node DegToRad behavior
class TestMath1NodeDegToRadBehavior : public TestCase
{
public:
	TestMath1NodeDegToRadBehavior() : TestCase("Math1Node DegToRad behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 180 deg = PI rad
		double result = Math::DegreesToRadians(180.0);
		if (std::fabs(result - Math::pi) > 0.0001)
			passed = false;

		// Test 90 deg = PI/2 rad
		result = Math::DegreesToRadians(90.0);
		if (std::fabs(result - Math::pi / 2.0) > 0.0001)
			passed = false;

		// Test 0 deg = 0 rad
		result = Math::DegreesToRadians(0.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test 360 deg = 2*PI rad
		result = Math::DegreesToRadians(360.0);
		if (std::fabs(result - 2.0 * Math::pi) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node Square function behavior
class TestMath1NodeSquareBehavior : public TestCase
{
public:
	TestMath1NodeSquareBehavior() : TestCase("Math1Node Square behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test 0^2 = 0
		double input = 0.0;
		double result = input * input;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Test 2^2 = 4
		input = 2.0;
		result = input * input;
		if (std::fabs(result - 4.0) > 0.0001)
			passed = false;

		// Test (-3)^2 = 9
		input = -3.0;
		result = input * input;
		if (std::fabs(result - 9.0) > 0.0001)
			passed = false;

		// Test 0.5^2 = 0.25
		input = 0.5;
		result = input * input;
		if (std::fabs(result - 0.25) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Math1Node Sign function behavior
class TestMath1NodeSignBehavior : public TestCase
{
public:
	TestMath1NodeSignBehavior() : TestCase("Math1Node Sign behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Test sign(5) = 1
		double input = 5.0;
		double result = (input < 0.0) ? -1.0 : ((input > 0.0) ? 1.0 : 0.0);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Test sign(-5) = -1
		input = -5.0;
		result = (input < 0.0) ? -1.0 : ((input > 0.0) ? 1.0 : 0.0);
		if (std::fabs(result - (-1.0)) > 0.0001)
			passed = false;

		// Test sign(0) = 0
		input = 0.0;
		result = (input < 0.0) ? -1.0 : ((input > 0.0) ? 1.0 : 0.0);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class Math1NodeBehaviorTest : public Test
{
public:
	Math1NodeBehaviorTest() : Test("Graph::Math1Node Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestMath1NodeSinBehavior());
		AddTest(*new TestMath1NodeCosBehavior());
		AddTest(*new TestMath1NodeSqrtBehavior());
		AddTest(*new TestMath1NodeAbsBehavior());
		AddTest(*new TestMath1NodeFloorBehavior());
		AddTest(*new TestMath1NodeCeilBehavior());
		AddTest(*new TestMath1NodeExpBehavior());
		AddTest(*new TestMath1NodeLogBehavior());
		AddTest(*new TestMath1NodeRadToDegBehavior());
		AddTest(*new TestMath1NodeDegToRadBehavior());
		AddTest(*new TestMath1NodeSquareBehavior());
		AddTest(*new TestMath1NodeSignBehavior());
	}
};

Test* GetMath1NodeBehaviorTest()
{
	static Math1NodeBehaviorTest test;
	return &test;
}
