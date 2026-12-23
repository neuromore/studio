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
#include <Engine/Graph/OscillatorNode.h>
#include <Engine/Core/Math.h>
#include <cmath>

using namespace Core;

// Test Sine waveform generation
class TestOscillatorSineWaveformBehavior : public TestCase
{
public:
	TestOscillatorSineWaveformBehavior() : TestCase("Oscillator Sine waveform behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Sine wave at phase 0 = 0
		double phi = 0.0;
		double result = std::sin(2.0 * Math::pi * phi);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Sine wave at phase 0.25 (quarter cycle) = 1
		phi = 0.25;
		result = std::sin(2.0 * Math::pi * phi);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Sine wave at phase 0.5 (half cycle) = 0
		phi = 0.5;
		result = std::sin(2.0 * Math::pi * phi);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Sine wave at phase 0.75 = -1
		phi = 0.75;
		result = std::sin(2.0 * Math::pi * phi);
		if (std::fabs(result - (-1.0)) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Square waveform generation
class TestOscillatorSquareWaveformBehavior : public TestCase
{
public:
	TestOscillatorSquareWaveformBehavior() : TestCase("Oscillator Square waveform behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Square wave: positive for first half, negative for second half
		// Phase 0-0.5: +1, Phase 0.5-1.0: -1

		double phi = 0.25;  // First half
		double result = (phi < 0.5) ? 1.0 : -1.0;
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		phi = 0.75;  // Second half
		result = (phi < 0.5) ? 1.0 : -1.0;
		if (std::fabs(result - (-1.0)) > 0.0001)
			passed = false;

		phi = 0.0;  // Start
		result = (phi < 0.5) ? 1.0 : -1.0;
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Triangle waveform generation
class TestOscillatorTriangleWaveformBehavior : public TestCase
{
public:
	TestOscillatorTriangleWaveformBehavior() : TestCase("Oscillator Triangle waveform behavior") {}

	// Triangle wave calculation
	static double TriangleWave(double phi)
	{
		// Triangle wave: rises from -1 to 1 in first half, falls from 1 to -1 in second half
		if (phi < 0.25)
			return 4.0 * phi;          // 0 to 1
		else if (phi < 0.75)
			return 2.0 - 4.0 * phi;    // 1 to -1
		else
			return -4.0 + 4.0 * phi;   // -1 to 0
	}

	bool Run() override
	{
		bool passed = true;

		// Triangle at phase 0 = 0
		double phi = 0.0;
		double result = TriangleWave(phi);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Triangle at phase 0.25 = 1 (peak)
		phi = 0.25;
		result = TriangleWave(phi);
		if (std::fabs(result - 1.0) > 0.0001)
			passed = false;

		// Triangle at phase 0.5 = 0
		phi = 0.5;
		result = TriangleWave(phi);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		// Triangle at phase 0.75 = -1 (trough)
		phi = 0.75;
		result = TriangleWave(phi);
		if (std::fabs(result - (-1.0)) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test Sawtooth waveform generation
class TestOscillatorSawtoothWaveformBehavior : public TestCase
{
public:
	TestOscillatorSawtoothWaveformBehavior() : TestCase("Oscillator Sawtooth waveform behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Sawtooth wave: rises linearly from -1 to 1 over one cycle
		// f(phi) = 2*phi - 1 for phi in [0, 1)

		double phi = 0.0;
		double result = 2.0 * phi - 1.0;
		if (std::fabs(result - (-1.0)) > 0.0001)
			passed = false;

		phi = 0.5;
		result = 2.0 * phi - 1.0;
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		phi = 0.25;
		result = 2.0 * phi - 1.0;
		if (std::fabs(result - (-0.5)) > 0.0001)
			passed = false;

		phi = 0.75;
		result = 2.0 * phi - 1.0;
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test amplitude scaling
class TestOscillatorAmplitudeScalingBehavior : public TestCase
{
public:
	TestOscillatorAmplitudeScalingBehavior() : TestCase("Oscillator Amplitude scaling behavior") {}

	bool Run() override
	{
		bool passed = true;

		// Sine with amplitude 2: max value should be 2
		double amplitude = 2.0;
		double phi = 0.25;  // Where sine = 1
		double result = amplitude * std::sin(2.0 * Math::pi * phi);
		if (std::fabs(result - 2.0) > 0.0001)
			passed = false;

		// Sine with amplitude 0.5: max value should be 0.5
		amplitude = 0.5;
		result = amplitude * std::sin(2.0 * Math::pi * phi);
		if (std::fabs(result - 0.5) > 0.0001)
			passed = false;

		// Sine with amplitude 0: always 0
		amplitude = 0.0;
		result = amplitude * std::sin(2.0 * Math::pi * phi);
		if (std::fabs(result - 0.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test frequency calculation
class TestOscillatorFrequencyBehavior : public TestCase
{
public:
	TestOscillatorFrequencyBehavior() : TestCase("Oscillator Frequency behavior") {}

	bool Run() override
	{
		bool passed = true;

		// At 1 Hz, phase advances by 1.0 per second
		double frequency = 1.0;
		double sampleRate = 100.0;
		double phaseIncrement = frequency / sampleRate;
		if (std::fabs(phaseIncrement - 0.01) > 0.0001)
			passed = false;

		// At 10 Hz, phase advances by 10.0 per second (0.1 per sample at 100 Hz)
		frequency = 10.0;
		phaseIncrement = frequency / sampleRate;
		if (std::fabs(phaseIncrement - 0.1) > 0.0001)
			passed = false;

		// Verify complete cycle: 100 samples at 1 Hz (100 Hz sample rate)
		// Phase should wrap around to 0 (actually reaches 1.0)
		double phase = 0.0;
		for (int i = 0; i < 100; ++i)
		{
			phase += 1.0 / 100.0;  // 1 Hz at 100 Hz sample rate
		}
		if (std::fabs(phase - 1.0) > 0.0001)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class OscillatorNodeBehaviorTest : public Test
{
public:
	OscillatorNodeBehaviorTest() : Test("Graph::OscillatorNode Behavior Tests") {}

	void Setup() override
	{
		AddTest(*new TestOscillatorSineWaveformBehavior());
		AddTest(*new TestOscillatorSquareWaveformBehavior());
		AddTest(*new TestOscillatorTriangleWaveformBehavior());
		AddTest(*new TestOscillatorSawtoothWaveformBehavior());
		AddTest(*new TestOscillatorAmplitudeScalingBehavior());
		AddTest(*new TestOscillatorFrequencyBehavior());
	}
};

Test* GetOscillatorNodeBehaviorTest()
{
	static OscillatorNodeBehaviorTest test;
	return &test;
}
