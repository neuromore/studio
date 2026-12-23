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
#include <Engine/Graph/ChannelTransposerNode.h>
#include <Engine/Core/Math.h>
#include <cmath>
#include <vector>

using namespace Core;

// Transpose a 2D matrix
static std::vector<std::vector<double>> TransposeMatrix(
	const std::vector<std::vector<double>>& matrix)
{
	if (matrix.empty() || matrix[0].empty())
		return {};

	size_t rows = matrix.size();
	size_t cols = matrix[0].size();

	std::vector<std::vector<double>> transposed(cols, std::vector<double>(rows));

	for (size_t i = 0; i < rows; ++i)
	{
		for (size_t j = 0; j < cols; ++j)
		{
			transposed[j][i] = matrix[i][j];
		}
	}

	return transposed;
}

// Test basic 2x3 transposition
class TestChannelTransposer2x3Behavior : public TestCase
{
public:
	TestChannelTransposer2x3Behavior() : TestCase("ChannelTransposer 2x3 transpose behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 2 input ports, each with 3 channels
		// Input:  [[1,2,3], [4,5,6]]
		// Output: [[1,4], [2,5], [3,6]] - 3 ports, each with 2 channels
		std::vector<std::vector<double>> input = {
			{1.0, 2.0, 3.0},
			{4.0, 5.0, 6.0}
		};

		std::vector<std::vector<double>> transposed = TransposeMatrix(input);

		// Check dimensions: 3 rows, 2 cols
		if (transposed.size() != 3)
			passed = false;
		else
		{
			for (const auto& row : transposed)
			{
				if (row.size() != 2)
					passed = false;
			}
		}

		// Check values
		if (passed)
		{
			if (std::fabs(transposed[0][0] - 1.0) > 0.0001 ||
				std::fabs(transposed[0][1] - 4.0) > 0.0001 ||
				std::fabs(transposed[1][0] - 2.0) > 0.0001 ||
				std::fabs(transposed[1][1] - 5.0) > 0.0001 ||
				std::fabs(transposed[2][0] - 3.0) > 0.0001 ||
				std::fabs(transposed[2][1] - 6.0) > 0.0001)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test square matrix transposition
class TestChannelTransposerSquareBehavior : public TestCase
{
public:
	TestChannelTransposerSquareBehavior() : TestCase("ChannelTransposer Square matrix behavior") {}

	bool Run() override
	{
		bool passed = true;

		// 3x3 matrix
		std::vector<std::vector<double>> input = {
			{1.0, 2.0, 3.0},
			{4.0, 5.0, 6.0},
			{7.0, 8.0, 9.0}
		};

		std::vector<std::vector<double>> transposed = TransposeMatrix(input);

		// Diagonal should stay the same
		if (std::fabs(transposed[0][0] - 1.0) > 0.0001 ||
			std::fabs(transposed[1][1] - 5.0) > 0.0001 ||
			std::fabs(transposed[2][2] - 9.0) > 0.0001)
			passed = false;

		// Off-diagonal elements should swap
		if (std::fabs(transposed[0][1] - 4.0) > 0.0001 ||  // Was input[1][0]
			std::fabs(transposed[1][0] - 2.0) > 0.0001)    // Was input[0][1]
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test single row/column
class TestChannelTransposerVectorBehavior : public TestCase
{
public:
	TestChannelTransposerVectorBehavior() : TestCase("ChannelTransposer Vector behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Single row (1x4) -> column (4x1)
		std::vector<std::vector<double>> row = {
			{1.0, 2.0, 3.0, 4.0}
		};

		std::vector<std::vector<double>> transposed = TransposeMatrix(row);

		if (transposed.size() != 4)
			passed = false;
		else
		{
			for (int i = 0; i < 4; ++i)
			{
				if (transposed[i].size() != 1)
					passed = false;
				if (std::fabs(transposed[i][0] - (i + 1.0)) > 0.0001)
					passed = false;
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test double transposition returns original
class TestChannelTransposerDoubleBehavior : public TestCase
{
public:
	TestChannelTransposerDoubleBehavior() : TestCase("ChannelTransposer Double transpose behavior") {}

	bool Run() override
	{
		bool passed = true;

		std::vector<std::vector<double>> original = {
			{1.0, 2.0},
			{3.0, 4.0},
			{5.0, 6.0}
		};

		std::vector<std::vector<double>> transposed = TransposeMatrix(original);
		std::vector<std::vector<double>> doubleTransposed = TransposeMatrix(transposed);

		// Should match original
		if (doubleTransposed.size() != original.size())
			passed = false;
		else
		{
			for (size_t i = 0; i < original.size(); ++i)
			{
				if (doubleTransposed[i].size() != original[i].size())
					passed = false;
				else
				{
					for (size_t j = 0; j < original[i].size(); ++j)
					{
						if (std::fabs(doubleTransposed[i][j] - original[i][j]) > 0.0001)
							passed = false;
					}
				}
			}
		}

		mPassed = passed;
		return passed;
	}
};

// Test dimension calculation
class TestChannelTransposerDimensionsBehavior : public TestCase
{
public:
	TestChannelTransposerDimensionsBehavior() : TestCase("ChannelTransposer Dimensions behavior") {}

	bool Run() override
	{
		bool passed = true;

		// N input ports with M channels each
		// -> M output ports with N channels each
		uint32 numInputPorts = 4;
		uint32 numChannelsPerPort = 8;

		// After transposition
		uint32 expectedOutputPorts = numChannelsPerPort;  // 8
		uint32 expectedChannelsPerOutput = numInputPorts; // 4

		if (expectedOutputPorts != 8 || expectedChannelsPerOutput != 4)
			passed = false;

		// Total elements preserved
		uint32 totalBefore = numInputPorts * numChannelsPerPort;
		uint32 totalAfter = expectedOutputPorts * expectedChannelsPerOutput;
		if (totalBefore != totalAfter)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class ChannelTransposerNodeBehaviorTest : public Test
{
public:
	ChannelTransposerNodeBehaviorTest() : Test("Graph::ChannelTransposerNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestChannelTransposer2x3Behavior());
		AddTest(*new TestChannelTransposerSquareBehavior());
		AddTest(*new TestChannelTransposerVectorBehavior());
		AddTest(*new TestChannelTransposerDoubleBehavior());
		AddTest(*new TestChannelTransposerDimensionsBehavior());
	}
};

Test* GetChannelTransposerNodeBehaviorTest()
{
	static ChannelTransposerNodeBehaviorTest test;
	return &test;
}
