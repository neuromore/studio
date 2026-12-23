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
#include <Engine/DSP/HrvTimeDomain.h>
#include <Engine/DSP/Channel.h>
#include <Engine/DSP/ChannelReader.h>
#include <Engine/Core/Math.h>

using namespace Core;

// Test HrvTimeDomain EMethod enum
class TestHrvTimeDomainMethodEnum : public TestCase
{
public:
	TestHrvTimeDomainMethodEnum() : TestCase("HrvTimeDomain EMethod enum") {}

	bool Run() override
	{
		bool passed = (HrvTimeDomain::METHOD_RMSSD == 0);
		passed = passed && (HrvTimeDomain::METHOD_SDSD == 1);
		passed = passed && (HrvTimeDomain::METHOD_EBC == 2);
		passed = passed && (HrvTimeDomain::METHOD_RR50 == 3);
		passed = passed && (HrvTimeDomain::METHOD_pRR50 == 4);
		passed = passed && (HrvTimeDomain::METHOD_pRR20 == 5);
		passed = passed && (HrvTimeDomain::NUM_TIME_DOMAIN_METHODS == 6);

		mPassed = passed;
		return passed;
	}
};

// Test HrvTimeDomain GetName
class TestHrvTimeDomainGetName : public TestCase
{
public:
	TestHrvTimeDomainGetName() : TestCase("HrvTimeDomain GetName") {}

	bool Run() override
	{
		bool passed = true;

		// Check that all methods have non-null names
		for (int i = 0; i < HrvTimeDomain::NUM_TIME_DOMAIN_METHODS; i++)
		{
			const char* name = HrvTimeDomain::GetName((HrvTimeDomain::EMethod)i);
			passed = passed && (name != nullptr);
			passed = passed && (strlen(name) > 0);
		}

		mPassed = passed;
		return passed;
	}
};

// Test HrvTimeDomain GetFunction
class TestHrvTimeDomainGetFunction : public TestCase
{
public:
	TestHrvTimeDomainGetFunction() : TestCase("HrvTimeDomain GetFunction") {}

	bool Run() override
	{
		bool passed = true;

		// Check that all methods have function pointers
		for (int i = 0; i < HrvTimeDomain::NUM_TIME_DOMAIN_METHODS; i++)
		{
			HrvTimeDomain::Function func = HrvTimeDomain::GetFunction((HrvTimeDomain::EMethod)i);
			passed = passed && (func != nullptr);
		}

		mPassed = passed;
		return passed;
	}
};

// Test HrvTimeDomain GetIntervalRequirement
class TestHrvTimeDomainGetIntervalRequirement : public TestCase
{
public:
	TestHrvTimeDomainGetIntervalRequirement() : TestCase("HrvTimeDomain GetIntervalRequirement") {}

	bool Run() override
	{
		bool passed = true;

		// Just verify the function doesn't crash for all methods
		for (int i = 0; i < HrvTimeDomain::NUM_TIME_DOMAIN_METHODS; i++)
		{
			bool requirement = HrvTimeDomain::GetIntervalRequirement((HrvTimeDomain::EMethod)i);
			// Just check it returns a valid boolean (doesn't crash)
			passed = passed && (requirement == true || requirement == false);
		}

		mPassed = passed;
		return passed;
	}
};

// Test HrvTimeDomain RMSSD method name
class TestHrvTimeDomainRMSSDName : public TestCase
{
public:
	TestHrvTimeDomainRMSSDName() : TestCase("HrvTimeDomain RMSSD method name") {}

	bool Run() override
	{
		const char* name = HrvTimeDomain::GetName(HrvTimeDomain::METHOD_RMSSD);
		bool passed = (strcmp(name, "RMSSD") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvTimeDomain SDSD method name
class TestHrvTimeDomainSDSDName : public TestCase
{
public:
	TestHrvTimeDomainSDSDName() : TestCase("HrvTimeDomain SDSD method name") {}

	bool Run() override
	{
		const char* name = HrvTimeDomain::GetName(HrvTimeDomain::METHOD_SDSD);
		bool passed = (strcmp(name, "SDSD") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvTimeDomain pRR50 method name
class TestHrvTimeDomainpRR50Name : public TestCase
{
public:
	TestHrvTimeDomainpRR50Name() : TestCase("HrvTimeDomain pRR50 method name") {}

	bool Run() override
	{
		const char* name = HrvTimeDomain::GetName(HrvTimeDomain::METHOD_pRR50);
		bool passed = (strcmp(name, "pRR50") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test HrvTimeDomain pRR20 method name
class TestHrvTimeDomainpRR20Name : public TestCase
{
public:
	TestHrvTimeDomainpRR20Name() : TestCase("HrvTimeDomain pRR20 method name") {}

	bool Run() override
	{
		const char* name = HrvTimeDomain::GetName(HrvTimeDomain::METHOD_pRR20);
		bool passed = (strcmp(name, "pRR20") == 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class HrvTimeDomainTest : public Test
{
public:
	HrvTimeDomainTest() : Test("DSP::HrvTimeDomain Tests") {}

	void Setup() override
	{
		AddTest(*new TestHrvTimeDomainMethodEnum());
		AddTest(*new TestHrvTimeDomainGetName());
		AddTest(*new TestHrvTimeDomainGetFunction());
		AddTest(*new TestHrvTimeDomainGetIntervalRequirement());
		AddTest(*new TestHrvTimeDomainRMSSDName());
		AddTest(*new TestHrvTimeDomainSDSDName());
		AddTest(*new TestHrvTimeDomainpRR50Name());
		AddTest(*new TestHrvTimeDomainpRR20Name());
	}
};

Test* GetHrvTimeDomainTest()
{
	static HrvTimeDomainTest test;
	return &test;
}
