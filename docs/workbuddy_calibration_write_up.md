# Corporate-Action Adjustments & American Option Pricing: A `0700.HK` Case Study

This note documents a data-calibration test comparing **unadjusted** vs. **forward-adjusted** daily K-line data for `0700.HK` pulled via WorkBuddy (Futunn/moomoo `quote:read` connector) and fed into [`stochastic-derivatives-engine`](https://github.com/Yerzhan2208/stochastic-derivatives-engine).

## 1. Prompts Used

* **Prompt 1 (Unadjusted K-Line):**

  > *"Pull 1 year of daily OHLCV bars for 0700.HK as a CSV, unadjusted for corporate actions. State the adjustment basis you used. If the connector doesn't return it, say unknown."*

* **Prompt 2 (Forward-Adjusted K-Line):**

  > *"Same request, but forward-adjusted. State the adjustment basis you used, or unknown."*

* **Prompt 3 (Spot Snapshot):**

  > *"Get the current spot snapshot for 0700.HK: last price, currency, quote timestamp (with timezone), trading session, bid, ask. Mark any field not returned as unknown."*

## 2. Sample Data Around the Ex-Dividend Date (`2026-05-15`)

Both CSVs contain **247 daily bars** (`2025-12-02` to `2026-12-02`), with **108 bars differing** prior to `2026-05-15`. Comparing the two series via `scripts/check_and_vol.py` shows an **additive** forward adjustment: a flat **HK\$5.30** subtracted from every close before the `2026-05-15` ex-dividend date.

| Date | Unadjusted Close (HKD) | Forward-Adjusted Close (HKD) | Notes |
| :--- | :---: | :---: | :--- |
| `2026-05-11` | `464.4` | `459.1` | Pre-ex-date (`-5.3`) |
| `2026-05-12` | `457.2` | `451.9` | Pre-ex-date (`-5.3`) |
| `2026-05-13` | `462.6` | `457.3` | Pre-ex-date (`-5.3`) |
| `2026-05-14` | `460.2` | `454.9` | Last adjusted bar (`-5.3`) |
| `2026-05-15` | `456.4` | `456.4` | **Ex-dividend (first untouched bar)** |
| `2026-05-18` | `449.2` | `449.2` | Post-ex-date |
| `2026-05-19` | `460.0` | `460.0` | Post-ex-date |

## 3. Metadata & Calibration Findings

1. **Adjustment Basis & Method:** WorkBuddy stated `unadjusted` (`autype=0`) and `forward-adjusted` (`autype=1`) based on the request parameters, but the returned payload carried no explicit `autype`, `factor`, or `ex-date` fields. The additive `HK$5.30` adjustment and `2026-05-15` ex-date had to be verified by comparing the two files and checking Tencent's HKEX notice.
2. **Snapshot Fields (`2026-12-02 16:02:11 HKT`):**
   * `last price` (`HKD 345.00`) and `quote timestamp` (`2026-12-02 16:02:11 HKT`) were returned cleanly.
   * `currency` was not returned by the connector (inferred as `HKD` from the HKEX listing).
   * `trading session` was `unknown` (not returned; deduced as post-close/closing auction from the `16:02 HKT` timestamp).
   * `bid` (`HKD 344.80`, 17,500 shares) and `ask` (`HKD 345.00`, 388,500 shares) were returned, but reflected a stale post-close book rather than a live two-sided quote.

## 4. Volatility & Pricing Impact (`stochastic-derivatives-engine`)

Annualized realized volatility ($\sigma_{\text{realized}} = \sqrt{252} \cdot \text{std}(\ln(C_t / C_{t-1}))$) was computed across 246 daily log returns in `scripts/check_and_vol.py`:

| Series | Returns | Annualized $\sigma$ | Ex-Date Return (`2026-05-15`) |
| :--- | :---: | :---: | :---: |
| **Unadjusted** | 246 | `0.348513` ($34.85\%$) | `-0.00829` ($-0.83\%$) |
| **Forward-Adjusted (WorkBuddy)** | 246 | `0.349677` ($34.97\%$) | `+0.00329` ($+0.33\%$) |
| **Multiplicative (Check)** | 246 | `0.348508` ($34.85\%$) | `+0.00329` ($+0.33\%$) |

Feeding $\sigma_{\text{raw}}$ and $\sigma_{\text{adj}}$ into `tests/main_ab.cpp` (Longstaff-Schwartz American Put with $S_0 = 345$, $K = 345$, $r = 0.03$, $T = 1.0$, $50$ steps, $100{,}000$ paths, and fixed `seed = 42`):

| Metric | Test A (Unadjusted) | Test B (Forward-Adjusted) | Difference |
| :--- | :---: | :---: | :---: |
| **Input $\sigma$** | `0.348513` ($34.85\%$) | `0.349677` ($34.97\%$) | `+0.001164` ($+0.12\%$) |
| **LSM American Put Price** | `HK$42.98198` | `HK$43.12901` | **`+HK$0.14703` (`+0.34%`)** |
| **Delta** | `-0.41367` | `-0.41383` | `-0.00016` |
| **Vega** | `131.19703` | `131.53001` | `+0.33298` |

### Takeaway

Subtracting a flat `HK$5.30` from earlier prices lowers the historical price base by ~1%, which slightly inflates percentage returns and raises realized volatility by $12\text{ bps}$ ($34.85\% \rightarrow 34.97\%$). With Vega at `131.2`, that single adjustment-method choice shifts the modelled American put price by **HK\$0.15** ($\text{Vega} \times \Delta\sigma \approx 131.2 \times 0.001164 \approx 0.15$). Explicit adjustment-basis, method, and session metadata at the connector level prevents silent calibration drift in downstream pricing models.