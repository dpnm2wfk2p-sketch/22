import subprocess
from pathlib import Path


def compile_driver(root: Path) -> Path:
    build_dir = root / "build"
    build_dir.mkdir(exist_ok=True)
    output = build_dir / "robot_tester"

    srcs = [
        root / "tests" / "robot_driver.cpp",
        root / "src" / "3_Robot" / "walk.cpp",
        root / "src" / "structures" / "queue.cpp",
        root / "src" / "structures" / "stack.cpp",
        root / "src" / "structures" / "unordered_set.cpp",
    ]

    includes = [
        "-I", str(root / "include"),
        "-I", str(root / "src" / "3_Robot"),
        "-I", str(root / "src" / "structures"),
    ]

    cmd = ["g++", "-std=c++17", "-O2", "-o", str(output)] + includes + [str(s) for s in srcs]
    subprocess.run(cmd, check=True)
    return output


def run_case(exe: Path, steps, coins):
    n = len(coins)
    lines = [f"{steps} {n}"]
    for x, y, val in coins:
        lines.append(f"{x} {y} {val}")
    proc = subprocess.run(
        [str(exe)],
        input="\n".join(lines) + "\n",
        text=True,
        capture_output=True,
        check=True,
    )
    return float(proc.stdout.strip())


def main():
    root = Path(__file__).resolve().parents[1]
    exe = compile_driver(root)

    cases = [
        (1, [(1, 0, 5)], 5.0),
        (1, [(2, 0, 7)], 7.0),
        (3, [(1, 0, 5), (0, 2, 6)], 11.0),
        (4, [(-1, 0, 4), (-1, -2, 9), (2, 0, 8)], 21.0),
        (5, [(2, 2, 4), (0, -2, 6), (-2, 0, 5), (1, -1, 3)], 14.0),
        (6, [(3, 0, 10), (3, 2, 15), (0, -3, 12), (-2, -2, 8), (1, 1, 5)], 30.0),
    ]

    passed = 0
    for idx, (steps, coins, expected) in enumerate(cases, 1):
        actual = run_case(exe, steps, coins)
        ok = abs(actual - expected) < 1e-6
        status = "PASS" if ok else "FAIL"
        print(f"Case {idx}: {status} (got {actual}, expected {expected})")
        if ok:
            passed += 1

    print(f"\nSummary: {passed}/{len(cases)} cases passed.")


if __name__ == "__main__":
    main()

