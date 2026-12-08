#include "extrema.hpp"




extrema::ExtremaResults extrema::FindExtrema(
    const std::function<double(double)>& f, 
    double a, double b) {

    const int kSamples = 1e5;
    const double h = (b - a) / (kSamples - 1);

    ExtremaResults ex_res = {f(a), f(b), a, b};

    for (int i = 0; i < kSamples; ++i) {
        double x = a + i * h;
        double y = f(x);

        if (y < ex_res.min_value) {
            ex_res.min_value = y;
            ex_res.min_x = x;
        }
        if (y > ex_res.max_value) {
            ex_res.max_value = y;
            ex_res.max_x = x;
        }
    }

    return ex_res;
}
