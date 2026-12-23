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

// Extended mock for tracking
class ExtendedMockLogCallback : public LogCallback
{
public:
	enum { TYPE_ID = 0x2000000 };

	ExtendedMockLogCallback() : LogCallback(), mLogCount(0), mCriticalCount(0),
		mErrorCount(0), mWarningCount(0), mInfoCount(0), mDebugCount(0) {}

	void Log(const char* text, ELogLevel logLevel) override
	{
		mLogCount++;
		mLastMessage = text;
		mLastLevel = logLevel;

		if (logLevel == LOGLEVEL_CRITICAL) mCriticalCount++;
		else if (logLevel == LOGLEVEL_ERROR) mErrorCount++;
		else if (logLevel == LOGLEVEL_WARNING) mWarningCount++;
		else if (logLevel == LOGLEVEL_INFO) mInfoCount++;
		else if (logLevel == LOGLEVEL_DEBUG) mDebugCount++;
	}

	uint32 GetType() const override { return TYPE_ID; }

	void Reset()
	{
		mLogCount = 0;
		mCriticalCount = 0;
		mErrorCount = 0;
		mWarningCount = 0;
		mInfoCount = 0;
		mDebugCount = 0;
		mLastMessage = "";
		mLastLevel = LOGLEVEL_NONE;
	}

	int mLogCount;
	int mCriticalCount;
	int mErrorCount;
	int mWarningCount;
	int mInfoCount;
	int mDebugCount;
	String mLastMessage;
	ELogLevel mLastLevel;
};

// Test log level hierarchy
class TestLogLevelHierarchy : public TestCase
{
public:
	TestLogLevelHierarchy() : TestCase("Log level hierarchy") {}

	bool Run() override
	{
		// Critical < Error < Warning < Info < DetailedInfo < Debug
		bool passed = (LOGLEVEL_CRITICAL < LOGLEVEL_ERROR);
		passed = passed && (LOGLEVEL_ERROR < LOGLEVEL_WARNING);
		passed = passed && (LOGLEVEL_WARNING < LOGLEVEL_INFO);
		passed = passed && (LOGLEVEL_INFO < LOGLEVEL_DETAILEDINFO);
		passed = passed && (LOGLEVEL_DETAILEDINFO < LOGLEVEL_DEBUG);

		mPassed = passed;
		return passed;
	}
};

// Test log callback counts by level
class TestLogCallbackCountsByLevel : public TestCase
{
public:
	TestLogCallbackCountsByLevel() : TestCase("LogCallback counts by level") {}

	bool Run() override
	{
		ExtendedMockLogCallback callback;

		callback.Log("Critical", LOGLEVEL_CRITICAL);
		callback.Log("Critical2", LOGLEVEL_CRITICAL);
		callback.Log("Error", LOGLEVEL_ERROR);
		callback.Log("Warning", LOGLEVEL_WARNING);
		callback.Log("Info", LOGLEVEL_INFO);
		callback.Log("Debug", LOGLEVEL_DEBUG);
		callback.Log("Debug2", LOGLEVEL_DEBUG);
		callback.Log("Debug3", LOGLEVEL_DEBUG);

		bool passed = (callback.mLogCount == 8);
		passed = passed && (callback.mCriticalCount == 2);
		passed = passed && (callback.mErrorCount == 1);
		passed = passed && (callback.mWarningCount == 1);
		passed = passed && (callback.mInfoCount == 1);
		passed = passed && (callback.mDebugCount == 3);

		mPassed = passed;
		return passed;
	}
};

// Test log callback enable toggle
class TestLogCallbackEnableToggle : public TestCase
{
public:
	TestLogCallbackEnableToggle() : TestCase("LogCallback enable toggle") {}

	bool Run() override
	{
		ExtendedMockLogCallback callback;

		bool passed = true;
		for (int i = 0; i < 5; i++)
		{
			callback.SetIsEnabled(false);
			if (callback.IsEnabled())
				passed = false;
			callback.SetIsEnabled(true);
			if (!callback.IsEnabled())
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test LogLevelPreset equality
class TestLogLevelPresetEquality : public TestCase
{
public:
	TestLogLevelPresetEquality() : TestCase("LogLevelPreset equality") {}

	bool Run() override
	{
		LogLevelPreset preset1("Debug", LOGLEVEL_DEBUG);
		LogLevelPreset preset2("Debug", LOGLEVEL_DEBUG);
		LogLevelPreset preset3("Info", LOGLEVEL_INFO);

		bool passed = (preset1.GetLogLevel() == preset2.GetLogLevel());
		passed = passed && (preset1.GetLogLevel() != preset3.GetLogLevel());

		mPassed = passed;
		return passed;
	}
};

// Test log callback with long message
class TestLogCallbackLongMessage : public TestCase
{
public:
	TestLogCallbackLongMessage() : TestCase("LogCallback long message") {}

	bool Run() override
	{
		ExtendedMockLogCallback callback;

		String longMsg;
		for (int i = 0; i < 100; i++)
			longMsg += "This is a very long log message. ";

		callback.Log(longMsg.AsChar(), LOGLEVEL_INFO);

		bool passed = (callback.mLogCount == 1);
		passed = passed && (callback.mLastMessage.GetLength() > 0);

		mPassed = passed;
		return passed;
	}
};

// Test log callback with special characters
class TestLogCallbackSpecialChars : public TestCase
{
public:
	TestLogCallbackSpecialChars() : TestCase("LogCallback special characters") {}

	bool Run() override
	{
		ExtendedMockLogCallback callback;

		callback.Log("Special: !@#$%^&*()_+-={}[]|\\:\";<>?,./", LOGLEVEL_INFO);

		bool passed = (callback.mLogCount == 1);
		passed = passed && callback.mLastMessage.Contains("Special");

		mPassed = passed;
		return passed;
	}
};

// Test all log level combinations
class TestLogLevelAllCombinations : public TestCase
{
public:
	TestLogLevelAllCombinations() : TestCase("Log level all combinations") {}

	bool Run() override
	{
		// Test that all levels can be combined with bitwise OR
		ELogLevel allLevels = (ELogLevel)(
			LOGLEVEL_CRITICAL | LOGLEVEL_ERROR | LOGLEVEL_WARNING |
			LOGLEVEL_INFO | LOGLEVEL_DETAILEDINFO | LOGLEVEL_DEBUG
		);

		bool passed = ((allLevels & LOGLEVEL_CRITICAL) != 0);
		passed = passed && ((allLevels & LOGLEVEL_ERROR) != 0);
		passed = passed && ((allLevels & LOGLEVEL_WARNING) != 0);
		passed = passed && ((allLevels & LOGLEVEL_INFO) != 0);
		passed = passed && ((allLevels & LOGLEVEL_DETAILEDINFO) != 0);
		passed = passed && ((allLevels & LOGLEVEL_DEBUG) != 0);

		mPassed = passed;
		return passed;
	}
};

// Test log callback reset multiple times
class TestLogCallbackResetMultiple : public TestCase
{
public:
	TestLogCallbackResetMultiple() : TestCase("LogCallback reset multiple times") {}

	bool Run() override
	{
		ExtendedMockLogCallback callback;

		bool passed = true;
		for (int i = 0; i < 5; i++)
		{
			callback.Log("Test", LOGLEVEL_INFO);
			callback.Log("Test2", LOGLEVEL_ERROR);
			callback.Reset();
			if (callback.mLogCount != 0)
				passed = false;
			if (callback.mInfoCount != 0)
				passed = false;
			if (callback.mErrorCount != 0)
				passed = false;
		}

		mPassed = passed;
		return passed;
	}
};

// Test LogLevelPreset name variations
class TestLogLevelPresetNames : public TestCase
{
public:
	TestLogLevelPresetNames() : TestCase("LogLevelPreset name variations") {}

	bool Run() override
	{
		LogLevelPreset preset1("", LOGLEVEL_DEBUG);
		LogLevelPreset preset2("A", LOGLEVEL_INFO);
		LogLevelPreset preset3("Very Long Preset Name Here", LOGLEVEL_WARNING);

		bool passed = (preset1.GetNameString().IsEmpty());
		passed = passed && (preset2.GetNameString().Compare("A") == 0);
		passed = passed && (preset3.GetNameString().Contains("Long"));

		mPassed = passed;
		return passed;
	}
};

// Test log callback rapid logging
class TestLogCallbackRapidLogging : public TestCase
{
public:
	TestLogCallbackRapidLogging() : TestCase("LogCallback rapid logging") {}

	bool Run() override
	{
		ExtendedMockLogCallback callback;

		for (int i = 0; i < 1000; i++)
		{
			callback.Log("Rapid", LOGLEVEL_DEBUG);
		}

		bool passed = (callback.mLogCount == 1000);
		passed = passed && (callback.mDebugCount == 1000);

		mPassed = passed;
		return passed;
	}
};

// Test log level NONE
class TestLogLevelNone : public TestCase
{
public:
	TestLogLevelNone() : TestCase("Log level NONE") {}

	bool Run() override
	{
		bool passed = (LOGLEVEL_NONE == 0);

		// NONE should not match any other level
		passed = passed && ((LOGLEVEL_NONE & LOGLEVEL_CRITICAL) == 0);
		passed = passed && ((LOGLEVEL_NONE & LOGLEVEL_ERROR) == 0);
		passed = passed && ((LOGLEVEL_NONE & LOGLEVEL_WARNING) == 0);
		passed = passed && ((LOGLEVEL_NONE & LOGLEVEL_INFO) == 0);

		mPassed = passed;
		return passed;
	}
};

// Test log callback type uniqueness
class TestLogCallbackTypeUnique : public TestCase
{
public:
	TestLogCallbackTypeUnique() : TestCase("LogCallback type uniqueness") {}

	bool Run() override
	{
		ExtendedMockLogCallback callback;

		bool passed = (callback.GetType() == ExtendedMockLogCallback::TYPE_ID);
		passed = passed && (callback.GetType() != 0);

		mPassed = passed;
		return passed;
	}
};

// Main test class
class LogManagerExtendedTest : public Test
{
public:
	LogManagerExtendedTest() : Test("Core::LogManager Extended Tests") {}

	void Setup() override
	{
		AddTest(*new TestLogLevelHierarchy());
		AddTest(*new TestLogCallbackCountsByLevel());
		AddTest(*new TestLogCallbackEnableToggle());
		AddTest(*new TestLogLevelPresetEquality());
		AddTest(*new TestLogCallbackLongMessage());
		AddTest(*new TestLogCallbackSpecialChars());
		AddTest(*new TestLogLevelAllCombinations());
		AddTest(*new TestLogCallbackResetMultiple());
		AddTest(*new TestLogLevelPresetNames());
		AddTest(*new TestLogCallbackRapidLogging());
		AddTest(*new TestLogLevelNone());
		AddTest(*new TestLogCallbackTypeUnique());
	}
};

Test* GetLogManagerExtendedTest()
{
	static LogManagerExtendedTest test;
	return &test;
}
