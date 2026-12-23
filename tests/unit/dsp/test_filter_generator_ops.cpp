/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** neuromore Public License Usage
** Filter generator operations tests
****************************************************************************/

#include <Engine/Core/Test.h>
#include <Engine/DSP/FilterGenerator.h>
#include <Engine/DSP/Filter.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test filter generator creation
class TestFilterGenCreation : public TestCase
{
public:
	TestFilterGenCreation() : TestCase("FilterGen creation") {}

	bool Run() override
	{
		FilterGenerator gen;
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test filter settings creation
class TestFilterSettingsCreation : public TestCase
{
public:
	TestFilterSettingsCreation() : TestCase("FilterSettings creation") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Test filter settings set sample rate
class TestFilterSettingsSampleRate : public TestCase
{
public:
	TestFilterSettingsSampleRate() : TestCase("FilterSettings sample rate") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mSampleRate = 256.0;
		bool passed = (std::fabs(settings.mSampleRate - 256.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings set type lowpass
class TestFilterSettingsTypeLowpass : public TestCase
{
public:
	TestFilterSettingsTypeLowpass() : TestCase("FilterSettings type lowpass") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterType = Filter::LOWPASS;
		bool passed = (settings.mFilterType == Filter::LOWPASS);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings set type highpass
class TestFilterSettingsTypeHighpass : public TestCase
{
public:
	TestFilterSettingsTypeHighpass() : TestCase("FilterSettings type highpass") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterType = Filter::HIGHPASS;
		bool passed = (settings.mFilterType == Filter::HIGHPASS);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings set type bandpass
class TestFilterSettingsTypeBandpass : public TestCase
{
public:
	TestFilterSettingsTypeBandpass() : TestCase("FilterSettings type bandpass") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterType = Filter::BANDPASS;
		bool passed = (settings.mFilterType == Filter::BANDPASS);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings set type bandstop
class TestFilterSettingsTypeBandstop : public TestCase
{
public:
	TestFilterSettingsTypeBandstop() : TestCase("FilterSettings type bandstop") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterType = Filter::BANDSTOP;
		bool passed = (settings.mFilterType == Filter::BANDSTOP);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings set method butterworth
class TestFilterSettingsButterworth : public TestCase
{
public:
	TestFilterSettingsButterworth() : TestCase("FilterSettings butterworth") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		bool passed = (settings.mFilterMethod == Filter::BUTTERWORTH);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings set filter order
class TestFilterSettingsOrder : public TestCase
{
public:
	TestFilterSettingsOrder() : TestCase("FilterSettings order") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mFilterOrder = 4;
		bool passed = (settings.mFilterOrder == 4);
		mPassed = passed;
		return passed;
	}
};

// Test filter settings set cutoff frequencies
class TestFilterSettingsCutoff : public TestCase
{
public:
	TestFilterSettingsCutoff() : TestCase("FilterSettings cutoff") {}

	bool Run() override
	{
		Filter::FilterSettings settings;
		settings.mLowCutFrequency = 10.0;
		settings.mHighCutFrequency = 50.0;
		bool passed = (std::fabs(settings.mLowCutFrequency - 10.0) < 0.001 &&
		               std::fabs(settings.mHighCutFrequency - 50.0) < 0.001);
		mPassed = passed;
		return passed;
	}
};

// Test filter generator create filter
class TestFilterGenCreateFilter : public TestCase
{
public:
	TestFilterGenCreateFilter() : TestCase("FilterGen create filter") {}

	bool Run() override
	{
		FilterGenerator gen;
		Filter::FilterSettings settings;
		settings.mSampleRate = 256.0;
		settings.mFilterType = Filter::LOWPASS;
		settings.mFilterMethod = Filter::BUTTERWORTH;
		settings.mFilterOrder = 2;
		settings.mLowCutFrequency = 30.0;
		Filter* filter = gen.CreateFilter(&settings);
		bool passed = (filter != nullptr);
		if (filter != nullptr)
			delete filter;
		mPassed = passed;
		return passed;
	}
};

// Test filter coefficients creation
class TestFilterCoeffsCreation : public TestCase
{
public:
	TestFilterCoeffsCreation() : TestCase("FilterCoeffs creation") {}

	bool Run() override
	{
		Filter::FilterCoefficients coeffs(4, 4);
		bool passed = true;  // No crash
		mPassed = passed;
		return passed;
	}
};

// Main test class
class FilterGeneratorOpsTest : public Test
{
public:
	FilterGeneratorOpsTest() : Test("DSP::FilterGenerator Ops") {}

	void Setup() override
	{
		AddTest(*new TestFilterGenCreation());
		AddTest(*new TestFilterSettingsCreation());
		AddTest(*new TestFilterSettingsSampleRate());
		AddTest(*new TestFilterSettingsTypeLowpass());
		AddTest(*new TestFilterSettingsTypeHighpass());
		AddTest(*new TestFilterSettingsTypeBandpass());
		AddTest(*new TestFilterSettingsTypeBandstop());
		AddTest(*new TestFilterSettingsButterworth());
		AddTest(*new TestFilterSettingsOrder());
		AddTest(*new TestFilterSettingsCutoff());
		AddTest(*new TestFilterGenCreateFilter());
		AddTest(*new TestFilterCoeffsCreation());
	}
};

Test* GetFilterGeneratorOpsTest()
{
	static FilterGeneratorOpsTest test;
	return &test;
}
