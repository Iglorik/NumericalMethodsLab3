#include "legendere.hpp"

#include <cmath>
#include <omp.h>


//HELPERS

//На отрезке [x_i, x_i+1] гарантированно только 1 корень
double NewtonMethod(int n, double initial_guess) {

    double x_new = initial_guess - legendere::Evaluate(initial_guess, n)
                / legendere::Derivative(initial_guess, n);

    if (std::abs(x_new - initial_guess) < 1e-12) {
        return x_new;
    }

    return NewtonMethod(n, x_new);
}

//GENERAL FUNCS

double legendere::Evaluate(double x, int n) {
    if (n == 0) {
        return 1;
    } else if (n == 1) {
        return x;
    } else if (n == 2) {
        return (3 * x * x - 1) / 2.0;
    }

    double l_prev = legendere::Evaluate(x, n - 1);
    double l_preprev = legendere::Evaluate(x, n - 2);
    return ((2 * n - 1) * x * l_prev - (n - 1) * l_preprev) / n;
}

double legendere::Derivative(double x, int n) {
    double numerator = n * (legendere::Evaluate(x, n - 1) - x * legendere::Evaluate(x, n));
    double denum = 1 - x * x;

    return numerator / denum;
}

Grid legendere::FindRoots(int n) {
    const int kSamples = 1e5;
    double a = -1;
    double b = 1;
    const double h = (b - a) / (kSamples - 1);
    Grid roots;
    
    for (int i = 1; i < kSamples; ++i) {
        double x_prev = a + (i - 1) * h;
        double x_cur = a + i * h;
        double initial_guess = (x_prev + x_cur) / 2.0;

        if (legendere::Evaluate(x_prev, n) * legendere::Evaluate(x_cur, n) < 0) {
            double x = NewtonMethod(n, initial_guess);
            roots.push_back(x);
        }
    }
    return roots;
}

Grid legendere::ComputeWeights(int n) {
    Grid weights(n, 0.0);
    Grid roots = FindRoots(n);

    for (int i = 0; i < n; ++i) {
        double x_i = roots[i];
        double denum = (1 - x_i * x_i) * legendere::Derivative(x_i, n) 
                     * legendere::Derivative(x_i, n);
        weights[i] = 2.0 / denum;
    }

    return weights;
}