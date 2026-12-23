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
#include <Engine/DSP/SpectrumAnalyzerSettings.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test SpectrumAnalyzerSettings default construction
class TestSpectrumAnalyzerSettingsConstruction : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsConstruction() : TestCase("SpectrumAnalyzerSettings default construction") {}

	bool Run() override
	{
		SpectrumAnalyzerSettings settings;

		// If we got here without crash, construction was successful
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test SpectrumAnalyzerSettings SetFFTOrder
class TestSpectrumAnalyzerSettingsSetFFTOrder : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsSetFFTOrder() : TestCase("SpectrumAnalyzerSettings SetFFTOrder") {}

	bool Run() override
	{
		SpectrumAnalyzerSettings settings;
		settings.SetFFTOrder(8);

		bool passed = (settings.GetFFTOrder() == 8);

		mPassed = passed;
		return passed;
	}
};

// Test SpectrumAnalyzerSettings GetNumFFTSamples
class TestSpectrumAnalyzerSettingsGetNumFFTSamples : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsGetNumFFTSamples() : TestCase("SpectrumAnalyzerSettings GetNumFFTSamples") {}

	bool Run() override
	{
		SpectrumAnalyzerSettings settings;
		settings.SetFFTOrder(8);

		// FFT order 8 means 2^8 = 256 samples
		bool passed = (settings.GetNumFFTSamples() == 256);

		mPassed = passed;
		return passed;
	}
};

// Test SpectrumAnalyzerSettings GetNumFFTBins
class TestSpectrumAnalyzerSettingsGetNumFFTBins : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsGetNumFFTBins() : TestCase("SpectrumAnalyzerSettings GetNumFFTBins") {}

	bool Run() override
	{
		SpectrumAnalyzerSettings settings;
		settings.SetFFTOrder(8);

		// FFT bins = samples/2 + 1 = 256/2 + 1 = 129
		bool passed = (settings.GetNumFFTBins() == 129);

		mPassed = passed;
		return passed;
	}
};

// Test SpectrumAnalyzerSettings GetFFTSettings
class TestSpectrumAnalyzerSettingsGetFFTSettings : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsGetFFTSettings() : TestCase("SpectrumAnalyzerSettings GetFFTSettings") {}

	bool Run() override
	{
		SpectrumAnalyzerSettings settings;
		settings.SetFFTOrder(7);

		const FFTProcessor::FFTSettings& fftSettings = settings.GetFFTSettings();

		bool passed = (fftSettings.mFFTOrder == 7);
		passed = passed && (fftSettings.mNumFFTSamples == 128);

		mPassed = passed;
		return passed;
	}
};

// Test SpectrumAnalyzerSettings GetWindowFunction
class TestSpectrumAnalyzerSettingsGetWindowFunction : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsGetWindowFunction() : TestCase("SpectrumAnalyzerSettings GetWindowFunction") {}

	bool Run() override
	{
		SpectrumAnalyzerSettings settings;

		WindowFunction* windowFunc = settings.GetWindowFunction();

		bool passed = (windowFunc != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test SpectrumAnalyzerSettings SetNumWindowShiftSamples
class TestSpectrumAnalyzerSettingsSetNumWindowShiftSamples : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsSetNumWindowShiftSamples() : TestCase("SpectrumAnalyzerSettings SetNumWindowShiftSamples") {}

	bool Run() override
	{
		SpectrumAnalyzerSettings settings;
		settings.SetNumWindowShiftSamples(64);

		bool passed = (settings.GetNumWindowShiftSamples() == 64);

		mPassed = passed;
		return passed;
	}
};

// Test SpectrumAnalyzerSettings GetNumFrequencyBands
class TestSpectrumAnalyzerSettingsGetNumFrequencyBands : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsGetNumFrequencyBands() : TestCase("SpectrumAnalyzerSettings GetNumFrequencyBands") {}

	bool Run() override
	{
		SpectrumAnalyzerSettings settings;

		// Default has 6 frequency bands (Delta, Theta, Alpha, SMR, Beta, Gamma)
		bool passed = (settings.GetNumFrequencyBands() == 6);

		mPassed = passed;
		return passed;
	}
};

// Test SpectrumAnalyzerSettings FFT order bounds
class TestSpectrumAnalyzerSettingsFFTOrderBounds : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsFFTOrderBounds() : TestCase("SpectrumAnalyzerSettings FFT order bounds") {}

	bool Run() override
	{
		SpectrumAnalyzerSettings settings;

		// Test various FFT orders
		settings.SetFFTOrder(4);  // 16 samples
		bool passed = (settings.GetNumFFTSamples() == 16);

		settings.SetFFTOrder(10);  // 1024 samples
		passed = passed && (settings.GetNumFFTSamples() == 1024);

		settings.SetFFTOrder(12);  // 4096 samples
		passed = passed && (settings.GetNumFFTSamples() == 4096);

		mPassed = passed;
		return passed;
	}
};

// Regression test: a default constructed settings object must already have a usable FFT
// size. SetFFTOrder() used to skip the mNumFFTSamples update when the requested order
// equalled the FFTSettings default, which left the sample count uninitialized and made the
// whole spectrum pipeline run on a garbage FFT size.
class TestSpectrumAnalyzerSettingsDefaultFFTSize : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsDefaultFFTSize() : TestCase("SpectrumAnalyzerSettings default FFT size is consistent") {}

	bool Run() override
	{
		SpectrumAnalyzerSettings settings;

		const uint32 order = settings.GetFFTOrder();

		bool passed = true;
		passed &= (order == 9);
		passed &= (settings.GetNumFFTSamples() == 512);
		passed &= (settings.GetNumFFTBins() == 257);

		mPassed = passed;
		return passed;
	}
};

// Regression test: setting the order that is already active must still leave the sample
// count in agreement with it, for every order the UI can produce.
class TestSpectrumAnalyzerSettingsSetSameFFTOrder : public TestCase
{
public:
	TestSpectrumAnalyzerSettingsSetSameFFTOrder() : TestCase("SpectrumAnalyzerSettings re-setting the same FFT order") {}

	bool Run() override
	{
		bool passed = true;

		// the slider offers orders 5 to 13
		for (uint32 order = 5; order <= 13; ++order)
		{
			SpectrumAnalyzerSettings settings;

			const uint32 expectedSamples = 1u << order;

			// set it twice, the second call is the one that used to be skipped
			settings.SetFFTOrder(order);
			settings.SetFFTOrder(order);

			passed &= (settings.GetFFTOrder() == order);
			passed &= (settings.GetNumFFTSamples() == expectedSamples);
			passed &= (settings.GetNumFFTBins() == expectedSamples / 2 + 1);
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SpectrumAnalyzerSettingsTest : public Test
{
public:
	SpectrumAnalyzerSettingsTest() : Test("DSP::SpectrumAnalyzerSettings Tests") {}

	void Setup() override
	{
		AddTest(*new TestSpectrumAnalyzerSettingsConstruction());
		AddTest(*new TestSpectrumAnalyzerSettingsSetFFTOrder());
		AddTest(*new TestSpectrumAnalyzerSettingsGetNumFFTSamples());
		AddTest(*new TestSpectrumAnalyzerSettingsGetNumFFTBins());
		AddTest(*new TestSpectrumAnalyzerSettingsGetFFTSettings());
		AddTest(*new TestSpectrumAnalyzerSettingsGetWindowFunction());
		AddTest(*new TestSpectrumAnalyzerSettingsSetNumWindowShiftSamples());
		AddTest(*new TestSpectrumAnalyzerSettingsGetNumFrequencyBands());
		AddTest(*new TestSpectrumAnalyzerSettingsFFTOrderBounds());
		AddTest(*new TestSpectrumAnalyzerSettingsDefaultFFTSize());
		AddTest(*new TestSpectrumAnalyzerSettingsSetSameFFTOrder());
	}
};

Test* GetSpectrumAnalyzerSettingsTest()
{
	static SpectrumAnalyzerSettingsTest test;
	return &test;
}
