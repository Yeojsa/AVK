import matplotlib.pyplot as plt

ms, mops, sp = [], [], []
with open("mlp.csv") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        r = line.split()
        ms.append(int(r[0]))
        mops.append(float(r[1]))
        sp.append(float(r[3]))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11, 4.8))
ax1.plot(ms, mops, "o-", linewidth=2, markersize=6)
ax1.set_xlabel("Число одновременных цепочек m")
ax1.set_ylabel("Млн обращений / с")
ax1.set_title("Пропускная способность pointer chasing")
ax1.grid(True, linestyle="--", alpha=0.4)

ax2.plot(ms, sp, "s-", linewidth=2, markersize=6, color="#d62728", label="Фактическое ускорение")
ax2.plot(ms, ms, "--", color="#888888", label="Линейное (m×)")
ax2.set_xlabel("Число одновременных цепочек m")
ax2.set_ylabel("Ускорение относительно m = 1")
ax2.set_title("Масштабирование MLP")
ax2.grid(True, linestyle="--", alpha=0.4)
ax2.legend()

plt.tight_layout()
plt.savefig("mlp.png", dpi=150)
print("mlp.png")
