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
#include <Engine/DSP/FilterGenerator.h>
#include <Engine/DSP/Filter.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test FilterGenerator default construction
class TestFilterGeneratorConstruction : public TestCase
{
public:
	TestFilterGeneratorConstruction() : TestCase("FilterGenerator default construction") {}

	bool Run() override
	{
		FilterGenerator generator;

		// If we got here without crash, construction was successful
		bool passed = true;

		mPassed = passed;
		return passed;
	}
};

// Test FilterGenerator TransformType enum
class TestFilterGeneratorTransformTypeEnum : public TestCase
{
public:
	TestFilterGeneratorTransformTypeEnum() : TestCase("FilterGenerator TransformType enum") {}

	bool Run() override
	{
		bool passed = (FilterGenerator::AUTOMATIC == 0);
		passed = passed && (FilterGenerator::BILINEAR_TRANSFORM == 1);
		passed = passed && (FilterGenerator::MATCHED_Z_TRANSFORM == 2);

		mPassed = passed;
		return passed;
	}
};

// Test FilterGenerator CreateFilter with Butterworth lowpass
class TestFilterGeneratorCreateButterworthLowpass : public TestCase
{
public:
	TestFilterGeneratorCreateButterworthLowpass() : TestCase("FilterGenerator CreateFilter Butterworth lowpass") {}

	bool Run() override
	{
		FilterGenerator generator;

		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 0.0;
		settings.mHighCutFrequency = 10.0;

		Filter* filter = generator.CreateFilter(&settings);

		bool passed = (filter != nullptr);

		delete filter;

		mPassed = passed;
		return passed;
	}
};

// Test FilterGenerator CreateFilter with Chebyshev lowpass
class TestFilterGeneratorCreateChebyshevLowpass : public TestCase
{
public:
	TestFilterGeneratorCreateChebyshevLowpass() : TestCase("FilterGenerator CreateFilter Chebyshev lowpass") {}

	bool Run() override
	{
		FilterGenerator generator;

		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::CHEBYSHEV;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 0.0;
		settings.mHighCutFrequency = 10.0;

		Filter* filter = generator.CreateFilter(&settings);

		bool passed = (filter != nullptr);

		delete filter;

		mPassed = passed;
		return passed;
	}
};

// Test FilterGenerator CreateFilter with highpass
class TestFilterGeneratorCreateHighpass : public TestCase
{
public:
	TestFilterGeneratorCreateHighpass() : TestCase("FilterGenerator CreateFilter highpass") {}

	bool Run() override
	{
		FilterGenerator generator;

		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::HIGHPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 5.0;
		settings.mHighCutFrequency = 50.0;

		Filter* filter = generator.CreateFilter(&settings);

		bool passed = (filter != nullptr);

		delete filter;

		mPassed = passed;
		return passed;
	}
};

// Test FilterGenerator CreateFilter with bandpass
class TestFilterGeneratorCreateBandpass : public TestCase
{
public:
	TestFilterGeneratorCreateBandpass() : TestCase("FilterGenerator CreateFilter bandpass") {}

	bool Run() override
	{
		FilterGenerator generator;

		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::BANDPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 5.0;
		settings.mHighCutFrequency = 15.0;

		Filter* filter = generator.CreateFilter(&settings);

		bool passed = (filter != nullptr);

		delete filter;

		mPassed = passed;
		return passed;
	}
};

// Test FilterGenerator CreateFilter with bandstop (notch)
class TestFilterGeneratorCreateBandstop : public TestCase
{
public:
	TestFilterGeneratorCreateBandstop() : TestCase("FilterGenerator CreateFilter bandstop") {}

	bool Run() override
	{
		FilterGenerator generator;

		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::BANDSTOP;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 8.0;
		settings.mHighCutFrequency = 12.0;

		Filter* filter = generator.CreateFilter(&settings);

		bool passed = (filter != nullptr);

		delete filter;

		mPassed = passed;
		return passed;
	}
};

// Test FilterGenerator ComputeCoefficients
class TestFilterGeneratorComputeCoefficients : public TestCase
{
public:
	TestFilterGeneratorComputeCoefficients() : TestCase("FilterGenerator ComputeCoefficients") {}

	bool Run() override
	{
		FilterGenerator generator;

		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 0.0;
		settings.mHighCutFrequency = 10.0;

		Filter::FilterCoefficients* coeffs = generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

		// Note: coeffs points to settings.mCoefficients, do not delete
		bool passed = (coeffs != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FilterGenerator with Bessel filter
class TestFilterGeneratorCreateBessel : public TestCase
{
public:
	TestFilterGeneratorCreateBessel() : TestCase("FilterGenerator CreateFilter Bessel") {}

	bool Run() override
	{
		FilterGenerator generator;

		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BESSEL;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 0.0;
		settings.mHighCutFrequency = 10.0;

		Filter* filter = generator.CreateFilter(&settings);

		bool passed = (filter != nullptr);

		delete filter;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FilterGeneratorTest : public Test
{
public:
	FilterGeneratorTest() : Test("DSP::FilterGenerator Tests") {}

	void Setup() override
	{
		AddTest(*new TestFilterGeneratorConstruction());
		AddTest(*new TestFilterGeneratorTransformTypeEnum());
		AddTest(*new TestFilterGeneratorCreateButterworthLowpass());
		AddTest(*new TestFilterGeneratorCreateChebyshevLowpass());
		AddTest(*new TestFilterGeneratorCreateHighpass());
		AddTest(*new TestFilterGeneratorCreateBandpass());
		AddTest(*new TestFilterGeneratorCreateBandstop());
		AddTest(*new TestFilterGeneratorComputeCoefficients());
		AddTest(*new TestFilterGeneratorCreateBessel());
	}
};

Test* GetFilterGeneratorTest()
{
	static FilterGeneratorTest test;
	return &test;
}
