// This tells Catch2 to provide a main() function
#define CATCH_CONFIG_MAIN
#include "catch/catch_amalgamated.hpp"

// Your project's headers
#include "rbf_unit.h"
#include "growing_neural_gas.h" // I'll add this include since it's used in the test

// Test case from the original tests/test.cpp
TEST_CASE("RBF Unit Test", "[rbf]") {
    RbfUnit rbf(0.5, 0.1);
    REQUIRE(rbf.getCenter() == 0.5);
    REQUIRE(rbf.getWidth() == 0.1);
}

// Test case from main.cpp
TEST_CASE("GrowingNeuralGas Initialization and Training", "[neural_gas][rbf]") {

    // Create an instance of the GrowingNeuralGas class.
    GrowingNeuralGas gng;

    SECTION("Initial state") {
        // A freshly created network should have no nodes.
        REQUIRE(gng.getNodeCount() == 0);
    }

    // A basic "smoke test" to ensure the train method can be called without crashing.
    gng.train({1.0, 2.0, 3.0});
    REQUIRE(gng.getNodeCount() > 0); // After one training step, we expect at least one node.
}
