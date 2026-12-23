/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** Example of native Catch2 tests
** This file demonstrates how to write new tests using Catch2 features
** including parameterized tests, sections, and BDD-style tests.
****************************************************************************/

#include <catch2/catch_amalgamated.hpp>
#include <Engine/Core/Math.h>
#include <Engine/Core/Array.h>
#include <cmath>

using namespace Core;

// =============================================================================
// Basic TEST_CASE examples
// =============================================================================

TEST_CASE("Math::IsValidNumber detects invalid numbers", "[core][math][native]")
{
    SECTION("Valid numbers return true")
    {
        REQUIRE(Math::IsValidNumber(1.0f));
        REQUIRE(Math::IsValidNumber(0.0f));
        REQUIRE(Math::IsValidNumber(-999.999f));
    }

    SECTION("NaN returns false")
    {
        float nan_val = std::nanf("");
        REQUIRE_FALSE(Math::IsValidNumber(nan_val));
    }

    SECTION("Infinity returns false")
    {
        float inf_val = std::numeric_limits<float>::infinity();
        REQUIRE_FALSE(Math::IsValidNumber(inf_val));
        REQUIRE_FALSE(Math::IsValidNumber(-inf_val));
    }
}

TEST_CASE("Clamp works correctly", "[core][math][native]")
{
    SECTION("Value within range is unchanged")
    {
        REQUIRE(Clamp(5.0f, 0.0f, 10.0f) == Catch::Approx(5.0f));
    }

    SECTION("Value below min is clamped to min")
    {
        REQUIRE(Clamp(-5.0f, 0.0f, 10.0f) == Catch::Approx(0.0f));
    }

    SECTION("Value above max is clamped to max")
    {
        REQUIRE(Clamp(15.0f, 0.0f, 10.0f) == Catch::Approx(10.0f));
    }

    SECTION("Boundary values")
    {
        REQUIRE(Clamp(0.0f, 0.0f, 10.0f) == Catch::Approx(0.0f));
        REQUIRE(Clamp(10.0f, 0.0f, 10.0f) == Catch::Approx(10.0f));
    }
}

// =============================================================================
// Parameterized test examples using GENERATE
// =============================================================================

TEST_CASE("Math::Abs returns correct absolute values", "[core][math][native]")
{
    auto value = GENERATE(0.0f, 1.0f, -1.0f, 3.14159f, -3.14159f, 1000.0f, -1000.0f);

    CAPTURE(value); // Shows value in output if test fails
    REQUIRE(Math::Abs(value) >= 0.0f);
    REQUIRE(Math::Abs(value) == Math::Abs(-value));
}

TEST_CASE("Power of two calculations", "[core][math][native]")
{
    auto exponent = GENERATE(0, 1, 2, 3, 4, 5, 10, 15);

    CAPTURE(exponent);
    uint32 expected = 1u << exponent;
    REQUIRE(Math::NextPowerOfTwo(expected) == expected);

    // One less should give the same power of two
    // Note: Skip exponent 1 because (2-1)=1 which is already 2^0, so NextPowerOfTwo(1)=1
    if (exponent > 1)
    {
        REQUIRE(Math::NextPowerOfTwo(expected - 1) == expected);
    }
}

// =============================================================================
// BDD-style tests using SCENARIO
// =============================================================================

SCENARIO("Array can grow dynamically", "[core][array][native][bdd]")
{
    GIVEN("An empty array")
    {
        Array<int> arr;

        REQUIRE(arr.IsEmpty());
        REQUIRE(arr.Size() == 0);

        WHEN("Elements are added")
        {
            arr.Add(1);
            arr.Add(2);
            arr.Add(3);

            THEN("The size increases")
            {
                REQUIRE(arr.Size() == 3);
                REQUIRE_FALSE(arr.IsEmpty());
            }

            AND_THEN("Elements can be accessed by index")
            {
                REQUIRE(arr[0] == 1);
                REQUIRE(arr[1] == 2);
                REQUIRE(arr[2] == 3);
            }
        }
    }
}

SCENARIO("Array removal operations", "[core][array][native][bdd]")
{
    GIVEN("An array with three elements")
    {
        Array<int> arr;
        arr.Add(10);
        arr.Add(20);
        arr.Add(30);

        WHEN("The middle element is removed by index")
        {
            arr.Remove(1);

            THEN("Only two elements remain")
            {
                REQUIRE(arr.Size() == 2);
                REQUIRE(arr[0] == 10);
                REQUIRE(arr[1] == 30);
            }
        }

        WHEN("An element is removed by value")
        {
            bool removed = arr.RemoveByValue(20);

            THEN("The removal succeeds")
            {
                REQUIRE(removed);
                REQUIRE(arr.Size() == 2);
                REQUIRE_FALSE(arr.Contains(20));
            }
        }

        WHEN("A non-existent value is removed")
        {
            bool removed = arr.RemoveByValue(999);

            THEN("The removal fails and array is unchanged")
            {
                REQUIRE_FALSE(removed);
                REQUIRE(arr.Size() == 3);
            }
        }
    }
}

// =============================================================================
// Table-driven tests
// =============================================================================

TEST_CASE("Trigonometric function accuracy", "[core][math][native]")
{
    struct TestData {
        float angle_degrees;
        float expected_sin;
        float expected_cos;
    };

    auto td = GENERATE(
        TestData{0.0f, 0.0f, 1.0f},
        TestData{90.0f, 1.0f, 0.0f},
        TestData{180.0f, 0.0f, -1.0f},
        TestData{270.0f, -1.0f, 0.0f},
        TestData{360.0f, 0.0f, 1.0f}
    );

    CAPTURE(td.angle_degrees);

    float radians = Math::DegreesToRadians(td.angle_degrees);
    REQUIRE(Math::Sin(radians) == Catch::Approx(td.expected_sin).margin(0.0001f));
    REQUIRE(Math::Cos(radians) == Catch::Approx(td.expected_cos).margin(0.0001f));
}

// =============================================================================
// Matcher examples
// =============================================================================

TEST_CASE("Array find operations", "[core][array][native]")
{
    Array<int> arr;
    arr.Add(5);
    arr.Add(10);
    arr.Add(15);
    arr.Add(20);

    SECTION("Finding existing element returns valid index")
    {
        uint32 idx = arr.Find(15);
        REQUIRE(idx != CORE_INVALIDINDEX32);
        REQUIRE(idx == 2);
    }

    SECTION("Finding non-existent element returns invalid index")
    {
        uint32 idx = arr.Find(999);
        REQUIRE(idx == CORE_INVALIDINDEX32);
    }

    SECTION("Contains check")
    {
        REQUIRE(arr.Contains(10));
        REQUIRE_FALSE(arr.Contains(100));
    }
}

// =============================================================================
// Edge case tests
// =============================================================================

TEST_CASE("Math edge cases", "[core][math][native][edge]")
{
    SECTION("Division protection")
    {
        // SafeSqrt should handle negative numbers
        REQUIRE(Math::SafeSqrt(-1.0f) == Catch::Approx(0.0f));
        REQUIRE(Math::SafeSqrt(0.0f) == Catch::Approx(0.0f));
    }

    SECTION("Zero handling")
    {
        REQUIRE(Math::Abs(0.0f) == Catch::Approx(0.0f));
        REQUIRE(Math::Abs(-0.0f) == Catch::Approx(0.0f));
    }

    SECTION("Very small numbers")
    {
        float epsilon = std::numeric_limits<float>::epsilon();
        REQUIRE(Math::IsValidNumber(epsilon));
        REQUIRE(Math::Abs(epsilon) == Catch::Approx(epsilon));
    }

    SECTION("Very large numbers")
    {
        float max_float = std::numeric_limits<float>::max();
        REQUIRE(Math::IsValidNumber(max_float));
    }
}

// =============================================================================
// EventManager diagnostic test
// =============================================================================

#include <Engine/Core/EventManager.h>
#include <Engine/Core/EventHandler.h>

class SimpleTestHandler : public Core::EventHandler
{
public:
    SimpleTestHandler() : Core::EventHandler(), mCallCount(0) {}
    void OnStartSession() override { mCallCount++; }
    int mCallCount;
};

TEST_CASE("EventManager basic operations", "[core][eventmanager][native]")
{
    SECTION("Construction creates empty manager in release mode")
    {
        Core::EventManager manager;
        // In debug builds, EventLogger is auto-added (count=1)
        // In release builds, should be 0
        uint32 count = manager.GetNumEventHandlers();
        INFO("Handler count: " << count);
        REQUIRE(count <= 1);
    }

    SECTION("Add and remove handler")
    {
        Core::EventManager manager;
        SimpleTestHandler* handler = new SimpleTestHandler();

        uint32 initialCount = manager.GetNumEventHandlers();
        manager.AddEventHandler(handler);
        REQUIRE(manager.GetNumEventHandlers() == initialCount + 1);

        manager.RemoveEventHandler(handler, true);
        REQUIRE(manager.GetNumEventHandlers() == initialCount);
    }

    SECTION("Event dispatch works")
    {
        Core::EventManager manager;
        SimpleTestHandler* handler = new SimpleTestHandler();

        manager.AddEventHandler(handler);
        REQUIRE(handler->mCallCount == 0);

        manager.OnStartSession();
        REQUIRE(handler->mCallCount == 1);

        manager.OnStartSession();
        REQUIRE(handler->mCallCount == 2);

        manager.RemoveEventHandler(handler, true);
    }
}
