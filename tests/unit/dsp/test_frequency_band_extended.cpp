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
#include <Engine/DSP/FrequencyBand.h>
#include <Engine/DSP/Spectrum.h>
#include <Engine/Core/Math.h>
#include <Engine/Core/Color.h>
#include <cmath>

using namespace Core;

// Test FrequencyBand default constructor
class TestFrequencyBandDefaultConstructor : public TestCase
{
public:
	TestFrequencyBandDefaultConstructor() : TestCase("FrequencyBand default constructor") {}

	bool Run() override
	{
		FrequencyBand band;

		bool passed = (band.GetMinFrequency() == 0.0);
		passed = passed && (band.GetMaxFrequency() == 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBand parameterized constructor
class TestFrequencyBandParamConstructor : public TestCase
{
public:
	TestFrequencyBandParamConstructor() : TestCase("FrequencyBand parameterized constructor") {}

	bool Run() override
	{
		Color color(1.0f, 0.0f, 0.0f, 1.0f);
		FrequencyBand band(8.0, 12.0, color, "Alpha", "Alpha brain waves");

		bool passed = (Math::AbsD(band.GetMinFrequency() - 8.0) < 0.001);
		passed = passed && (Math::AbsD(band.GetMaxFrequency() - 12.0) < 0.001);
		passed = passed && (String(band.GetName()) == "Alpha");
		passed = passed && (String(band.GetDescription()) == "Alpha brain waves");

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBand setters
class TestFrequencyBandSetters : public TestCase
{
public:
	TestFrequencyBandSetters() : TestCase("FrequencyBand setters") {}

	bool Run() override
	{
		FrequencyBand band;

		band.SetMinFrequency(4.0);
		band.SetMaxFrequency(8.0);
		band.SetName("Theta");
		band.SetDescription("Theta brain waves");

		Color color(0.0f, 1.0f, 0.0f, 1.0f);
		band.SetColor(color);

		bool passed = (Math::AbsD(band.GetMinFrequency() - 4.0) < 0.001);
		passed = passed && (Math::AbsD(band.GetMaxFrequency() - 8.0) < 0.001);
		passed = passed && (String(band.GetName()) == "Theta");
		passed = passed && (String(band.GetDescription()) == "Theta brain waves");
		passed = passed && (Math::Abs(band.GetColor().g - 1.0f) < 0.001f);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBand SetFromFrequencyBand
class TestFrequencyBandSetFrom : public TestCase
{
public:
	TestFrequencyBandSetFrom() : TestCase("FrequencyBand SetFromFrequencyBand") {}

	bool Run() override
	{
		Color color(1.0f, 0.0f, 0.0f, 1.0f);
		FrequencyBand source(8.0, 12.0, color, "Alpha", "Alpha waves");
		FrequencyBand dest;

		dest.SetFromFrequencyBand(&source);

		bool passed = (Math::AbsD(dest.GetMinFrequency() - 8.0) < 0.001);
		passed = passed && (Math::AbsD(dest.GetMaxFrequency() - 12.0) < 0.001);
		passed = passed && (String(dest.GetName()) == "Alpha");

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBand CalcMagnitude with spectrum
class TestFrequencyBandCalcMagnitude : public TestCase
{
public:
	TestFrequencyBandCalcMagnitude() : TestCase("FrequencyBand CalcMagnitude") {}

	bool Run() override
	{
		// Create a spectrum from 0 to 50 Hz with 100 bins (0.5 Hz per bin)
		Spectrum spectrum(0.0, 50.0, 100);

		// Set some bin values (bins 16-24 correspond to 8-12 Hz)
		for (uint32 i = 0; i < 100; i++)
		{
			if (i >= 16 && i <= 24)
				spectrum.SetBin(i, Complex(1.0, 0.0));
			else
				spectrum.SetBin(i, Complex(0.0, 0.0));
		}

		Color color(1.0f, 0.0f, 0.0f, 1.0f);
		FrequencyBand band(8.0, 12.0, color, "Alpha", "Alpha waves");

		double magnitude = band.CalcMagnitude(&spectrum);

		bool passed = Math::IsValidNumberD(magnitude);
		passed = passed && (magnitude > 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBand CalcPower with spectrum
class TestFrequencyBandCalcPower : public TestCase
{
public:
	TestFrequencyBandCalcPower() : TestCase("FrequencyBand CalcPower") {}

	bool Run() override
	{
		// Create a spectrum from 0 to 50 Hz with 100 bins
		Spectrum spectrum(0.0, 50.0, 100);

		// Set some bin values
		for (uint32 i = 0; i < 100; i++)
		{
			spectrum.SetBin(i, Complex(0.5, 0.0));
		}

		Color color(1.0f, 0.0f, 0.0f, 1.0f);
		FrequencyBand band(8.0, 12.0, color, "Alpha", "Alpha waves");

		double power = band.CalcPower(&spectrum);

		bool passed = Math::IsValidNumberD(power);
		passed = passed && (power >= 0.0);

		mPassed = passed;
		return passed;
	}
};

// Test FrequencyBand CalcPhase with spectrum
class TestFrequencyBandCalcPhase : public TestCase
{
public:
	TestFrequencyBandCalcPhase() : TestCase("FrequencyBand CalcPhase") {}

	bool Run() override
	{
		// Create a spectrum from 0 to 50 Hz with 100 bins
		Spectrum spectrum(0.0, 50.0, 100);

		// Set some bin values with phase information
		for (uint32 i = 0; i < 100; i++)
		{
			// Create complex value with phase
			double phase = Math::piD / 4.0;  // 45 degrees
			spectrum.SetBin(i, Complex(Math::Cos(phase), Math::Sin(phase)));
		}

		Color color(1.0f, 0.0f, 0.0f, 1.0f);
		FrequencyBand band(8.0, 12.0, color, "Alpha", "Alpha waves");

		double phase = band.CalcPhase(&spectrum);

		bool passed = Math::IsValidNumberD(phase);

		mPassed = passed;
		return passed;
	}
};

// Test Delta band (0.5-4 Hz)
class TestDeltaBand : public TestCase
{
public:
	TestDeltaBand() : TestCase("Delta band configuration") {}

	bool Run() override
	{
		Color color(0.5f, 0.0f, 0.5f, 1.0f);
		FrequencyBand deltaBand(0.5, 4.0, color, "Delta", "Deep sleep");

		bool passed = (Math::AbsD(deltaBand.GetMinFrequency() - 0.5) < 0.001);
		passed = passed && (Math::AbsD(deltaBand.GetMaxFrequency() - 4.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Theta band (4-8 Hz)
class TestThetaBand : public TestCase
{
public:
	TestThetaBand() : TestCase("Theta band configuration") {}

	bool Run() override
	{
		Color color(0.0f, 0.0f, 1.0f, 1.0f);
		FrequencyBand thetaBand(4.0, 8.0, color, "Theta", "Deep meditation");

		bool passed = (Math::AbsD(thetaBand.GetMinFrequency() - 4.0) < 0.001);
		passed = passed && (Math::AbsD(thetaBand.GetMaxFrequency() - 8.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Alpha band (8-15 Hz)
class TestAlphaBand : public TestCase
{
public:
	TestAlphaBand() : TestCase("Alpha band configuration") {}

	bool Run() override
	{
		Color color(0.0f, 1.0f, 0.0f, 1.0f);
		FrequencyBand alphaBand(8.0, 15.0, color, "Alpha", "Relaxed alertness");

		bool passed = (Math::AbsD(alphaBand.GetMinFrequency() - 8.0) < 0.001);
		passed = passed && (Math::AbsD(alphaBand.GetMaxFrequency() - 15.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test Beta band (15-30 Hz)
class TestBetaBand : public TestCase
{
public:
	TestBetaBand() : TestCase("Beta band configuration") {}

	bool Run() override
	{
		Color color(1.0f, 1.0f, 0.0f, 1.0f);
		FrequencyBand betaBand(15.0, 30.0, color, "Beta", "Wakefulness");

		bool passed = (Math::AbsD(betaBand.GetMinFrequency() - 15.0) < 0.001);
		passed = passed && (Math::AbsD(betaBand.GetMaxFrequency() - 30.0) < 0.001);

		mPassed = passed;
		return passed;
	}
};

// Test band with empty spectrum
class TestFrequencyBandEmptySpectrum : public TestCase
{
public:
	TestFrequencyBandEmptySpectrum() : TestCase("FrequencyBand with empty spectrum") {}

	bool Run() override
	{
		Spectrum spectrum(0.0, 50.0, 100);

		// All bins are zero by default
		Color color(1.0f, 0.0f, 0.0f, 1.0f);
		FrequencyBand band(8.0, 12.0, color, "Alpha", "Alpha waves");

		double magnitude = band.CalcMagnitude(&spectrum);
		double power = band.CalcPower(&spectrum);

		// With zero bins, magnitude and power should be 0
		bool passed = Math::IsValidNumberD(magnitude);
		passed = passed && Math::IsValidNumberD(power);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FrequencyBandExtendedTest : public Test
{
public:
	FrequencyBandExtendedTest() : Test("DSP::FrequencyBand Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestFrequencyBandDefaultConstructor());
		AddTest(*new TestFrequencyBandParamConstructor());
		AddTest(*new TestFrequencyBandSetters());
		AddTest(*new TestFrequencyBandSetFrom());
		AddTest(*new TestFrequencyBandCalcMagnitude());
		AddTest(*new TestFrequencyBandCalcPower());
		AddTest(*new TestFrequencyBandCalcPhase());
		AddTest(*new TestDeltaBand());
		AddTest(*new TestThetaBand());
		AddTest(*new TestAlphaBand());
		AddTest(*new TestBetaBand());
		AddTest(*new TestFrequencyBandEmptySpectrum());
	}
};

Test* GetFrequencyBandExtendedTest()
{
	static FrequencyBandExtendedTest test;
	return &test;
}
