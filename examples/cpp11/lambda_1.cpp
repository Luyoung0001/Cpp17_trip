/**
 * 示例: cpp11_lambda_1.cpp
 * 主题: Lambda 表达式基础
 *
 * 知识点:
 * - Lambda 表达式语法
 * - 捕获列表（值捕获、引用捕获）
 * - Lambda 与函数对象
 * - Lambda 在 STL 算法中的应用
 *
 * 重点: ⭐⭐⭐⭐⭐
 * Lambda 是现代 C++ 最常用的特性之一
 *
 * 编译运行: make cpp11_lambda_1
 */

#include <iostream>
#include <vector>
#include <algorithm>
#include <functional>

void demonstrateBasicSyntax() {
    std::cout << "=== Lambda 基础语法 ===" << std::endl << std::endl;

    // 最简单的 lambda
    auto hello = []() {
        std::cout << "Hello from lambda!" << std::endl;
    };
    hello();

    // 带参数的 lambda
    auto add = [](int a, int b) {
        return a + b;
    };
    std::cout << "add(3, 4) = " << add(3, 4) << std::endl;

    // 带返回类型的 lambda（通常可以自动推导）
    auto multiply = [](int a, int b) -> int {
        return a * b;
    };
    std::cout << "multiply(3, 4) = " << multiply(3, 4) << std::endl;

    std::cout << "\nLambda 语法: [capture](params) -> return_type { body }" << std::endl;
}

void demonstrateCapture() {
    std::cout << "\n\n=== 捕获列表 ===" << std::endl << std::endl;

    int x = 10;
    int y = 20;

    // 1. 值捕获 [=]
    auto lambda1 = [=]() {
        std::cout << "值捕获: x = " << x << ", y = " << y << std::endl;
        // x = 100;  // 错误！值捕获是 const 的
    };
    lambda1();

    // 2. 引用捕获 [&]
    auto lambda2 = [&]() {
        x = 30;  // OK！可以修改
        std::cout << "引用捕获: 修改 x = " << x << std::endl;
    };
    lambda2();
    std::cout << "外部 x = " << x << std::endl;

    // 3. 混合捕获
    auto lambda3 = [x, &y]() {
        std::cout << "x (值): " << x << ", y (引用): " << y << std::endl;
        y = 40;  // 可以修改 y
    };
    lambda3();
    std::cout << "外部 y = " << y << std::endl;

    // 4. 显式捕获
    auto lambda4 = [x]() {
        std::cout << "只捕获 x: " << x << std::endl;
    };
    lambda4();
}

void demonstrateMutable() {
    std::cout << "\n\n=== mutable Lambda ===" << std::endl << std::endl;

    int count = 0;

    // 值捕获默认是 const
    auto counter1 = [count]() {
        // count++;  // 错误！
        std::cout << "count = " << count << std::endl;
    };

    // mutable 允许修改值捕获的变量
    auto counter2 = [count]() mutable {
        count++;  // OK！但不影响外部 count
        std::cout << "Lambda 内 count = " << count << std::endl;
    };

    counter2();
    counter2();
    std::cout << "外部 count = " << count << " (没变)" << std::endl;
}

void demonstrateWithSTL() {
    std::cout << "\n\n=== Lambda 与 STL 算法 ===" << std::endl << std::endl;

    std::vector<int> vec = {5, 2, 8, 1, 9, 3, 7};

    // 1. 排序
    std::cout << "原始: ";
    for (int n : vec) std::cout << n << " ";
    std::cout << std::endl;

    std::sort(vec.begin(), vec.end(), [](int a, int b) {
        return a < b;  // 升序
    });

    std::cout << "升序: ";
    for (int n : vec) std::cout << n << " ";
    std::cout << std::endl;

    // 2. 查找
    int threshold = 5;
    auto it = std::find_if(vec.begin(), vec.end(), [threshold](int n) {
        return n > threshold;
    });
    if (it != vec.end()) {
        std::cout << "第一个 > " << threshold << " 的数: " << *it << std::endl;
    }

    // 3. 统计
    int count = std::count_if(vec.begin(), vec.end(), [](int n) {
        return n % 2 == 0;  // 偶数
    });
    std::cout << "偶数个数: " << count << std::endl;

    // 4. 变换
    std::vector<int> squared;
    std::transform(vec.begin(), vec.end(), std::back_inserter(squared),
                   [](int n) { return n * n; });

    std::cout << "平方: ";
    for (int n : squared) std::cout << n << " ";
    std::cout << std::endl;
}

void demonstrateLambdaType() {
    std::cout << "\n\n=== Lambda 的类型 ===" << std::endl << std::endl;

    // 每个 lambda 都有唯一类型
    auto lambda1 = []() { std::cout << "Lambda 1" << std::endl; };
    auto lambda2 = []() { std::cout << "Lambda 2" << std::endl; };

    // lambda1 = lambda2;  // 错误！类型不同

    // 使用 std::function 存储
    std::function<void()> func1 = lambda1;
    std::function<void()> func2 = lambda2;

    func1();
    func2();

    // std::function 可以存储任何可调用对象
    std::vector<std::function<int(int, int)>> ops;
    ops.push_back([](int a, int b) { return a + b; });
    ops.push_back([](int a, int b) { return a - b; });
    ops.push_back([](int a, int b) { return a * b; });

    std::cout << "\n3 + 4 = " << ops[0](3, 4) << std::endl;
    std::cout << "3 - 4 = " << ops[1](3, 4) << std::endl;
    std::cout << "3 * 4 = " << ops[2](3, 4) << std::endl;
}

// Lambda 作为参数
template<typename Func>
void repeat(int n, Func func) {
    for (int i = 0; i < n; ++i) {
        func(i);
    }
}

void demonstrateLambdaAsParameter() {
    std::cout << "\n\n=== Lambda 作为参数 ===" << std::endl << std::endl;

    repeat(5, [](int i) {
        std::cout << "Iteration " << i << std::endl;
    });
}

int main() {
    std::cout << "=== C++11: Lambda 表达式 ===" << std::endl << std::endl;

    demonstrateBasicSyntax();
    demonstrateCapture();
    demonstrateMutable();
    demonstrateWithSTL();
    demonstrateLambdaType();
    demonstrateLambdaAsParameter();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 语法: [capture](params) -> return_type { body }" << std::endl;
    std::cout << "2. [=]: 值捕获所有外部变量（默认 const）" << std::endl;
    std::cout << "3. [&]: 引用捕获所有外部变量" << std::endl;
    std::cout << "4. [x, &y]: 混合捕获（x 值，y 引用）" << std::endl;
    std::cout << "5. mutable: 允许修改值捕获的变量" << std::endl;
    std::cout << "6. Lambda 是函数对象的语法糖" << std::endl;
    std::cout << "7. 常用于 STL 算法、回调函数等" << std::endl;

    return 0;
}
