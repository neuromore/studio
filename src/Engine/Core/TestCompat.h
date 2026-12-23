/****************************************************************************
**
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** Compatibility layer for integrating existing tests with Catch2
** This header provides macros to automatically register existing Test classes
** with the Catch2 framework while maintaining backward compatibility.
**
** MACRO USAGE GUIDE:
**
** Use REGISTER_LEGACY_TEST_DETAILED for most cases - it provides:
**   - Pass/fail count reporting in test output
**   - Works with existing Test* getter functions
**   - Better diagnostics when tests fail
**
** Use REGISTER_LEGACY_TEST only when:
**   - You have a simple Test class that doesn't use getter functions
**   - You don't need detailed pass/fail counts in the output
**   - The test class is instantiable directly (not a singleton pattern)
**
** For new tests, prefer writing native Catch2 tests using TEST_CASE directly.
**
****************************************************************************/

#ifndef __NEUROMORE_TESTCOMPAT_H
#define __NEUROMORE_TESTCOMPAT_H

#include "Test.h"
#include "TestCase.h"

#ifdef USE_CATCH2

#include <catch2/catch_amalgamated.hpp>
#include <exception>

/**
 * Adapter that runs a legacy TestCase within Catch2
 * Converts the legacy Run() pattern to Catch2 assertions
 */
class Catch2TestCaseAdapter
{
public:
    static void RunTestCase(TestCase* testCase)
    {
        REQUIRE(testCase != nullptr);
        bool passed = testCase->Run();
        if (!passed)
        {
            FAIL(testCase->GetErrorDescription());
        }
    }
};

/**
 * Macro to register a legacy Test class with Catch2 (simple version)
 *
 * Note: This macro does NOT report detailed pass/fail counts.
 * For most cases, prefer REGISTER_LEGACY_TEST_DETAILED which provides
 * better diagnostics and works with the existing Test* getter pattern.
 *
 * Usage: REGISTER_LEGACY_TEST(MathBasicTest, "Core::Math Basic Tests", "[core][math]")
 */
#define REGISTER_LEGACY_TEST(TestClass, TestName, Tags) \
    TEST_CASE(TestName, Tags) { \
        try { \
            TestClass test; \
            test.Setup(); \
            REQUIRE(test.Run()); \
        } catch (const std::exception& e) { \
            FAIL("Exception during test execution: " << e.what()); \
        } catch (...) { \
            FAIL("Unknown exception during test execution"); \
        } \
    }

/**
 * Macro for registering individual test cases from a legacy Test class (recommended)
 *
 * This is the PREFERRED macro for registering legacy tests because:
 * - Reports pass/fail counts in test output (e.g., "Passed: 10, Failed: 0")
 * - Works with existing Test* getter functions (GetMathBasicTest, etc.)
 * - Provides better diagnostics when tests fail
 * - Includes exception safety for robustness
 *
 * Usage: REGISTER_LEGACY_TEST_DETAILED(GetMathBasicTest, "Core::Math Basic Tests", "[core][math]")
 */
#define REGISTER_LEGACY_TEST_DETAILED(GetterFunc, TestName, Tags) \
    TEST_CASE(TestName, Tags) { \
        try { \
            Test* test = GetterFunc(); \
            REQUIRE(test != nullptr); \
            test->ClearTests(); \
            test->Setup(); \
            bool passed = test->Run(); \
            INFO("Passed: " << test->GetNumTestCasesPassed() << ", Failed: " << test->GetNumTestCasesFailed()); \
            REQUIRE(passed); \
        } catch (const std::exception& e) { \
            FAIL("Exception during test execution: " << e.what()); \
        } catch (...) { \
            FAIL("Unknown exception during test execution"); \
        } \
    }

#endif // USE_CATCH2

// Native Catch2 test macros (for new tests)
#ifdef USE_CATCH2

// Convenient alias for Catch2 floating point comparison
#define REQUIRE_CLOSE(a, b, eps) REQUIRE(std::fabs((a) - (b)) < (eps))

// Convenient alias for checking valid numbers
#define REQUIRE_VALID(x) REQUIRE(Test::IsValid(x))

#endif // USE_CATCH2

#endif // __NEUROMORE_TESTCOMPAT_H
