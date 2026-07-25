#pragma once

#include <vector>
#include <cstdint>

struct PricingResult
{
    double price;
    double delta;
    double gamma;
    double vega;
    double rho;
};

double lsm_american_put(
    double S0,
    double K,
    double r,
    double sigma,
    double T,
    int num_steps,
    int num_simulations,
    uint64_t seed = 42);

PricingResult lsm_american_put_greeks(
    double S0,
    double K,
    double r,
    double sigma,
    double T,
    int num_steps,
    int num_simulations,
    uint64_t seed = 42);