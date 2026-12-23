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
#include <Engine/Core/ComplexMath.h>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace Core;

/**
 * Integration tests for spectral analysis pipeline
 * Tests FFT, windowing, spectrum magnitude, frequency bands, and filter interactions
 */

// Window functions
static std::vector<double> HannWindow(size_t size)
{
	std::vector<double> window(size);
	for (size_t i = 0; i < size; ++i)
	{
		window[i] = 0.5 * (1.0 - std::cos(2.0 * Math::pi * i / (size - 1)));
	}
	return window;
}

static std::vector<double> HammingWindow(size_t size)
{
	std::vector<double> window(size);
	for (size_t i = 0; i < size; ++i)
	{
		window[i] = 0.54 - 0.46 * std::cos(2.0 * Math::pi * i / (size - 1));
	}
	return window;
}

// Apply window to signal
static std::vector<double> ApplyWindow(const std::vector<double>& signal,
									   const std::vector<double>& window)
{
	std::vector<double> windowed(signal.size());
	for (size_t i = 0; i < signal.size(); ++i)
	{
		windowed[i] = signal[i] * window[i];
	}
	return windowed;
}

// Simple DFT (not FFT, but correct for testing)
static std::vector<Complex> ComputeDFT(const std::vector<double>& signal)
{
	size_t N = signal.size();
	std::vector<Complex> spectrum(N / 2 + 1);

	for (size_t k = 0; k <= N / 2; ++k)
	{
		double real = 0.0;
		double imag = 0.0;

		for (size_t n = 0; n < N; ++n)
		{
			double angle = 2.0 * Math::pi * k * n / N;
			real += signal[n] * std::cos(angle);
			imag -= signal[n] * std::sin(angle);
		}

		spectrum[k] = Complex(real, imag);
	}

	return spectrum;
}

// Compute magnitude spectrum
static std::vector<double> ComputeMagnitude(const std::vector<Complex>& spectrum)
{
	std::vector<double> magnitude(spectrum.size());
	for (size_t i = 0; i < spectrum.size(); ++i)
	{
		magnitude[i] = spectrum[i].Norm();
	}
	return magnitude;
}

// Compute power spectrum (magnitude squared)
static std::vector<double> ComputePowerSpectrum(const std::vector<Complex>& spectrum)
{
	std::vector<double> power(spectrum.size());
	for (size_t i = 0; i < spectrum.size(); ++i)
	{
		power[i] = spectrum[i].SquaredNorm();
	}
	return power;
}

// Find dominant frequency bin
static size_t FindDominantBin(const std::vector<double>& spectrum)
{
	size_t maxBin = 0;
	double maxVal = spectrum[0];

	for (size_t i = 1; i < spectrum.size(); ++i)
	{
		if (spectrum[i] > maxVal)
		{
			maxVal = spectrum[i];
			maxBin = i;
		}
	}
	return maxBin;
}

// Calculate band power
static double CalcBandPower(const std::vector<double>& powerSpectrum,
							double sampleRate, double lowFreq, double highFreq)
{
	size_t N = (powerSpectrum.size() - 1) * 2;
	double freqResolution = sampleRate / N;

	size_t lowBin = static_cast<size_t>(lowFreq / freqResolution);
	size_t highBin = static_cast<size_t>(highFreq / freqResolution);

	if (highBin >= powerSpectrum.size())
		highBin = powerSpectrum.size() - 1;

	double power = 0.0;
	for (size_t i = lowBin; i <= highBin; ++i)
	{
		power += powerSpectrum[i];
	}
	return power;
}

// Low-pass filter
static std::vector<double> LowPassFilter(const std::vector<double>& signal, double alpha)
{
	std::vector<double> filtered(signal.size());
	if (signal.empty()) return filtered;

	filtered[0] = signal[0];
	for (size_t i = 1; i < signal.size(); ++i)
	{
		filtered[i] = alpha * signal[i] + (1.0 - alpha) * filtered[i - 1];
	}
	return filtered;
}

// Test FFT detects correct frequency
class TestSpectralDominantFrequency : public TestCase
{
public:
	TestSpectralDominantFrequency() : TestCase("Spectral Analysis Dominant frequency detection") {}

	bool Run() override
	{
		bool passed = true;

		double sampleRate = 256.0;
		size_t N = 256;
		double targetFreq = 10.0;  // 10 Hz

		// Generate sine wave
		std::vector<double> signal(N);
		for (size_t i = 0; i < N; ++i)
		{
			double t = i / sampleRate;
			signal[i] = std::sin(2.0 * Math::pi * targetFreq * t);
		}

		// Apply Hann window
		std::vector<double> window = HannWindow(N);
		std::vector<double> windowed = ApplyWindow(signal, window);

		// Compute spectrum
		std::vector<Complex> spectrum = ComputeDFT(windowed);
		std::vector<double> magnitude = ComputeMagnitude(spectrum);

		// Find dominant frequency
		size_t dominantBin = FindDominantBin(magnitude);
		double freqResolution = sampleRate / N;
		double detectedFreq = dominantBin * freqResolution;

		// Should detect 10 Hz (within 1 Hz tolerance)
		if (std::fabs(detectedFreq - targetFreq) > 1.0)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test multi-frequency signal
class TestSpectralMultiFrequency : public TestCase
{
public:
	TestSpectralMultiFrequency() : TestCase("Spectral Analysis Multi-frequency signal") {}

	bool Run() override
	{
		bool passed = true;

		double sampleRate = 256.0;
		size_t N = 256;

		// Generate signal with 5 Hz, 10 Hz, and 20 Hz components
		std::vector<double> signal(N);
		for (size_t i = 0; i < N; ++i)
		{
			double t = i / sampleRate;
			signal[i] = std::sin(2.0 * Math::pi * 5.0 * t) +
						0.5 * std::sin(2.0 * Math::pi * 10.0 * t) +
						0.25 * std::sin(2.0 * Math::pi * 20.0 * t);
		}

		// Compute power spectrum
		std::vector<Complex> spectrum = ComputeDFT(signal);
		std::vector<double> power = ComputePowerSpectrum(spectrum);

		// Calculate band powers
		double lowBandPower = CalcBandPower(power, sampleRate, 4.0, 6.0);    // 5 Hz
		double midBandPower = CalcBandPower(power, sampleRate, 9.0, 11.0);   // 10 Hz
		double highBandPower = CalcBandPower(power, sampleRate, 19.0, 21.0); // 20 Hz

		// All bands should have power
		if (lowBandPower <= 0.0 || midBandPower <= 0.0 || highBandPower <= 0.0)
			passed = false;

		// 5 Hz has largest amplitude, should have most power
		if (lowBandPower < midBandPower || lowBandPower < highBandPower)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test EEG frequency bands
class TestSpectralEEGBands : public TestCase
{
public:
	TestSpectralEEGBands() : TestCase("Spectral Analysis EEG frequency bands") {}

	bool Run() override
	{
		bool passed = true;

		double sampleRate = 256.0;
		size_t N = 512;

		// Generate EEG-like signal with different band components
		std::vector<double> signal(N);
		for (size_t i = 0; i < N; ++i)
		{
			double t = i / sampleRate;
			// Delta (2 Hz), Theta (6 Hz), Alpha (10 Hz), Beta (20 Hz), Gamma (40 Hz)
			signal[i] = 5.0 * std::sin(2.0 * Math::pi * 2.0 * t) +   // Delta
						3.0 * std::sin(2.0 * Math::pi * 6.0 * t) +   // Theta
						4.0 * std::sin(2.0 * Math::pi * 10.0 * t) +  // Alpha
						2.0 * std::sin(2.0 * Math::pi * 20.0 * t) +  // Beta
						1.0 * std::sin(2.0 * Math::pi * 40.0 * t);   // Gamma
		}

		// Apply window and compute spectrum
		std::vector<double> window = HannWindow(N);
		std::vector<double> windowed = ApplyWindow(signal, window);
		std::vector<Complex> spectrum = ComputeDFT(windowed);
		std::vector<double> power = ComputePowerSpectrum(spectrum);

		// Extract EEG bands
		double deltaPower = CalcBandPower(power, sampleRate, 0.5, 4.0);
		double thetaPower = CalcBandPower(power, sampleRate, 4.0, 8.0);
		double alphaPower = CalcBandPower(power, sampleRate, 8.0, 13.0);
		double betaPower = CalcBandPower(power, sampleRate, 13.0, 30.0);
		double gammaPower = CalcBandPower(power, sampleRate, 30.0, 100.0);

		// All bands should have power
		if (deltaPower <= 0.0 || thetaPower <= 0.0 || alphaPower <= 0.0 ||
			betaPower <= 0.0 || gammaPower <= 0.0)
			passed = false;

		// Delta has largest amplitude (5.0), should have most power
		if (deltaPower < alphaPower)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test filter effect on spectrum
class TestSpectralFilterEffect : public TestCase
{
public:
	TestSpectralFilterEffect() : TestCase("Spectral Analysis Filter effect on spectrum") {}

	bool Run() override
	{
		bool passed = true;

		double sampleRate = 256.0;
		size_t N = 256;

		// Generate high-frequency signal
		std::vector<double> signal(N);
		for (size_t i = 0; i < N; ++i)
		{
			double t = i / sampleRate;
			signal[i] = std::sin(2.0 * Math::pi * 50.0 * t);  // 50 Hz
		}

		// Compute original spectrum
		std::vector<Complex> origSpectrum = ComputeDFT(signal);
		std::vector<double> origPower = ComputePowerSpectrum(origSpectrum);
		double origHighPower = CalcBandPower(origPower, sampleRate, 45.0, 55.0);

		// Apply low-pass filter
		std::vector<double> filtered = LowPassFilter(signal, 0.1);

		// Compute filtered spectrum
		std::vector<Complex> filtSpectrum = ComputeDFT(filtered);
		std::vector<double> filtPower = ComputePowerSpectrum(filtSpectrum);
		double filtHighPower = CalcBandPower(filtPower, sampleRate, 45.0, 55.0);

		// High frequency power should be reduced after filtering
		if (filtHighPower >= origHighPower * 0.5)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Test window function effect
class TestSpectralWindowEffect : public TestCase
{
public:
	TestSpectralWindowEffect() : TestCase("Spectral Analysis Window function effect") {}

	bool Run() override
	{
		bool passed = true;

		size_t N = 256;

		// Generate rectangular pulse (should have spectral leakage)
		std::vector<double> signal(N, 0.0);
		for (size_t i = N / 4; i < 3 * N / 4; ++i)
		{
			signal[i] = 1.0;
		}

		// Spectrum without windowing
		std::vector<Complex> rawSpectrum = ComputeDFT(signal);
		std::vector<double> rawMag = ComputeMagnitude(rawSpectrum);

		// Spectrum with Hann window
		std::vector<double> window = HannWindow(N);
		std::vector<double> windowed = ApplyWindow(signal, window);
		std::vector<Complex> winSpectrum = ComputeDFT(windowed);
		std::vector<double> winMag = ComputeMagnitude(winSpectrum);

		// Calculate sidelobe levels (simplified: check high frequency content)
		double rawHighFreqSum = 0.0, winHighFreqSum = 0.0;
		for (size_t i = N / 4; i < rawMag.size(); ++i)
		{
			rawHighFreqSum += rawMag[i];
			winHighFreqSum += winMag[i];
		}

		// Windowed spectrum should have lower sidelobes (less high freq content)
		// Note: This is a simplified test; real sidelobe analysis is more complex
		if (winHighFreqSum > rawHighFreqSum)
			passed = false;

		mPassed = passed;
		return passed;
	}
};

// Main test class
class SpectralAnalysisIntegrationTest : public Test
{
public:
	SpectralAnalysisIntegrationTest() : Test("Integration::Spectral Analysis Tests") {}

	void Setup() override
	{
		AddTest(*new TestSpectralDominantFrequency());
		AddTest(*new TestSpectralMultiFrequency());
		AddTest(*new TestSpectralEEGBands());
		AddTest(*new TestSpectralFilterEffect());
		AddTest(*new TestSpectralWindowEffect());
	}
};

Test* GetSpectralAnalysisIntegrationTest()
{
	static SpectralAnalysisIntegrationTest test;
	return &test;
}
