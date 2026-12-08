#include "function.hpp"

#include <cmath>

double Func(double x) {
    return x * x * std::cos(constants::kPi*x);
}

double FuncDerivative(double x) {
    return 2 * x * std::cos(constants::kPi * x) 
           - constants::kPi * x * x * std::sin(constants::kPi * x);
}

