/**
 * 示例: cpp14_return_4.cpp
 * 主题: 递归函数的返回类型推导
 *
 * 知识点:
 * - 递归函数 auto 推导
 * - 基础情况必须在前
 * - 尾递归优化
 * - 相互递归
 * - 模板递归
 * - constexpr 递归
 * - 常见模式
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_return_4
 */

#include <iostream>
#include <string>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("递归函数返回类型推导");

    std::cout << "C++14 递归函数 auto 推导:" << std::endl;
    std::cout << "• 基础情况必须在递归调用前" << std::endl;
    std::cout << "• 第一个 return 确定类型" << std::endl;
    std::cout << "• 递归调用使用已推导的类型" << std::endl;
    std::cout << "• 编译器逐步推导" << std::endl;

    std::cout << "\n--- 正确示例 ---" << std::endl << std::endl;

    std::cout << "auto factorial(int n) {" << std::endl;
    std::cout << "    if (n <= 1)" << std::endl;
    std::cout << "        return 1;  // ✓ 基础情况在前" << std::endl;
    std::cout << "    return n * factorial(n - 1);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 错误示例 ---" << std::endl << std::endl;

    std::cout << "auto bad(int n) {" << std::endl;
    std::cout << "    return bad(n - 1);  // ❌ 无基础情况" << std::endl;
    std::cout << "}" << std::endl;
}

// ============ 基本递归 ============

auto factorial(int n) {
    if (n <= 1)
        return 1;
    return n * factorial(n - 1);
}

auto fibonacci(int n) {
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

auto power(int base, int exp) {
    if (exp == 0)
        return 1;
    return base * power(base, exp - 1);
}

void demonstrateBasicRecursion() {
    printSeparator("基本递归");

    std::cout << "--- 阶乘 ---" << std::endl << std::endl;

    std::cout << "factorial(5) = " << factorial(5) << std::endl;
    std::cout << "factorial(10) = " << factorial(10) << std::endl;

    std::cout << "\n--- 斐波那契 ---" << std::endl << std::endl;

    std::cout << "fibonacci 数列 (0-10): ";
    for (int i = 0; i <= 10; ++i) {
        std::cout << fibonacci(i) << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- 幂运算 ---" << std::endl << std::endl;

    std::cout << "power(2, 5) = " << power(2, 5) << std::endl;
    std::cout << "power(3, 4) = " << power(3, 4) << std::endl;

    std::cout << "\n基础情况确定返回类型" << std::endl;
}

// ============ 尾递归 ============

auto factorial_tail(int n, int acc = 1) {
    if (n <= 1)
        return acc;
    return factorial_tail(n - 1, n * acc);
}

auto sum_tail(int n, int acc = 0) {
    if (n <= 0)
        return acc;
    return sum_tail(n - 1, acc + n);
}

void demonstrateTailRecursion() {
    printSeparator("尾递归");

    std::cout << "--- 尾递归阶乘 ---" << std::endl << std::endl;

    std::cout << "auto factorial_tail(int n, int acc = 1) {" << std::endl;
    std::cout << "    if (n <= 1)" << std::endl;
    std::cout << "        return acc;" << std::endl;
    std::cout << "    return factorial_tail(n - 1, n * acc);" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "factorial_tail(5) = " << factorial_tail(5) << std::endl;
    std::cout << "factorial_tail(10) = " << factorial_tail(10) << std::endl;

    std::cout << "\n--- 求和 ---" << std::endl << std::endl;

    std::cout << "sum_tail(100) = " << sum_tail(100) << std::endl;

    std::cout << "\n尾递归可能被优化为循环" << std::endl;
}

// ============ 相互递归 ============

bool isEven(int n);
bool isOdd(int n);

bool isEven(int n) {
    if (n == 0)
        return true;
    return isOdd(n - 1);
}

bool isOdd(int n) {
    if (n == 0)
        return false;
    return isEven(n - 1);
}

void demonstrateMutualRecursion() {
    printSeparator("相互递归");

    std::cout << "--- 奇偶判断 ---" << std::endl << std::endl;

    std::cout << "auto isEven(int n) {" << std::endl;
    std::cout << "    if (n == 0) return true;" << std::endl;
    std::cout << "    return isOdd(n - 1);" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "auto isOdd(int n) {" << std::endl;
    std::cout << "    if (n == 0) return false;" << std::endl;
    std::cout << "    return isEven(n - 1);" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    for (int i = 0; i <= 5; ++i) {
        std::cout << i << ": "
                  << (isEven(i) ? "偶数" : "奇数") << std::endl;
    }

    std::cout << "\n相互递归需要前向声明" << std::endl;
}

// ============ 模板递归 ============

template<typename T>
auto sum_recursive(const std::vector<T>& vec, std::size_t index = 0) {
    if (index >= vec.size())
        return T{};
    return vec[index] + sum_recursive(vec, index + 1);
}

template<typename T>
auto max_recursive(const std::vector<T>& vec, std::size_t index = 0) {
    if (index >= vec.size() - 1)
        return vec[index];

    auto rest_max = max_recursive(vec, index + 1);
    return vec[index] > rest_max ? vec[index] : rest_max;
}

void demonstrateTemplateRecursion() {
    printSeparator("模板递归");

    std::cout << "--- 向量求和 ---" << std::endl << std::endl;

    std::vector<int> ints = {1, 2, 3, 4, 5};
    std::cout << "sum_recursive({1,2,3,4,5}) = "
              << sum_recursive(ints) << std::endl;

    std::vector<double> doubles = {1.5, 2.5, 3.5};
    std::cout << "sum_recursive({1.5,2.5,3.5}) = "
              << sum_recursive(doubles) << std::endl;

    std::cout << "\n--- 最大值 ---" << std::endl << std::endl;

    std::cout << "max_recursive({1,5,3,9,2}) = "
              << max_recursive(std::vector<int>{1, 5, 3, 9, 2}) << std::endl;

    std::cout << "\n模板递归 + auto 推导" << std::endl;
}

// ============ constexpr 递归 ============

constexpr auto factorial_constexpr(int n) {
    if (n <= 1)
        return 1;
    return n * factorial_constexpr(n - 1);
}

constexpr auto fibonacci_constexpr(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    return fibonacci_constexpr(n - 1) + fibonacci_constexpr(n - 2);
}

void demonstrateConstexprRecursion() {
    printSeparator("constexpr 递归");

    std::cout << "--- 编译期计算 ---" << std::endl << std::endl;

    std::cout << "constexpr auto factorial_constexpr(int n) {" << std::endl;
    std::cout << "    if (n <= 1) return 1;" << std::endl;
    std::cout << "    return n * factorial_constexpr(n - 1);" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    constexpr int fact5 = factorial_constexpr(5);
    constexpr int fib10 = fibonacci_constexpr(10);

    std::cout << "constexpr int fact5 = factorial_constexpr(5);" << std::endl;
    std::cout << "fact5 = " << fact5 << " (编译期)" << std::endl;

    std::cout << "\nconstexpr int fib10 = fibonacci_constexpr(10);" << std::endl;
    std::cout << "fib10 = " << fib10 << " (编译期)" << std::endl;

    std::cout << "\nconstexpr + 递归 = 编译期计算" << std::endl;
}

// ============ 字符串递归 ============

auto reverse_string(const std::string& s, std::size_t index = 0) {
    if (index >= s.size())
        return std::string{};
    return reverse_string(s, index + 1) + s[index];
}

auto count_char(const std::string& s, char c, std::size_t index = 0) {
    if (index >= s.size())
        return 0;
    return (s[index] == c ? 1 : 0) + count_char(s, c, index + 1);
}

void demonstrateStringRecursion() {
    printSeparator("字符串递归");

    std::cout << "--- 反转字符串 ---" << std::endl << std::endl;

    std::string text = "hello";
    std::cout << "reverse_string(\"hello\") = "
              << reverse_string(text) << std::endl;

    std::cout << "\n--- 字符计数 ---" << std::endl << std::endl;

    std::string text2 = "hello world";
    std::cout << "count_char(\"hello world\", 'l') = "
              << count_char(text2, 'l') << std::endl;
    std::cout << "count_char(\"hello world\", 'o') = "
              << count_char(text2, 'o') << std::endl;

    std::cout << "\n递归处理字符串" << std::endl;
}

// ============ 实际应用 ============

auto gcd(int a, int b) {
    if (b == 0)
        return a;
    return gcd(b, a % b);
}

auto sum_digits(int n) {
    if (n < 10)
        return n;
    return (n % 10) + sum_digits(n / 10);
}

auto binary_search_recursive(const std::vector<int>& vec, int target,
                             int left, int right) {
    if (left > right)
        return -1;

    int mid = left + (right - left) / 2;
    if (vec[mid] == target)
        return mid;
    else if (vec[mid] < target)
        return binary_search_recursive(vec, target, mid + 1, right);
    else
        return binary_search_recursive(vec, target, left, mid - 1);
}

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- 最大公约数 (欧几里得算法) ---" << std::endl << std::endl;

    std::cout << "gcd(48, 18) = " << gcd(48, 18) << std::endl;
    std::cout << "gcd(100, 35) = " << gcd(100, 35) << std::endl;

    std::cout << "\n--- 数字求和 ---" << std::endl << std::endl;

    std::cout << "sum_digits(12345) = " << sum_digits(12345) << std::endl;
    std::cout << "sum_digits(999) = " << sum_digits(999) << std::endl;

    std::cout << "\n--- 二分查找 ---" << std::endl << std::endl;

    std::vector<int> sorted = {1, 3, 5, 7, 9, 11, 13};

    std::cout << "数组: ";
    for (int x : sorted) std::cout << x << " ";
    std::cout << std::endl;

    int index = binary_search_recursive(sorted, 7, 0, sorted.size() - 1);
    std::cout << "查找 7: 索引 " << index << std::endl;

    index = binary_search_recursive(sorted, 10, 0, sorted.size() - 1);
    std::cout << "查找 10: " << (index == -1 ? "未找到" : "找到") << std::endl;

    std::cout << "\n递归算法的经典应用" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 基础情况必须在前" << std::endl;
    std::cout << "   确保类型可推导" << std::endl;

    std::cout << "\n2. 确保递归终止" << std::endl;
    std::cout << "   避免无限递归" << std::endl;

    std::cout << "\n3. 考虑尾递归优化" << std::endl;
    std::cout << "   更高效" << std::endl;

    std::cout << "\n4. constexpr 用于编译期" << std::endl;
    std::cout << "   提前计算结果" << std::endl;

    std::cout << "\n5. 类型一致性" << std::endl;
    std::cout << "   所有路径同类型" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 无基础情况编译失败" << std::endl;
    std::cout << "   编译器无法推导" << std::endl;

    std::cout << "\n2. 栈溢出风险" << std::endl;
    std::cout << "   深度递归危险" << std::endl;

    std::cout << "\n3. 性能考虑" << std::endl;
    std::cout << "   递归可能较慢" << std::endl;

    std::cout << "\n4. 相互递归需前向声明" << std::endl;
    std::cout << "   否则编译错误" << std::endl;

    std::cout << "\n5. 调试困难" << std::endl;
    std::cout << "   调用栈复杂" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 数学计算" << std::endl;
    std::cout << "  • 树/图遍历" << std::endl;
    std::cout << "  • 分治算法" << std::endl;
    std::cout << "  • 编译期计算" << std::endl;

    std::cout << "\n\n💡 替代方案:" << std::endl;
    std::cout << "  • 循环更高效" << std::endl;
    std::cout << "  • 迭代器遍历" << std::endl;
    std::cout << "  • STL 算法" << std::endl;

    std::cout << "\n递归 + auto：简洁但需谨慎！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 递归函数返回类型推导 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicRecursion();
    demonstrateTailRecursion();
    demonstrateMutualRecursion();
    demonstrateTemplateRecursion();
    demonstrateConstexprRecursion();
    demonstrateStringRecursion();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 基础情况必须在递归前" << std::endl;
    std::cout << "2. 第一个 return 决定类型" << std::endl;
    std::cout << "3. 支持尾递归" << std::endl;
    std::cout << "4. 相互递归需前向声明" << std::endl;
    std::cout << "5. 模板递归可用" << std::endl;
    std::cout << "6. constexpr 编译期计算" << std::endl;
    std::cout << "7. 注意栈溢出" << std::endl;
    std::cout << "8. 类型必须一致" << std::endl;
    std::cout << "\n递归函数：auto 推导的优雅应用！" << std::endl;

    return 0;
}
