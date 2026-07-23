#pragma once
#include <vector>

// Function to solve a 3x3 linear system (A * x = b) using Gaussian elimination or Cramer's rule
std::vector<double> solve_3x3(const std::vector<std::vector<double>> &A, const std::vector<double> &b);

// Main Longstaff-Schwartz American Put option pricer
double lsm_american_put(
    double S0,
    double K,
    double r,
    double sigma,
    double T,
    int num_steps,
    int num_simulations);