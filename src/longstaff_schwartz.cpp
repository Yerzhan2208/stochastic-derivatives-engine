#include "longstaff_schwartz.hpp"
#include "monte_carlo.hpp"
#include <cmath>
#include <vector>
#include <algorithm>

// matrix solver for 3x3
std::vector<double> solve_3x3(const std::vector<std::vector<double>> &A, const std::vector<double> &b)
{
    auto det3x3 = [](const std::vector<std::vector<double>> &M)
    {
        return M[0][0] * M[1][1] * M[2][2] + M[0][1] * M[1][2] * M[2][0] + M[0][2] * M[1][0] * M[2][1] - M[0][2] * M[1][1] * M[2][0] - M[1][2] * M[2][1] * M[0][0] - M[2][2] * M[0][1] * M[1][0];
    };

    double detA = det3x3(A);
    if (std::abs(detA) < 1e-12)
        return {0.0, 0.0, 0.0};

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

double lsm_american_put(
    double S0,
    double K,
    double r,
    double sigma,
    double T,
    int num_steps,
    int num_simulations,
    uint64_t seed)
{
    double dt = T / static_cast<double>(num_steps);
    double discount = std::exp(-r * dt);

    // generate paths using passed seed for Common Random Numbers
    std::vector<std::vector<double>> paths = generate_gbm_paths(S0, r, sigma, T, num_steps, num_simulations, seed);

    std::vector<double> cash_flows(num_simulations);
    for (int i = 0; i < num_simulations; ++i)
    {
        cash_flows[i] = std::max(K - paths[i][num_steps], 0.0);
    }

    for (int t = num_steps - 1; t >= 1; --t)
    {
        std::vector<int> itm_indices;

        for (int i = 0; i < num_simulations; ++i)
        {
            if (paths[i][t] < K)
            {
                itm_indices.push_back(i);
            }
        }

        int m = static_cast<int>(itm_indices.size());
        if (m < 3)
        {
            for (int i = 0; i < num_simulations; ++i)
            {
                cash_flows[i] *= discount;
            }
            continue;
        }

        std::vector<std::vector<double>> XtX(3, std::vector<double>(3, 0.0));
        std::vector<double> XtY(3, 0.0);

        for (int idx : itm_indices)
        {
            double x = paths[idx][t];
            double y = cash_flows[idx] * discount;

            double x_pow[] = {1.0, x, x * x, x * x * x, x * x * x * x};

            for (int r_idx = 0; r_idx < 3; ++r_idx)
            {
                for (int c_idx = 0; c_idx < 3; ++c_idx)
                {
                    XtX[r_idx][c_idx] += x_pow[r_idx + c_idx];
                }
                XtY[r_idx] += x_pow[r_idx] * y;
            }
        }

        std::vector<double> a = solve_3x3(XtX, XtY);

        for (int i = 0; i < num_simulations; ++i)
        {
            double x = paths[i][t];
            if (x < K)
            {
                double immediate_exercise = K - x;
                double continuation_value = a[0] + a[1] * x + a[2] * x * x;

                if (immediate_exercise > continuation_value)
                {
                    cash_flows[i] = immediate_exercise;
                }
                else
                {
                    cash_flows[i] *= discount;
                }
            }
            else
            {
                cash_flows[i] *= discount;
            }
        }
    }

    double sum = 0.0;
    for (int i = 0; i < num_simulations; ++i)
    {
        sum += cash_flows[i];
    }

    return (sum / num_simulations) * discount;
}

PricingResult lsm_american_put_greeks(
    double S0,
    double K,
    double r,
    double sigma,
    double T,
    int num_steps,
    int num_simulations,
    uint64_t seed)
{
    // base valuation
    double V0 = lsm_american_put(S0, K, r, sigma, T, num_steps, num_simulations, seed);

    // bump sizes
    double h_S = 0.01 * S0;
    double h_sigma = 0.01;
    double h_r = 0.0001;

    // delta & gamma
    double V_up_S = lsm_american_put(S0 + h_S, K, r, sigma, T, num_steps, num_simulations, seed);
    double V_down_S = lsm_american_put(S0 - h_S, K, r, sigma, T, num_steps, num_simulations, seed);

    double delta = (V_up_S - V_down_S) / (2.0 * h_S);
    double gamma = (V_up_S - 2.0 * V0 + V_down_S) / (h_S * h_S);

    // vega
    double V_up_sig = lsm_american_put(S0, K, r, sigma + h_sigma, T, num_steps, num_simulations, seed);
    double vega = (V_up_sig - V0) / h_sigma;

    // rho
    double V_up_r = lsm_american_put(S0, K, r + h_r, sigma, T, num_steps, num_simulations, seed);
    double rho = (V_up_r - V0) / h_r;

    return {V0, delta, gamma, vega, rho};
}