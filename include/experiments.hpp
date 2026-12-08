#pragma once

#include "integration.hpp"
#include "types.hpp"

#include <utility>

namespace experiments {

inline constexpr int kMonteCarloRepetitions = 100;

std::vector<double> ComputeIntegrationAbsErrors(
    const std::function<double(double)>& f,
    QuadratureRule rule,
    double a,
    double b,
    double exact_value,
    int first_node_count = 2);

int FindOptimalCountNodesForDelta(
    const std::vector<double>& integration_errors,
    double delta,
    int first_node_count = 2);

std::vector<std::pair<int, double>> ComputeMonteCarloMeanAbsErrors(
    const std::function<double(double)>& f,
    double a, double b, double exact_value,
    const std::vector<int>& point_counts);

}
