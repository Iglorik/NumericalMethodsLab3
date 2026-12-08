#include "grid.hpp"



Grid CreateUniformGrid(double a, double b, int count_of_nodes) {
    double h = (b - a) / (count_of_nodes - 1);
    Grid grid(count_of_nodes, 0.0);

    for (int i = 0; i < count_of_nodes; ++i) {
        double x = a + i * h; 
        grid[i] = x; 
    }

    return grid;
}