#include <cassert>
#include <catch2/catch_test_macros.hpp>
#include <cmath>
#include <iostream>
#include <string>

#include "Kernels.h"
#include "SPH.h"

bool roughlyEquals(float a, float b, float range){
    return a < b + range && a > b - range;
}

TEST_CASE("Spiky Gradient Kernel", "[spiky-grad]") {
    glm::vec2 testVec(0.2,0.2);
    REQUIRE(spikyGrad(testVec, 0.2) == glm::vec2(0.0));

    testVec = glm::vec2(0.1,0.0);
    glm::vec2 res = spikyGrad(testVec, 0.2);
    REQUIRE(roughlyEquals(res.x, -149.208, 0.001));
    REQUIRE(roughlyEquals(res.y, 0, 0.001));

    testVec = glm::vec2(0.5,0.3);
    res = spikyGrad(testVec, 0.2);
    REQUIRE(roughlyEquals(res.x, 0, 0.001));
    REQUIRE(roughlyEquals(res.y, 0, 0.001));

    testVec = glm::vec2(0.03 ,0.01);
    res = spikyGrad(testVec, 0.2);
    REQUIRE(roughlyEquals(res.x, -401.309, 0.001));
    REQUIRE(roughlyEquals(res.y, -133.77, 0.001));

    testVec = glm::vec2(0.1 ,0.3);
    res = spikyGrad(testVec, 0.2);
    REQUIRE(roughlyEquals(res.x, 0, 0.001));
    REQUIRE(roughlyEquals(res.y, 0, 0.001));
}

TEST_CASE("Solver functions", "[solver]") {
}
