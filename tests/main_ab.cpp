// Step 4: Test A / Test B without editing code between runs.
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include "longstaff_schwartz.hpp"

int main(int argc, char **argv)
{
    if (argc != 5)
    {
        std::cerr << "Usage: main_ab <S0> <K> <r> <sigma>\n";
        return 1;
    }
    double S0 = std::atof(argv[1]);
    double K = std::atof(argv[2]);
    double r = std::atof(argv[3]);
    double sigma = std::atof(argv[4]);
    double T = 1.0;
    int num_steps = 50;
    int num_simulations = 100000;
    uint64_t seed = 42;

    PricingResult res = lsm_american_put_greeks(S0, K, r, sigma, T, num_steps, num_simulations, seed);

    std::cout << std::fixed << std::setprecision(5);
    std::cout << "--- LSM American Put (S0=" << S0 << ", K=" << K
              << ", r=" << r << ", sigma=" << sigma << ") ---\n";
    std::cout << "Option Price: " << res.price << "\n";
    std::cout << "Delta:        " << res.delta << "\n";
    std::cout << "Gamma:        " << res.gamma << "   (noisy at 100k paths)\n";
    std::cout << "Vega:         " << res.vega << "\n";
    std::cout << "Rho:          " << res.rho << "   (noisy with 1bp bump)\n";
    return 0;
}
