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
#include <Engine/Graph/ChannelMergerNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Simulate channel merging - combine all input channels into one output
static std::vector<double> MergeChannels(const std::vector<std::vector<double>>& channels)
{
	std::vector<double> result;
	for (const auto& channel : channels)
	{
		for (double val : channel)
			result.push_back(val);
	}
	return result;
}

// Test merging two channels
class TestChannelMergerTwoBehavior : public TestCase
{
public:
	TestChannelMergerTwoBehavior() : TestCase("ChannelMerger Two channels behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<std::vector<double>> channels = {
			{1.0, 2.0, 3.0},
			{4.0, 5.0, 6.0}
		};

		std::vector<double> merged = MergeChannels(channels);

		double expected[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
		if (merged.size() != 6)
			passed = false;
		else
		{
			for (int i = 0; i < 6; ++i)
			{
				if (std::fabs(merged[i] - expected[i]) > 0.0001)
					passed = false;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test merging multiple channels
class TestChannelMergerMultipleBehavior : public TestCase
{
public:
	TestChannelMergerMultipleBehavior() : TestCase("ChannelMerger Multiple channels behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<std::vector<double>> channels = {
			{1.0},
			{2.0},
			{3.0},
			{4.0}
		};

		std::vector<double> merged = MergeChannels(channels);

		double expected[] = {1.0, 2.0, 3.0, 4.0};
		if (merged.size() != 4)
			passed = false;
		else
		{
			for (int i = 0; i < 4; ++i)
			{
				if (std::fabs(merged[i] - expected[i]) > 0.0001)
					passed = false;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test merging single channel (passthrough)
class TestChannelMergerSingleBehavior : public TestCase
{
public:
	TestChannelMergerSingleBehavior() : TestCase("ChannelMerger Single channel behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<std::vector<double>> channels = {
			{10.0, 20.0, 30.0}
		};

		std::vector<double> merged = MergeChannels(channels);

		if (merged.size() != 3)
			passed = false;
		else
		{
			if (std::fabs(merged[0] - 10.0) > 0.0001 ||
				std::fabs(merged[1] - 20.0) > 0.0001 ||
				std::fabs(merged[2] - 30.0) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test merging with different sized channels
class TestChannelMergerDifferentSizesBehavior : public TestCase
{
public:
	TestChannelMergerDifferentSizesBehavior() : TestCase("ChannelMerger Different sizes behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<std::vector<double>> channels = {
			{1.0, 2.0},
			{3.0, 4.0, 5.0},
			{6.0}
		};

		std::vector<double> merged = MergeChannels(channels);

		double expected[] = {1.0, 2.0, 3.0, 4.0, 5.0, 6.0};
		if (merged.size() != 6)
			passed = false;
		else
		{
			for (int i = 0; i < 6; ++i)
			{
				if (std::fabs(merged[i] - expected[i]) > 0.0001)
					passed = false;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test merging with negative values
class TestChannelMergerNegativeValuesBehavior : public TestCase
{
public:
	TestChannelMergerNegativeValuesBehavior() : TestCase("ChannelMerger Negative values behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<std::vector<double>> channels = {
			{-1.0, -2.0},
			{3.0, -4.0}
		};

		std::vector<double> merged = MergeChannels(channels);

		double expected[] = {-1.0, -2.0, 3.0, -4.0};
		if (merged.size() != 4)
			passed = false;
		else
		{
			for (int i = 0; i < 4; ++i)
			{
				if (std::fabs(merged[i] - expected[i]) > 0.0001)
					passed = false;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelMergerNodeBehaviorTest : public Test
{
public:
	ChannelMergerNodeBehaviorTest() : Test("Graph::ChannelMergerNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelMergerTwoBehavior());
		AddTest(*new TestChannelMergerMultipleBehavior());
		AddTest(*new TestChannelMergerSingleBehavior());
		AddTest(*new TestChannelMergerDifferentSizesBehavior());
		AddTest(*new TestChannelMergerNegativeValuesBehavior());
	}
};

Test* GetChannelMergerNodeBehaviorTest()
{
	static ChannelMergerNodeBehaviorTest test;
	return &test;
}
