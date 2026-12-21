import matplotlib.pyplot as plt

levels, g0, g4, g1 = [], [], [], []
with open("align.csv") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        r = line.split()
        levels.append(r[0])
        g0.append(float(r[1]))
        g4.append(float(r[2]))
        g1.append(float(r[3]))

x = range(len(levels))
w = 0.25
plt.figure(figsize=(8.5, 4.8))
plt.bar([i - w for i in x], g0, width=w, color="#2ca02c", label="aligned_alloc(64) (+0 Б)")
plt.bar(x, g4, width=w, color="#1f77b4", label="смещение +4 Б")
plt.bar([i + w for i in x], g1, width=w, color="#d62728", label="смещение +1 Б")
plt.xticks(x, levels)
plt.ylabel("Пропускная способность, ГБ/с")
plt.title("Влияние 64-байтного выравнивания в L1d, L2 и DRAM")
plt.grid(True, axis="y", linestyle="--", alpha=0.4)
plt.legend()
plt.tight_layout()
plt.savefig("align.png", dpi=150)
print("align.png")
