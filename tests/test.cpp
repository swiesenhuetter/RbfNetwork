// This tells Catch2 to provide a main() function
#define CATCH_CONFIG_MAIN
#include "catch_amalgamated.hpp"

// Your project's headers
#include "rbf_unit.h"
// #include "growing_neural_gas.h" // Commented out: File does not exist yet

// Test case for RbfUnit
TEST_CASE("RBF Unit Test", "[rbf]") {
    RBFNode rbf({0.5, 0.1});
    REQUIRE(rbf.center[0] == Catch::Approx(0.5));
    REQUIRE(rbf.center[1] == Catch::Approx(0.1));

}

TEST_CASE("GrowingNeuralGas Initial Node Creation", "[gng]") {
    GrowingNeuralGas gng;

    // Initially, there should be no nodes
    REQUIRE(gng.getNodeCount() == 0);

    // First call to train should create the first node
    gng.train({1.0, 2.0});
    REQUIRE(gng.getNodeCount() == 1);

    // Second call to train should create the second node
    gng.train({3.0, 4.0});
    REQUIRE(gng.getNodeCount() == 2);

    // Third call should not create a new node immediately
    gng.train({5.0, 6.0});
    REQUIRE(gng.getNodeCount() == 2);
}
