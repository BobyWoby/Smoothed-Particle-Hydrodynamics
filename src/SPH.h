#pragma once
#include <functional>

#include "Circle.h"

class Solver {
   private:
    // mu - viscosity coefficient
    // k - pressure coefficient
    float mu, k, smoothingRadius, restingDensity;
    glm::vec2 g;

    std::function<float(float, float)> kernel;

    std::function<glm::vec2(glm::vec2, float)> kernelGradient, kernelLaplacian;

    void calcNorm();
    float calculatePressureForce(float density);

   public:
    Solver(const Solver &) = default;
    Solver(Solver &&) = default;
    Solver &operator=(const Solver &) = default;
    Solver &operator=(Solver &&) = default;

    Solver(float viscosity, float gravity, float densityCoefficient,
           float radius, float density);

    /**
     * @brief Initialize a new SPH Solver
     *
     * @param viscosity the mu term, used to calculate viscosity, bigger -> more
     * viscous
     * @param gravity how much gravity the  fluid experiences
     * @param densityCoefficient how much the density affects the pressure
     * coefficient
     * @param radius the smoothing radius of the kernels
     * @param kernelFunc the smoothing kernel to be used in calculating the
     * density
     * @param kernelG the gradient of the smoothing kernel, used to calculate
     * the pressure force
     * @param kernelL the Laplacian Operator on the smoothing kernel, used to
     * calculate viscosity
     */
    Solver(float viscosity, float gravity, float densityCoefficient,
           float radius, float density, std::function<float(float, float)> kernelFunc,
           std::function<glm::vec2(glm::vec2, float)> kernelG,
           std::function<glm::vec2(glm::vec2, float)> kernelL);

    void updateDensities(std::vector<Circle> particles);

    // Approximate N-S equations for 1 particle, solves for the acceleration  of
    // a particle
    glm::vec2 solveAcceleration(Circle particle, std::vector<Circle> neighbors);


    void setGravity(glm::vec2 gravity);
    void setViscosity(float viscosity);
    void setDensity(float density);
    void setSmoothingRadius(float radius);
};
