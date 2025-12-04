/**
 * 示例: cpp14_constexpr_4.cpp
 * 主题: constexpr vs template 元编程
 *
 * 知识点:
 * - constexpr 与模板对比
 * - 编译期计算方式
 * - 性能对比
 * - 可读性对比
 * - 使用场景
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_constexpr_4
 */

#include <iostream>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// ============ 模板元编程方式 ============

template<int N>
struct Factorial {
    static constexpr int value = N * Factorial<N-1>::value;
};

template<>
struct Factorial<0> {
    static constexpr int value = 1;
};

// ============ constexpr 方式 ============

constexpr int factorial_constexpr(int n) {
    return n <= 1 ? 1 : n * factorial_constexpr(n - 1);
}

void demonstrateComparison() {
    printSeparator("constexpr vs 模板元编程");

    std::cout << "--- 模板元编程 ---" << std::endl;
    std::cout << "Factorial<5>::value = " << Factorial<5>::value << std::endl;
    std::cout << "优点：编译期计算" << std::endl;
    std::cout << "缺点：语法复杂，难调试" << std::endl;

    std::cout << "\n--- constexpr 函数 ---" << std::endl;
    constexpr int fact5 = factorial_constexpr(5);
    std::cout << "factorial_constexpr(5) = " << fact5 << std::endl;
    std::cout << "优点：正常函数语法，易读易写" << std::endl;
    std::cout << "缺点：C++11 限制多（C++14已改善）" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");
    std::cout << "✅ 推荐使用 constexpr:" << std::endl;
    std::cout << "1. 更易读易维护" << std::endl;
    std::cout << "2. 可调试" << std::endl;
    std::cout << "3. 运行时也可用" << std::endl;
    std::cout << "\n💡 模板元编程仍有价值:" << std::endl;
    std::cout << "• 类型计算" << std::endl;
    std::cout << "• 特化和SFINAE" << std::endl;
    std::cout << "\nconstexpr：现代编译期编程首选！" << std::endl;
}

int main() {
    std::cout << "=== C++14: constexpr vs 模板元编程 ===" << std::endl;
    demonstrateComparison();
    demonstrateBestPractices();
    return 0;
}
