/****************************************************************************
** Copyright 2019 neuromore co
** Contact: https://neuromore.com/contact
**
** Test runner using Catch2 framework
** Provides modern test features: filtering, tagging, parameterized tests
****************************************************************************/

#define CATCH_CONFIG_RUNNER
#include <catch2/catch_amalgamated.hpp>
#include <Engine/EngineManager.h>

int main(int argc, char* argv[])
{
    // Initialize the neuromore engine
    if (!EngineInitializer::Init())
    {
        std::cerr << "Failed to initialize engine\n";
        return 1;
    }

    // Run Catch2 with command line args
    int result = Catch::Session().run(argc, argv);

    // Shutdown engine
    EngineInitializer::Shutdown();

    return result;
}
