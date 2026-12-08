#include "experiments.hpp"

#include <cmath>
#include <omp.h>

std::vector<double> experiments::ComputeIntegrationAbsErrors(
    const std::function<double(double)>& f,
    QuadratureRule rule,
    double a,
    double b,
    double exact_value,
    int first_node_count) {

    int kMaxCountNodes;   
    
    switch (rule)
    {
    case QuadratureRule::Rectangle:
        kMaxCountNodes = 3000;
        break;
    case QuadratureRule::Trapezoid:
        kMaxCountNodes = 3000;
        break;
    case QuadratureRule::Simpson:
        kMaxCountNodes = 200;
        break;
    case QuadratureRule::Gauss_Legendre:
        kMaxCountNodes = 15;
        break;
    case QuadratureRule::Monte_Carlo:
        kMaxCountNodes = 250000;
        break;
    }

    std::vector<double> integration_errors(kMaxCountNodes - first_node_count + 1, 0);

    #pragma omp parallel for schedule(dynamic)
    for (int n = first_node_count; n <= kMaxCountNodes; ++n) {
        integration_errors[n - first_node_count] =
            std::abs(Integrate(f, a, b, n, rule).integral_value - exact_value);
    }

    return integration_errors;
}

int experiments::FindOptimalCountNodesForDelta(
    const std::vector<double>& integration_errors,
    double delta,
    int first_node_count) {

    const int count = static_cast<int>(integration_errors.size());
    for (int i = 0; i < count; ++i) {
        if (integration_errors[i] <= delta) {
            return first_node_count + i;
        }
    }
    return -1;
}

std::vector<std::pair<int, double>> experiments::ComputeMonteCarloMeanAbsErrors(
    const std::function<double(double)>& f,
    double a, double b, double exact_value,
    const std::vector<int>& point_counts) {

    std::vector<std::pair<int, double>> errors(point_counts.size());
    const int count = static_cast<int>(point_counts.size());

    #pragma omp parallel for schedule(dynamic)
    for (int i = 0; i < count; ++i) {
        const int n = point_counts[i];
        const unsigned int first_seed = static_cast<unsigned int>(i) * kMonteCarloRepetitions;
        double total_abs_error = 0.0;
        for (int trial = 0; trial < kMonteCarloRepetitions; ++trial) {
            const double value = Integrate(
                f, a, b, n, QuadratureRule::Monte_Carlo, first_seed + trial).integral_value;
            total_abs_error += std::abs(value - exact_value);
        }
        errors[i] = {n, total_abs_error / kMonteCarloRepetitions};
    }

    return errors;
}
