/**
 * 示例: cpp17_binding_1.cpp
 * 主题: 结构化绑定
 *
 * 知识点:
 * - 从 tuple、pair 解包
 * - 从结构体解包
 * - 在循环中使用
 *
 * 重点: ⭐⭐⭐⭐⭐
 * 结构化绑定是 C++17 最实用的特性
 *
 * 编译运行: make cpp17_binding_1
 */

#include <iostream>
#include <tuple>
#include <map>
#include <string>

std::tuple<int, double, std::string> getData() {
    return {42, 3.14, "Hello"};
}

void demonstrateBasic() {
    std::cout << "=== 结构化绑定基础 ===" << std::endl << std::endl;

    // 从 tuple 解包
    auto [id, value, name] = getData();
    std::cout << "id=" << id << ", value=" << value << ", name=" << name << std::endl;

    // 从 pair 解包
    std::pair<int, std::string> p{1, "one"};
    auto [num, str] = p;
    std::cout << "num=" << num << ", str=" << str << std::endl;

    // 从数组解包
    int arr[] = {1, 2, 3};
    auto [a, b, c] = arr;
    std::cout << "a=" << a << ", b=" << b << ", c=" << c << std::endl;
}

struct Point {
    int x;
    int y;
};

void demonstrateStruct() {
    std::cout << "\n\n=== 从结构体解包 ===" << std::endl << std::endl;

    Point p{10, 20};
    auto [x, y] = p;
    std::cout << "x=" << x << ", y=" << y << std::endl;
}

void demonstrateMap() {
    std::cout << "\n\n=== 在 map 遍历中使用 ===" << std::endl << std::endl;

    std::map<std::string, int> ages{
        {"Alice", 25},
        {"Bob", 30}
    };

    // C++17 之前
    for (const auto& pair : ages) {
        std::cout << pair.first << ": " << pair.second << std::endl;
    }

    std::cout << "\n使用结构化绑定:" << std::endl;
    // C++17
    for (const auto& [name, age] : ages) {
        std::cout << name << ": " << age << std::endl;
    }
}

int main() {
    std::cout << "=== C++17: 结构化绑定 ===" << std::endl << std::endl;

    demonstrateBasic();
    demonstrateStruct();
    demonstrateMap();

    std::cout << "\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. auto [a, b, c] = expr; 解包多个值" << std::endl;
    std::cout << "2. 支持 tuple, pair, 数组, 结构体" << std::endl;
    std::cout << "3. 常用于 map 遍历，避免 .first/.second" << std::endl;
    std::cout << "4. 可以使用 const auto&, auto& 等" << std::endl;

    return 0;
}
