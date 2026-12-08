#pragma once


#include <functional>

namespace extrema {
    struct ExtremaResults {
        double min_value;
        double max_value;
        double min_x;
        double max_x;
    };

    ExtremaResults FindExtrema(const std::function<double(double)>& f, double a, double b);
}

