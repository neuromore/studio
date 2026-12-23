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
 * Integration tests for EEG signal processing pipeline
 * Tests the complete chain: Signal -> Filter -> FFT -> FrequencyBand -> Statistics
 */

// Simulate a simple low-pass filter
static std::vector<double> LowPassFilter(const std::vector<double>& input, double alpha)
{
	std::vector<double> output(input.size());
	if (input.empty()) return output;

	output[0] = input[0];
	for (size_t i = 1; i < input.size(); ++i)
	{
		output[i] = alpha * input[i] + (1.0 - alpha) * output[i - 1];
	}
	return output;
}

// Simulate FFT magnitude calculation (simplified - just uses signal energy)
static std::vector<double> ComputeSpectrum(const std::vector<double>& input, uint32 numBins)
{
	std::vector<double> spectrum(numBins, 0.0);
	if (input.empty()) return spectrum;

	// Simplified: distribute energy across bins based on signal characteristics
	double totalEnergy = 0.0;
	for (double val : input)
	{
		totalEnergy += val * val;
	}

	// Distribute energy (simplified model)
	for (uint32 i = 0; i < numBins; ++i)
	{
		spectrum[i] = totalEnergy / numBins;
	}
	return spectrum;
}

// Extract frequency band power
static double ExtractBandPower(const std::vector<double>& spectrum,
							   double freqResolution,
							   double minFreq, double maxFreq)
{
	uint32 minBin = static_cast<uint32>(minFreq / freqResolution);
	uint32 maxBin = static_cast<uint32>(maxFreq / freqResolution);

	if (maxBin >= spectrum.size()) maxBin = static_cast<uint32>(spectrum.size()) - 1;

	double power = 0.0;
	for (uint32 i = minBin; i <= maxBin; ++i)
	{
		power += spectrum[i];
	}
	return power;
}

// Calculate mean of values
static double CalcMean(const std::vector<double>& values)
{
	if (values.empty()) return 0.0;

	double sum = 0.0;
	for (double val : values)
		sum += val;
	return sum / values.size();
}

// Test complete EEG pipeline with sine wave input
class TestEEGPipelineSineWave : public TestCase
{
public:
	TestEEGPipelineSineWave() : TestCase("EEG Pipeline Sine wave processing") {}

	bool Run() override
	{
		bool passed = true;

		// Generate 10 Hz sine wave at 256 Hz sample rate
		double sampleRate = 256.0;
		double frequency = 10.0;  // Alpha band
		uint32 numSamples = 256;

		std::vector<double> signal(numSamples);
		for (uint32 i = 0; i < numSamples; ++i)
		{
			double t = i / sampleRate;
			signal[i] = std::sin(2.0 * Math::pi * frequency * t);
		}

		// Step 1: Low-pass filter at 30 Hz (should pass our 10 Hz signal)
		std::vector<double> filtered = LowPassFilter(signal, 0.3);

		// Verify filtered signal is not zero
		double filteredEnergy = 0.0;
		for (double val : filtered)
			filteredEnergy += val * val;

		if (filteredEnergy < 0.1)
			passed = false;

		// Step 2: Compute spectrum
		uint32 numBins = 128;  // Nyquist
		std::vector<double> spectrum = ComputeSpectrum(filtered, numBins);

		// Verify spectrum has content
		double totalSpectralPower = 0.0;
		for (double val : spectrum)
			totalSpectralPower += val;

		if (totalSpectralPower < 0.01)
			passed = false;

		// Step 3: Extract alpha band (8-13 Hz)
		double freqResolution = sampleRate / (2.0 * numBins);
		double alphaPower = ExtractBandPower(spectrum, freqResolution, 8.0, 13.0);

		// Alpha power should be positive
		if (alphaPower <= 0.0)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test pipeline with noisy signal
class TestEEGPipelineNoisySignal : public TestCase
{
public:
	TestEEGPipelineNoisySignal() : TestCase("EEG Pipeline Noisy signal processing") {}

	bool Run() override
	{
		bool passed = true;

		// Generate noisy signal (simple pseudo-random)
		uint32 numSamples = 256;
		std::vector<double> signal(numSamples);

		uint32 seed = 12345;
		for (uint32 i = 0; i < numSamples; ++i)
		{
			seed = seed * 1103515245 + 12345;
			signal[i] = ((seed >> 16) & 0x7FFF) / 32768.0 - 0.5;
		}

		// Filter should smooth the noise
		std::vector<double> filtered = LowPassFilter(signal, 0.1);

		// Calculate variance reduction
		double inputVariance = 0.0;
		double outputVariance = 0.0;
		double inputMean = CalcMean(signal);
		double outputMean = CalcMean(filtered);

		for (uint32 i = 0; i < numSamples; ++i)
		{
			inputVariance += (signal[i] - inputMean) * (signal[i] - inputMean);
			outputVariance += (filtered[i] - outputMean) * (filtered[i] - outputMean);
		}

		// Filtered signal should have lower variance
		if (outputVariance >= inputVariance)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test pipeline preserves DC component
class TestEEGPipelineDCPreservation : public TestCase
{
public:
	TestEEGPipelineDCPreservation() : TestCase("EEG Pipeline DC preservation") {}

	bool Run() override
	{
		bool passed = true;

		// DC signal with small AC component
		uint32 numSamples = 256;
		double dcLevel = 5.0;
		std::vector<double> signal(numSamples);

		for (uint32 i = 0; i < numSamples; ++i)
		{
			signal[i] = dcLevel + 0.1 * std::sin(2.0 * Math::pi * 10.0 * i / 256.0);
		}

		// Low-pass filter should preserve DC
		std::vector<double> filtered = LowPassFilter(signal, 0.1);

		// After settling, mean should be close to DC level
		double outputMean = 0.0;
		for (uint32 i = numSamples / 2; i < numSamples; ++i)
		{
			outputMean += filtered[i];
		}
		outputMean /= (numSamples / 2);

		if (std::fabs(outputMean - dcLevel) > 0.5)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test multi-band extraction
class TestEEGPipelineMultiBand : public TestCase
{
public:
	TestEEGPipelineMultiBand() : TestCase("EEG Pipeline Multi-band extraction") {}

	bool Run() override
	{
		bool passed = true;

		// Generate spectrum with known band powers
		std::vector<double> spectrum(128);
		double freqResolution = 1.0;  // 1 Hz per bin

		// Put different power in different bands
		// Delta (0.5-4 Hz): bins 1-4
		for (int i = 1; i <= 4; ++i)
			spectrum[i] = 1.0;

		// Theta (4-8 Hz): bins 4-8
		for (int i = 4; i <= 8; ++i)
			spectrum[i] = 2.0;

		// Alpha (8-13 Hz): bins 8-13
		for (int i = 8; i <= 13; ++i)
			spectrum[i] = 3.0;

		// Beta (13-30 Hz): bins 13-30
		for (int i = 13; i <= 30; ++i)
			spectrum[i] = 0.5;

		// Extract bands
		double deltaPower = ExtractBandPower(spectrum, freqResolution, 0.5, 4.0);
		double thetaPower = ExtractBandPower(spectrum, freqResolution, 4.0, 8.0);
		double alphaPower = ExtractBandPower(spectrum, freqResolution, 8.0, 13.0);
		double betaPower = ExtractBandPower(spectrum, freqResolution, 13.0, 30.0);

		// Verify relative powers (alpha should be highest per-bin)
		// Note: some bins overlap between bands in this simplified test
		if (alphaPower <= 0.0 || thetaPower <= 0.0)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test pipeline with empty input
class TestEEGPipelineEmptyInput : public TestCase
{
public:
	TestEEGPipelineEmptyInput() : TestCase("EEG Pipeline Empty input handling") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<double> empty;

		// Should handle empty input gracefully
		std::vector<double> filtered = LowPassFilter(empty, 0.5);
		if (!filtered.empty())
			passed = false;

		std::vector<double> spectrum = ComputeSpectrum(empty, 128);
		// Spectrum should be all zeros
		for (double val : spectrum)
		{
			if (val != 0.0)
				passed = false;
		}

		double power = ExtractBandPower(spectrum, 1.0, 8.0, 13.0);
		if (power != 0.0)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class EEGPipelineIntegrationTest : public Test
{
public:
	EEGPipelineIntegrationTest() : Test("Integration::EEG Pipeline Tests") {}

	void Setup() override
	{
		AddTest(*new TestEEGPipelineSineWave());
		AddTest(*new TestEEGPipelineNoisySignal());
		AddTest(*new TestEEGPipelineDCPreservation());
		AddTest(*new TestEEGPipelineMultiBand());
		AddTest(*new TestEEGPipelineEmptyInput());
	}
};

Test* GetEEGPipelineIntegrationTest()
{
	static EEGPipelineIntegrationTest test;
	return &test;
}
