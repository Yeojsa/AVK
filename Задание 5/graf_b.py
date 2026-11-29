import statistics
import math
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

with open("baseline_times.txt") as f:
    times = [float(line.strip()) for line in f if line.strip()]

s = sorted(times)
n = len(s)

def percentile(data, p):
    k = (len(data) - 1) * p
    lo, hi = math.floor(k), math.ceil(k)
    return data[lo] + (data[hi] - data[lo]) * (k - lo)

med = statistics.median(s)
q1, q3 = percentile(s, 0.25), percentile(s, 0.75)
iqr = q3 - q1
mean = statistics.mean(s)
stdev = statistics.stdev(s)
cv = stdev / mean * 100

print(f"N={n} | median={med:.6f} s | min={s[0]:.6f} s | max={s[-1]:.6f} s")
print(f"Q1={q1:.6f} s | Q3={q3:.6f} s | IQR={iqr:.6f} s")
print(f"mean={mean:.6f} s | stdev={stdev:.6f} s | CV={cv:.2f}%")

fig, axes = plt.subplots(1, 2, figsize=(10, 4))

axes[0].hist(times, bins=6, edgecolor="black", alpha=0.75)
axes[0].axvline(med, color="red", linestyle="--", label=f"Медиана: {med:.2f} с")
axes[0].set_title("Гистограмма времени")
axes[0].set_xlabel("Время, с")
axes[0].set_ylabel("Число запусков")
axes[0].legend()
axes[0].grid(alpha=0.3)

axes[1].plot(range(1, n + 1), times, marker="o")
axes[1].axhline(med, color="red", linestyle="--", alpha=0.7, label=f"Медиана: {med:.2f} с")
axes[1].set_title("Время по порядку запусков")
axes[1].set_xlabel("Номер запуска")
axes[1].set_ylabel("Время, с")
axes[1].set_xticks(range(1, n + 1))
axes[1].legend()
axes[1].grid(alpha=0.3)

plt.tight_layout()
plt.savefig("graf_b.png", dpi=150)
print("График сохранен в graf_b.png")
