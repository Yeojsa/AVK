import matplotlib.pyplot as plt

labels, ns = [], []
with open("tlb_huge.csv") as f:
    for line in f:
        if not line.strip():
            continue
        parts = line.split()
        labels.append(f"Страницы {parts[0]}")
        ns.append(float(parts[2].split("=")[1]))

plt.figure(figsize=(7, 4.5))
bars = plt.bar(labels, ns, color=["#4c78a8", "#f58518"], width=0.5)
plt.ylabel("Латентность pointer chasing (1 ГиБ), нс")
plt.title("Влияние Transparent Huge Pages на TLB/EPT")
plt.grid(True, axis="y", linestyle="--", alpha=0.4)
for b, val in zip(bars, ns):
    plt.text(b.get_x() + b.get_width() / 2, val + max(ns) * 0.02, f"{val:.2f} нс",
             ha="center", va="bottom", fontweight="bold")
plt.ylim(0, max(ns) * 1.18)
plt.tight_layout()
plt.savefig("tlb.png", dpi=150)
print("tlb.png")
