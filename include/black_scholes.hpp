#include <cmath>
#include <iostream>

const double PI = 3.14159265358979323846;

// function for normal cumulative distribution function
double norm_cdf(double x)
{
    return 1 / 2.0 * (1 + std::erf(x / sqrt(2)));
}

// function for Black-Scholes Call
double black_scholes_call(double S, double K, double r, double s, double T)
{
    double d1 = (std::log(S / K) + (r + s * s / 2) * T) / (s * std::sqrt(T));
    double d2 = d1 - s * std::sqrt(T);
    return S * norm_cdf(d1) - K * std::exp(-r * T) * norm_cdf(d2);
}

// function for normal probability density function
double norm_pdf(double x)
{
    return 1 / std::sqrt(2 * PI) * std::exp(-1 / 2.0 * x * x);
}

// function for gamma
double bs_gamma(double S, double K, double r, double s, double T)
{
    double d1 = (std::log(S / K) + (r + s * s / 2) * T) / (s * std::sqrt(T));
    return norm_pdf(d1) / (S * s * std::sqrt(T));
}

// function for vega
double bs_vega(double S, double K, double r, double s, double T)
{
    double d1 = (std::log(S / K) + (r + s * s / 2) * T) / (s * std::sqrt(T));
    return norm_pdf(d1) * S * std::sqrt(T);
}