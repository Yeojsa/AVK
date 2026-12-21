import matplotlib.pyplot as plt

ns, ijk_gf, ikj_gf, tile_gf = [], [], [], []
with open("matmul.csv") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        r = line.split()
        ns.append(r[0])
        ijk_gf.append(float(r[2]))
        ikj_gf.append(float(r[4]))
        tile_gf.append(float(r[6]))

x = range(len(ns))
w = 0.25
plt.figure(figsize=(8, 4.8))
plt.bar([i - w for i in x], ijk_gf, width=w, color="#d62728", label="ijk")
plt.bar(x, ikj_gf, width=w, color="#1f77b4", label="ikj")
plt.bar([i + w for i in x], tile_gf, width=w, color="#2ca02c", label="tiled (b=64)")
plt.xticks(x, [f"N={n}" for n in ns])
plt.ylabel("Производительность, GFLOP/s")
plt.title("Умножение матриц float")
plt.grid(True, axis="y", linestyle="--", alpha=0.4)
plt.legend()
plt.tight_layout()
plt.savefig("matmul.png", dpi=150)
print("matmul.png")
