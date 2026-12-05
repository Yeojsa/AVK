import csv
from collections import defaultdict
import matplotlib.pyplot as plt

data = defaultdict(lambda: ([], []))
with open("results_d.csv") as f:
    for r in csv.DictReader(f):
        data[r["version"]][0].append(int(r["n"]))
        data[r["version"]][1].append(float(r["ns_per_query"]))

plt.figure(figsize=(8, 4.8))
for ver, style in [("branchy", "o-"), ("branchless", "s-"), ("prefetch", "^--")]:
    xs, ys = data[ver]
    plt.plot(xs, ys, style, label=ver, markersize=5)

plt.xscale("log", base=2)
plt.xlabel("Размер массива N")
plt.ylabel("Время на запрос, нс")
plt.title("Бинарный поиск")
plt.grid(True, which="both", alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig("binary-search.png", dpi=150)
print("binary-search.png")
