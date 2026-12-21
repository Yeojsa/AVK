import matplotlib.pyplot as plt

s_labels, s_ms = [], []
with open("bench_sum.csv") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        r = line.split()
        s_labels.append(r[0])
        s_ms.append(float(r[1]))

f_n, f_vec, f_list = [], [], []
with open("bench_front.csv") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        r = line.split()
        f_n.append(int(r[0]) // 1000)
        f_vec.append(float(r[1]))
        f_list.append(float(r[2]))

h_labels, h_put, h_get = [], [], []
with open("bench_hmap.csv") as f:
    for line in f:
        if line.startswith("#") or not line.strip():
            continue
        r = line.split()
        h_labels.append(r[0])
        h_put.append(float(r[3]))
        h_get.append(float(r[4]))

fig, (ax1, ax2, ax3) = plt.subplots(1, 3, figsize=(15, 4.6))

# Panel 1
bars = ax1.bar(s_labels, s_ms, color=["#2ca02c", "#1f77b4", "#d62728"], width=0.55)
ax1.set_title("Сумма 10^6 элементов")
ax1.set_ylabel("Время, мс")
ax1.grid(True, axis="y", linestyle="--", alpha=0.4)
for b, v in zip(bars, s_ms):
    ax1.text(b.get_x() + b.get_width() / 2, v + max(s_ms) * 0.02, f"{v:.2f}",
             ha="center", va="bottom", fontsize=9, fontweight="bold")
ax1.set_ylim(0, max(s_ms) * 1.18)

# Panel 2
ax2.plot(f_n, f_vec, "o-", color="#d62728", linewidth=2, label="vec_push_front O(N²)")
ax2.plot(f_n, f_list, "s-", color="#2ca02c", linewidth=2, label="list_push_front O(N)")
ax2.set_title("Вставка в начало")
ax2.set_xlabel("Число элементов N (тыс.)")
ax2.set_ylabel("Время, мс")
ax2.grid(True, linestyle="--", alpha=0.4)
ax2.legend()

# Panel 3
x = range(len(h_labels))
w = 0.36
ax3.bar([i - w / 2 for i in x], h_put, width=w, color="#1f77b4", label="put (100k)")
ax3.bar([i + w / 2 for i in x], h_get, width=w, color="#ff7f0e", label="get (100k)")
ax3.set_xticks(x)
ax3.set_xticklabels(h_labels, rotation=40, ha="right", fontsize=8)
ax3.set_title("hmap")
ax3.set_ylabel("Время, мс")
ax3.grid(True, axis="y", linestyle="--", alpha=0.4)
ax3.legend()

plt.tight_layout()
plt.savefig("adt_bench.png", dpi=150)
print("adt_bench.png")
