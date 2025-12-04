/**
 * 示例: cpp14_lambda_1.cpp
 * 主题: 泛型 Lambda - auto 参数基础
 *
 * 知识点:
 * - auto 参数的 lambda
 * - 泛型 lambda 原理
 * - 与普通 lambda 对比
 * - 编译器推导机制
 * - 类型约束
 * - 多 auto 参数
 * - 与 STL 算法配合
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_lambda_1
 */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>
#include <map>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("泛型 Lambda 基础");

    std::cout << "C++14 泛型 Lambda:" << std::endl;
    std::cout << "• lambda 参数使用 auto" << std::endl;
    std::cout << "• 编译器自动推导类型" << std::endl;
    std::cout << "• 每种类型生成不同实例" << std::endl;
    std::cout << "• 类似函数模板" << std::endl;

    std::cout << "\n--- C++11 vs C++14 ---" << std::endl << std::endl;

    std::cout << "C++11 (必须指定类型):" << std::endl;
    std::cout << "auto lambda = [](int x) { return x * 2; };" << std::endl;
    std::cout << "只能用于 int 类型" << std::endl;

    std::cout << "\nC++14 (泛型 lambda):" << std::endl;
    std::cout << "auto lambda = [](auto x) { return x * 2; };" << std::endl;
    std::cout << "可用于任何支持 * 运算的类型" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "[](auto x) { ... }           // 单个 auto 参数" << std::endl;
    std::cout << "[](auto x, auto y) { ... }   // 多个 auto 参数" << std::endl;
    std::cout << "[](const auto& x) { ... }    // auto 引用" << std::endl;
    std::cout << "[](auto&& x) { ... }         // auto 转发引用" << std::endl;
}

// ============ 基本泛型 Lambda ============

void demonstrateBasicGeneric() {
    printSeparator("基本泛型 Lambda");

    std::cout << "--- 单个 auto 参数 ---" << std::endl << std::endl;

    auto doubler = [](auto x) {
        return x * 2;
    };

    std::cout << "auto doubler = [](auto x) { return x * 2; };" << std::endl << std::endl;

    std::cout << "doubler(5) = " << doubler(5) << "         // int" << std::endl;
    std::cout << "doubler(3.14) = " << doubler(3.14) << "  // double" << std::endl;
    std::cout << "doubler(2.5f) = " << doubler(2.5f) << "   // float" << std::endl;

    std::cout << "\n--- 字符串操作 ---" << std::endl << std::endl;

    auto repeat = [](auto x) {
        return x + x;
    };

    std::cout << "auto repeat = [](auto x) { return x + x; };" << std::endl << std::endl;

    std::cout << "repeat(10) = " << repeat(10) << std::endl;
    std::cout << "repeat(std::string(\"Hi\")) = " << repeat(std::string("Hi")) << std::endl;

    std::cout << "\n每种类型生成独立的函数实例" << std::endl;
}

// ============ 多参数泛型 Lambda ============

void demonstrateMultiParam() {
    printSeparator("多参数泛型 Lambda");

    std::cout << "--- 两个 auto 参数 ---" << std::endl << std::endl;

    auto add = [](auto a, auto b) {
        return a + b;
    };

    std::cout << "auto add = [](auto a, auto b) { return a + b; };" << std::endl << std::endl;

    std::cout << "add(3, 4) = " << add(3, 4) << "           // int + int" << std::endl;
    std::cout << "add(2.5, 3.7) = " << add(2.5, 3.7) << "   // double + double" << std::endl;
    std::cout << "add(1, 2.5) = " << add(1, 2.5) << "       // int + double" << std::endl;

    std::string s1 = "Hello";
    std::string s2 = "World";
    std::cout << "add(\"Hello\", \"World\") = " << add(s1, s2) << std::endl;

    std::cout << "\n--- 混合具体类型和 auto ---" << std::endl << std::endl;

    auto scale = [](int factor, auto value) {
        return factor * value;
    };

    std::cout << "auto scale = [](int factor, auto value) {" << std::endl;
    std::cout << "    return factor * value;" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "scale(2, 10) = " << scale(2, 10) << "       // int * int" << std::endl;
    std::cout << "scale(3, 2.5) = " << scale(3, 2.5) << "     // int * double" << std::endl;

    std::cout << "\nauto 可以与具体类型混合使用" << std::endl;
}

// ============ 引用和 const ============

void demonstrateRefAndConst() {
    printSeparator("引用和 const");

    std::cout << "--- const auto& 参数 ---" << std::endl << std::endl;

    auto print = [](const auto& value) {
        std::cout << "  " << value << std::endl;
    };

    std::cout << "auto print = [](const auto& value) {" << std::endl;
    std::cout << "    std::cout << value;" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "print(42):" << std::endl;
    print(42);

    std::cout << "print(\"Hello\"):" << std::endl;
    print("Hello");

    std::string big_string(1000, 'x');
    std::cout << "print(big_string): (避免拷贝)" << std::endl;
    std::cout << "  <1000 字符的字符串>" << std::endl;

    std::cout << "\n--- auto& 修改参数 ---" << std::endl << std::endl;

    auto increment = [](auto& value) {
        ++value;
    };

    int n = 10;
    double d = 3.14;

    std::cout << "auto increment = [](auto& value) { ++value; };" << std::endl << std::endl;

    std::cout << "int n = " << n << std::endl;
    increment(n);
    std::cout << "increment(n) → n = " << n << std::endl;

    std::cout << "\ndouble d = " << d << std::endl;
    increment(d);
    std::cout << "increment(d) → d = " << d << std::endl;

    std::cout << "\n--- auto&& 转发引用 ---" << std::endl << std::endl;

    auto forward_print = [](auto&& value) {
        std::cout << "  value: " << value << std::endl;
    };

    std::cout << "auto forward_print = [](auto&& value) { ... };" << std::endl << std::endl;

    int x = 42;
    std::cout << "forward_print(x):    // 左值" << std::endl;
    forward_print(x);

    std::cout << "forward_print(100):  // 右值" << std::endl;
    forward_print(100);

    std::cout << "\nauto&& 可接受左值和右值" << std::endl;
}

// ============ 返回类型推导 ============

void demonstrateReturnType() {
    printSeparator("返回类型推导");

    std::cout << "--- 自动推导返回类型 ---" << std::endl << std::endl;

    auto max_value = [](auto a, auto b) {
        return a > b ? a : b;
    };

    std::cout << "auto max_value = [](auto a, auto b) {" << std::endl;
    std::cout << "    return a > b ? a : b;" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "max_value(3, 5) = " << max_value(3, 5) << std::endl;
    std::cout << "max_value(2.5, 1.8) = " << max_value(2.5, 1.8) << std::endl;

    std::cout << "\n--- 不同类型推导 ---" << std::endl << std::endl;

    auto mixed = [](auto x) {
        if (x > 0)
            return x;
        else
            return -x;
    };

    std::cout << "返回类型根据参数类型推导:" << std::endl;
    std::cout << "mixed(5) 返回 int: " << mixed(5) << std::endl;
    std::cout << "mixed(-3.14) 返回 double: " << mixed(-3.14) << std::endl;

    std::cout << "\n返回类型与参数类型匹配" << std::endl;
}

// ============ 与 STL 算法配合 ============

void demonstrateWithSTL() {
    printSeparator("与 STL 算法配合");

    std::cout << "泛型 lambda 让算法更灵活" << std::endl << std::endl;

    std::cout << "--- for_each ---" << std::endl << std::endl;

    std::vector<int> ints = {1, 2, 3, 4, 5};
    std::vector<double> doubles = {1.1, 2.2, 3.3};
    std::vector<std::string> strings = {"hello", "world", "cpp14"};

    auto printer = [](const auto& item) {
        std::cout << item << " ";
    };

    std::cout << "auto printer = [](const auto& item) { cout << item; };" << std::endl << std::endl;

    std::cout << "int 向量: ";
    std::for_each(ints.begin(), ints.end(), printer);
    std::cout << std::endl;

    std::cout << "double 向量: ";
    std::for_each(doubles.begin(), doubles.end(), printer);
    std::cout << std::endl;

    std::cout << "string 向量: ";
    std::for_each(strings.begin(), strings.end(), printer);
    std::cout << std::endl;

    std::cout << "\n--- transform ---" << std::endl << std::endl;

    auto square = [](auto x) { return x * x; };

    std::vector<int> int_squares(ints.size());
    std::transform(ints.begin(), ints.end(), int_squares.begin(), square);

    std::cout << "int 平方: ";
    std::for_each(int_squares.begin(), int_squares.end(), printer);
    std::cout << std::endl;

    std::vector<double> double_squares(doubles.size());
    std::transform(doubles.begin(), doubles.end(), double_squares.begin(), square);

    std::cout << "double 平方: ";
    std::for_each(double_squares.begin(), double_squares.end(), printer);
    std::cout << std::endl;

    std::cout << "\n--- count_if ---" << std::endl << std::endl;

    auto greater_than_2 = [](auto x) { return x > 2; };

    int count_ints = std::count_if(ints.begin(), ints.end(), greater_than_2);
    int count_doubles = std::count_if(doubles.begin(), doubles.end(), greater_than_2);

    std::cout << "int 中 > 2 的数量: " << count_ints << std::endl;
    std::cout << "double 中 > 2.0 的数量: " << count_doubles << std::endl;

    std::cout << "\n同一个 lambda 用于多种类型" << std::endl;
}

// ============ 泛型 Lambda 原理 ============

void demonstratePrinciple() {
    printSeparator("泛型 Lambda 原理");

    std::cout << "泛型 lambda 实际上是模板" << std::endl << std::endl;

    std::cout << "--- 等价代码 ---" << std::endl << std::endl;

    std::cout << "C++14 泛型 lambda:" << std::endl;
    std::cout << "auto lambda = [](auto x) { return x * 2; };" << std::endl;

    std::cout << "\n等价于匿名类:" << std::endl;
    std::cout << "struct __lambda {" << std::endl;
    std::cout << "    template<typename T>" << std::endl;
    std::cout << "    auto operator()(T x) const { return x * 2; }" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "auto lambda = __lambda{};" << std::endl;

    std::cout << "\n--- 实例化 ---" << std::endl << std::endl;

    auto multiply = [](auto a, auto b) { return a * b; };

    std::cout << "auto multiply = [](auto a, auto b) { return a * b; };" << std::endl << std::endl;

    std::cout << "调用 multiply(3, 4):" << std::endl;
    std::cout << "  生成 operator()<int, int>" << std::endl;
    std::cout << "  结果: " << multiply(3, 4) << std::endl;

    std::cout << "\n调用 multiply(2.5, 3.0):" << std::endl;
    std::cout << "  生成 operator()<double, double>" << std::endl;
    std::cout << "  结果: " << multiply(2.5, 3.0) << std::endl;

    std::cout << "\n每次调用不同类型会生成新的实例" << std::endl;
}

// ============ 类型约束 ============

void demonstrateTypeConstraints() {
    printSeparator("类型约束");

    std::cout << "泛型 lambda 仍然受操作约束" << std::endl << std::endl;

    std::cout << "--- 编译期检查 ---" << std::endl << std::endl;

    auto square = [](auto x) {
        return x * x;
    };

    std::cout << "auto square = [](auto x) { return x * x; };" << std::endl << std::endl;

    std::cout << "square(5) = " << square(5) << "  // OK: int 支持 *" << std::endl;
    std::cout << "square(3.14) = " << square(3.14) << "  // OK: double 支持 *" << std::endl;

    // square("text");  // 编译错误：const char* 不支持 *
    std::cout << "\nsquare(\"text\")  // 编译错误" << std::endl;
    std::cout << "const char* 不支持 * 运算符" << std::endl;

    std::cout << "\n--- 依赖类型特征 ---" << std::endl << std::endl;

    auto print_arithmetic = [](auto x) {
        static_assert(std::is_arithmetic<decltype(x)>::value,
                      "只接受算术类型");
        std::cout << "  算术值: " << x << std::endl;
    };

    std::cout << "使用 static_assert 约束类型:" << std::endl;
    std::cout << "print_arithmetic(42):" << std::endl;
    print_arithmetic(42);

    std::cout << "print_arithmetic(3.14):" << std::endl;
    print_arithmetic(3.14);

    // print_arithmetic("text");  // 编译错误：static_assert 失败

    std::cout << "\n可以使用 static_assert 显式约束" << std::endl;
}

// ============ 实际应用示例 ============

void demonstratePracticalUse() {
    printSeparator("实际应用示例");

    std::cout << "--- 通用比较器 ---" << std::endl << std::endl;

    auto descending = [](const auto& a, const auto& b) {
        return a > b;
    };

    std::vector<int> nums = {3, 1, 4, 1, 5, 9, 2, 6};
    std::sort(nums.begin(), nums.end(), descending);

    std::cout << "int 降序: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << std::endl;

    std::vector<std::string> words = {"apple", "zebra", "banana", "cherry"};
    std::sort(words.begin(), words.end(), descending);

    std::cout << "string 降序: ";
    for (const auto& w : words) std::cout << w << " ";
    std::cout << std::endl;

    std::cout << "\n--- Map 遍历 ---" << std::endl << std::endl;

    std::map<std::string, int> scores = {
        {"Alice", 95},
        {"Bob", 87},
        {"Charlie", 92}
    };

    auto print_pair = [](const auto& pair) {
        std::cout << "  " << pair.first << ": " << pair.second << std::endl;
    };

    std::cout << "成绩单:" << std::endl;
    std::for_each(scores.begin(), scores.end(), print_pair);

    std::cout << "\n泛型 lambda 简化通用代码" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 简化 STL 算法调用" << std::endl;
    std::cout << "   一个 lambda 用于多种类型" << std::endl;

    std::cout << "\n2. 使用 const auto& 避免拷贝" << std::endl;
    std::cout << "   只读操作时" << std::endl;

    std::cout << "\n3. auto&& 用于完美转发" << std::endl;
    std::cout << "   接受左值和右值" << std::endl;

    std::cout << "\n4. 配合 static_assert 约束类型" << std::endl;
    std::cout << "   提供清晰错误信息" << std::endl;

    std::cout << "\n5. 与 decltype 配合" << std::endl;
    std::cout << "   获取推导的类型" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 类型必须支持操作" << std::endl;
    std::cout << "   编译期检查" << std::endl;

    std::cout << "\n2. 每种类型生成代码" << std::endl;
    std::cout << "   可能增加二进制大小" << std::endl;

    std::cout << "\n3. 错误信息可能复杂" << std::endl;
    std::cout << "   模板实例化错误" << std::endl;

    std::cout << "\n4. 不能显式实例化" << std::endl;
    std::cout << "   类型由调用决定" << std::endl;

    std::cout << "\n5. 调试可能困难" << std::endl;
    std::cout << "   多个实例" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • STL 算法谓词" << std::endl;
    std::cout << "  • 通用工具函数" << std::endl;
    std::cout << "  • 容器操作" << std::endl;
    std::cout << "  • 简化模板代码" << std::endl;

    std::cout << "\n\n💡 避免使用:" << std::endl;
    std::cout << "  • 类型要求复杂时" << std::endl;
    std::cout << "  • 需要明确类型时" << std::endl;
    std::cout << "  • 性能关键且类型固定" << std::endl;

    std::cout << "\n泛型 Lambda：C++14 的强大特性！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 泛型 Lambda - auto 参数 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicGeneric();
    demonstrateMultiParam();
    demonstrateRefAndConst();
    demonstrateReturnType();
    demonstrateWithSTL();
    demonstratePrinciple();
    demonstrateTypeConstraints();
    demonstratePracticalUse();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. auto 参数创建泛型 lambda" << std::endl;
    std::cout << "2. 类似函数模板" << std::endl;
    std::cout << "3. 每种类型生成实例" << std::endl;
    std::cout << "4. 简化 STL 算法使用" << std::endl;
    std::cout << "5. const auto& 避免拷贝" << std::endl;
    std::cout << "6. auto&& 完美转发" << std::endl;
    std::cout << "7. 受操作约束" << std::endl;
    std::cout << "8. 返回类型自动推导" << std::endl;
    std::cout << "\n泛型 Lambda：让 Lambda 更加强大！" << std::endl;

    return 0;
}
