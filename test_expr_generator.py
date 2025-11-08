#!/usr/bin/env python3
import subprocess
import os

def test_with_generator():
    calculator_path = "./build/src/2_Expression/2_Expression"
    
    print("=== 使用 expr_generator.py 测试计算器 ===")
    
    # 1. 首先测试生成器是否能正常工作
    print("1. 测试表达式生成器...")
    result = subprocess.run(
        ["python3", "expr_generator.py"],
        capture_output=True,
        text=True
    )
    
    if result.returncode != 0:
        print(f"生成器错误: {result.stderr}")
        return
    
    test_cases = result.stdout.strip().split('\n')
    print(f"生成了 {len(test_cases)} 个测试用例")
    
    # 2. 显示生成的测试用例
    print("\n2. 生成的测试用例:")
    for i, case in enumerate(test_cases, 1):
        print(f"  {i:2d}. {case}")
    
    # 3. 创建输入文件给计算器
    print("\n3. 运行计算器...")
    with open("temp_input.txt", "w") as f:
        for case in test_cases:
            # 提取表达式（去掉等号后面的说明）
            if '=' in case:
                expr = case.split('=')[0].strip()
            else:
                expr = case.strip()
            f.write(expr + "\n")
        f.write("q\n")  # 退出命令
    
    # 4. 运行计算器
    print("=" * 50)
    subprocess.run([calculator_path], stdin=open("temp_input.txt", "r"))
    print("=" * 50)
    
    # 5. 清理
    os.remove("temp_input.txt")
    print("\n测试完成!")

if __name__ == "__main__":
    test_with_generator()
