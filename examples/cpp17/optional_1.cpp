/**
 * 示例: cpp17_optional_1.cpp
 * 主题: std::optional
 *
 * 知识点:
 * - optional 表示可能不存在的值
 * - 替代指针和异常
 * - value(), value_or(), has_value()
 *
 * 重点: ⭐⭐⭐⭐⭐
 * optional 是处理可选值的标准方式
 *
 * 编译运行: make cpp17_optional_1
 */

#include <iostream>
#include <optional>
#include <string>

std::optional<int> divide(int a, int b) {
    if (b == 0) {
        return std::nullopt;  // 无值
    }
    return a / b;
}

std::optional<std::string> find(int key) {
    if (key == 1) {
        return "one";
    }
    return std::nullopt;
}

void demonstrateBasic() {
    std::cout << "=== optional 基础 ===" << std::endl << std::endl;

    auto result1 = divide(10, 2);
    if (result1.has_value()) {
        std::cout << "10 / 2 = " << result1.value() << std::endl;
    }

    auto result2 = divide(10, 0);
    if (!result2) {  // 隐式转换为 bool
        std::cout << "除以 0，无结果" << std::endl;
    }

    // value_or 提供默认值
    std::cout << "结果: " << result2.value_or(-1) << std::endl;
}

void demonstrateUsage() {
    std::cout << "\n\n=== 实际应用 ===" << std::endl << std::endl;

    auto str1 = find(1);
    std::cout << "key=1: " << str1.value_or("not found") << std::endl;

    auto str2 = find(2);
    std::cout << "key=2: " << str2.value_or("not found") << std::endl;
}

int main() {
    std::cout << "=== C++17: std::optional ===" << std::endl << std::endl;

    demonstrateBasic();
    demonstrateUsage();

    std::cout << "\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. optional<T> 表示可能不存在的 T 类型值" << std::endl;
    std::cout << "2. has_value() 检查是否有值" << std::endl;
    std::cout << "3. value() 获取值（无值时抛异常）" << std::endl;
    std::cout << "4. value_or(default) 提供默认值" << std::endl;
    std::cout << "5. 替代指针和异常的更安全方式" << std::endl;

    return 0;
}
