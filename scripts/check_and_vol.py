import sys
import numpy as np
import pandas as pd

raw_path, adj_path = sys.argv[1], sys.argv[2]
raw = pd.read_csv(raw_path, parse_dates=["date"]).set_index("date").sort_index()
adj = pd.read_csv(adj_path, parse_dates=["date"]).set_index("date").sort_index()
assert raw.index.equals(adj.index), "The two files cover different dates"

# Step 2: where and how was the series adjusted?
diff = (raw["close"] - adj["close"]).round(4)
ratio = (adj["close"] / raw["close"]).round(6)
changed = diff[diff != 0]
print(f"Bars: {len(raw)}   bars that differ: {len(changed)}")
if changed.empty:
    print("Files are identical -> the 'adjusted' pull was not adjusted.")
    sys.exit()

last_changed = changed.index.max()
ex_date = raw.index[raw.index.get_loc(last_changed) + 1]
print(f"Last adjusted bar: {last_changed.date()}   first untouched bar (ex-date): {ex_date.date()}")

if changed.nunique() == 1:
    amount = changed.iloc[0]
    print(f"ADDITIVE adjustment: a flat {amount} subtracted from every earlier price")
elif ratio[diff != 0].nunique() == 1:
    amount = raw.loc[last_changed, "close"] * (1 - ratio[last_changed])
    print(f"MULTIPLICATIVE adjustment: factor {ratio[last_changed]}")
else:
    amount = changed.iloc[-1]
    print("Mixed or multiple adjustments - inspect manually")

window = raw.index[(raw.index >= last_changed - pd.Timedelta(days=4)) &
                   (raw.index <= ex_date + pd.Timedelta(days=4))]
print("\nCloses around the ex-date:")
print(pd.DataFrame({"raw": raw.loc[window, "close"],
                    "adjusted": adj.loc[window, "close"]}).to_string())

factor = 1 - amount / raw.loc[last_changed, "close"]
mult = raw["close"].where(raw.index >= ex_date, raw["close"] * factor)

# Step 3: annualised realised volatility
def realised_vol(close):
    r = np.log(close / close.shift(1)).dropna()
    return r, r.std(ddof=1) * np.sqrt(252)

print("\nSeries                     returns   sigma     ex-date return")
for name, series in [("unadjusted", raw["close"]),
                     ("forward-adjusted (file)", adj["close"]),
                     ("multiplicative (check)", mult)]:
    r, sig = realised_vol(series)
    print(f"{name:26s} {len(r):5d}   {sig:.6f}  {r.loc[ex_date]:+.5f}")

print(f"\nSpot for the engine = last close: {raw['close'].iloc[-1]}")
