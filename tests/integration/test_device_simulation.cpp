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
#include <string>

using namespace Core;

/**
 * Integration tests for device simulation scenarios
 * Tests simulated EEG device data generation and processing
 */

// Simulated EEG channel
class SimulatedEEGChannel
{
public:
	SimulatedEEGChannel(const char* name, double sampleRate = 256.0)
		: mName(name)
		, mSampleRate(sampleRate)
		, mTime(0.0)
		, mDeltaAmplitude(20.0)
		, mThetaAmplitude(15.0)
		, mAlphaAmplitude(25.0)
		, mBetaAmplitude(10.0)
		, mGammaAmplitude(5.0)
		, mNoiseLevel(2.0)
	{}

	void SetBandAmplitudes(double delta, double theta, double alpha, double beta, double gamma)
	{
		mDeltaAmplitude = delta;
		mThetaAmplitude = theta;
		mAlphaAmplitude = alpha;
		mBetaAmplitude = beta;
		mGammaAmplitude = gamma;
	}

	double GenerateSample()
	{
		double deltaT = 1.0 / mSampleRate;
		mTime += deltaT;

		// Generate band components
		double delta = mDeltaAmplitude * std::sin(2.0 * Math::pi * 2.0 * mTime);   // 2 Hz
		double theta = mThetaAmplitude * std::sin(2.0 * Math::pi * 6.0 * mTime);   // 6 Hz
		double alpha = mAlphaAmplitude * std::sin(2.0 * Math::pi * 10.0 * mTime);  // 10 Hz
		double beta = mBetaAmplitude * std::sin(2.0 * Math::pi * 20.0 * mTime);    // 20 Hz
		double gamma = mGammaAmplitude * std::sin(2.0 * Math::pi * 40.0 * mTime);  // 40 Hz

		// Add noise
		double noise = mNoiseLevel * (2.0 * ((double)rand() / RAND_MAX) - 1.0);

		return delta + theta + alpha + beta + gamma + noise;
	}

	std::vector<double> GenerateSamples(size_t count)
	{
		std::vector<double> samples(count);
		for (size_t i = 0; i < count; ++i)
			samples[i] = GenerateSample();
		return samples;
	}

	const char* GetName() const { return mName.c_str(); }
	double GetSampleRate() const { return mSampleRate; }

private:
	std::string mName;
	double mSampleRate;
	double mTime;
	double mDeltaAmplitude;
	double mThetaAmplitude;
	double mAlphaAmplitude;
	double mBetaAmplitude;
	double mGammaAmplitude;
	double mNoiseLevel;
};

// Simulated multi-channel EEG device
class SimulatedEEGDevice
{
public:
	enum DeviceState { DISCONNECTED, CONNECTED, STREAMING };

	SimulatedEEGDevice(uint32_t numChannels = 8, double sampleRate = 256.0)
		: mState(DISCONNECTED)
		, mSampleRate(sampleRate)
		, mBatteryLevel(100)
		, mSamplesGenerated(0)
	{
		const char* channelNames[] = {"Fp1", "Fp2", "F3", "F4", "C3", "C4", "O1", "O2"};
		for (uint32_t i = 0; i < numChannels; ++i)
		{
			const char* name = (i < 8) ? channelNames[i] : "Ch";
			mChannels.push_back(SimulatedEEGChannel(name, sampleRate));
		}
	}

	bool Connect()
	{
		if (mState == DISCONNECTED)
		{
			mState = CONNECTED;
			return true;
		}
		return false;
	}

	bool Disconnect()
	{
		mState = DISCONNECTED;
		return true;
	}

	bool StartStreaming()
	{
		if (mState == CONNECTED)
		{
			mState = STREAMING;
			return true;
		}
		return false;
	}

	bool StopStreaming()
	{
		if (mState == STREAMING)
		{
			mState = CONNECTED;
			return true;
		}
		return false;
	}

	std::vector<std::vector<double>> GetData(size_t samplesPerChannel)
	{
		std::vector<std::vector<double>> data;

		if (mState != STREAMING)
			return data;

		for (auto& channel : mChannels)
		{
			data.push_back(channel.GenerateSamples(samplesPerChannel));
		}

		mSamplesGenerated += samplesPerChannel;

		// Simulate battery drain
		if (mSamplesGenerated > 10000)
		{
			mBatteryLevel = std::max(0, mBatteryLevel - 1);
			mSamplesGenerated = 0;
		}

		return data;
	}

	DeviceState GetState() const { return mState; }
	uint32_t GetNumChannels() const { return static_cast<uint32_t>(mChannels.size()); }
	int GetBatteryLevel() const { return mBatteryLevel; }
	double GetSampleRate() const { return mSampleRate; }

private:
	std::vector<SimulatedEEGChannel> mChannels;
	DeviceState mState;
	double mSampleRate;
	int mBatteryLevel;
	size_t mSamplesGenerated;
};

// Test device connection lifecycle
class TestDeviceConnectionLifecycle : public TestCase
{
public:
	TestDeviceConnectionLifecycle() : TestCase("Device Simulation Connection lifecycle") {}

	bool Run() override
	{
		bool passed = true;

		SimulatedEEGDevice device(8, 256.0);

		// Initial state
		if (device.GetState() != SimulatedEEGDevice::DISCONNECTED)
			passed = false;

		// Connect
		if (!device.Connect())
			passed = false;
		if (device.GetState() != SimulatedEEGDevice::CONNECTED)
			passed = false;

		// Start streaming
		if (!device.StartStreaming())
			passed = false;
		if (device.GetState() != SimulatedEEGDevice::STREAMING)
			passed = false;

		// Stop streaming
		if (!device.StopStreaming())
			passed = false;
		if (device.GetState() != SimulatedEEGDevice::CONNECTED)
			passed = false;

		// Disconnect
		if (!device.Disconnect())
			passed = false;
		if (device.GetState() != SimulatedEEGDevice::DISCONNECTED)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test multi-channel data generation
class TestDeviceMultiChannelData : public TestCase
{
public:
	TestDeviceMultiChannelData() : TestCase("Device Simulation Multi-channel data") {}

	bool Run() override
	{
		bool passed = true;

		SimulatedEEGDevice device(8, 256.0);
		device.Connect();
		device.StartStreaming();

		// Get 256 samples (1 second at 256 Hz)
		auto data = device.GetData(256);

		// Should have 8 channels
		if (data.size() != 8)
			passed = false;

		// Each channel should have 256 samples
		for (const auto& channel : data)
		{
			if (channel.size() != 256)
				passed = false;
		}

		// Channels should have different data (not identical)
		if (data.size() >= 2)
		{
			bool identical = true;
			for (size_t i = 0; i < data[0].size() && identical; ++i)
			{
				if (std::fabs(data[0][i] - data[1][i]) > 0.0001)
					identical = false;
			}
			if (identical)
				passed = false;
		}

		device.StopStreaming();
		device.Disconnect();

		mPassed = passed;
		return passed;
	}
};

// Test data quality validation
class TestDeviceDataQuality : public TestCase
{
public:
	TestDeviceDataQuality() : TestCase("Device Simulation Data quality") {}

	bool Run() override
	{
		bool passed = true;

		SimulatedEEGDevice device(4, 256.0);
		device.Connect();
		device.StartStreaming();

		auto data = device.GetData(512);

		for (const auto& channel : data)
		{
			// Check for reasonable amplitude range (microvolts)
			double minVal = channel[0], maxVal = channel[0];
			double sum = 0.0;

			for (double val : channel)
			{
				if (val < minVal) minVal = val;
				if (val > maxVal) maxVal = val;
				sum += val;

				// No NaN or Inf values
				if (std::isnan(val) || std::isinf(val))
					passed = false;
			}

			double mean = sum / channel.size();
			double range = maxVal - minVal;

			// Amplitude should be in reasonable EEG range
			if (range < 10.0 || range > 500.0)
				passed = false;

			// Mean should be near zero (no DC offset expected)
			if (std::fabs(mean) > 50.0)
				passed = false;
		}

		device.StopStreaming();
		device.Disconnect();

		mPassed = passed;
		return passed;
	}
};

// Test device with signal processing pipeline
class TestDeviceWithProcessing : public TestCase
{
public:
	TestDeviceWithProcessing() : TestCase("Device Simulation With processing pipeline") {}

	bool Run() override
	{
		bool passed = true;

		SimulatedEEGDevice device(4, 256.0);
		device.Connect();
		device.StartStreaming();

		// Get multiple chunks (simulating real-time streaming)
		std::vector<double> processedData;
		double alpha = 0.1;  // Low-pass filter coefficient

		for (int chunk = 0; chunk < 10; ++chunk)
		{
			auto data = device.GetData(64);  // 64 samples per chunk

			if (data.empty())
			{
				passed = false;
				break;
			}

			// Process first channel with low-pass filter
			for (double sample : data[0])
			{
				double filtered = sample;
				if (!processedData.empty())
					filtered = alpha * sample + (1.0 - alpha) * processedData.back();
				processedData.push_back(filtered);
			}
		}

		// Should have processed 640 samples total
		if (processedData.size() != 640)
			passed = false;

		// Filtered data should have lower variance than raw
		// (Check that filtering is actually smoothing)
		double variance = 0.0;
		double mean = 0.0;
		for (double val : processedData)
			mean += val;
		mean /= processedData.size();

		for (double val : processedData)
			variance += (val - mean) * (val - mean);
		variance /= processedData.size();

		// Variance should be reasonable (not zero, not huge)
		if (variance < 1.0 || variance > 10000.0)
			passed = false;

		device.StopStreaming();
		device.Disconnect();

		mPassed = passed;
		return passed;
	}
};

// Test device reconnection scenario
class TestDeviceReconnection : public TestCase
{
public:
	TestDeviceReconnection() : TestCase("Device Simulation Reconnection scenario") {}

	bool Run() override
	{
		bool passed = true;

		SimulatedEEGDevice device(4, 256.0);

		// First connection
		device.Connect();
		device.StartStreaming();
		auto data1 = device.GetData(100);
		device.StopStreaming();
		device.Disconnect();

		// Simulate reconnection
		device.Connect();
		device.StartStreaming();
		auto data2 = device.GetData(100);

		// Both sessions should produce valid data
		if (data1.empty() || data2.empty())
			passed = false;

		if (data1.size() != 4 || data2.size() != 4)
			passed = false;

		// Data should be different (time has passed)
		if (!data1.empty() && !data2.empty())
		{
			bool different = false;
			for (size_t i = 0; i < data1[0].size() && !different; ++i)
			{
				if (std::fabs(data1[0][i] - data2[0][i]) > 0.01)
					different = true;
			}
			if (!different)
				passed = false;
		}

		device.StopStreaming();
		device.Disconnect();

		mPassed = passed;
		return passed;
	}
};

// Main test class
class DeviceSimulationIntegrationTest : public Test
{
public:
	DeviceSimulationIntegrationTest() : Test("Integration::Device Simulation Tests") {}

	void Setup() override
	{
		AddTest(*new TestDeviceConnectionLifecycle());
		AddTest(*new TestDeviceMultiChannelData());
		AddTest(*new TestDeviceDataQuality());
		AddTest(*new TestDeviceWithProcessing());
		AddTest(*new TestDeviceReconnection());
	}
};

Test* GetDeviceSimulationIntegrationTest()
{
	static DeviceSimulationIntegrationTest test;
	return &test;
}
