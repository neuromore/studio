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
#include <Engine/Graph/ChannelSelectorNode.h>
#include <Engine/Core/Math.h>
#include <Engine/Core/String.h>
#include <cmath>
#include <vector>

using namespace Core;

// Simulate channel selection by index
static std::vector<double> SelectChannelsByIndex(
	const std::vector<std::vector<double>>& channels,
	const std::vector<int>& selectedIndices)
{
	std::vector<double> result;
	for (int idx : selectedIndices)
	{
		if (idx >= 0 && idx < static_cast<int>(channels.size()))
		{
			for (double val : channels[idx])
				result.push_back(val);
		}
	}
	return result;
}

// Test selecting single channel
class TestChannelSelectorSingleBehavior : public TestCase
{
public:
	TestChannelSelectorSingleBehavior() : TestCase("ChannelSelector Single channel behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 3 input channels
		std::vector<std::vector<double>> channels = {
			{1.0, 2.0, 3.0},   // Channel 0
			{10.0, 20.0, 30.0}, // Channel 1
			{100.0, 200.0, 300.0} // Channel 2
		};

		// Select only channel 1
		std::vector<int> selection = {1};
		std::vector<double> output = SelectChannelsByIndex(channels, selection);

		// Expected: values from channel 1
		double expected[] = {10.0, 20.0, 30.0};
		if (output.size() != 3)
			passed = false;
		else
		{
			for (int i = 0; i < 3; ++i)
			{
				if (std::fabs(output[i] - expected[i]) > 0.0001)
					passed = false;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test selecting multiple channels
class TestChannelSelectorMultipleBehavior : public TestCase
{
public:
	TestChannelSelectorMultipleBehavior() : TestCase("ChannelSelector Multiple channels behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 4 input channels
		std::vector<std::vector<double>> channels = {
			{1.0},   // Channel 0
			{2.0},   // Channel 1
			{3.0},   // Channel 2
			{4.0}    // Channel 3
		};

		// Select channels 0, 2, 3
		std::vector<int> selection = {0, 2, 3};
		std::vector<double> output = SelectChannelsByIndex(channels, selection);

		// Expected: values from channels 0, 2, 3
		double expected[] = {1.0, 3.0, 4.0};
		if (output.size() != 3)
			passed = false;
		else
		{
			for (int i = 0; i < 3; ++i)
			{
				if (std::fabs(output[i] - expected[i]) > 0.0001)
					passed = false;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test selecting all channels
class TestChannelSelectorAllBehavior : public TestCase
{
public:
	TestChannelSelectorAllBehavior() : TestCase("ChannelSelector All channels behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<std::vector<double>> channels = {
			{1.0},
			{2.0},
			{3.0}
		};

		// Select all
		std::vector<int> selection = {0, 1, 2};
		std::vector<double> output = SelectChannelsByIndex(channels, selection);

		double expected[] = {1.0, 2.0, 3.0};
		if (output.size() != 3)
			passed = false;
		else
		{
			for (int i = 0; i < 3; ++i)
			{
				if (std::fabs(output[i] - expected[i]) > 0.0001)
					passed = false;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test channel reordering
class TestChannelSelectorReorderBehavior : public TestCase
{
public:
	TestChannelSelectorReorderBehavior() : TestCase("ChannelSelector Reorder behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<std::vector<double>> channels = {
			{1.0},   // Channel 0
			{2.0},   // Channel 1
			{3.0}    // Channel 2
		};

		// Select in different order: 2, 0, 1
		std::vector<int> selection = {2, 0, 1};
		std::vector<double> output = SelectChannelsByIndex(channels, selection);

		// Expected: reordered
		double expected[] = {3.0, 1.0, 2.0};
		if (output.size() != 3)
			passed = false;
		else
		{
			for (int i = 0; i < 3; ++i)
			{
				if (std::fabs(output[i] - expected[i]) > 0.0001)
					passed = false;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test empty selection
class TestChannelSelectorEmptyBehavior : public TestCase
{
public:
	TestChannelSelectorEmptyBehavior() : TestCase("ChannelSelector Empty selection behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<std::vector<double>> channels = {
			{1.0},
			{2.0}
		};

		// Empty selection
		std::vector<int> selection = {};
		std::vector<double> output = SelectChannelsByIndex(channels, selection);

		// Expected: empty output
		if (output.size() != 0)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelSelectorNodeBehaviorTest : public Test
{
public:
	ChannelSelectorNodeBehaviorTest() : Test("Graph::ChannelSelectorNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelSelectorSingleBehavior());
		AddTest(*new TestChannelSelectorMultipleBehavior());
		AddTest(*new TestChannelSelectorAllBehavior());
		AddTest(*new TestChannelSelectorReorderBehavior());
		AddTest(*new TestChannelSelectorEmptyBehavior());
	}
};

Test* GetChannelSelectorNodeBehaviorTest()
{
	static ChannelSelectorNodeBehaviorTest test;
	return &test;
}
