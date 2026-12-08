#pragma once

#include <functional>
#include <utility>
#include <vector>


enum class QuadratureRule {
    Rectangle,
    Trapezoid,
    Simpson,
    Gauss_Legendre,
    Monte_Carlo
};

namespace results {
    struct IntegrationResult {
        double integral_value;
    };

    struct MonteCarloResult : IntegrationResult {
        std::vector<std::pair<double, double>> plane_points;
        int hit_count; // points below graph
    };
};



results::MonteCarloResult IntegrateMonteCarlo(
    const std::function<double(double)>& f,
    double a, double b, int n, unsigned int seed);

results::IntegrationResult Integrate(
    const std::function<double(double)>& f,
    double a, double b, int n,
    QuadratureRule rule = QuadratureRule::Simpson, 
    unsigned int seed = 42);





