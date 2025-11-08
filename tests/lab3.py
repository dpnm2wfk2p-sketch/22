import re
from pathlib import Path
import subprocess
import sys

root = Path(__file__).resolve().parents[1]
test_file = root / "tests" / "lab3_testcases.txt"

expr_exe_candidates = [
    root / "build" / "src" / "2_Expression" / "2_Expression.exe",  # Windows
    root / "build" / "src" / "2_Expression" / "2_Expression"       # Linux / WSL
]
expr_exe = next((p for p in expr_exe_candidates if p.exists()), None)

if expr_exe is None:
    print("未找到表达式可执行文件。请先运行：")
    print("  cmake -S . -B build")
    print("  cmake --build build --target 2_Expression")
    sys.exit(1)

robot_exe_candidates = [
    root / "build" / "src" / "3_Robot" / "3_Robot.exe",
    root / "build" / "src" / "3_Robot" / "3_Robot"
]
robot_exe = next((p for p in robot_exe_candidates if p.exists()), None)

expr_cases = []
robot_blocks = []
with test_file.open(encoding="utf-8") as fh:
    block = []
    in_robot = False
    for line in fh:
        line = line.strip()
        if not line or line.startswith("#"):
            continue
        if line.startswith("Steps="):
            in_robot = True
            block = [line]
        elif in_robot:
            if line.startswith("Expected="):
                block.append(line)
                robot_blocks.append(block)
                in_robot = False
            else:
                block.append(line)
        else:
            expr_cases.append(line)

expr_input = "\n".join([case.split("=", 1)[0] for case in expr_cases] + ["q"])
result = subprocess.run([str(expr_exe)], input=expr_input, text=True, capture_output=True)
print("=== Calculator Output ===")
print(result.stdout)

print("\n=== Robot Cases (需手动改 main 输入) ===")
for block in robot_blocks:
    print("\n".join(block))