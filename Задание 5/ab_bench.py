import csv, math, statistics, subprocess, sys, time

bin_a, bin_b = sys.argv[1], sys.argv[2]
pairs = int(sys.argv[3])
out_csv = sys.argv[4]
pause = float(sys.argv[5]) if len(sys.argv) > 5 else 1.0

def run_once(binary):
    t0 = time.perf_counter()
    subprocess.run(
        ["taskset", "-c", "2", binary, "--n", "2048", "--steps", "200"],
        stdout=subprocess.DEVNULL, check=True
    )
    return time.perf_counter() - t0

def stats(vals):
    s = sorted(vals)
    def pct(p):
        k = (len(s) - 1) * p
        lo, hi = math.floor(k), math.ceil(k)
        return s[lo] + (s[hi] - s[lo]) * (k - lo)
    med = statistics.median(s)
    iqr = pct(0.75) - pct(0.25)
    cv = (statistics.stdev(s) / statistics.mean(s) * 100) if len(s) > 1 else 0.0
    return med, s[0], s[-1], iqr, cv

rows = []
for p in range(1, pairs + 1):
    ta = run_once(bin_a)
    print(f"Pair {p:2d} | A ({bin_a}): {ta:.4f} s", flush=True)
    time.sleep(pause)
    tb = run_once(bin_b)
    print(f"Pair {p:2d} | B ({bin_b}): {tb:.4f} s | speedup: {ta/tb:.3f}x", flush=True)
    rows.append((p, ta, tb, ta / tb))
    if p < pairs:
        time.sleep(pause)

with open(out_csv, "w", newline="") as f:
    w = csv.writer(f)
    w.writerow(["pair", "time_A_s", "time_B_s", "speedup_A_over_B"])
    w.writerows(rows)

a_vals = [r[1] for r in rows]
b_vals = [r[2] for r in rows]
ma, mina, maxa, iqra, cva = stats(a_vals)
mb, minb, maxb, iqrb, cvb = stats(b_vals)

print("\nИтог")
print(f"A ({bin_a}): median={ma:.4f}s  min={mina:.4f}s  max={maxa:.4f}s  IQR={iqra:.4f}s  CV={cva:.2f}%")
print(f"B ({bin_b}): median={mb:.4f}s  min={minb:.4f}s  max={maxb:.4f}s  IQR={iqrb:.4f}s  CV={cvb:.2f}%")
print(f"Ускорение: {ma/mb:.3f}x  ({(1 - mb/ma)*100:+.2f}%)")
print(f"Данные сохранены в {out_csv}")
