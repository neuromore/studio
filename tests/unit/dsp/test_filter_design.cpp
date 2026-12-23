/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Filter design tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/Filter.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test filter settings creation
class TestFilterSettingsCreate : public TestCase
{
public:
	TestFilterSettingsCreate() : TestCase("Filter settings create") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		bool passed = true;  // Default construction should work
		mPassed = passed;
		return passed;
	}
};

// Test filter settings lowpass type
class TestFilterSettingsLowpass : public TestCase
{
public:
	TestFilterSettingsLowpass() : TestCase("Filter settings lowpass") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterType = Filter::LOWPASS;

		bool passed = (settings.mFilterType == Filter::LOWPASS);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings highpass type
class TestFilterSettingsHighpass : public TestCase
{
public:
	TestFilterSettingsHighpass() : TestCase("Filter settings highpass") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterType = Filter::HIGHPASS;

		bool passed = (settings.mFilterType == Filter::HIGHPASS);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings bandpass type
class TestFilterSettingsBandpass : public TestCase
{
public:
	TestFilterSettingsBandpass() : TestCase("Filter settings bandpass") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterType = Filter::BANDPASS;

		bool passed = (settings.mFilterType == Filter::BANDPASS);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings sample rate
class TestFilterSettingsSampleRate : public TestCase
{
public:
	TestFilterSettingsSampleRate() : TestCase("Filter settings sample rate") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 256.0;

		bool passed = (std::fabs(settings.mSampleRate - 256.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings order
class TestFilterSettingsOrder : public TestCase
{
public:
	TestFilterSettingsOrder() : TestCase("Filter settings order") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterOrder = 4;

		bool passed = (settings.mFilterOrder == 4);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings low cutoff
class TestFilterSettingsLowCutoff : public TestCase
{
public:
	TestFilterSettingsLowCutoff() : TestCase("Filter settings low cutoff") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mLowCutFrequency = 10.0;

		bool passed = (std::fabs(settings.mLowCutFrequency - 10.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings high cutoff
class TestFilterSettingsHighCutoff : public TestCase
{
public:
	TestFilterSettingsHighCutoff() : TestCase("Filter settings high cutoff") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mHighCutFrequency = 30.0;

		bool passed = (std::fabs(settings.mHighCutFrequency - 30.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test filter Butterworth method
class TestFilterMethodButterworth : public TestCase
{
public:
	TestFilterMethodButterworth() : TestCase("Filter method Butterworth") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterMethod = Filter::BUTTERWORTH;

		bool passed = (settings.mFilterMethod == Filter::BUTTERWORTH);
		mPassed = passed;
		return passed;
	}
};

// Test filter Chebyshev method
class TestFilterMethodChebyshev : public TestCase
{
public:
	TestFilterMethodChebyshev() : TestCase("Filter method Chebyshev") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterMethod = Filter::CHEBYSHEV;

		bool passed = (settings.mFilterMethod == Filter::CHEBYSHEV);
		mPassed = passed;
		return passed;
	}
};

// Test filter coefficients
class TestFilterCoefficients : public TestCase
{
public:
	TestFilterCoefficients() : TestCase("Filter coefficients") {}

	bool Run() override
	{
		Filter::FilterCoefficients coeffs(4, 4);
		bool passed = (coeffs.mNumPoles == 4 && coeffs.mNumZeroes == 4);
		mPassed = passed;
		return passed;
	}
};

// Test filter coefficients clear
class TestFilterCoefficientsClear : public TestCase
{
public:
	TestFilterCoefficientsClear() : TestCase("Filter coefficients clear") {}

	bool Run() override
	{
		Filter::FilterCoefficients coeffs(4, 4);
		coeffs.Clear();

		bool passed = !coeffs.IsInitialized();
		mPassed = passed;
		return passed;
	}
};

// Main test class
class FilterDesignTest : public Test
{
public:
	FilterDesignTest() : Test("DSP::Filter Design") {}

	void Setup() override
	{
		AddTest(*new TestFilterSettingsCreate());
		AddTest(*new TestFilterSettingsLowpass());
		AddTest(*new TestFilterSettingsHighpass());
		AddTest(*new TestFilterSettingsBandpass());
		AddTest(*new TestFilterSettingsSampleRate());
		AddTest(*new TestFilterSettingsOrder());
		AddTest(*new TestFilterSettingsLowCutoff());
		AddTest(*new TestFilterSettingsHighCutoff());
		AddTest(*new TestFilterMethodButterworth());
		AddTest(*new TestFilterMethodChebyshev());
		AddTest(*new TestFilterCoefficients());
		AddTest(*new TestFilterCoefficientsClear());
	}
};

Test* GetFilterDesignTest()
{
	static FilterDesignTest test;
	return &test;
}
