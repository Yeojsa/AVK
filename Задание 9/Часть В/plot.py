import matplotlib.pyplot as plt

kbs, rd, wr = [], [], []
with open("bandwidth.csv") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        r = line.split()
        kbs.append(int(r[0]))
        rd.append(float(r[1]))
        wr.append(float(r[2]))

plt.figure(figsize=(10, 5.5))
plt.plot(kbs, rd, "o-", linewidth=2, markersize=5, label="Чтение (read), ГБ/с")
plt.plot(kbs, wr, "s-", linewidth=2, markersize=5, label="Запись (write), ГБ/с")
plt.xscale("log", base=2)
plt.xlabel("Размер массива")
plt.ylabel("Пропускная способность, ГБ/с")
plt.grid(True, which="both", linestyle="--", alpha=0.4)

ticks = [4, 16, 48, 128, 512, 2048, 8192, 36864, 131072, 1048576]
labels = ["4K", "16K", "48K", "128K", "512K", "2M", "8M", "36M", "128M", "1G"]
plt.xticks(ticks, labels)

for val, name, col in [(48, "L1d = 48K", "#2ca02c"), (2048, "L2 = 2M", "#ff7f0e"), (36864, "L3 = 36M", "#d62728")]:
    plt.axvline(val, color=col, linestyle=":", linewidth=1.6, label=name)

plt.legend(loc="upper right")
plt.title("Пропускная способность чтения и записи")
plt.tight_layout()
plt.savefig("memory-bandwidth.png", dpi=150)
print("memory-bandwidth.png")
