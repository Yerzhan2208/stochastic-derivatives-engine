# Stochastic Derivatives Pricing Engine

A high-performance C++ pricing engine for European and American-style financial derivatives using Monte Carlo simulations, Geometric Brownian Motion (GBM), and the Longstaff-Schwartz Least Squares Monte Carlo (LSM) algorithm.

## Case Study: WorkBuddy + Futu MCP

I used [Tencent WorkBuddy](https://www.workbuddy.ai/?fromSource=intl.25949173.25949173.25949173&utm_medium=cpc&utm_id=intl.25949173.25949173.25949173&utm_content=yerzhan_github_readme) to compare unadjusted and dividend-adjusted prices for 0700.HK. In my model, that choice shifted the American put price by HK$0.15. [Read the case study](docs/workbuddy_calibration_write_up.md).

## 📌 Features

- **Analytic European Option Pricing:** Closed-form Black-Scholes model implementation for European calls and puts.
- **American Option Pricing (LSM):** Longstaff-Schwartz Monte Carlo algorithm utilizing polynomial regression to evaluate optimal early exercise boundaries.
- **Risk Sensitivities (Greeks):** Complete finite-difference ("bump-and-revalue") estimation for Delta ($\Delta$), Gamma ($\Gamma$), Vega ($\nu$), and Rho ($\rho$).
- **Common Random Numbers (CRN):** Deterministic random seeding across simulation runs to reduce Monte Carlo variance during Greek calculations.

---

## 📁 Repository Structure

```text
├── .vscode/
│   ├── c_cpp_properties.json
│   └── tasks.json
├── include/
│   ├── black_scholes.hpp
│   ├── longstaff_schwartz.hpp
│   └── monte_carlo.hpp
├── src/
│   ├── black_scholes.cpp
│   ├── longstaff_schwartz.cpp
│   └── monte_carlo.cpp
└── tests/
    ├── main.cpp
    └── main2.cpp
```

---

## 🛠️ Build & Run Instructions

### Prerequisites

- `g++` (supporting C++17 or higher)

### Compilation

From the root directory of the project, run:

```bash
g++ -std=c++17 -Iinclude tests/main2.cpp src/black_scholes.cpp src/longstaff_schwartz.cpp src/monte_carlo.cpp -o main2
```

### Execution

```bash
./main2
```

---

## 📊 Sample Output

```text
--- LSM American Put Greeks ---
Option Price: $4.46809
Delta:        -0.69457
Gamma:         0.08402
Vega:         11.31294
Rho:          -8.40993
```
