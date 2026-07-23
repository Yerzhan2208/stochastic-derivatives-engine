#include <iostream>
#include "../include/black_scholes.hpp"
#include "../include/longstaff_schwartz.hpp"

int main()
{
    double S0 = 36.0;   // Stock price
    double K = 40.0;    // Strike price
    double r = 0.06;    // Risk-free rate
    double sigma = 0.2; // Volatility
    double T = 1.0;     // Time to maturity (1 year)

    std::cout << "--- Option Engine Test ---" << std::endl;

    // European Call Pricing
    double bs_call = black_scholes_call(S0, K, r, sigma, T);
    std::cout << "BSM European Call Price: $" << bs_call << std::endl;

    // American Put Pricing via LSM
    double lsm_put = lsm_american_put(S0, K, r, sigma, T, 50, 100000);
    std::cout << "LSM American Put Price:  $" << lsm_put << std::endl;

    return 0;
}