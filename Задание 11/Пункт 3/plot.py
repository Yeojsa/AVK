import matplotlib.pyplot as plt

labels, ms = [], []
with open("aos_soa.csv") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        r = line.split()
        labels.append(r[0])
        ms.append(float(r[1]))

colors = ["#d62728", "#2ca02c", "#ff7f0e", "#1f77b4"]
plt.figure(figsize=(8, 4.6))
bars = plt.bar(labels, ms, color=colors, width=0.55)
plt.ylabel("Время (минимум из 10), мс")
plt.title("AoS vs SoA")
plt.grid(True, axis="y", linestyle="--", alpha=0.4)
for bar, v in zip(bars, ms):
    plt.text(bar.get_x() + bar.get_width() / 2, v + max(ms) * 0.02, f"{v:.2f} мс",
             ha="center", va="bottom", fontweight="bold")
plt.ylim(0, max(ms) * 1.18)
plt.tight_layout()
plt.savefig("aos_soa.png", dpi=150)
print("aos_soa.png")
