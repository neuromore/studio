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
 * Integration tests for resampling pipelines
 * Tests sample rate conversion in signal processing chains
 */

// Linear interpolation resampling
static std::vector<double> Resample(const std::vector<double>& input,
									double inputRate, double outputRate)
{
	if (input.empty() || inputRate <= 0 || outputRate <= 0)
		return std::vector<double>();

	double ratio = inputRate / outputRate;
	size_t outputSize = static_cast<size_t>(input.size() / ratio);

	std::vector<double> output(outputSize);

	for (size_t i = 0; i < outputSize; ++i)
	{
		double srcIndex = i * ratio;
		size_t srcLow = static_cast<size_t>(std::floor(srcIndex));
		size_t srcHigh = srcLow + 1;

		if (srcHigh >= input.size())
		{
			output[i] = input[input.size() - 1];
		}
		else
		{
			double frac = srcIndex - srcLow;
			output[i] = input[srcLow] * (1.0 - frac) + input[srcHigh] * frac;
		}
	}

	return output;
}

// Simple low-pass filter for anti-aliasing
static std::vector<double> AntiAliasFilter(const std::vector<double>& input, double cutoffRatio)
{
	std::vector<double> output(input.size());
	if (input.empty()) return output;

	double alpha = cutoffRatio;
	output[0] = input[0];

	for (size_t i = 1; i < input.size(); ++i)
	{
		output[i] = alpha * input[i] + (1.0 - alpha) * output[i - 1];
	}

	return output;
}

// Calculate signal frequency content (simplified)
static double EstimateFrequency(const std::vector<double>& signal, double sampleRate)
{
	if (signal.size() < 3) return 0.0;

	// Count zero crossings
	int crossings = 0;
	for (size_t i = 1; i < signal.size(); ++i)
	{
		if ((signal[i - 1] < 0 && signal[i] >= 0) ||
			(signal[i - 1] >= 0 && signal[i] < 0))
		{
			crossings++;
		}
	}

	// Frequency = crossings / 2 / duration
	double duration = signal.size() / sampleRate;
	return crossings / 2.0 / duration;
}

// Test downsample 2x
class TestResamplingDownsample2x : public TestCase
{
public:
	TestResamplingDownsample2x() : TestCase("Resampling Downsample 2x") {}

	bool Run() override
	{
		bool passed = true;

		// Generate 256 samples at 256 Hz
		size_t inputSize = 256;
		double inputRate = 256.0;
		double outputRate = 128.0;

		std::vector<double> input(inputSize);
		for (size_t i = 0; i < inputSize; ++i)
		{
			input[i] = std::sin(2.0 * Math::pi * 10.0 * i / inputRate);
		}

		// Downsample to 128 Hz
		std::vector<double> output = Resample(input, inputRate, outputRate);

		// Output should have half the samples
		if (output.size() != inputSize / 2)
			passed = false;

		// Signal should still be recognizable (10 Hz is well below Nyquist)
		double inputEnergy = 0.0, outputEnergy = 0.0;
		for (double v : input) inputEnergy += v * v;
		for (double v : output) outputEnergy += v * v;

		// Energy per sample should be similar
		double inputEnergyPerSample = inputEnergy / input.size();
		double outputEnergyPerSample = outputEnergy / output.size();

		if (std::fabs(inputEnergyPerSample - outputEnergyPerSample) > 0.1)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test upsample 2x
class TestResamplingUpsample2x : public TestCase
{
public:
	TestResamplingUpsample2x() : TestCase("Resampling Upsample 2x") {}

	bool Run() override
	{
		bool passed = true;

		// Generate 128 samples at 128 Hz
		size_t inputSize = 128;
		double inputRate = 128.0;
		double outputRate = 256.0;

		std::vector<double> input(inputSize);
		for (size_t i = 0; i < inputSize; ++i)
		{
			input[i] = std::sin(2.0 * Math::pi * 10.0 * i / inputRate);
		}

		// Upsample to 256 Hz
		std::vector<double> output = Resample(input, inputRate, outputRate);

		// Output should have double the samples
		if (output.size() != inputSize * 2)
			passed = false;

		// Interpolated values should be smooth
		bool smooth = true;
		for (size_t i = 1; i < output.size(); ++i)
		{
			double diff = std::fabs(output[i] - output[i - 1]);
			// Large jumps indicate interpolation issues
			if (diff > 0.5)
				smooth = false;
		}

		if (!smooth)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test resample then process then resample back
class TestResamplingRoundTrip : public TestCase
{
public:
	TestResamplingRoundTrip() : TestCase("Resampling Round trip") {}

	bool Run() override
	{
		bool passed = true;

		// Original: 256 Hz
		size_t inputSize = 256;
		double originalRate = 256.0;
		double processRate = 128.0;

		std::vector<double> input(inputSize);
		for (size_t i = 0; i < inputSize; ++i)
		{
			input[i] = std::sin(2.0 * Math::pi * 5.0 * i / originalRate);
		}

		// Downsample to 128 Hz
		std::vector<double> downsampled = Resample(input, originalRate, processRate);

		// Apply some processing (low-pass filter)
		std::vector<double> processed = AntiAliasFilter(downsampled, 0.3);

		// Upsample back to 256 Hz
		std::vector<double> output = Resample(processed, processRate, originalRate);

		// Output size should match input
		if (output.size() != inputSize)
			passed = false;

		// Signal should be recognizable (some loss expected)
		double correlation = 0.0;
		for (size_t i = 0; i < inputSize && i < output.size(); ++i)
		{
			correlation += input[i] * output[i];
		}
		correlation /= inputSize;

		// Should have positive correlation
		if (correlation < 0.1)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test anti-aliasing before downsample
class TestResamplingAntiAliasing : public TestCase
{
public:
	TestResamplingAntiAliasing() : TestCase("Resampling Anti-aliasing") {}

	bool Run() override
	{
		bool passed = true;

		// High frequency signal that will alias without filtering
		size_t inputSize = 256;
		double inputRate = 256.0;
		double outputRate = 64.0;  // 4x downsample

		// 60 Hz signal (above Nyquist of 32 Hz for 64 Hz output)
		std::vector<double> highFreq(inputSize);
		for (size_t i = 0; i < inputSize; ++i)
		{
			highFreq[i] = std::sin(2.0 * Math::pi * 60.0 * i / inputRate);
		}

		// Without anti-alias filter
		std::vector<double> aliased = Resample(highFreq, inputRate, outputRate);

		// With anti-alias filter
		std::vector<double> filtered = AntiAliasFilter(highFreq, 0.1);
		std::vector<double> notAliased = Resample(filtered, inputRate, outputRate);

		// Filtered version should have less energy (high freq removed)
		double aliasedEnergy = 0.0, filteredEnergy = 0.0;
		for (double v : aliased) aliasedEnergy += v * v;
		for (double v : notAliased) filteredEnergy += v * v;

		if (filteredEnergy >= aliasedEnergy)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test multi-stage resampling
class TestResamplingMultiStage : public TestCase
{
public:
	TestResamplingMultiStage() : TestCase("Resampling Multi-stage") {}

	bool Run() override
	{
		bool passed = true;

		// 256 Hz -> 128 Hz -> 64 Hz (two-stage)
		// vs 256 Hz -> 64 Hz (single-stage)

		size_t inputSize = 256;
		double rate256 = 256.0;
		double rate128 = 128.0;
		double rate64 = 64.0;

		std::vector<double> input(inputSize);
		for (size_t i = 0; i < inputSize; ++i)
		{
			input[i] = std::sin(2.0 * Math::pi * 10.0 * i / rate256);
		}

		// Two-stage: 256 -> 128 -> 64
		std::vector<double> stage1 = Resample(input, rate256, rate128);
		std::vector<double> twoStage = Resample(stage1, rate128, rate64);

		// Single-stage: 256 -> 64
		std::vector<double> singleStage = Resample(input, rate256, rate64);

		// Both should produce similar size
		if (twoStage.size() != singleStage.size())
			passed = false;

		// Results should be similar
		double maxDiff = 0.0;
		for (size_t i = 0; i < twoStage.size() && i < singleStage.size(); ++i)
		{
			double diff = std::fabs(twoStage[i] - singleStage[i]);
			if (diff > maxDiff) maxDiff = diff;
		}

		// Allow some difference due to interpolation differences
		if (maxDiff > 0.5)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ResamplingPipelineIntegrationTest : public Test
{
public:
	ResamplingPipelineIntegrationTest() : Test("Integration::Resampling Pipeline Tests") {}

	void Setup() override
	{
		AddTest(*new TestResamplingDownsample2x());
		AddTest(*new TestResamplingUpsample2x());
		AddTest(*new TestResamplingRoundTrip());
		AddTest(*new TestResamplingAntiAliasing());
		AddTest(*new TestResamplingMultiStage());
	}
};

Test* GetResamplingPipelineIntegrationTest()
{
	static ResamplingPipelineIntegrationTest test;
	return &test;
}
