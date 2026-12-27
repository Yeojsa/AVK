#!/usr/bin/env python3
import csv
from pathlib import Path
import numpy as np
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

RESULTS_DIR = Path(__file__).resolve().parent.parent / "results"

plt.rcParams["figure.dpi"] = 150
plt.rcParams["axes.grid"] = True
plt.rcParams["grid.alpha"] = 0.3


def load_summary(tag: str) -> dict[int, dict[str, float]]:
    path = RESULTS_DIR / f"{tag}_summary.csv"
    data = {}
    with open(path, encoding="utf-8") as f:
        for row in csv.DictReader(f):
            n = int(row["n"])
            data[n] = {
                "median": float(row["median_sec"]),
                "min": float(row["min_sec"]),
                "max": float(row["max_sec"]),
                "iqr": float(row["iqr_sec"]),
                "cv": float(row["cv_pct"]),
                "gflops": float(row["gflops"]),
            }
    return data


def load_raw(tag: str, target_n: int) -> list[float]:
    path = RESULTS_DIR / f"{tag}_raw.csv"
    vals = []
    with open(path, encoding="utf-8") as f:
        for row in csv.DictReader(f):
            if int(row["n"]) == target_n:
                vals.append(float(row["time_sec"]))
    return vals


def plot_stages() -> None:
    stages = [
        ("v0_baseline", "v0: naive i-j-k (1t)"),
        ("v1_ikj", "v1: i-k-j + restrict (1t)"),
        ("v2_avx2_fma_1t", "v2: AVX2+FMA 6x16 (1t)"),
        ("v3_avx2_fma_omp", "v3: OpenMP 64 барьера (32t)"),
        ("v4_final_12t", "v4: OpenMP 1 барьер (12t)"),
    ]
    sizes = [257, 1000, 1023, 1025, 1920]
    x = np.arange(len(sizes))
    width = 0.16

    fig, ax = plt.subplots(figsize=(10.5, 5.2))
    for idx, (tag, label) in enumerate(stages):
        s = load_summary(tag)
        ys = [s[n]["gflops"] for n in sizes]
        offset = (idx - (len(stages) - 1) / 2.0) * width
        bars = ax.bar(x + offset, ys, width, label=label)
        for b, val in zip(bars, ys):
            if val >= 20:
                ax.text(b.get_x() + b.get_width() / 2, val * 1.04, f"{val:.0f}",
                        ha="center", va="bottom", fontsize=7, rotation=90)

    ax.set_yscale("log")
    ax.set_ylim(1, 2200)
    ax.set_xticks(x)
    ax.set_xticklabels([str(n) for n in sizes])
    ax.set_xlabel("Размер матрицы N")
    ax.set_ylabel("Производительность, GFLOPS")
    ax.set_title("Сравнение этапов оптимизации SGEMM")
    ax.legend(loc="upper left", fontsize=8.5)
    fig.tight_layout()
    fig.savefig(RESULTS_DIR / "plot_stages.png")
    plt.close(fig)


def plot_distribution() -> None:
    fig, axes = plt.subplots(1, 3, figsize=(12.5, 4.3))
    configs = [
        ("v0_baseline", "v0: baseline (1t)\nN=1920", 1920, "мс", 1000.0),
        ("v2_avx2_fma_1t", "v2: AVX2+FMA (1t)\nN=1920", 1920, "мс", 1000.0),
        ("v3_vs_v4", "v3 (32t) vs v4 (12t)\nN=1920", 1920, "мс", 1000.0),
    ]

    for ax, (tag, title, n, unit, scale) in zip(axes, configs):
        if tag == "v3_vs_v4":
            t3 = [v * scale for v in load_raw("v3_avx2_fma_omp", n)]
            t4 = [v * scale for v in load_raw("v4_final_12t", n)]
            bp = ax.boxplot([t3, t4], tick_labels=["v3 (32t,\n64 барьера)", "v4 (12t,\n1 барьер)"],
                            patch_artist=True, widths=0.5)
            bp["boxes"][0].set_facecolor("#e07a5f")
            bp["boxes"][1].set_facecolor("#3d9970")
            for i, vals in enumerate([t3, t4], start=1):
                ax.scatter([i] * len(vals), vals, color="black", s=16, zorder=3, alpha=0.75)
            ax.set_ylabel(f"Время, {unit}")
        else:
            vals = [v * scale for v in load_raw(tag, n)]
            runs = list(range(1, len(vals) + 1))
            med = float(np.median(vals))
            ax.plot(runs, vals, marker="o", linewidth=1.6, label="Запуск")
            ax.axhline(med, color="crimson", linestyle="--", linewidth=1.2, label=f"Медиана = {med:.1f} {unit}")
            ax.set_xlabel("Номер запуска")
            ax.set_ylabel(f"Время, {unit}")
            ax.set_xticks(runs)
            ax.legend(fontsize=8)
        ax.set_title(title, fontsize=10)

    fig.suptitle("Распределение времени 10 независимых запусков", fontsize=12)
    fig.tight_layout()
    fig.savefig(RESULTS_DIR / "plot_distribution.png")
    plt.close(fig)


def plot_scaling() -> None:
    threads = [1, 2, 4, 8, 12, 16, 20, 24, 32]
    gf_1000, gf_1920 = [], []
    for th in threads:
        s = load_summary(f"scale_{th}t")
        gf_1000.append(s[1000]["gflops"])
        gf_1920.append(s[1920]["gflops"])

    sp_1000 = [g / gf_1000[0] for g in gf_1000]
    sp_1920 = [g / gf_1920[0] for g in gf_1920]

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(11.5, 4.5))

    ax1.plot(threads, gf_1920, marker="o", linewidth=2, label="N = 1920")
    ax1.plot(threads, gf_1000, marker="s", linewidth=2, label="N = 1000")
    ax1.axvline(12, color="gray", linestyle=":", linewidth=1.2, label="Выбрано по умолчанию")
    ax1.set_xticks(threads)
    ax1.set_xlabel("Число потоков OpenMP")
    ax1.set_ylabel("Производительность, GFLOPS")
    ax1.set_title("Производительность от числа потоков")
    ax1.legend(fontsize=8.5)

    ax2.plot(threads, sp_1920, marker="o", linewidth=2, label="Ускорение (N = 1920)")
    ax2.plot(threads, sp_1000, marker="s", linewidth=2, label="Ускорение (N = 1000)")
    ideal_t = [1, 2, 4, 8, 12]
    ax2.plot(ideal_t, ideal_t, linestyle="--", color="black", alpha=0.6, label="Идеальное линейное")
    ax2.set_xticks(threads)
    ax2.set_xlabel("Число потоков OpenMP")
    ax2.set_ylabel("Ускорение относительно 1 потока, ×")
    ax2.set_title("Масштабируемость OpenMP ")
    ax2.legend(fontsize=8.5)

    fig.tight_layout()
    fig.savefig(RESULTS_DIR / "plot_scaling.png")
    plt.close(fig)


def plot_roofline() -> None:
    bw_multi = 60.45
    bw_1t = 29.03
    peak_1t = 160.0
    peak_12t = 1293.0

    ai = np.logspace(-2, 3, 500)
    roof_multi = np.minimum(peak_12t, bw_multi * ai)
    roof_1t = np.minimum(peak_1t, bw_1t * ai)

    s0 = load_summary("v0_baseline")[1920]["gflops"]
    s1 = load_summary("v1_ikj")[1920]["gflops"]
    s2 = load_summary("v2_avx2_fma_1t")[1920]["gflops"]
    s4 = load_summary("v4_final_12t")[1920]["gflops"]

    points = [
        ("v0_baseline (1t)", 0.08, s0, "#d62728", (-10, 12)),
        ("v1_ikj (1t)", 1.5, s1, "#ff7f0e", (8, -14)),
        ("v2_avx2_fma (1t)", 120.0, s2, "#1f77b4", (-65, -20)),
        ("v4_final (12t)", 120.0, s4, "#2ca02c", (-55, 10)),
    ]

    fig, ax = plt.subplots(figsize=(9.5, 5.4))
    ax.loglog(ai, roof_multi, linewidth=2.4, color="#222222",
              label=f"Roofline 12t (пик ≈ {peak_12t:.0f} GFLOPS, ПСП = {bw_multi:.1f} ГБ/с)")
    ax.loglog(ai, roof_1t, linewidth=1.8, linestyle="--", color="#555555",
              label=f"Roofline 1t (пик ≈ {peak_1t:.0f} GFLOPS, ПСП = {bw_1t:.1f} ГБ/с)")

    ridge_12t = peak_12t / bw_multi
    ridge_1t = peak_1t / bw_1t
    ax.axvline(ridge_12t, color="#222222", linestyle=":", alpha=0.45)
    ax.text(ridge_12t * 1.1, 3.0, f"Перегиб 12t\n{ridge_12t:.1f} FLOP/Б", fontsize=8, color="#333333")
    ax.axvline(ridge_1t, color="#555555", linestyle=":", alpha=0.45)
    ax.text(ridge_1t * 1.1, 1.5, f"Перегиб 1t\n{ridge_1t:.1f} FLOP/Б", fontsize=8, color="#555555")

    for name, x_ai, y_gf, color, (dx, dy) in points:
        ax.scatter([x_ai], [y_gf], s=75, color=color, zorder=5, edgecolors="black", linewidth=0.7)
        ax.annotate(f"{name}\n{y_gf:.1f} GFLOPS", xy=(x_ai, y_gf),
                    xytext=(dx, dy), textcoords="offset points",
                    fontsize=8.5, fontweight="bold", color=color)

    ax.set_xlim(0.02, 500)
    ax.set_ylim(1, 2500)
    ax.set_xlabel("Арифметическая интенсивность, FLOP / байт ")
    ax.set_ylabel("Производительность, GFLOPS ")
    ax.set_title("Модель Roofline для SGEMM")
    ax.legend(loc="lower right", fontsize=8.5)
    fig.tight_layout()
    fig.savefig(RESULTS_DIR / "plot_roofline.png")
    plt.close(fig)


if __name__ == "__main__":
    plot_stages()
    plot_distribution()
    plot_scaling()
    plot_roofline()
    print(f"Графики успешно сохранены в папке {RESULTS_DIR}:")
    for fn in ("plot_stages.png", "plot_distribution.png", "plot_scaling.png", "plot_roofline.png"):
        p = RESULTS_DIR / fn
        print(f"  {p} ({p.stat().st_size} байт)")