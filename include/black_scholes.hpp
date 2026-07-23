#pragma once

// Cumulative Standard Normal Distribution Function N(x)
double norm_cdf(double x);

// Standard Normal Probability Density Function N'(x)
double norm_pdf(double x);

// Analytical Black-Scholes European Call Pricer
double black_scholes_call(double S, double K, double r, double s, double T);

// Analytical Greeks
double bs_gamma(double S, double K, double r, double s, double T);
double bs_vega(double S, double K, double r, double s, double T);