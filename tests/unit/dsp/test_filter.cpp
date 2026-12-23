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
** ensure the neuromore Public License requirements will be met:**
** https://neuromore.com/npl
**
****************************************************************************/

// include required headers
#include <Engine/Core/Test.h>
#include <Engine/DSP/Filter.h>
#include <Engine/DSP/FilterGenerator.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Butterworth lowpass filter
class TestButterworthLowpass : public TestCase
{
public:
	TestButterworthLowpass() : TestCase("Butterworth lowpass filter") {}

	bool Run() override
	{
		std::cout << "  Creating FilterSettings...\n"; std::cout.flush();
		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 0.0;
		settings.mHighCutFrequency = 10.0;

		std::cout << "  Creating FilterGenerator...\n"; std::cout.flush();
		// Generate filter coefficients
		FilterGenerator generator;
		std::cout << "  Calling ComputeCoefficients...\n"; std::cout.flush();
		generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

		std::cout << "  Creating Filter...\n"; std::cout.flush();
		Filter* filter = new Filter(&settings);

		if (filter == nullptr)
		{
			mPassed = false;
			return false;
		}

		std::cout << "  Calling Evaluate...\n"; std::cout.flush();
		// Test that filter produces valid output
		double output = filter->Evaluate(1.0);
		if (!Math::IsValidNumberD(output))
		{
			delete filter;
			mPassed = false;
			return false;
		}

		delete filter;
		mPassed = true;
		return true;
	}
};

// Test Butterworth highpass filter
class TestButterworthHighpass : public TestCase
{
public:
	TestButterworthHighpass() : TestCase("Butterworth highpass filter") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::HIGHPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 10.0;
		settings.mHighCutFrequency = 0.0;

		// Generate filter coefficients
		FilterGenerator generator;
		generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

		Filter* filter = new Filter(&settings);

		if (filter == nullptr)
		{
			mPassed = false;
			return false;
		}

		// Test evaluation
		double output = filter->Evaluate(1.0);
		if (!Math::IsValidNumberD(output))
		{
			delete filter;
			mPassed = false;
			return false;
		}

		delete filter;
		mPassed = true;
		return true;
	}
};

// Test Butterworth bandpass filter
class TestButterworthBandpass : public TestCase
{
public:
	TestButterworthBandpass() : TestCase("Butterworth bandpass filter") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::BANDPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 5.0;
		settings.mHighCutFrequency = 15.0;

		// Generate filter coefficients
		FilterGenerator generator;
		generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

		Filter* filter = new Filter(&settings);

		if (filter == nullptr)
		{
			mPassed = false;
			return false;
		}

		double output = filter->Evaluate(1.0);
		if (!Math::IsValidNumberD(output))
		{
			delete filter;
			mPassed = false;
			return false;
		}

		delete filter;
		mPassed = true;
		return true;
	}
};

// Test Butterworth bandstop filter
class TestButterworthBandstop : public TestCase
{
public:
	TestButterworthBandstop() : TestCase("Butterworth bandstop filter") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::BANDSTOP;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 5.0;
		settings.mHighCutFrequency = 15.0;

		// Generate filter coefficients
		FilterGenerator generator;
		generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

		Filter* filter = new Filter(&settings);

		if (filter == nullptr)
		{
			mPassed = false;
			return false;
		}

		double output = filter->Evaluate(1.0);
		if (!Math::IsValidNumberD(output))
		{
			delete filter;
			mPassed = false;
			return false;
		}

		delete filter;
		mPassed = true;
		return true;
	}
};

// Test filter signal processing
class TestFilterSignalProcessing : public TestCase
{
public:
	TestFilterSignalProcessing() : TestCase("Filter signal processing") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 0.0;
		settings.mHighCutFrequency = 10.0;

		// Generate filter coefficients
		FilterGenerator generator;
		generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);

		Filter* filter = new Filter(&settings);

		if (filter == nullptr)
		{
			mPassed = false;
			return false;
		}

		// Process a sequence of samples
		for (int i = 0; i < 100; i++)
		{
			double input = std::sin(2.0 * Math::pi * 5.0 * i / 100.0);
			double output = filter->Evaluate(input);

			if (!Math::IsValidNumberD(output))
			{
				delete filter;
				mPassed = false;
				return false;
			}
		}

		delete filter;
		mPassed = true;
		return true;
	}
};

// Test high order Butterworth filter
class TestHighOrderFilter : public TestCase
{
public:
	TestHighOrderFilter() : TestCase("High order Butterworth filter") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 8;
		settings.mLowCutFrequency = 0.0;
		settings.mHighCutFrequency = 20.0;

		FilterGenerator generator;
		generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);
		Filter* filter = new Filter(&settings);

		if (filter == nullptr)
		{
			mPassed = false;
			return false;
		}

		double output = filter->Evaluate(1.0);
		if (!Math::IsValidNumberD(output))
		{
			delete filter;
			mPassed = false;
			return false;
		}

		delete filter;
		mPassed = true;
		return true;
	}
};

// Test filter stability with zero input
class TestFilterZeroInput : public TestCase
{
public:
	TestFilterZeroInput() : TestCase("Filter with zero input") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 100.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 4;
		settings.mLowCutFrequency = 0.0;
		settings.mHighCutFrequency = 10.0;

		FilterGenerator generator;
		generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);
		Filter* filter = new Filter(&settings);

		if (filter == nullptr)
		{
			mPassed = false;
			return false;
		}

		for (int i = 0; i < 100; i++)
		{
			double output = filter->Evaluate(0.0);
			if (!Math::IsValidNumberD(output))
			{
				delete filter;
				mPassed = false;
				return false;
			}
		}

		delete filter;
		mPassed = true;
		return true;
	}
};

// Test various filter orders
class TestVariousFilterOrders : public TestCase
{
public:
	TestVariousFilterOrders() : TestCase("Various Butterworth filter orders") {}

	bool Run() override
	{
		// Test orders 1-10
		for (int order = 1; order <= 10; order++)
		{
			Filter::FilterSettings settings;
			settings.mSampleRate = 100.0;
			settings.mFilterType = Filter::LOWPASS;
			settings.mFilterMethod = Filter::BUTTERWORTH;
			settings.mFilterOrder = order;
			settings.mLowCutFrequency = 0.0;
			settings.mHighCutFrequency = 10.0;

			FilterGenerator generator;
			generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);
			Filter* filter = new Filter(&settings);

			if (filter == nullptr)
			{
				mPassed = false;
				return false;
			}

			double output = filter->Evaluate(1.0);
			if (!Math::IsValidNumberD(output))
			{
				delete filter;
				mPassed = false;
				return false;
			}

			delete filter;
		}

		mPassed = true;
		return true;
	}
};

// Test multiple filter types with same settings
class TestAllFilterTypes : public TestCase
{
public:
	TestAllFilterTypes() : TestCase("All Butterworth filter types") {}

	bool Run() override
	{
		Filter::EFilterType types[] = {
			Filter::LOWPASS,
			Filter::HIGHPASS,
			Filter::BANDPASS,
			Filter::BANDSTOP
		};

		for (int i = 0; i < 4; i++)
		{
			Filter::FilterSettings settings;
			settings.mSampleRate = 200.0;
			settings.mFilterType = types[i];
			settings.mFilterMethod = Filter::BUTTERWORTH;
			settings.mFilterOrder = 4;
			settings.mLowCutFrequency = 10.0;
			settings.mHighCutFrequency = 30.0;

			FilterGenerator generator;
			generator.ComputeCoefficients(&settings, FilterGenerator::AUTOMATIC);
			Filter* filter = new Filter(&settings);

			if (filter == nullptr)
			{
				mPassed = false;
				return false;
			}

			// Process several samples
			for (int j = 0; j < 10; j++)
			{
				double output = filter->Evaluate(1.0);
				if (!Math::IsValidNumberD(output))
				{
					delete filter;
					mPassed = false;
					return false;
				}
			}

			delete filter;
		}

		mPassed = true;
		return true;
	}
};

// Main test class
class FilterTest : public Test
{
public:
	FilterTest() : Test("DSP::Filter Tests") {}

	void Setup() override
	{
		AddTest(*new TestButterworthLowpass());
		AddTest(*new TestButterworthHighpass());
		AddTest(*new TestButterworthBandpass());
		AddTest(*new TestButterworthBandstop());
		AddTest(*new TestFilterSignalProcessing());
		AddTest(*new TestHighOrderFilter());
		AddTest(*new TestFilterZeroInput());
		AddTest(*new TestVariousFilterOrders());
		AddTest(*new TestAllFilterTypes());
	}
};

// Export function for test runner
Test* GetFilterTest()
{
	static FilterTest* test = nullptr;
	if (test == nullptr)
	{
		test = new FilterTest();
	}
	return test;
}
