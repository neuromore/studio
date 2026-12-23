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
#include <Engine/DSP/Filter.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test FilterSettings default constructor
class TestFilterSettingsDefault : public TestCase
{
public:
	TestFilterSettingsDefault() : TestCase("FilterSettings default constructor") {}

	bool Run() override
	{
		Filter::FilterSettings settings;

		bool passed = (settings.mFilterOrder > 0);
		passed = passed && (settings.mSampleRate >= 0);

		mPassed = passed;
		return passed;
	}
};

// Test Filter GetFilterMethodName
class TestFilterGetMethodName : public TestCase
{
public:
	TestFilterGetMethodName() : TestCase("Filter GetFilterMethodName") {}

	bool Run() override
	{
		bool passed = true;

		const char* name = Filter::GetFilterMethodName(Filter::BUTTERWORTH);
		passed = passed && (name != nullptr);

		name = Filter::GetFilterMethodName(Filter::BESSEL);
		passed = passed && (name != nullptr);

		name = Filter::GetFilterMethodName(Filter::CHEBYSHEV);
		passed = passed && (name != nullptr);

		name = Filter::GetFilterMethodName(Filter::HANN);
		passed = passed && (name != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test Filter GetFilterTypeName
class TestFilterGetTypeName : public TestCase
{
public:
	TestFilterGetTypeName() : TestCase("Filter GetFilterTypeName") {}

	bool Run() override
	{
		bool passed = true;

		const char* name = Filter::GetFilterTypeName(Filter::LOWPASS);
		passed = passed && (name != nullptr);

		name = Filter::GetFilterTypeName(Filter::HIGHPASS);
		passed = passed && (name != nullptr);

		name = Filter::GetFilterTypeName(Filter::BANDPASS);
		passed = passed && (name != nullptr);

		name = Filter::GetFilterTypeName(Filter::BANDSTOP);
		passed = passed && (name != nullptr);

		mPassed = passed;
		return passed;
	}
};

// Test FilterCoefficients
class TestFilterCoefficients : public TestCase
{
public:
	TestFilterCoefficients() : TestCase("FilterCoefficients") {}

	bool Run() override
	{
		Filter::FilterCoefficients coeffs(4, 4);

		bool passed = (coeffs.mNumZeroes == 4);
		passed = passed && (coeffs.mNumPoles == 4);

		coeffs.Clear();
		passed = passed && !coeffs.IsInitialized();

		mPassed = passed;
		return passed;
	}
};

// Test Filter enum ranges
class TestFilterEnumRanges : public TestCase
{
public:
	TestFilterEnumRanges() : TestCase("Filter enum ranges") {}

	bool Run() override
	{
		bool passed = (Filter::NUM_FILTERTYPES == 4);
		passed = passed && (Filter::NUM_FILTERMETHODS >= 5);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FilterExtendedTest : public Test
{
public:
	FilterExtendedTest() : Test("DSP::Filter Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestFilterSettingsDefault());
		AddTest(*new TestFilterGetMethodName());
		AddTest(*new TestFilterGetTypeName());
		AddTest(*new TestFilterCoefficients());
		AddTest(*new TestFilterEnumRanges());
	}
};

Test* GetFilterExtendedTest()
{
	static FilterExtendedTest test;
	return &test;
}
