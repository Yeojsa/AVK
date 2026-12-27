import argparse
import hashlib
import os
import subprocess
import sys
import tempfile
import numpy as np

REQUIRED_SIZES = [1, 7, 64, 257, 1000, 1023, 1025, 1920]
FAST_SIZES = [1, 7, 64, 257, 513]
TOL = 1e-4


def sha256_file(path: str) -> str:
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def run_case(a: np.ndarray, b: np.ndarray, tmpdir: str) -> tuple[bool, float, str]:
    n = a.shape[0]
    path_a = os.path.join(tmpdir, "A.bin")
    path_b = os.path.join(tmpdir, "B.bin")
    path_c = os.path.join(tmpdir, "C.bin")

    np.ascontiguousarray(a, dtype="<f4").tofile(path_a)
    np.ascontiguousarray(b, dtype="<f4").tofile(path_b)

    with open(path_c, "wb") as f:
        f.write(b"\xDE\xAD\xBE\xEF" * (n * n + 17))

    hash_a = sha256_file(path_a)
    hash_b = sha256_file(path_b)

    res = subprocess.run(
        ["./run.sh", str(n), path_a, path_b, path_c],
        capture_output=True,
        text=True,
    )
    if res.returncode != 0:
        return False, float("nan"), f"код возврата {res.returncode}: {res.stderr.strip()}"

    if sha256_file(path_a) != hash_a or sha256_file(path_b) != hash_b:
        return False, float("nan"), "входные файлы A.bin или B.bin были изменены"

    expected_bytes = n * n * 4
    actual_bytes = os.path.getsize(path_c)
    if actual_bytes != expected_bytes:
        return False, float("nan"), f"размер C.bin равен {actual_bytes} байт, ожидалось {expected_bytes}"

    c = np.fromfile(path_c, dtype="<f4").reshape((n, n))
    if not np.all(np.isfinite(c)):
        return False, float("nan"), "результат C содержит NaN или Inf"

    c_ref = a.astype(np.float64) @ b.astype(np.float64)
    diff_norm = np.linalg.norm(c.astype(np.float64) - c_ref, ord="fro")
    ref_norm = np.linalg.norm(c_ref, ord="fro")
    rel_err = float(diff_norm if ref_norm == 0.0 else diff_norm / ref_norm)

    return rel_err <= TOL, rel_err, res.stdout.strip()


def main() -> int:
    parser = argparse.ArgumentParser(description="Проверка корректности SGEMM через ./run.sh")
    parser.add_argument("--fast", action="store_true", help="Быстрый режим без крупных размеров (1000..1920)")
    args = parser.parse_args()

    rng = np.random.default_rng(12345)
    sizes = FAST_SIZES if args.fast else REQUIRED_SIZES

    cases = [
        ("нулевая_64", np.zeros((64, 64), dtype=np.float32), rng.uniform(-1, 1, (64, 64)).astype(np.float32)),
        ("единичная_65", rng.uniform(-5, 5, (65, 65)).astype(np.float32), np.eye(65, dtype=np.float32)),
        ("отриц_73", rng.uniform(-10, -0.1, (73, 73)).astype(np.float32), rng.uniform(-10, -0.1, (73, 73)).astype(np.float32)),
    ]
    for small_n in (2, 3, 15, 17):
        cases.append((
            f"малая_{small_n}",
            rng.uniform(-1, 1, (small_n, small_n)).astype(np.float32),
            rng.uniform(-1, 1, (small_n, small_n)).astype(np.float32),
        ))
    for n in sizes:
        cases.append((
            f"обяз_{n}",
            rng.uniform(-1, 1, (n, n)).astype(np.float32),
            rng.uniform(-1, 1, (n, n)).astype(np.float32),
        ))

    print(f"Проверка корректности SGEMM:")
    print(f"{'Тест':<15} {'N':>5} {'Отн.ошибка':>12} {'Статус':>8}  Подробности")
    print("-" * 78)

    all_ok = True
    with tempfile.TemporaryDirectory(prefix="sgemm_check_") as tmpdir:
        for name, a, b in cases:
            ok, err, info = run_case(a, b, tmpdir)
            status = "ОК" if ok else "ОШИБКА"
            if not ok:
                all_ok = False
            print(f"{name:<15} {a.shape[0]:>5} {err:>12.3e} {status:>8}  {info}")

    print("-" * 78)
    print("Все проверки пройдены" if all_ok else "Ошибка проверки")
    return 0 if all_ok else 1


if __name__ == "__main__":
    sys.exit(main())
