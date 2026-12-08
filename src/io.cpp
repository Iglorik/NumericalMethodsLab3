#include "io.hpp"

#include "extrema.hpp"
#include "grid.hpp"
#include "integration.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <algorithm>
#include <stdexcept>

#pragma GCC push_options
#pragma GCC optimize ("O0") 

void IntegrationErrorsToFile(
    const std::string& path,
    const std::vector<double>& integration_errors,
    int first_node_count) {

    std::ofstream fout(path);

    if (!fout) {
        throw std::runtime_error("Cannot open " + path);
    }

    int len = static_cast<int>(integration_errors.size());

    fout << "n delta\n";
    fout << std::setprecision(17);

    for (int i = 0; i < len; ++i) {
        fout << (i + first_node_count) << " " << integration_errors[i] << "\n";
    }
}

void OptimalCountNodesToFile(
    const std::string& path,
    const std::vector<double>& integration_errors,
    int optimal_count_nodes, double target_delta,
    int first_node_count) {

    std::ofstream fout(path);
    if (!fout) {
        throw std::runtime_error("Cannot open " + path);
    }

    fout << "optimal_count_nodes delta target_delta\n" << std::setprecision(17);
    const int index = optimal_count_nodes - first_node_count;
    if (index < 0 || index >= static_cast<int>(integration_errors.size())) {
        fout << "-1 nan " << target_delta << "\n";
        return;
    }
    fout << optimal_count_nodes << " " << integration_errors[index] << " " << target_delta << "\n";
}

void MonteCarloMeanAbsErrorsToFile(
    const std::string& path, int repetitions,
    const std::vector<std::pair<int, double>>& errors) {

    std::ofstream fout(path);
    if (!fout) {
        throw std::runtime_error("Cannot open " + path);
    }

    fout << "n mean_abs_error repetitions\n" << std::setprecision(17);
    for (const auto& [n, error] : errors) {
        fout << n << " " << error << " " << repetitions << "\n";
    }
}

void MonteCarloPointsToFile(
    const std::string& path,
    const std::vector<std::pair<double, double>>& points,
    const std::function<double(double)>& f) {

    std::ofstream fout(path);
    if (!fout) {
        throw std::runtime_error("Cannot open " + path);
    }

    fout << "x y f_x\n" << std::setprecision(17);
    for (const auto& [x, y] : points) {
        fout << x << " " << y << " " << f(x) << "\n";
    }
}

void FunctionSamplesToFile(
    const std::string& path, const std::function<double(double)>& f,
    double a, double b) {

    std::ofstream fout(path);
    if (!fout) {
        throw std::runtime_error("Cannot open " + path);
    }

    const auto limits = extrema::FindExtrema(f, a, b);
    Grid nodes = CreateUniformGrid(a, b, 1000);
    nodes.push_back(limits.min_x);
    nodes.push_back(limits.max_x);
    std::sort(nodes.begin(), nodes.end());

    fout << "x f_x\n" << std::setprecision(17);
    for (const double x : nodes) {
        fout << x << " " << f(x) << "\n";
    }
}

void PrintArr(const std::vector<double>& arr) {
    int len = static_cast<int>(arr.size());
    for (int i = 0; i < len; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}

#pragma GCC pop_options
