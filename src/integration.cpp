#include "integration.hpp"
#include "grid.hpp"
#include "legendere.hpp"
#include "extrema.hpp"

#include <algorithm>
#include <stdexcept>
#include <random>

#include <cmath>


//Methods
results::IntegrationResult IntegrateRectangle(
    const std::function<double(double)>& f, 
    double a, double b, int n) {

    Grid x = CreateUniformGrid(a, b, n);

    double quadrature_sum = 0.0;

    for (int i = 0; i < n - 1; ++i) {
        double h_i = x[i + 1] - x[i];
        double x_mid = x[i] + 0.5 * h_i;
        double w_coef = f(x_mid);
        quadrature_sum += w_coef * h_i;
    }    

    return {quadrature_sum};
}

results::IntegrationResult IntegrateTrapezoid(
    const std::function<double(double)>& f, 
    double a, double b, int n) {

    Grid x = CreateUniformGrid(a, b, n);

    double quadrature_sum = 0.0;

    for (int i = 0; i < n - 1; ++i) {
        double h_i = x[i + 1] - x[i];
        double w_coef = (f(x[i]) + f(x[i + 1])) / 2.0;
        quadrature_sum += w_coef * h_i;
    }    

    return {quadrature_sum};
}

results::IntegrationResult IntegrateSimpson(
    const std::function<double(double)>& f, 
    double a, double b, int n) {

    Grid x = CreateUniformGrid(a, b, n);

    double quadrature_sum = 0.0;

    for (int i = 0; i < n - 1; ++i) {
        double h_i = x[i + 1] - x[i];
        double m = (x[i] + x[i + 1]) / 2.0;
        double w_coef = (f(x[i]) + 4 * f(m) + f(x[i + 1])) / 6.0;
        quadrature_sum += w_coef * h_i;
    }    

    return {quadrature_sum};
}

results::IntegrationResult IntegrateGaussLegendere(
    const std::function<double(double)>& f, 
    double a, double b, int n) {

    Grid x = legendere::FindRoots(n);
    Grid w_coefs = legendere::ComputeWeights(n);

    double quadrature_sum = 0.0;

    for (int i = 0; i < n; ++i) {
        quadrature_sum += w_coefs[i] * f(((a + b) / 2.0) + ((b - a) / 2.0) * x[i]);
    }    

    return {((b - a) / 2.0) * quadrature_sum};
}

results::MonteCarloResult IntegrateMonteCarlo(
    const std::function<double(double)>& f, 
    double a, double b, int n, unsigned int seed) {

    extrema::ExtremaResults extrema_res = extrema::FindExtrema(f, a, b);
    double m = extrema_res.min_value;
    double M = extrema_res.max_value;

    std::mt19937 gen(seed);
    std::uniform_real_distribution<double> dist_x(a, b);
    std::uniform_real_distribution<double> dist_y(m, M);
    
    std::vector<std::pair<double, double>> points;

    int hit_count = 0; // points below graph

    for (int i = 0; i < n; ++i) {
        double x = dist_x(gen);
        double y = dist_y(gen);
        
        if (y <= f(x)) {
            ++hit_count;
        }

        std::pair<double, double> point = {x, y};
        points.push_back(point);
    }

    double hit_ratio = static_cast<double>(hit_count) / static_cast<double>(n);
    double integrale_value = (b - a) * (hit_ratio * (M - m) + m);

    return {integrale_value, points, hit_count};
}


results::IntegrationResult Integrate(
    const std::function<double(double)>& f,
    double a, double b, int n,
    QuadratureRule rule, unsigned int seed) {

    results::IntegrationResult results;

    switch (rule)
    {
    case QuadratureRule::Rectangle:
        results = IntegrateRectangle(f, a, b, n);
        break;
    case QuadratureRule::Trapezoid:
        results = IntegrateTrapezoid(f, a, b, n);
        break;
    case QuadratureRule::Simpson:
        results = IntegrateSimpson(f, a, b, n);
        break;
    case QuadratureRule::Gauss_Legendre:
        results = IntegrateGaussLegendere(f, a, b, n);
        break;
    case QuadratureRule::Monte_Carlo:
        results = IntegrateMonteCarlo(f, a, b, n, seed);
        break;
    }

    return results;
}





