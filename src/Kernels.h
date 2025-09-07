#pragma once
#include <cmath>
#include <glm/geometric.hpp>
#include <iostream>

#include "glm/glm.hpp"
#define INTEGRAL_PRECISION 100

#include <functional>

inline float poly6(float r, float h) {
    float norm = 4.f / M_PI / (std::pow(h, 8));
    if (0 < r && r <= h) {
        return norm * std::pow(h * h - r * r, 3);
    }
    return 0;
}

/**
 * @brief Same as poly6, but assumes inputs are r^2 and h^2
 *
 * @param r
 * @param h
 * @return
 */
inline float poly6squared(float r, float h) {
    float norm = 4.f / M_PI / (std::pow(h, 8));
    if (0 <= r && r <= h) {
        return norm * std::pow(h - r, 3);
    }
    return 0;
}

inline glm::vec2 spikyGrad(glm::vec2 r, float h) {
    float norm = -15.f / M_PI / std::pow(h, 5);
    float rMag = glm::length(r);
    // std::cout << "h: " << h << "\n";
    if (0 < rMag && rMag <= h) {
        float mag = (norm * (h - rMag) * (h - rMag));
        // std::cout << "Mag: " << mag << "\n";
        return mag * glm::normalize(r);
    }
    return glm::vec2(0);
}

inline glm::vec2 viscosityLaplacian(glm::vec2 r, float h) {
    float norm = 40.f / M_PI / std::pow(h, 5);

    if (0 < glm::length(r) && glm::length(r) <= h) {
        return norm * (h - r);
    }

    return glm::vec2(0);
}
