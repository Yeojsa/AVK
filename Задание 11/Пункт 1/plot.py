import matplotlib.pyplot as plt

labels, ms = [], []
with open("transpose.csv") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        var, b, t_ms, gbs, ok = line.split()
        labels.append(var if var != "block" else f"b={b}")
        ms.append(float(t_ms))

colors = ["#d62728" if l == "naive" else ("#2ca02c" if l == "rec" else "#1f77b4") for l in labels]
plt.figure(figsize=(10.5, 4.8))
bars = plt.bar(labels, ms, color=colors)
plt.ylabel("Время (минимум из 5), мс")
plt.title("Транспонирование")
plt.grid(True, axis="y", linestyle="--", alpha=0.4)
for bar, v in zip(bars, ms):
    plt.text(bar.get_x() + bar.get_width() / 2, v + max(ms) * 0.015, f"{v:.1f}",
             ha="center", va="bottom", fontsize=8)
plt.tight_layout()
plt.savefig("transpose.png", dpi=150)
print("transpose.png")
