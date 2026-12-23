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
#include <Engine/Core/LogManager.h>
#include <Engine/Core/LogCallbacks.h>

using namespace Core;

// Mock LogCallback for testing
class MockLogCallback : public LogCallback
{
public:
	enum { TYPE_ID = 0x1000000 };

	MockLogCallback() : LogCallback(), mLastLogLevel(LOGLEVEL_NONE), mLogCount(0) {}

	void Log(const char* text, ELogLevel logLevel) override
	{
		mLastMessage = text;
		mLastLogLevel = logLevel;
		mLogCount++;
	}

	uint32 GetType() const override { return TYPE_ID; }

	void Reset()
	{
		mLastMessage = "";
		mLastLogLevel = LOGLEVEL_NONE;
		mLogCount = 0;
	}

	String mLastMessage;
	ELogLevel mLastLogLevel;
	int mLogCount;
};

// Test LogLevelPreset construction
class TestLogLevelPreset : public TestCase
{
public:
	TestLogLevelPreset() : TestCase("LogLevelPreset construction") {}

	bool Run() override
	{
		LogLevelPreset preset("Debug", LOGLEVEL_DEBUG);

		bool passed = (strcmp(preset.GetName(), "Debug") == 0);
		passed = passed && (preset.GetLogLevel() == LOGLEVEL_DEBUG);

		mPassed = passed;
		return passed;
	}
};

// Test LogCallback enable/disable
class TestLogCallbackEnabled : public TestCase
{
public:
	TestLogCallbackEnabled() : TestCase("LogCallback enable/disable") {}

	bool Run() override
	{
		MockLogCallback callback;

		// Default should be enabled
		bool passed = callback.IsEnabled();

		callback.SetIsEnabled(false);
		passed = passed && !callback.IsEnabled();

		callback.SetIsEnabled(true);
		passed = passed && callback.IsEnabled();

		mPassed = passed;
		return passed;
	}
};

// Test LogCallback Log call
class TestLogCallbackLog : public TestCase
{
public:
	TestLogCallbackLog() : TestCase("LogCallback Log") {}

	bool Run() override
	{
		MockLogCallback callback;

		callback.Log("Test message", LOGLEVEL_INFO);

		bool passed = (callback.mLastMessage.Compare("Test message") == 0);
		passed = passed && (callback.mLastLogLevel == LOGLEVEL_INFO);
		passed = passed && (callback.mLogCount == 1);

		mPassed = passed;
		return passed;
	}
};

// Test LogCallback GetType
class TestLogCallbackGetType : public TestCase
{
public:
	TestLogCallbackGetType() : TestCase("LogCallback GetType") {}

	bool Run() override
	{
		MockLogCallback callback;

		bool passed = (callback.GetType() == MockLogCallback::TYPE_ID);

		mPassed = passed;
		return passed;
	}
};

// Test ELogLevel values
class TestLogLevelValues : public TestCase
{
public:
	TestLogLevelValues() : TestCase("ELogLevel values") {}

	bool Run() override
	{
		// Test that log levels are distinct bit flags
		bool passed = (LOGLEVEL_NONE == 0);
		passed = passed && (LOGLEVEL_CRITICAL == (1 << 0));
		passed = passed && (LOGLEVEL_ERROR == (1 << 1));
		passed = passed && (LOGLEVEL_WARNING == (1 << 2));
		passed = passed && (LOGLEVEL_INFO == (1 << 3));
		passed = passed && (LOGLEVEL_DETAILEDINFO == (1 << 4));
		passed = passed && (LOGLEVEL_DEBUG == (1 << 5));

		mPassed = passed;
		return passed;
	}
};

// Test log level combinations (bitwise OR)
class TestLogLevelCombinations : public TestCase
{
public:
	TestLogLevelCombinations() : TestCase("ELogLevel combinations") {}

	bool Run() override
	{
		// Test combining log levels
		ELogLevel combined = (ELogLevel)(LOGLEVEL_CRITICAL | LOGLEVEL_ERROR);

		bool passed = ((combined & LOGLEVEL_CRITICAL) != 0);
		passed = passed && ((combined & LOGLEVEL_ERROR) != 0);
		passed = passed && ((combined & LOGLEVEL_WARNING) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test LogLevelPreset name string
class TestLogLevelPresetNameString : public TestCase
{
public:
	TestLogLevelPresetNameString() : TestCase("LogLevelPreset GetNameString") {}

	bool Run() override
	{
		LogLevelPreset preset("Production", LOGLEVEL_ERROR);

		bool passed = (preset.GetNameString().Compare("Production") == 0);

		mPassed = passed;
		return passed;
	}
};

// Test multiple log calls
class TestMultipleLogCalls : public TestCase
{
public:
	TestMultipleLogCalls() : TestCase("Multiple log calls") {}

	bool Run() override
	{
		MockLogCallback callback;

		callback.Log("First", LOGLEVEL_INFO);
		callback.Log("Second", LOGLEVEL_WARNING);
		callback.Log("Third", LOGLEVEL_ERROR);

		bool passed = (callback.mLogCount == 3);
		passed = passed && (callback.mLastMessage.Compare("Third") == 0);
		passed = passed && (callback.mLastLogLevel == LOGLEVEL_ERROR);

		mPassed = passed;
		return passed;
	}
};

// Test LogCallback reset functionality
class TestLogCallbackReset : public TestCase
{
public:
	TestLogCallbackReset() : TestCase("LogCallback reset") {}

	bool Run() override
	{
		MockLogCallback callback;

		callback.Log("Message", LOGLEVEL_DEBUG);
		callback.Reset();

		bool passed = (callback.mLogCount == 0);
		passed = passed && (callback.mLastMessage.IsEmpty());
		passed = passed && (callback.mLastLogLevel == LOGLEVEL_NONE);

		mPassed = passed;
		return passed;
	}
};

// Test different log levels
class TestDifferentLogLevels : public TestCase
{
public:
	TestDifferentLogLevels() : TestCase("Different log levels") {}

	bool Run() override
	{
		MockLogCallback callback;

		callback.Log("Critical", LOGLEVEL_CRITICAL);
		bool passed = (callback.mLastLogLevel == LOGLEVEL_CRITICAL);

		callback.Log("Error", LOGLEVEL_ERROR);
		passed = passed && (callback.mLastLogLevel == LOGLEVEL_ERROR);

		callback.Log("Warning", LOGLEVEL_WARNING);
		passed = passed && (callback.mLastLogLevel == LOGLEVEL_WARNING);

		callback.Log("Info", LOGLEVEL_INFO);
		passed = passed && (callback.mLastLogLevel == LOGLEVEL_INFO);

		callback.Log("DetailedInfo", LOGLEVEL_DETAILEDINFO);
		passed = passed && (callback.mLastLogLevel == LOGLEVEL_DETAILEDINFO);

		callback.Log("Debug", LOGLEVEL_DEBUG);
		passed = passed && (callback.mLastLogLevel == LOGLEVEL_DEBUG);

		mPassed = passed;
		return passed;
	}
};

// Test LogLevelPreset with different log levels
class TestPresetLogLevels : public TestCase
{
public:
	TestPresetLogLevels() : TestCase("LogLevelPreset with different levels") {}

	bool Run() override
	{
		LogLevelPreset critical("Critical", LOGLEVEL_CRITICAL);
		LogLevelPreset error("Error", LOGLEVEL_ERROR);
		LogLevelPreset warning("Warning", LOGLEVEL_WARNING);
		LogLevelPreset info("Info", LOGLEVEL_INFO);

		bool passed = (critical.GetLogLevel() == LOGLEVEL_CRITICAL);
		passed = passed && (error.GetLogLevel() == LOGLEVEL_ERROR);
		passed = passed && (warning.GetLogLevel() == LOGLEVEL_WARNING);
		passed = passed && (info.GetLogLevel() == LOGLEVEL_INFO);

		mPassed = passed;
		return passed;
	}
};

// Test empty log message
class TestEmptyLogMessage : public TestCase
{
public:
	TestEmptyLogMessage() : TestCase("Empty log message") {}

	bool Run() override
	{
		MockLogCallback callback;

		callback.Log("", LOGLEVEL_INFO);

		bool passed = (callback.mLastMessage.IsEmpty());
		passed = passed && (callback.mLogCount == 1);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class LogManagerTest : public Test
{
public:
	LogManagerTest() : Test("Core::LogManager Tests") {}

	void Setup() override
	{
		// LogLevelPreset tests
		AddTest(*new TestLogLevelPreset());
		AddTest(*new TestLogLevelPresetNameString());
		AddTest(*new TestPresetLogLevels());

		// LogCallback tests
		AddTest(*new TestLogCallbackEnabled());
		AddTest(*new TestLogCallbackLog());
		AddTest(*new TestLogCallbackGetType());
		AddTest(*new TestLogCallbackReset());

		// Log level tests
		AddTest(*new TestLogLevelValues());
		AddTest(*new TestLogLevelCombinations());
		AddTest(*new TestDifferentLogLevels());

		// Misc tests
		AddTest(*new TestMultipleLogCalls());
		AddTest(*new TestEmptyLogMessage());
	}
};

Test* GetLogManagerTest()
{
	static LogManagerTest test;
	return &test;
}
