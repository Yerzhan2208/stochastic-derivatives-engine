#include "black_scholes.hpp"
#include <cmath>

// Using acos(-1.0) for standard-compliant PI across all C++ versions
const double PI = std::acos(-1.0);

double norm_cdf(double x)
{
    return 0.5 * (1.0 + std::erf(x / std::sqrt(2.0)));
}

double norm_pdf(double x)
{
    return (1.0 / std::sqrt(2.0 * PI)) * std::exp(-0.5 * x * x);
}

double black_scholes_call(double S, double K, double r, double s, double T)
{
    double d1 = (std::log(S / K) + (r + 0.5 * s * s) * T) / (s * std::sqrt(T));
    double d2 = d1 - s * std::sqrt(T);
    return S * norm_cdf(d1) - K * std::exp(-r * T) * norm_cdf(d2);
}

double bs_gamma(double S, double K, double r, double s, double T)
{
    double d1 = (std::log(S / K) + (r + 0.5 * s * s) * T) / (s * std::sqrt(T));
    return norm_pdf(d1) / (S * s * std::sqrt(T));
}

double bs_vega(double S, double K, double r, double s, double T)
{
    double d1 = (std::log(S / K) + (r + 0.5 * s * s) * T) / (s * std::sqrt(T));
    return norm_pdf(d1) * S * std::sqrt(T);
}