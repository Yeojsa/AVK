import csv, math, statistics
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

def load_txt(path):
    with open(path) as f:
        return [float(x.strip()) for x in f if x.strip()]

def load_csv_col(path, col):
    with open(path) as f:
        return [float(r[col]) for r in csv.DictReader(f)]

def stats(vals):
    s = sorted(vals)
    def pct(p):
        k = (len(s) - 1) * p
        lo, hi = math.floor(k), math.ceil(k)
        return s[lo] + (s[hi] - s[lo]) * (k - lo)
    med = statistics.median(s)
    iqr = pct(0.75) - pct(0.25)
    cv = statistics.stdev(s) / statistics.mean(s) * 100
    return med, s[0], s[-1], iqr, cv

v0 = load_txt("baseline_times.txt")
v5 = load_txt("v5_times.txt")
m5, min5, max5, iqr5, cv5 = stats(v5)
m0 = statistics.median(v0)
print(f"v5 (N=10): median={m5:.6f} s | min={min5:.6f} s | max={max5:.6f} s | IQR={iqr5:.6f} s | CV={cv5:.2f}%")
print(f"Итоговое ускорение: {m0/m5:.2f}x")

labels = [
    "v0\n",
    "v1\n",
    "v2\n",
    "v3\n",
    "v4\n",
    "v5\n"
]
medians = [
    m0,
    statistics.median(load_csv_col("ab_v0_v1.csv", "time_B_s")),
    statistics.median(load_csv_col("ab_v1_v2.csv", "time_B_s")),
    statistics.median(load_csv_col("ab_v2_v3.csv", "time_B_s")),
    statistics.median(load_csv_col("ab_v3_v4.csv", "time_B_s")),
    m5,
]
speedups = [m0 / m for m in medians]

fig, axes = plt.subplots(1, 2, figsize=(11, 4.2))
bars = axes[0].bar(labels, medians, edgecolor="black", alpha=0.8)
axes[0].set_title("Медианное время")
axes[0].set_ylabel("Время, с")
axes[0].grid(axis="y", alpha=0.3)
for b, val in zip(bars, medians):
    axes[0].text(b.get_x() + b.get_width()/2, val + 0.35, f"{val:.2f} с", ha="center", va="bottom", fontsize=9)

bars2 = axes[1].bar(labels, speedups, color="seagreen", edgecolor="black", alpha=0.8)
axes[1].set_title("Суммарное ускорение")
axes[1].set_ylabel("Ускорение")
axes[1].grid(axis="y", alpha=0.3)
for b, val in zip(bars2, speedups):
    axes[1].text(b.get_x() + b.get_width()/2, val + 0.25, f"{val:.2f}×", ha="center", va="bottom", fontsize=9)

plt.tight_layout()
plt.savefig("graf_opt.png", dpi=150)
print("График сохранен в graf_opt.png")
