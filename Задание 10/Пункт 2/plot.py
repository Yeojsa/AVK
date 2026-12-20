import matplotlib.pyplot as plt

rows = [line.split() for line in open("assoc.csv") if line.strip()]
ks = [int(r[0]) for r in rows]
ns1 = [float(r[1]) for r in rows]
ns2 = [float(r[2]) for r in rows]

plt.figure(figsize=(9, 5))
plt.plot(ks, ns1, "o-", linewidth=2, markersize=6, label="Шаг 4096 Б (один набор L1d)")
plt.plot(ks, ns2, "s--", linewidth=2, markersize=5, label="Шаг 4160 Б (4096 + 64, разные наборы)")
plt.axvline(12, color="#2ca02c", linestyle=":", linewidth=1.8, label="L1d = 12-way (lscpu)")
plt.xticks(ks)
plt.xlabel("Число адресов k в цикле")
plt.ylabel("Латентность на обращение, нс")
plt.title("Ассоциативность L1d")
plt.grid(True, linestyle="--", alpha=0.4)
plt.legend()
plt.tight_layout()
plt.savefig("assoc.png", dpi=150)
print("assoc.png")
