#include "SPH.h"

#include <glm/ext/vector_float2.hpp>
#include <glm/geometric.hpp>

#include "Kernels.h"

Solver::Solver(float viscosity, float gravity, float densityCoefficient, 
               float radius, float density, std::function<float(float, float)> kernelFunc,
               std::function<glm::vec2(glm::vec2, float)> kernelG,
               std::function<glm::vec2(glm::vec2, float)> kernelL)
    : mu(viscosity),
      g(glm::vec2(0.0, gravity)),
      k(densityCoefficient),
      smoothingRadius(radius),
      restingDensity(density),
      kernel(kernelFunc),
      kernelGradient(kernelG),
      kernelLaplacian(kernelL) {}

Solver::Solver(float viscosity, float gravity, float densityCoefficient,
               float radius, float density)
    : mu(viscosity),
      g(glm::vec2(0.0, gravity)),
      k(densityCoefficient),
      smoothingRadius(radius),
      restingDensity(density),
      kernel(poly6),
      kernelGradient(spikyGrad),
      kernelLaplacian(viscosityLaplacian) {}

/**
 * @brief prerequisite: densities have been updated with updateDensities()
 *
 * @param particle
 * @param neighbors
 * @return
 */
glm::vec2 Solver::solveAcceleration(Circle particle,
                                    std::vector<Circle> neighbors) {
    glm::vec2 acceleration;
    glm::vec2 pressureGradient(0.0f);
    glm::vec2 pos(particle.x, particle.y);
    float pressurei = calculatePressureForce(particle.density);

    for (auto pj : neighbors) {
        glm::vec2 posj(pj.x, pj.y);
        float dist = std::sqrt((particle.x - pj.x) * (particle.x - pj.x) -
                               (particle.y - pj.y) * (particle.y - pj.y));
        float pressurej = calculatePressureForce(pj.density);
        // std::cout << "GradientLength: " << glm::length(kernelGradient(pos -
        // posj, smoothingRadius)) << "\n";
        glm::vec2 gradResult = kernelGradient(pos - posj, smoothingRadius);
        glm::vec2 inc = pj.mass *
                        (pressurei / (float)std::pow(particle.density, 2) +
                         pressurej / (float)(std::pow(pj.density, 2))) *
                        gradResult;

        // std::cout << "inc: " << glm::length(inc) << "\n";
        // std::cout << "kernel: " << glm::length(gradResult) << "\n";

        pressureGradient += inc;
    }
    // std::cout << "Pressure Gradient: " << glm::length(pressureGradient) <<
    // "\n";

    glm::vec2 viscosityTerm(0);
    for (auto pj : neighbors) {
        glm::vec2 posj(pj.x, pj.y);
        viscosityTerm += pj.mass * (pj.velocity - particle.velocity) /
                         pj.density *
                         kernelLaplacian(pos - posj, smoothingRadius);
    }
    viscosityTerm *= mu / pressurei;
    // std::cout << "viscosity: " << glm::length(viscosityTerm) << "\n";

    acceleration = g - pressureGradient + viscosityTerm;
    // std::cout << "ax: " << acceleration.x << ", ay: " << acceleration.y << "\n";
    // std::cout << glm::length(acceleration) << "\n";
    return acceleration * 0.001f;
    // return acceleration * 0.01f; 
}

float Solver::calculatePressureForce(float density) {
    return k * (density - restingDensity);
}

void Solver::updateDensities(std::vector<Circle> particles) {
    for (int i = 0; i < particles.size(); i++) {
        particles.at(i).density = 0;

        for (int j = 0; j < particles.size(); j++) {
            // if (i == j) continue;
            Circle pj = particles.at(j);
            float dist = std::sqrt(
                (particles.at(i).x - pj.x) * (particles.at(i).x - pj.x) -
                (particles.at(i).y - pj.y) * (particles.at(i).y - pj.y));

            particles.at(i).density += pj.mass * kernel(dist, smoothingRadius);
        }
    }
}
