#include <iostream>
#include <iomanip>
#include "longstaff_schwartz.hpp"

int main()
{
    double S0 = 36.0;
    double K = 40.0;
    double r = 0.06;
    double sigma = 0.20;
    double T = 1.0;
    int num_steps = 50;
    int num_simulations = 100000;

    PricingResult res = lsm_american_put_greeks(S0, K, r, sigma, T, num_steps, num_simulations);

    std::cout << std::fixed << std::setprecision(5);
    std::cout << "--- LSM American Put Greeks ---\n";
    std::cout << "Option Price: $" << res.price << "\n";
    std::cout << "Delta:        " << res.delta << "\n";
    std::cout << "Gamma:        " << res.gamma << "\n";
    std::cout << "Vega:         " << res.vega << "\n";
    std::cout << "Rho:          " << res.rho << "\n";

    return 0;
}