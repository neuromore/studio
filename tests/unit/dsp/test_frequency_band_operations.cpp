/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Frequency band operations tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/FrequencyBand.h>
#include <Engine/Core/Color.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test frequency band creation default
class TestFrequencyBandCreationDefault : public TestCase
{
public:
	TestFrequencyBandCreationDefault() : TestCase("FrequencyBand creation default") {}

	bool Run() override
	{
		FrequencyBand band;
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test frequency band creation with params
class TestFrequencyBandCreationParams : public TestCase
{
public:
	TestFrequencyBandCreationParams() : TestCase("FrequencyBand creation params") {}

	bool Run() override
	{
		Color color(1.0, 0.0, 0.0);
		FrequencyBand band(8.0, 12.0, color, "Alpha", "Alpha band");
		bool passed = (std::fabs(band.GetMinFrequency() - 8.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test frequency band set min frequency
class TestFrequencyBandSetMinFreq : public TestCase
{
public:
	TestFrequencyBandSetMinFreq() : TestCase("FrequencyBand set min freq") {}

	bool Run() override
	{
		FrequencyBand band;
		band.SetMinFrequency(10.0);
		bool passed = (std::fabs(band.GetMinFrequency() - 10.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test frequency band set max frequency
class TestFrequencyBandSetMaxFreq : public TestCase
{
public:
	TestFrequencyBandSetMaxFreq() : TestCase("FrequencyBand set max freq") {}

	bool Run() override
	{
		FrequencyBand band;
		band.SetMaxFrequency(30.0);
		bool passed = (std::fabs(band.GetMaxFrequency() - 30.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test frequency band compute center frequency
class TestFrequencyBandCalcCenterFreq : public TestCase
{
public:
	TestFrequencyBandCalcCenterFreq() : TestCase("FrequencyBand calc center freq") {}

	bool Run() override
	{
		FrequencyBand band;
		band.SetMinFrequency(10.0);
		band.SetMaxFrequency(20.0);
		double center = (band.GetMinFrequency() + band.GetMaxFrequency()) / 2.0;
		bool passed = (std::fabs(center - 15.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test frequency band compute bandwidth
class TestFrequencyBandCalcBandwidth : public TestCase
{
public:
	TestFrequencyBandCalcBandwidth() : TestCase("FrequencyBand calc bandwidth") {}

	bool Run() override
	{
		FrequencyBand band;
		band.SetMinFrequency(10.0);
		band.SetMaxFrequency(20.0);
		double bandwidth = band.GetMaxFrequency() - band.GetMinFrequency();
		bool passed = (std::fabs(bandwidth - 10.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test frequency band set name
class TestFrequencyBandSetName : public TestCase
{
public:
	TestFrequencyBandSetName() : TestCase("FrequencyBand set name") {}

	bool Run() override
	{
		FrequencyBand band;
		band.SetName("TestBand");
		bool passed = (Core::String(band.GetName()) == "TestBand");
		mPassed = passed;
		return passed;
	}
};

// Test frequency band set description
class TestFrequencyBandSetDescription : public TestCase
{
public:
	TestFrequencyBandSetDescription() : TestCase("FrequencyBand set description") {}

	bool Run() override
	{
		FrequencyBand band;
		band.SetDescription("Test description");
		bool passed = (Core::String(band.GetDescription()) == "Test description");
		mPassed = passed;
		return passed;
	}
};

// Test frequency band set color
class TestFrequencyBandSetColor : public TestCase
{
public:
	TestFrequencyBandSetColor() : TestCase("FrequencyBand set color") {}

	bool Run() override
	{
		FrequencyBand band;
		Color color(1.0, 0.5, 0.25);
		band.SetColor(color);
		Color result = band.GetColor();
		bool passed = (std::fabs(result.r - 1.0f) < 0.01f &&
		               std::fabs(result.g - 0.5f) < 0.01f &&
		               std::fabs(result.b - 0.25f) < 0.01f);
		mPassed = passed;
		return passed;
	}
};

// Test frequency band delta typical
class TestFrequencyBandDelta : public TestCase
{
public:
	TestFrequencyBandDelta() : TestCase("FrequencyBand delta") {}

	bool Run() override
	{
		Color color(0.0, 0.0, 1.0);
		FrequencyBand band(0.5, 4.0, color, "Delta", "Deep sleep");
		bool passed = (std::fabs(band.GetMinFrequency() - 0.5) < 0.001 &&
		               std::fabs(band.GetMaxFrequency() - 4.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test frequency band alpha typical
class TestFrequencyBandAlpha : public TestCase
{
public:
	TestFrequencyBandAlpha() : TestCase("FrequencyBand alpha") {}

	bool Run() override
	{
		Color color(0.0, 1.0, 0.0);
		FrequencyBand band(8.0, 15.0, color, "Alpha", "Relaxed alertness");
		bool passed = (std::fabs(band.GetMinFrequency() - 8.0) < 0.001 &&
		               std::fabs(band.GetMaxFrequency() - 15.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test frequency band beta typical
class TestFrequencyBandBeta : public TestCase
{
public:
	TestFrequencyBandBeta() : TestCase("FrequencyBand beta") {}

	bool Run() override
	{
		Color color(1.0, 0.0, 0.0);
		FrequencyBand band(15.0, 30.0, color, "Beta", "Wakefulness");
		bool passed = (std::fabs(band.GetMinFrequency() - 15.0) < 0.001 &&
		               std::fabs(band.GetMaxFrequency() - 30.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Main test class
class FrequencyBandOperationsTest : public Test
{
public:
	FrequencyBandOperationsTest() : Test("DSP::FrequencyBand Ops") {}

	void Setup() override
	{
		AddTest(*new TestFrequencyBandCreationDefault());
		AddTest(*new TestFrequencyBandCreationParams());
		AddTest(*new TestFrequencyBandSetMinFreq());
		AddTest(*new TestFrequencyBandSetMaxFreq());
		AddTest(*new TestFrequencyBandCalcCenterFreq());
		AddTest(*new TestFrequencyBandCalcBandwidth());
		AddTest(*new TestFrequencyBandSetName());
		AddTest(*new TestFrequencyBandSetDescription());
		AddTest(*new TestFrequencyBandSetColor());
		AddTest(*new TestFrequencyBandDelta());
		AddTest(*new TestFrequencyBandAlpha());
		AddTest(*new TestFrequencyBandBeta());
	}
};

Test* GetFrequencyBandOperationsTest()
{
	static FrequencyBandOperationsTest test;
	return &test;
}
