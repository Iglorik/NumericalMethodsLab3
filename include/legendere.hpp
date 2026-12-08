#pragma once

#include "types.hpp"


namespace legendere {
    double Evaluate(double x, int n);

    double Derivative(double x, int n);

    Grid FindRoots(int n);

    Grid ComputeWeights(int n);
}







