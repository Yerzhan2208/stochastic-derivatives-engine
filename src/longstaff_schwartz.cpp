#include "longstaff_schwartz.hpp"
#include "monte_carlo.hpp"
#include <cmath>
#include <vector>
#include <algorithm>

std::vector<double> solve_3x3(const std::vector<std::vector<double>> &A, const std::vector<double> &b)
{
    auto det3x3 = [](const std::vector<std::vector<double>> &M)
    {
        return M[0][0] * M[1][1] * M[2][2] + M[0][1] * M[1][2] * M[2][0] + M[0][2] * M[1][0] * M[2][1] - M[0][2] * M[1][1] * M[2][0] - M[1][2] * M[2][1] * M[0][0] - M[2][2] * M[0][1] * M[1][0];
    };

    double detA = det3x3(A);
    if (std::abs(detA) < 1e-12)
        return {0.0, 0.0, 0.0};

    // Replace column helper
    auto replace_col = [&](int col)
    {
        auto M = A;
        for (int i = 0; i < 3; ++i)
            M[i][col] = b[i];
        return M;
    };

    return {
        det3x3(replace_col(0)) / detA,
        det3x3(replace_col(1)) / detA,
        det3x3(replace_col(2)) / detA};
}