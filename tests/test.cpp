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
