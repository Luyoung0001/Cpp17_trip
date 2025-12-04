/**
 * 示例: cpp17_if_init_1.cpp
 * 主题: if/switch 初始化语句
 *
 * 知识点:
 * - if (init; condition) 语法
 * - 限制变量作用域
 *
 * 重点: ⭐⭐⭐
 *
 * 编译运行: make cpp17_if_init_1
 */

#include <iostream>
#include <map>

void demonstrateIfInit() {
    std::cout << "=== if 带初始化 ===" << std::endl << std::endl;

    std::map<int, std::string> data{{1, "one"}, {2, "two"}};

    // C++17 之前
    {
        auto it = data.find(1);
        if (it != data.end()) {
            std::cout << "找到: " << it->second << std::endl;
        }
        // it 仍然在作用域内
    }

    // C++17
    if (auto it = data.find(2); it != data.end()) {
        std::cout << "找到: " << it->second << std::endl;
    }  // it 作用域结束

    std::cout << "\n优势: 限制变量作用域，更清晰" << std::endl;
}

int main() {
    std::cout << "=== C++17: if 初始化语句 ===" << std::endl << std::endl;

    demonstrateIfInit();

    std::cout << "\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. if (init; condition) { } 语法" << std::endl;
    std::cout << "2. 限制变量作用域" << std::endl;
    std::cout << "3. 常用于查找、锁等场景" << std::endl;

    return 0;
}
