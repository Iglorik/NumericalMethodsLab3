#pragma once

#include "types.hpp"

#include <functional>
#include <vector>
#include <string>
#include <utility>

void IntegrationErrorsToFile(
    const std::string& path,
    const std::vector<double>& integration_errors,
    int first_node_count = 2);

void OptimalCountNodesToFile(
    const std::string& path,
    const std::vector<double>& integration_errors,
    int optimal_count_nodes, double target_delta,
    int first_node_count = 2);

void MonteCarloMeanAbsErrorsToFile(
    const std::string& path, int repetitions,
    const std::vector<std::pair<int, double>>& errors);

void MonteCarloPointsToFile(
    const std::string& path,
    const std::vector<std::pair<double, double>>& points,
    const std::function<double(double)>& f);

void FunctionSamplesToFile(
    const std::string& path, const std::function<double(double)>& f,
    double a, double b);

void PrintArr(const std::vector<double>& arr);
