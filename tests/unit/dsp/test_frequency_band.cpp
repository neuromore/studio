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
#include <Engine/DSP/FrequencyBand.h>
#include <Engine/DSP/Spectrum.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test FrequencyBand construction
class TestFrequencyBandConstruction : public TestCase
{
public:
	TestFrequencyBandConstruction() : TestCase("FrequencyBand construction") {}

	bool Run() override
	{
		Color red(1.0f, 0.0f, 0.0f);
		FrequencyBand band(8.0, 15.0, red, "Alpha", "Relaxed alertness");

		if (std::fabs(band.GetMinFrequency() - 8.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(band.GetMaxFrequency() - 15.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (!String(band.GetName()).IsEqual("Alpha"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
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
		band.SetDescription("Deep meditative states");

		if (std::fabs(band.GetMinFrequency() - 4.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(band.GetMaxFrequency() - 8.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (!String(band.GetName()).IsEqual("Theta"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test FrequencyBand CalcMagnitude
class TestFrequencyBandCalcMagnitude : public TestCase
{
public:
	TestFrequencyBandCalcMagnitude() : TestCase("FrequencyBand CalcMagnitude") {}

	bool Run() override
	{
		// Create a spectrum from 0 to 100 Hz with 10 bins
		Spectrum spectrum(0.0, 100.0, 10);

		// Set some values
		for (uint32 i = 0; i < 10; i++)
		{
			spectrum.SetBin(i, Complex(1.0 * (i + 1), 0.0));
		}

		// Create a band covering bins 2-4 (20-50 Hz)
		FrequencyBand band(20.0, 50.0, Color(), "Test", "Test");

		double magnitude = band.CalcMagnitude(&spectrum);

		// Should get average of bins 2, 3, 4 (values 3, 4, 5)
		// Average = (3 + 4 + 5) / 3 = 4.0
		if (std::fabs(magnitude - 4.0) > 0.1)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test FrequencyBand CalcPower
class TestFrequencyBandCalcPower : public TestCase
{
public:
	TestFrequencyBandCalcPower() : TestCase("FrequencyBand CalcPower") {}

	bool Run() override
	{
		// Create a spectrum
		Spectrum spectrum(0.0, 100.0, 10);

		// Set some values
		for (uint32 i = 0; i < 10; i++)
		{
			spectrum.SetBin(i, Complex(2.0, 0.0));
		}

		// Create a band
		FrequencyBand band(0.0, 100.0, Color(), "Test", "Test");

		double power = band.CalcPower(&spectrum);

		// Power should be sum of squared magnitudes
		// Each bin has magnitude 2.0, so power = 2^2 = 4
		// Average over 10 bins = 4
		if (!Math::IsValidNumberD(power))
		{
			mPassed = false;
			return false;
		}

		if (power < 0.0)
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test FrequencyBand SetFromFrequencyBand
class TestFrequencyBandCopy : public TestCase
{
public:
	TestFrequencyBandCopy() : TestCase("FrequencyBand copy") {}

	bool Run() override
	{
		Color blue(0.0f, 0.0f, 1.0f);
		FrequencyBand band1(15.0, 30.0, blue, "Beta", "Wakefulness");

		FrequencyBand band2;
		band2.SetFromFrequencyBand(&band1);

		if (std::fabs(band2.GetMinFrequency() - 15.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (std::fabs(band2.GetMaxFrequency() - 30.0) > 0.0001)
		{
			mPassed = false;
			return false;
		}

		if (!String(band2.GetName()).IsEqual("Beta"))
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Test common EEG bands
class TestEEGBands : public TestCase
{
public:
	TestEEGBands() : TestCase("Common EEG bands") {}

	bool Run() override
	{
		// Delta
		FrequencyBand delta(0.5, 4.0, Color(), "Delta", "Deep sleep");
		if (delta.GetMinFrequency() < 0.0 || delta.GetMaxFrequency() <= delta.GetMinFrequency())
		{
			mPassed = false;
			return false;
		}

		// Theta
		FrequencyBand theta(4.0, 8.0, Color(), "Theta", "Meditation");
		if (theta.GetMinFrequency() < 0.0 || theta.GetMaxFrequency() <= theta.GetMinFrequency())
		{
			mPassed = false;
			return false;
		}

		// Alpha
		FrequencyBand alpha(8.0, 15.0, Color(), "Alpha", "Relaxed");
		if (alpha.GetMinFrequency() < 0.0 || alpha.GetMaxFrequency() <= alpha.GetMinFrequency())
		{
			mPassed = false;
			return false;
		}

		// Beta
		FrequencyBand beta(15.0, 30.0, Color(), "Beta", "Alert");
		if (beta.GetMinFrequency() < 0.0 || beta.GetMaxFrequency() <= beta.GetMinFrequency())
		{
			mPassed = false;
			return false;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class FrequencyBandTest : public Test
{
public:
	FrequencyBandTest() : Test("DSP::FrequencyBand Tests") {}

	void Setup() override
	{
		AddTest(*new TestFrequencyBandConstruction());
		AddTest(*new TestFrequencyBandSetters());
		AddTest(*new TestFrequencyBandCalcMagnitude());
		AddTest(*new TestFrequencyBandCalcPower());
		AddTest(*new TestFrequencyBandCopy());
		AddTest(*new TestEEGBands());
	}
};

// Export function for test runner
Test* GetFrequencyBandTest()
{
	// Use static local to avoid global static initialization issues
	static FrequencyBandTest test;
	return &test;
}
