/**
 * 示例: cpp11_auto_1.cpp
 * 主题: auto 基础用法
 *
 * 知识点:
 * - auto 自动类型推导的基本语法
 * - auto 与各种类型配合
 * - auto 推导规则详解
 * - 使用场景和注意事项
 *
 * 编译运行:
 * make cpp11_auto_1
 */

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <typeinfo>

// 用于打印类型的辅助函数（简化版）
template<typename T>
void printType(const char* name) {
    std::cout << name << " 的类型: " << typeid(T).name() << std::endl;
}

void demonstrateBasicAuto() {
    std::cout << "=== auto 基础用法 ===" << std::endl << std::endl;

    // 1. 基本类型的 auto 推导
    auto intVal = 42;                // int
    auto doubleVal = 3.14;           // double
    auto charVal = 'A';              // char
    auto boolVal = true;             // bool
    auto stringVal = std::string("Hello");  // std::string

    std::cout << "--- 基本类型推导 ---" << std::endl;
    std::cout << "auto intVal = 42;         -> int, 值: " << intVal << std::endl;
    std::cout << "auto doubleVal = 3.14;    -> double, 值: " << doubleVal << std::endl;
    std::cout << "auto charVal = 'A';       -> char, 值: " << charVal << std::endl;
    std::cout << "auto boolVal = true;      -> bool, 值: " << boolVal << std::endl;
    std::cout << "auto stringVal = string;  -> std::string, 值: " << stringVal << std::endl;

    // 2. 字符串字面量的 auto 推导
    std::cout << "\n--- 字符串字面量推导 ---" << std::endl;
    auto cstr = "Hello";  // const char*，不是 std::string！
    auto str = std::string("Hello");  // std::string

    std::cout << "auto cstr = \"Hello\";      -> const char*" << std::endl;
    std::cout << "auto str = string(\"...\"); -> std::string" << std::endl;
    std::cout << "注意: 字符串字面量推导为 const char*，不是 std::string！" << std::endl;

    // 3. 数值字面量后缀
    std::cout << "\n--- 数值字面量后缀 ---" << std::endl;
    auto a = 10;       // int
    auto b = 10L;      // long
    auto c = 10LL;     // long long
    auto d = 10U;      // unsigned int
    auto e = 10.0f;    // float
    auto f = 10.0;     // double

    std::cout << "auto a = 10;     -> int" << std::endl;
    std::cout << "auto b = 10L;    -> long" << std::endl;
    std::cout << "auto c = 10LL;   -> long long" << std::endl;
    std::cout << "auto d = 10U;    -> unsigned int" << std::endl;
    std::cout << "auto e = 10.0f;  -> float" << std::endl;
    std::cout << "auto f = 10.0;   -> double" << std::endl;
}

void demonstrateAutoWithIterators() {
    std::cout << "\n\n=== auto 简化迭代器声明 ===" << std::endl << std::endl;

    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::map<std::string, int> scores = {
        {"Alice", 95},
        {"Bob", 87},
        {"Charlie", 92}
    };

    // 传统写法 vs auto
    std::cout << "--- vector 迭代器 ---" << std::endl;
    std::cout << "传统: std::vector<int>::iterator it = vec.begin();" << std::endl;
    std::cout << "auto:  auto it = vec.begin();" << std::endl;

    // 使用 auto 遍历 vector
    std::cout << "\nvector 内容: ";
    for (auto it = vec.begin(); it != vec.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    // map 迭代器更能体现 auto 的优势
    std::cout << "\n--- map 迭代器 ---" << std::endl;
    std::cout << "传统: std::map<std::string, int>::const_iterator it = ..." << std::endl;
    std::cout << "auto:  auto it = scores.begin();" << std::endl;

    std::cout << "\nmap 内容:" << std::endl;
    for (auto it = scores.begin(); it != scores.end(); ++it) {
        std::cout << "  " << it->first << ": " << it->second << std::endl;
    }
}

void demonstrateAutoWithRangeFor() {
    std::cout << "\n\n=== auto 与范围 for 循环 ===" << std::endl << std::endl;

    std::vector<std::string> names = {"Alice", "Bob", "Charlie"};

    // 1. 值拷贝
    std::cout << "--- 值拷贝 (auto) ---" << std::endl;
    std::cout << "for (auto name : names) - 每次循环都会拷贝" << std::endl;
    for (auto name : names) {
        std::cout << "  " << name << std::endl;
    }

    // 2. 引用（避免拷贝，可修改）
    std::cout << "\n--- 引用 (auto&) ---" << std::endl;
    std::cout << "for (auto& name : names) - 可以修改元素" << std::endl;
    for (auto& name : names) {
        name = "[Modified] " + name;
    }
    for (const auto& name : names) {
        std::cout << "  " << name << std::endl;
    }

    // 3. const 引用（最佳实践：只读时使用）
    std::cout << "\n--- const 引用 (const auto&) ---" << std::endl;
    std::cout << "for (const auto& name : names) - 最佳实践，避免拷贝，只读" << std::endl;
    for (const auto& name : names) {
        std::cout << "  " << name << std::endl;
    }

    // 遍历 map
    std::cout << "\n--- 遍历 map ---" << std::endl;
    std::map<int, std::string> idNames = {{1, "Alice"}, {2, "Bob"}};

    std::cout << "传统方式:" << std::endl;
    for (auto it = idNames.begin(); it != idNames.end(); ++it) {
        std::cout << "  " << it->first << " -> " << it->second << std::endl;
    }

    std::cout << "\n范围 for + auto:" << std::endl;
    for (const auto& pair : idNames) {
        std::cout << "  " << pair.first << " -> " << pair.second << std::endl;
    }
}

void demonstrateAutoWithComplexTypes() {
    std::cout << "\n\n=== auto 简化复杂类型 ===" << std::endl << std::endl;

    // 嵌套容器
    std::map<std::string, std::vector<int>> data = {
        {"numbers", {1, 2, 3, 4, 5}},
        {"primes", {2, 3, 5, 7, 11}}
    };

    std::cout << "--- 嵌套容器类型 ---" << std::endl;
    std::cout << "类型: std::map<std::string, std::vector<int>>" << std::endl;
    std::cout << "传统迭代器: std::map<std::string, std::vector<int>>::iterator" << std::endl;
    std::cout << "使用 auto: 大大简化！" << std::endl;

    for (const auto& pair : data) {
        std::cout << "\n" << pair.first << ": ";
        for (const auto& num : pair.second) {
            std::cout << num << " ";
        }
    }
    std::cout << std::endl;

    // 函数指针
    std::cout << "\n--- 函数指针 ---" << std::endl;
    auto func = [](int x, int y) { return x + y; };
    std::cout << "auto func = [](int x, int y) { return x + y; };" << std::endl;
    std::cout << "func(3, 4) = " << func(3, 4) << std::endl;
}

void demonstrateAutoLimitations() {
    std::cout << "\n\n=== auto 的限制和注意事项 ===" << std::endl << std::endl;

    std::cout << "--- auto 的限制 ---" << std::endl;

    // 1. 必须初始化
    std::cout << "1. 必须初始化:" << std::endl;
    std::cout << "   auto x;        // 错误！无法推导类型" << std::endl;
    std::cout << "   auto x = 10;   // OK" << std::endl;

    // 2. 不能用于函数参数（C++11/14）
    std::cout << "\n2. 不能用于函数参数（C++11/14）:" << std::endl;
    std::cout << "   void func(auto x) { }  // C++11/14 错误，C++20 OK" << std::endl;

    // 3. 不能用于非静态类成员
    std::cout << "\n3. 不能用于非静态类成员:" << std::endl;
    std::cout << "   class A { auto x = 0; };  // 错误！" << std::endl;
    std::cout << "   class A { static const auto x = 0; };  // OK（C++11需要const）" << std::endl;

    // 4. 不能用于数组
    std::cout << "\n4. 不能用于数组声明:" << std::endl;
    std::cout << "   auto arr[3] = {1, 2, 3};  // 错误！" << std::endl;
    std::cout << "   auto arr = new int[3];    // OK，但不推荐" << std::endl;

    // 5. 不能用于模板参数
    std::cout << "\n5. 不能用于模板参数:" << std::endl;
    std::cout << "   std::vector<auto> v;  // 错误！" << std::endl;

    std::cout << "\n--- 注意事项 ---" << std::endl;
    std::cout << "1. auto 会丢失 const 和引用，需要显式添加" << std::endl;
    std::cout << "2. 初始化值应该能明确类型，避免歧义" << std::endl;
    std::cout << "3. 过度使用可能降低代码可读性" << std::endl;
    std::cout << "4. 对于简单类型（int, double等）使用 auto 可能适得其反" << std::endl;
}

void demonstrateBestPractices() {
    std::cout << "\n\n=== auto 最佳实践 ===" << std::endl << std::endl;

    std::cout << "推荐使用 auto 的场景:" << std::endl;
    std::cout << "1. 迭代器: auto it = container.begin();" << std::endl;
    std::cout << "2. Lambda: auto func = [](int x) { return x * 2; };" << std::endl;
    std::cout << "3. 复杂类型: auto it = map<string, vector<int>>::iterator" << std::endl;
    std::cout << "4. 工厂函数返回值: auto ptr = make_shared<MyClass>();" << std::endl;

    std::cout << "\n不推荐使用 auto 的场景:" << std::endl;
    std::cout << "1. 简单类型: 使用 int x = 10; 而不是 auto x = 10;" << std::endl;
    std::cout << "2. 类型不明显时: 避免 auto x = getValue(); 如果类型不清楚" << std::endl;
    std::cout << "3. 接口类型: 函数返回类型应该明确" << std::endl;

    std::cout << "\n关于 const auto&:" << std::endl;
    std::cout << "- 遍历容器时，使用 const auto& 是最佳实践" << std::endl;
    std::cout << "- 避免不必要的拷贝" << std::endl;
    std::cout << "- 防止意外修改" << std::endl;
}

int main() {
    std::cout << "=== C++11: auto 类型推导 ===" << std::endl << std::endl;

    demonstrateBasicAuto();
    demonstrateAutoWithIterators();
    demonstrateAutoWithRangeFor();
    demonstrateAutoWithComplexTypes();
    demonstrateAutoLimitations();
    demonstrateBestPractices();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. auto 让编译器自动推导变量类型" << std::endl;
    std::cout << "2. 必须有初始化表达式" << std::endl;
    std::cout << "3. auto 会丢失 const 和引用" << std::endl;
    std::cout << "4. 使用 const auto& 遍历容器是最佳实践" << std::endl;
    std::cout << "5. 特别适合迭代器、lambda、复杂类型" << std::endl;
    std::cout << "6. 不要过度使用，保持代码可读性" << std::endl;

    return 0;
}
