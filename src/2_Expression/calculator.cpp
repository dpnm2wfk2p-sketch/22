#include "calculator.h"

#include <cctype>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace DATA_STRUCTURE {

std::string calculator::get_expr() {
    return expr;
}

bool calculator::legal() {
    std::vector<char> kuohao;
    bool expect_operand = true;
    char last_token = '\0'; 

    auto print_error = [&](const std::string& msg) {
        std::cout << expr << "=<错误:" << msg << ">" << std::endl;
    };

    for (size_t i = 0; i < expr.size(); ++i) {
        char c = expr[i];
        if (std::isspace(static_cast<unsigned char>(c))) {
            continue;
        }
        if (c == '(') {
            kuohao.push_back(c);
            expect_operand = true;
            last_token = '(';
        } else if (c == ')') {
            if (expect_operand) {
                print_error("运算符连续出现");
                return false;
            }
            if (kuohao.empty()) {
                print_error("括号不匹配");
                return false;
            }
            kuohao.pop_back();
            expect_operand = false;
            last_token = ')';
        } else if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            bool has_digit = std::isdigit(static_cast<unsigned char>(c));
            bool has_dot = (c == '.');
            size_t j = i + 1;
            while (j < expr.size()) {
                char nc = expr[j];
                if (std::isdigit(static_cast<unsigned char>(nc))) {
                    has_digit = true;
                    ++j;
                } else if (nc == '.') {
                    if (has_dot) {
                        print_error("运算符连续出现");
                        return false;
                    }
                    has_dot = true;
                    ++j;
                } else {
                    break;
                }
            }
            if (!has_digit) {
                print_error("运算符连续出现");
                return false;
            }
            expect_operand = false;
            last_token = 'N';
            i = j - 1;
        } else if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
            if (expect_operand) {
                if (c == '+' || c == '-') {
                    if (!(last_token == '\0' || last_token == '(')) {
                        print_error("运算符连续出现");
                        return false;
                    }
                    size_t j = i + 1;
                    while (j < expr.size() && std::isspace(static_cast<unsigned char>(expr[j]))) {
                        ++j;
                    }
                    if (j == expr.size()) {
                        print_error("运算符连续出现");
                        return false;
                    }
                    char next_char = expr[j];
                    if (std::isdigit(static_cast<unsigned char>(next_char)) || next_char == '.') {
                        last_token = 'U';
                        continue;
                    }
                }
                print_error("运算符连续出现");
                return false;
            } else {
                expect_operand = true;
                last_token = 'O';
            }
        } else {
            print_error("运算符连续出现");
            return false;
        }
    }

    if (expect_operand) {
        print_error("运算符连续出现");
        return false;
    }
    if (!kuohao.empty()) {
        print_error("括号不匹配");
        return false;
    }

    return true;
}

int calculator::priority_regular(char c) {
    switch (c) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return 0;
    }
}

int calculator::priority(char c1, char c2) {
    int p1 = priority_regular(c1);
    int p2 = priority_regular(c2);
    if (p1 == p2) {
        if (c1 == '^' && c2 == '^')
            return -1;
        return 0;
    }
    return p1 > p2 ? 1 : -1;
}

struct calculator::element calculator::read_num() {
    bool negative = false;
    if (expr_index < static_cast<int>(expr.size()) &&
        (expr[expr_index] == '+' || expr[expr_index] == '-')) {
        negative = expr[expr_index] == '-';
        ++expr_index;
    }

    int begin_idx = expr_index;
    bool has_digit = false;
    bool has_dot = false;
    while (expr_index < static_cast<int>(expr.size())) {
        char c = expr[expr_index];
        if (std::isdigit(static_cast<unsigned char>(c))) {
            has_digit = true;
            ++expr_index;
        } else if (c == '.') {
            if (has_dot)
                break;
            has_dot = true;
            ++expr_index;
        } else {
            break;
        }
    }

    if (!has_digit) {
        throw std::runtime_error("数字格式错误");
    }

    std::string token = expr.substr(begin_idx, expr_index - begin_idx);
    double val = std::stod(token);
    if (negative)
        val = -val;

    calculator::element result;
    if (!has_dot && std::fabs(val - std::round(val)) < 1e-6) {
        result.flag = 0;
        result.num_int = static_cast<int>(std::round(val));
        result.num_double = static_cast<double>(result.num_int);
    } else {
        result.flag = 1;
        result.num_double = val;
        result.num_int = static_cast<int>(std::round(val));
    }
    return result;
}

struct calculator::element calculator::operate(struct calculator::element element1, char c, struct calculator::element element2) {
    double lhs = (element1.flag == 0) ? static_cast<double>(element1.num_int) : element1.num_double;
    double rhs = (element2.flag == 0) ? static_cast<double>(element2.num_int) : element2.num_double;
    double result = 0.0;

    switch (c) {
        case '+':
            result = lhs + rhs;
            break;
        case '-':
            result = lhs - rhs;
            break;
        case '*':
            result = lhs * rhs;
            break;
        case '/':
            if (std::fabs(rhs) < 1e-9) {
                throw std::runtime_error("除以0");
            }
            result = lhs / rhs;
            break;
        case '^':
            if (std::fabs(lhs) < 1e-9 && rhs < 0) {
                throw std::runtime_error("0的负数次方");
            }
            result = std::pow(lhs, rhs);
            break;
        default:
            throw std::runtime_error("未知运算符");
    }

    if (std::fabs(result) < 1e-6)
        result = 0.0;

    calculator::element res;
    if (std::fabs(result - std::round(result)) < 1e-6) {
        res.flag = 0;
        res.num_int = static_cast<int>(std::round(result));
        res.num_double = static_cast<double>(res.num_int);
    } else {
        res.flag = 1;
        res.num_double = result;
        res.num_int = static_cast<int>(std::round(result));
    }
    return res;
}

struct calculator::element calculator::get_ans() {
    num.clear();
    op.clear();
    expr_index = 0;

    auto apply_operator = [&](char oper) {
        if (num.empty())
            throw std::runtime_error("表达式错误");
        calculator::element right = num.top(); num.pop();
        if (num.empty())
            throw std::runtime_error("表达式错误");
        calculator::element left = num.top();  num.pop();
        calculator::element tmp = operate(left, oper, right);
        num.push(tmp);
    };

    try {
        while (expr_index < static_cast<int>(expr.size())) {
            char c = expr[expr_index];
            if (std::isspace(static_cast<unsigned char>(c))) {
                ++expr_index;
                continue;
            }

            if (c == '(') {
                op.push(c);
                ++expr_index;
                continue;
            }

            if (c == ')') {
                ++expr_index;
                while (!op.empty() && op.top() != '(') {
                    char top_op = op.top();
                    op.pop();
                    apply_operator(top_op);
                }
                if (!op.empty() && op.top() == '(') {
                    op.pop();
                }
                continue;
            }

            char prev = '\0';
            for (int i = expr_index - 1; i >= 0; --i) {
                if (!std::isspace(static_cast<unsigned char>(expr[i]))) {
                    prev = expr[i];
                    break;
                }
            }

            bool unary = (c == '+' || c == '-') &&
                         (expr_index == 0 || prev == '\0' || prev == '(');

            if (std::isdigit(static_cast<unsigned char>(c)) || c == '.' || unary) {
                calculator::element num_value = read_num();
                num.push(num_value);
                continue;
            }

            if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
                while (!op.empty() && op.top() != '(') {
                    char top_op = op.top();
                    int cmp = priority(top_op, c);
                    if (cmp > 0 || (cmp == 0 && c != '^')) {
                        op.pop();
                        apply_operator(top_op);
                    } else {
                        break;
                    }
                }
                op.push(c);
                ++expr_index;
                continue;
            }

            throw std::runtime_error("表达式错误");
        }

        while (!op.empty()) {
            char top_op = op.top();
            op.pop();
            if (top_op == '(' || top_op == ')') {
                throw std::runtime_error("括号不匹配");
            }
            apply_operator(top_op);
        }

        if (num.empty()) {
            throw std::runtime_error("表达式错误");
        }
        calculator::element result = num.top();
        num.pop();
        return result;
    } catch (const std::runtime_error& e) {
        std::cout << "<错误:" << e.what() << ">" << std::endl;
        return {-1, 0, 0};
    }
}

}