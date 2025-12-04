/**
 * 示例: cpp14_var_template_1.cpp
 * 主题: 变量模板基础
 *
 * 知识点:
 * - 变量模板语法
 * - 类型参数化变量
 * - 与类模板对比
 * - 特化变量模板
 * - 编译期常量
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_var_template_1
 */

#include <iostream>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// ============ 基本变量模板 ============

template<typename T>
constexpr T pi = T(3.14159265358979323846);

template<typename T>
constexpr T e = T(2.71828182845904523536);

template<typename T>
constexpr T zero = T(0);

void demonstrateBasic() {
    printSeparator("基本变量模板");

    std::cout << "template<typename T>" << std::endl;
    std::cout << "constexpr T pi = T(3.14159...);" << std::endl << std::endl;

    std::cout << "pi<float>  = " << pi<float> << std::endl;
    std::cout << "pi<double> = " << pi<double> << std::endl;
    std::cout << "pi<int>    = " << pi<int> << " (截断)" << std::endl;

    std::cout << "\ne<double> = " << e<double> << std::endl;
}

// ============ 非类型参数 ============

template<int N>
constexpr int squared = N * N;

template<int N>
constexpr int factorial = N * factorial<N - 1>;

template<>
constexpr int factorial<0> = 1;

void demonstrateNonType() {
    printSeparator("非类型参数");

    std::cout << "template<int N>" << std::endl;
    std::cout << "constexpr int squared = N * N;" << std::endl << std::endl;

    std::cout << "squared<5> = " << squared<5> << std::endl;
    std::cout << "squared<10> = " << squared<10> << std::endl;

    std::cout << "\nfactorial<5> = " << factorial<5> << std::endl;
    std::cout << "factorial<10> = " << factorial<10> << std::endl;
}

// ============ 类型特征简化 ============

template<typename T>
constexpr bool is_integral_v = std::is_integral<T>::value;

template<typename T>
constexpr bool is_floating_point_v = std::is_floating_point<T>::value;

template<typename T, typename U>
constexpr bool is_same_v = std::is_same<T, U>::value;

void demonstrateTypeTraits() {
    printSeparator("类型特征简化");

    std::cout << "C++11: std::is_integral<T>::value" << std::endl;
    std::cout << "C++14: is_integral_v<T>  (变量模板)" << std::endl << std::endl;

    std::cout << "is_integral_v<int>    = " << is_integral_v<int> << std::endl;
    std::cout << "is_integral_v<double> = " << is_integral_v<double> << std::endl;

    std::cout << "\nis_floating_point_v<double> = " << is_floating_point_v<double> << std::endl;
    std::cout << "is_same_v<int, int> = " << is_same_v<int, int> << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");
    std::cout << "✅ 使用场景:" << std::endl;
    std::cout << "1. 数学常量 (pi<T>, e<T>)" << std::endl;
    std::cout << "2. 类型特征简化 (_v 后缀)" << std::endl;
    std::cout << "3. 配置常量" << std::endl;
    std::cout << "\n变量模板：简洁的参数化常量！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 变量模板基础 ===" << std::endl;
    demonstrateBasic();
    demonstrateNonType();
    demonstrateTypeTraits();
    demonstrateBestPractices();
    return 0;
}
