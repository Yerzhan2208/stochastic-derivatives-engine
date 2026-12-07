# Stochastic Derivatives Pricing Engine

A high-performance C++ pricing engine for European and American-style financial derivatives using Monte Carlo simulations, Geometric Brownian Motion (GBM), and the Longstaff-Schwartz Least Squares Monte Carlo (LSM) algorithm.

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

---

## Case Study: Corporate-Action Adjustments (`0700.HK`)

See [`docs/workbuddy_calibration_write_up.md`](docs/workbuddy_calibration_write_up.md) for a walkthrough of how a single corporate-action adjustment shifts model inputs and option prices:

- **Data:** 1 year of daily `0700.HK` OHLCV bars (unadjusted vs. forward-adjusted) pulled via WorkBuddy.
- **Finding:** An additive `HK$5.30` forward adjustment prior to the `2026-05-15` ex-dividend date increased annualized realized volatility from `34.85%` (`0.348513`) to `34.97%` (`0.349677`).
- **Pricing Impact:** Running both inputs through `tests/main_ab.cpp` ($S_0 = K = 345$, $r = 0.03$, $T = 1.0$, 100k paths, `seed = 42`) shifted the Longstaff-Schwartz American put price by **+HK$0.15** (`42.98198` $\rightarrow$ `43.12901`).

### Reproducing the Test

```bash
# 1. Check adjustment basis & compute annualized realized volatility
python scripts/check_and_vol.py HK00700_daily_1y_unadjusted.csv HK00700_daily_1y_forward_adjusted.csv

# 2. Build and run the A/B pricing comparison
g++ -O2 -std=c++17 -Iinclude tests/main_ab.cpp src/black_scholes.cpp src/longstaff_schwartz.cpp src/monte_carlo.cpp -o main_ab
./main_ab 345 345 0.03 0.348513
./main_ab 345 345 0.03 0.349677
```
