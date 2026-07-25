#include "monte_carlo.hpp"
#include <cmath>
#include <random>
#include <vector>

std::vector<std::vector<double>> generate_gbm_paths(
    double S0,
    double r,
    double sigma,
    double T,
    int num_steps,
    int num_simulations,
    uint64_t seed)
{
    double dt = T / static_cast<double>(num_steps);
    std::vector<std::vector<double>> paths(num_simulations, std::vector<double>(num_steps + 1));

    std::random_device rd;
    std::mt19937_64 rng(seed);
    std::normal_distribution<double> dist(0.0, 1.0);

    for (int i = 0; i < num_simulations; ++i)
    {
        paths[i][0] = S0;
        for (int t = 0; t < num_steps; ++t)
        {
            double Z = dist(rng);
            paths[i][t + 1] = paths[i][t] * std::exp((r - 0.5 * sigma * sigma) * dt + sigma * std::sqrt(dt) * Z);
        }
    }

    return paths;
}
