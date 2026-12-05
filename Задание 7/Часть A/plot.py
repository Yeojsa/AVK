import csv
from collections import defaultdict
import matplotlib.pyplot as plt

def load_csv(path):
    data = defaultdict(lambda: ([], []))
    with open(path, newline="") as f:
        for row in csv.DictReader(f):
            key = (row["order"], row["version"])
            data[key][0].append(int(row["P"]))
            data[key][1].append(float(row["ns_per_elem"]))
    return data

d1m = load_csv("results_1m.csv")
d1k = load_csv("results_1k.csv")

fig, axes = plt.subplots(1, 2, figsize=(13, 5))
styles = [
    ("random", "if",      "if (рандом)",      "tab:red",    "-",  "o"),
    ("sorted", "if",      "if (сортирован)",      "tab:orange", "--", "s"),
    ("random", "ternary", "ternary (рандом)", "tab:blue",   "-",  "^"),
    ("random", "mul",     "mul (рандом)",     "tab:green",  "-",  "v"),
    ("random", "all",     "all",   "black",      ":",  None),
]

for ax, data, title in [
    (axes[0], d1m, "N = 1 000 000 (4 MB)"),
    (axes[1], d1k, "N = 1 000 (4 KB)"),
]:
    for order, ver, label, color, ls, mk in styles:
        xs, ys = data[(order, ver)]
        ax.plot(xs, ys, label=label, color=color, linestyle=ls, marker=mk, markersize=4)
    ax.set_title(title)
    ax.set_xlabel("Порог P")
    ax.set_ylabel("Время на элемент, нс")
    ax.grid(True, alpha=0.3)
    ax.legend(fontsize=8)

plt.tight_layout()
plt.savefig("branch.png", dpi=150)
print("branch.png")

for name, d in [("N=1M", d1m), ("N=1K", d1k)]:
    for order in ("рандом", "сортирован"):
        for ver in ("if", "ternary", "mul", "all"):
            xs, ys = d[(order, ver)]
            by_p = dict(zip(xs, ys))
            peak_p = max(by_p, key=by_p.get)
            print(f"{order:6s} {ver:7s} | P=0: {by_p[0]:.3f} | P=50: {by_p[50]:.3f} | P=100: {by_p[100]:.3f} | max: {by_p[peak_p]:.3f} (P={peak_p})")
