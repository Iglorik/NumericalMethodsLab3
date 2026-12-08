//#include "io.hpp"

#include "grid.hpp"
#include "integration.hpp"
#include "function.hpp"
#include "io.hpp"
#include "convergence.hpp"
#include "experiments.hpp"

#include <iostream>
#include <iomanip>
#include <numbers>

namespace {
void SaveIntegrationErrors(
    const std::string& method, const std::vector<double>& errors,
    double delta, int first_node_count = 2) {

    IntegrationErrorsToFile("data/integration_error_" + method + ".txt",
                            errors, first_node_count);
    const int optimal_n = experiments::FindOptimalCountNodesForDelta(
        errors, delta, first_node_count);
    OptimalCountNodesToFile("data/optimal_" + method + "_count_nodes.txt",
                            errors, optimal_n, delta, first_node_count);

    if (optimal_n == -1) {
        std::cout << method << ": target error was not reached in the tested range\n";
    } else {
        std::cout << method << ": minimum n = " << optimal_n
                  << ", absolute error = " << errors[optimal_n - first_node_count] << "\n";
    }
}
}

int main() {
    const double a = 0, b = 1.5;
    const double delta = 1e-6;
    const double exact_integral = -9.0 / (4.0 * constants::kPi) 
    + 2.0 / (constants::kPi * constants::kPi * constants::kPi);
//Rectange and Trapezoid quadrature
    int n = 200;

    double integral_value_rect = Integrate(Func, a, b, n,
        QuadratureRule::Rectangle).integral_value;
    double integral_value_trapezoid = Integrate(Func, a, b, n,
        QuadratureRule::Trapezoid).integral_value;
    double integral_value_simpson = Integrate(Func, a, b, n,
        QuadratureRule::Simpson).integral_value;

    std::cout << "Rectangle quadrature: " << std::setprecision(17) << integral_value_rect << "\n" <<
        "Trapezoid quadrature: " << integral_value_trapezoid << "\n" <<
        "Simpson`s quadrature: " << integral_value_simpson << "\n";
//Integration error from Rect and Trapezoid quadratures
    std::vector<double> integration_errors_rect = experiments::ComputeIntegrationAbsErrors(
        Func, QuadratureRule::Rectangle, a, b, exact_integral);

    std::vector<double> integration_errors_trapezoid = experiments::ComputeIntegrationAbsErrors(
        Func, QuadratureRule::Trapezoid, a, b, exact_integral);

    std::vector<double> integration_errors_simpson = experiments::ComputeIntegrationAbsErrors(
        Func, QuadratureRule::Simpson, a, b, exact_integral);


    SaveIntegrationErrors("rect", integration_errors_rect, delta);
    SaveIntegrationErrors("trap", integration_errors_trapezoid, delta);
    SaveIntegrationErrors("simp", integration_errors_simpson, delta);

//Aitken order
    int N1 = 100;
    int N2 = 2*N1 - 1; // Number of segments of h-length
    int N3 = 2*N2 - 1;

    double S_N = Integrate(Func, a, b, N1, QuadratureRule::Rectangle).integral_value;
    double S_2N = Integrate(Func, a, b, N2, QuadratureRule::Rectangle).integral_value;
    double S_4N = Integrate(Func, a, b, N3, QuadratureRule::Rectangle).integral_value;

    double p_order = convergence::ComputeAitkenOrder(S_N, S_2N, S_4N);

    std::cout << "Aitken order of rectangle method p = " << p_order << "\n";

//Runge`s refine:
    double refined_value_integral = convergence::RungeRefine(S_N, S_2N, p_order);
    std::cout << "Refined value of S_2N by rectangle method: "
        << refined_value_integral << "\n";    

    std::cout << "Initial value of integrate by rectangle method: "     
        << S_2N << "\n"; 

//Aiken order of refined method Runge`s:
    int N4 = 2*N3 - 1;
    double S_8N = Integrate(Func, a, b, N4, QuadratureRule::Rectangle).integral_value;

    double refined_S_2N = convergence::RungeRefine(S_N, S_2N, 2.0);
    double refined_S_4N = convergence::RungeRefine(S_2N, S_4N, 2.0);
    double refined_S_8N = convergence::RungeRefine(S_4N, S_8N, 2.0);
    double p_order_refined = convergence::ComputeAitkenOrder(refined_S_2N, refined_S_4N, refined_S_8N);

    std::cout << "Aitken order of refined rectangle method p = " << p_order_refined << "\n";
    

//Legendre polynomials, Gausse`s quadrature
    
    const int gauss_first_node_count = 1;
    std::vector<double> integration_errors_gauss = experiments::ComputeIntegrationAbsErrors(
        Func, QuadratureRule::Gauss_Legendre, a, b, exact_integral, gauss_first_node_count);
    SaveIntegrationErrors("gauss", integration_errors_gauss, delta, gauss_first_node_count);

//Monte-Carlo method

    const auto monte_carlo = IntegrateMonteCarlo(Func, a, b, 3000, 13);
    MonteCarloPointsToFile("data/monte_carlo_points.txt", monte_carlo.plane_points, Func);
    FunctionSamplesToFile("data/monte_carlo_function.txt", Func, a, b);

    std::cout << "Method Monte-Carlo: " << monte_carlo.integral_value << "\n";

    const std::vector<int> mc_point_counts{
        2, 5, 10, 20, 50, 100, 200, 500, 1000, 2000,
        5000, 10000, 20000, 50000, 100000, 250000
    };
    const auto mean_abs_errors_mc = experiments::ComputeMonteCarloMeanAbsErrors(
        Func, a, b, exact_integral, mc_point_counts);
    MonteCarloMeanAbsErrorsToFile(
        "data/monte_carlo_mean_abs_error.txt",
        experiments::kMonteCarloRepetitions, mean_abs_errors_mc);

    return 0;
}
