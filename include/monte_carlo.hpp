#pragma once
#include <vector>

// Generates Geometric Brownian Motion (GBM) stock paths matrix (num_simulations x (num_steps + 1))
std::vector<std::vector<double>> generate_gbm_paths(
    double S0,
    double r,
    double sigma,
    double T,
    int num_steps,
    int num_simulations);