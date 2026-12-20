import math
import matplotlib.pyplot as plt

kbs, ns, cyc = [], [], []
with open("memlat.csv") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        r = line.split()
        kbs.append(int(r[0]))
        ns.append(float(r[1]))
        cyc.append(float(r[2]))

fig, ax1 = plt.subplots(figsize=(10, 5.5))
ax1.plot(kbs, ns, "o-", linewidth=2, markersize=5, color="#1f77b4", label="Латентность (нс)")
ax1.set_xscale("log", base=2)
ax1.set_xlabel("Размер массива")
ax1.set_ylabel("Латентность, нс", color="#1f77b4")
ax1.grid(True, which="both", linestyle="--", alpha=0.4)

ticks = [4, 16, 48, 128, 512, 2048, 8192, 36864, 131072, 1048576]
labels = ["4K", "16K", "48K", "128K", "512K", "2M", "8M", "36M", "128M", "1G"]
ax1.set_xticks(ticks)
ax1.set_xticklabels(labels)

for val, name, col in [(48, "L1d = 48K", "#2ca02c"), (2048, "L2 = 2M", "#ff7f0e"), (36864, "L3 = 36M", "#d62728")]:
    ax1.axvline(val, color=col, linestyle=":", linewidth=1.6, label=name)

ax2 = ax1.twinx()
ax2.plot(kbs, cyc, "--", alpha=0.0)
ax2.set_ylabel("Латентность, такты ядра", color="#555555")
ratio = sum(cyc) / sum(ns)
y0, y1 = ax1.get_ylim()
ax2.set_ylim(y0 * ratio, y1 * ratio)

ax1.legend(loc="upper left")
plt.title("Латентность случайного обхода")
plt.tight_layout()
plt.savefig("memory-latency.png", dpi=150)
print("Сохранено memory-latency.png")
