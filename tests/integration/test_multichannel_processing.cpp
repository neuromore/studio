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
#include <algorithm>
#include <numeric>

using namespace Core;

/**
 * Integration tests for multi-channel signal processing
 * Tests channel operations: selection, merging, transposition, math operations
 */

using Channel = std::vector<double>;
using MultiChannel = std::vector<Channel>;

// Select specific channels
static MultiChannel SelectChannels(const MultiChannel& input, const std::vector<int>& indices)
{
	MultiChannel output;
	for (int idx : indices)
	{
		if (idx >= 0 && idx < static_cast<int>(input.size()))
		{
			output.push_back(input[idx]);
		}
	}
	return output;
}

// Merge channels into single channel (interleaved)
static Channel MergeChannels(const MultiChannel& input)
{
	if (input.empty()) return Channel();

	size_t totalSamples = 0;
	for (const auto& ch : input)
		totalSamples += ch.size();

	Channel output;
	output.reserve(totalSamples);

	for (const auto& ch : input)
	{
		for (double val : ch)
			output.push_back(val);
	}
	return output;
}

// Transpose multi-channel data
static MultiChannel Transpose(const MultiChannel& input)
{
	if (input.empty()) return MultiChannel();

	size_t numChannels = input.size();
	size_t numSamples = input[0].size();

	MultiChannel output(numSamples);
	for (size_t s = 0; s < numSamples; ++s)
	{
		output[s].resize(numChannels);
		for (size_t c = 0; c < numChannels; ++c)
		{
			output[s][c] = input[c][s];
		}
	}
	return output;
}

// Calculate channel-wise average
static Channel ChannelAverage(const MultiChannel& input)
{
	if (input.empty()) return Channel();

	size_t numSamples = input[0].size();
	size_t numChannels = input.size();

	Channel output(numSamples, 0.0);
	for (size_t s = 0; s < numSamples; ++s)
	{
		double sum = 0.0;
		for (size_t c = 0; c < numChannels; ++c)
		{
			sum += input[c][s];
		}
		output[s] = sum / numChannels;
	}
	return output;
}

// Calculate channel-wise max
static Channel ChannelMax(const MultiChannel& input)
{
	if (input.empty()) return Channel();

	size_t numSamples = input[0].size();
	Channel output(numSamples);

	for (size_t s = 0; s < numSamples; ++s)
	{
		double maxVal = input[0][s];
		for (size_t c = 1; c < input.size(); ++c)
		{
			if (input[c][s] > maxVal)
				maxVal = input[c][s];
		}
		output[s] = maxVal;
	}
	return output;
}

// Test channel selection
class TestMultiChannelSelection : public TestCase
{
public:
	TestMultiChannelSelection() : TestCase("MultiChannel Selection") {}

	bool Run() override
	{
		bool passed = true;

		// Create 4 channels
		MultiChannel input = {
			{1.0, 1.0, 1.0},
			{2.0, 2.0, 2.0},
			{3.0, 3.0, 3.0},
			{4.0, 4.0, 4.0}
		};

		// Select channels 1 and 3
		MultiChannel selected = SelectChannels(input, {1, 3});

		if (selected.size() != 2)
			passed = false;
		else
		{
			if (std::fabs(selected[0][0] - 2.0) > 0.0001)
				passed = false;
			if (std::fabs(selected[1][0] - 4.0) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test channel merging
class TestMultiChannelMerging : public TestCase
{
public:
	TestMultiChannelMerging() : TestCase("MultiChannel Merging") {}

	bool Run() override
	{
		bool passed = true;

		MultiChannel input = {
			{1.0, 2.0},
			{3.0, 4.0},
			{5.0, 6.0}
		};

		Channel merged = MergeChannels(input);

		// Should have 6 samples total
		if (merged.size() != 6)
			passed = false;

		// Check order
		double expected[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
		for (size_t i = 0; i < 6 && passed; ++i)
		{
			if (std::fabs(merged[i] - expected[i]) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test channel transposition
class TestMultiChannelTransposition : public TestCase
{
public:
	TestMultiChannelTransposition() : TestCase("MultiChannel Transposition") {}

	bool Run() override
	{
		bool passed = true;

		// 3 channels, 4 samples each
		MultiChannel input = {
			{1.0, 2.0, 3.0, 4.0},
			{5.0, 6.0, 7.0, 8.0},
			{9.0, 10.0, 11.0, 12.0}
		};

		MultiChannel transposed = Transpose(input);

		// Should now be 4 channels, 3 samples each
		if (transposed.size() != 4)
			passed = false;

		if (transposed[0].size() != 3)
			passed = false;

		// Check specific values
		// transposed[0] should be first sample from each channel: 1, 5, 9
		if (std::fabs(transposed[0][0] - 1.0) > 0.0001 ||
			std::fabs(transposed[0][1] - 5.0) > 0.0001 ||
			std::fabs(transposed[0][2] - 9.0) > 0.0001)
			passed = false;

		// Double transpose should return original
		MultiChannel doubleTransposed = Transpose(transposed);
		if (doubleTransposed.size() != input.size())
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test channel averaging
class TestMultiChannelAverage : public TestCase
{
public:
	TestMultiChannelAverage() : TestCase("MultiChannel Average") {}

	bool Run() override
	{
		bool passed = true;

		MultiChannel input = {
			{10.0, 20.0, 30.0},
			{20.0, 30.0, 40.0},
			{30.0, 40.0, 50.0}
		};

		Channel averaged = ChannelAverage(input);

		// Average of first sample: (10+20+30)/3 = 20
		if (std::fabs(averaged[0] - 20.0) > 0.0001)
			passed = false;

		// Average of second sample: (20+30+40)/3 = 30
		if (std::fabs(averaged[1] - 30.0) > 0.0001)
			passed = false;

		// Average of third sample: (30+40+50)/3 = 40
		if (std::fabs(averaged[2] - 40.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test complete multi-channel pipeline
class TestMultiChannelPipeline : public TestCase
{
public:
	TestMultiChannelPipeline() : TestCase("MultiChannel Complete pipeline") {}

	bool Run() override
	{
		bool passed = true;

		// Simulate 8-channel EEG data
		size_t numChannels = 8;
		size_t numSamples = 256;

		MultiChannel eegData(numChannels);
		for (size_t c = 0; c < numChannels; ++c)
		{
			eegData[c].resize(numSamples);
			for (size_t s = 0; s < numSamples; ++s)
			{
				// Each channel has different amplitude
				double amplitude = (c + 1) * 10.0;
				eegData[c][s] = amplitude * std::sin(2.0 * Math::pi * 10.0 * s / 256.0);
			}
		}

		// Step 1: Select frontal channels (0, 1, 2, 3)
		MultiChannel frontal = SelectChannels(eegData, {0, 1, 2, 3});
		if (frontal.size() != 4)
			passed = false;

		// Step 2: Average frontal channels
		Channel frontalAvg = ChannelAverage(frontal);
		if (frontalAvg.size() != numSamples)
			passed = false;

		// Step 3: Select occipital channels (4, 5, 6, 7)
		MultiChannel occipital = SelectChannels(eegData, {4, 5, 6, 7});

		// Step 4: Calculate max across occipital
		Channel occipitalMax = ChannelMax(occipital);

		// Occipital max should be larger (higher channel indices = higher amplitude)
		double frontalEnergy = 0.0;
		double occipitalEnergy = 0.0;
		for (size_t s = 0; s < numSamples; ++s)
		{
			frontalEnergy += frontalAvg[s] * frontalAvg[s];
			occipitalEnergy += occipitalMax[s] * occipitalMax[s];
		}

		if (occipitalEnergy <= frontalEnergy)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class MultiChannelProcessingIntegrationTest : public Test
{
public:
	MultiChannelProcessingIntegrationTest() : Test("Integration::MultiChannel Processing Tests") {}

	void Setup() override
	{
		AddTest(*new TestMultiChannelSelection());
		AddTest(*new TestMultiChannelMerging());
		AddTest(*new TestMultiChannelTransposition());
		AddTest(*new TestMultiChannelAverage());
		AddTest(*new TestMultiChannelPipeline());
	}
};

Test* GetMultiChannelProcessingIntegrationTest()
{
	static MultiChannelProcessingIntegrationTest test;
	return &test;
}
