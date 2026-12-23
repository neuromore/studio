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
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

/**
 * Integration tests for cascaded filter chains
 * Tests multiple filters in series and their combined effects
 */

// First-order IIR low-pass filter
static std::vector<double> LowPass(const std::vector<double>& input, double alpha)
{
	std::vector<double> output(input.size());
	if (input.empty()) return output;

	output[0] = alpha * input[0];
	for (size_t i = 1; i < input.size(); ++i)
	{
		output[i] = alpha * input[i] + (1.0 - alpha) * output[i - 1];
	}
	return output;
}

// First-order IIR high-pass filter (complement of low-pass)
static std::vector<double> HighPass(const std::vector<double>& input, double alpha)
{
	std::vector<double> lowPassed = LowPass(input, alpha);
	std::vector<double> output(input.size());

	for (size_t i = 0; i < input.size(); ++i)
	{
		output[i] = input[i] - lowPassed[i];
	}
	return output;
}

// Band-pass = low-pass then high-pass
static std::vector<double> BandPass(const std::vector<double>& input,
									double lowAlpha, double highAlpha)
{
	std::vector<double> lowPassed = LowPass(input, lowAlpha);
	return HighPass(lowPassed, highAlpha);
}

// Calculate signal energy
static double CalcEnergy(const std::vector<double>& signal)
{
	double energy = 0.0;
	for (double val : signal)
		energy += val * val;
	return energy;
}

// Calculate signal RMS
static double CalcRMS(const std::vector<double>& signal)
{
	if (signal.empty()) return 0.0;
	return std::sqrt(CalcEnergy(signal) / signal.size());
}

// Test cascaded low-pass filters
class TestFilterChainCascadedLowPass : public TestCase
{
public:
	TestFilterChainCascadedLowPass() : TestCase("Filter Chain Cascaded low-pass") {}

	bool Run() override
	{
		bool passed = true;

		// Generate high-frequency noise
		uint32 numSamples = 512;
		std::vector<double> signal(numSamples);

		for (uint32 i = 0; i < numSamples; ++i)
		{
			// High frequency component
			signal[i] = std::sin(2.0 * Math::pi * 50.0 * i / 256.0);
		}

		double inputRMS = CalcRMS(signal);

		// Single low-pass
		std::vector<double> single = LowPass(signal, 0.1);
		double singleRMS = CalcRMS(single);

		// Cascaded low-pass (2 stages)
		std::vector<double> cascaded = LowPass(LowPass(signal, 0.1), 0.1);
		double cascadedRMS = CalcRMS(cascaded);

		// Cascaded should attenuate more than single
		if (cascadedRMS >= singleRMS)
			passed = false;

		// Both should attenuate the high frequency
		if (singleRMS >= inputRMS)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test band-pass filter chain
class TestFilterChainBandPass : public TestCase
{
public:
	TestFilterChainBandPass() : TestCase("Filter Chain Band-pass behavior") {}

	bool Run() override
	{
		bool passed = true;

		uint32 numSamples = 512;
		double sampleRate = 256.0;

		// Generate signal with multiple frequency components
		std::vector<double> signal(numSamples);
		for (uint32 i = 0; i < numSamples; ++i)
		{
			double t = i / sampleRate;
			// Low freq (2 Hz) + mid freq (10 Hz) + high freq (50 Hz)
			signal[i] = std::sin(2.0 * Math::pi * 2.0 * t) +
						std::sin(2.0 * Math::pi * 10.0 * t) +
						std::sin(2.0 * Math::pi * 50.0 * t);
		}

		// Band-pass to isolate mid frequency
		std::vector<double> bandPassed = BandPass(signal, 0.3, 0.05);

		// Should have less energy than original (removed low and high)
		double inputEnergy = CalcEnergy(signal);
		double outputEnergy = CalcEnergy(bandPassed);

		if (outputEnergy >= inputEnergy)
			passed = false;

		// Should still have some energy (mid frequency passes)
		if (outputEnergy < 0.01)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test filter chain with DC signal
class TestFilterChainDCBehavior : public TestCase
{
public:
	TestFilterChainDCBehavior() : TestCase("Filter Chain DC behavior") {}

	bool Run() override
	{
		bool passed = true;

		uint32 numSamples = 256;
		double dcLevel = 10.0;

		std::vector<double> dcSignal(numSamples, dcLevel);

		// Low-pass should preserve DC
		std::vector<double> lowPassed = LowPass(dcSignal, 0.1);

		// After settling, should be close to DC level
		double finalValue = lowPassed[numSamples - 1];
		if (std::fabs(finalValue - dcLevel) > 0.1)
			passed = false;

		// High-pass should remove DC
		std::vector<double> highPassed = HighPass(dcSignal, 0.1);

		// After settling, should be close to zero
		finalValue = highPassed[numSamples - 1];
		if (std::fabs(finalValue) > 0.5)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test filter chain order independence (for cascaded same-type filters)
class TestFilterChainOrderIndependence : public TestCase
{
public:
	TestFilterChainOrderIndependence() : TestCase("Filter Chain Order independence") {}

	bool Run() override
	{
		bool passed = true;

		uint32 numSamples = 256;
		std::vector<double> signal(numSamples);

		for (uint32 i = 0; i < numSamples; ++i)
		{
			signal[i] = std::sin(2.0 * Math::pi * 20.0 * i / 256.0);
		}

		// Two different alpha values
		double alpha1 = 0.2;
		double alpha2 = 0.3;

		// Order 1: alpha1 then alpha2
		std::vector<double> order1 = LowPass(LowPass(signal, alpha1), alpha2);

		// Order 2: alpha2 then alpha1
		std::vector<double> order2 = LowPass(LowPass(signal, alpha2), alpha1);

		// Results should be nearly identical (LTI system property)
		double maxDiff = 0.0;
		for (uint32 i = 0; i < numSamples; ++i)
		{
			double diff = std::fabs(order1[i] - order2[i]);
			if (diff > maxDiff) maxDiff = diff;
		}

		// Allow small numerical differences
		if (maxDiff > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test filter chain stability
class TestFilterChainStability : public TestCase
{
public:
	TestFilterChainStability() : TestCase("Filter Chain Stability") {}

	bool Run() override
	{
		bool passed = true;

		// Impulse response test
		uint32 numSamples = 1000;
		std::vector<double> impulse(numSamples, 0.0);
		impulse[0] = 1.0;

		// Apply multiple filter stages
		std::vector<double> filtered = impulse;
		for (int stage = 0; stage < 5; ++stage)
		{
			filtered = LowPass(filtered, 0.2);
		}

		// Output should decay, not grow
		double maxValue = 0.0;
		for (double val : filtered)
		{
			if (std::fabs(val) > maxValue)
				maxValue = std::fabs(val);
		}

		// Max should be bounded (no more than impulse amplitude)
		if (maxValue > 1.0)
			passed = false;

		// Should decay toward zero
		if (std::fabs(filtered[numSamples - 1]) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class FilterChainIntegrationTest : public Test
{
public:
	FilterChainIntegrationTest() : Test("Integration::Filter Chain Tests") {}

	void Setup() override
	{
		AddTest(*new TestFilterChainCascadedLowPass());
		AddTest(*new TestFilterChainBandPass());
		AddTest(*new TestFilterChainDCBehavior());
		AddTest(*new TestFilterChainOrderIndependence());
		AddTest(*new TestFilterChainStability());
	}
};

Test* GetFilterChainIntegrationTest()
{
	static FilterChainIntegrationTest test;
	return &test;
}
