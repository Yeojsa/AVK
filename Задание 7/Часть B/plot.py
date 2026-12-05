import csv
import numpy as np
import matplotlib.pyplot as plt

rows = list(csv.DictReader(open("results_b.csv")))
funcs = ["absdiff", "relu", "max"]
datasets = ["random", "const", "alt"]
versions = ["if", "ternary", "mask"]

fig, axes = plt.subplots(1, 3, figsize=(13, 4.2), sharey=True)
x = np.arange(len(datasets))
w = 0.25

for ax, fn in zip(axes, funcs):
    for i, ver in enumerate(versions):
        vals = [float(r["ns_per_call"]) for ds in datasets
                for r in rows if r["func"] == fn and r["dataset"] == ds and r["version"] == ver]
        ax.bar(x + (i - 1) * w, vals, w, label=ver)
    ax.set_title(fn)
    ax.set_xticks(x)
    ax.set_xticklabels(datasets)
    ax.grid(axis="y", alpha=0.3)

axes[0].set_ylabel("Время на вызов, нс")
axes[0].legend()
plt.tight_layout()
plt.savefig("branches.png", dpi=150)
print("branches.png")
