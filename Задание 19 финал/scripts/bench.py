import argparse
import csv
import os
import re
import subprocess
import sys
import time
import numpy as np


def run_once(n: int, pin_cpu: int | None, threads: int | None) -> tuple[float, float]:
    cmd = []
    if pin_cpu is not None:
        cmd.extend(["taskset", "-c", str(pin_cpu)])
    cmd.extend(["./build/sgemm", "--bench", str(n), "1"])

    env = os.environ.copy()
    if threads is not None:
        env["OMP_NUM_THREADS"] = str(threads)

    res = subprocess.run(cmd, env=env, capture_output=True, text=True)
    if res.returncode != 0:
        raise RuntimeError(f"Ошибка запуска ({res.returncode}): {res.stderr.strip()}")

    m_time = re.search(r"time_sec=([0-9.eE+-]+)", res.stdout)
    m_gf = re.search(r"gflops=([0-9.eE+-]+)", res.stdout)
    if not m_time or not m_gf:
        raise RuntimeError(f"Не удалось разобрать вывод: {res.stdout.strip()}")

    return float(m_time.group(1)), float(m_gf.group(1))


def main() -> int:
    parser = argparse.ArgumentParser(description="Замер производительности SGEMM")
    parser.add_argument("--tag", required=True, help="Имя этапа")
    parser.add_argument("--sizes", nargs="+", type=int, default=[257, 1000, 1023, 1025, 1920],
                        help="Список размеров матриц N")
    parser.add_argument("--runs", type=int, default=10, help="Число независимых запусков на каждый размер")
    parser.add_argument("--warmup", type=int, default=1, help="Число прогревочных запусков")
    parser.add_argument("--sleep", type=float, default=0.15, help="Пауза между запусками в секундах")
    parser.add_argument("--pin", type=int, default=None, help="Привязка к ядру через taskset -c")
    parser.add_argument("--threads", type=int, default=None, help="Значение OMP_NUM_THREADS")
    args = parser.parse_args()

    os.makedirs("results", exist_ok=True)
    raw_csv = os.path.join("results", f"{args.tag}_raw.csv")
    sum_csv = os.path.join("results", f"{args.tag}_summary.csv")

    print(f"Этап: {args.tag} | запусков: {args.runs} | прогрев: {args.warmup} | "
          f"pin={args.pin} | threads={args.threads}")
    print(f"{'N':>6} {'Медиана,с':>10} {'Мин,с':>10} {'Макс,с':>10} {'IQR,с':>10} {'CV,%':>7} {'GFLOPS':>9}")
    print("-" * 68)

    raw_rows = []
    summary_rows = []

    for n in args.sizes:
        for _ in range(args.warmup):
            run_once(n, args.pin, args.threads)

        times = []
        gflops_list = []
        for r in range(1, args.runs + 1):
            t_sec, gf = run_once(n, args.pin, args.threads)
            times.append(t_sec)
            gflops_list.append(gf)
            raw_rows.append({
                "tag": args.tag,
                "n": n,
                "run": r,
                "time_sec": f"{t_sec:.6f}",
                "gflops": f"{gf:.3f}",
            })
            if args.sleep > 0 and r < args.runs:
                time.sleep(args.sleep)

        arr = np.array(times, dtype=np.float64)
        med = float(np.median(arr))
        t_min = float(np.min(arr))
        t_max = float(np.max(arr))
        q75, q25 = np.percentile(arr, [75, 25])
        iqr = float(q75 - q25)
        mean = float(np.mean(arr))
        std = float(np.std(arr, ddof=1)) if len(arr) > 1 else 0.0
        cv_pct = (std / mean * 100.0) if mean > 0 else 0.0
        med_gflops = (2.0 * (n ** 3)) / (med * 1e9)

        print(f"{n:>6} {med:>10.6f} {t_min:>10.6f} {t_max:>10.6f} {iqr:>10.6f} {cv_pct:>6.2f}% {med_gflops:>9.3f}")

        summary_rows.append({
            "tag": args.tag,
            "n": n,
            "runs": args.runs,
            "median_sec": f"{med:.6f}",
            "min_sec": f"{t_min:.6f}",
            "max_sec": f"{t_max:.6f}",
            "iqr_sec": f"{iqr:.6f}",
            "cv_pct": f"{cv_pct:.2f}",
            "gflops": f"{med_gflops:.3f}",
        })

    with open(raw_csv, "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=["tag", "n", "run", "time_sec", "gflops"])
        w.writeheader()
        w.writerows(raw_rows)

    with open(sum_csv, "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(
            f,
            fieldnames=["tag", "n", "runs", "median_sec", "min_sec", "max_sec", "iqr_sec", "cv_pct", "gflops"],
        )
        w.writeheader()
        w.writerows(summary_rows)

    print("-" * 68)
    print(f"Сырые данные сохранены: {raw_csv}")
    print(f"Сводка сохранена:       {sum_csv}")
    return 0


if __name__ == "__main__":
    try:
        sys.exit(main())
    except Exception as exc:
        print(f"Ошибка: {exc}", file=sys.stderr)
        sys.exit(1)
