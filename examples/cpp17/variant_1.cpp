/**
 * 示例: cpp17_variant_1.cpp
 * 主题: std::variant
 *
 * 知识点:
 * - variant 类型安全的 union
 * - std::visit 访问
 * - std::get 获取值
 *
 * 重点: ⭐⭐⭐⭐
 *
 * 编译运行: make cpp17_variant_1
 */

#include <iostream>
#include <variant>
#include <string>

void demonstrateBasic() {
    std::cout << "=== variant 基础 ===" << std::endl << std::endl;

    std::variant<int, double, std::string> v;

    v = 42;
    std::cout << "int: " << std::get<int>(v) << std::endl;

    v = 3.14;
    std::cout << "double: " << std::get<double>(v) << std::endl;

    v = "Hello";
    std::cout << "string: " << std::get<std::string>(v) << std::endl;

    // 检查类型
    if (std::holds_alternative<std::string>(v)) {
        std::cout << "当前是 string" << std::endl;
    }
}

void demonstrateVisit() {
    std::cout << "\n\n=== std::visit 访问 ===" << std::endl << std::endl;

    std::variant<int, double, std::string> v = 42;

    // 使用 lambda 访问
    std::visit([](const auto& value) {
        std::cout << "值: " << value << std::endl;
    }, v);

    v = "World";
    std::visit([](const auto& value) {
        std::cout << "值: " << value << std::endl;
    }, v);
}

int main() {
    std::cout << "=== C++17: std::variant ===" << std::endl << std::endl;

    demonstrateBasic();
    demonstrateVisit();

    std::cout << "\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. variant<T1, T2, ...> 类型安全的 union" << std::endl;
    std::cout << "2. std::get<T> 获取值" << std::endl;
    std::cout << "3. std::visit 访问当前值" << std::endl;
    std::cout << "4. holds_alternative 检查类型" << std::endl;

    return 0;
}
