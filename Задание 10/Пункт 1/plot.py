import matplotlib.pyplot as plt

rows = [line.split() for line in open("stride.csv") if line.strip()]
ss = [int(r[0]) for r in rows]
ns = [float(r[1]) for r in rows]

plt.figure(figsize=(9, 5))
plt.plot(ss, ns, "o-", linewidth=2, markersize=6, label="Время на обращение (нс)")
plt.axvline(64, color="#d62728", linestyle=":", linewidth=1.8, label="Кэш-линия = 64 Б")
plt.xscale("log", base=2)
plt.xticks(ss, [str(s) for s in ss], rotation=45)
plt.xlabel("Шаг обхода, байт")
plt.ylabel("Латентность на обращение, нс")
plt.title("Время на обращение от шага обхода")
plt.grid(True, which="both", linestyle="--", alpha=0.4)
plt.legend()
plt.tight_layout()
plt.savefig("stride.png", dpi=150)
print("stride.png")
