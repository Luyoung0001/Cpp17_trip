/**
 * 示例: cpp11_range_for_1.cpp
 * 主题: 范围 for 循环
 *
 * 知识点:
 * - 范围 for 循环语法
 * - 值、引用、const 引用遍历
 * - 自定义类型的迭代支持
 * - 与传统 for 循环对比
 * - 常见陷阱
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_range_for_1
 */

#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <map>
#include <set>
#include <list>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasics() {
    printSeparator("范围 for 循环基础");

    std::cout << "语法: for (declaration : expression) statement" << std::endl;
    std::cout << "• 自动遍历容器中的所有元素" << std::endl;
    std::cout << "• 更简洁、更安全" << std::endl;
    std::cout << "• C++11 新特性" << std::endl;

    std::cout << "\n--- 基本用法 ---" << std::endl << std::endl;

    std::vector<int> numbers = {1, 2, 3, 4, 5};

    std::cout << "std::vector<int> numbers = {1, 2, 3, 4, 5};" << std::endl << std::endl;

    std::cout << "// 传统 for 循环" << std::endl;
    std::cout << "for (size_t i = 0; i < numbers.size(); ++i)" << std::endl;
    std::cout << "结果: ";
    for (size_t i = 0; i < numbers.size(); ++i) {
        std::cout << numbers[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "\n// 迭代器 for 循环" << std::endl;
    std::cout << "for (auto it = numbers.begin(); it != numbers.end(); ++it)" << std::endl;
    std::cout << "结果: ";
    for (auto it = numbers.begin(); it != numbers.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    std::cout << "\n// 范围 for 循环 ✅" << std::endl;
    std::cout << "for (int n : numbers)" << std::endl;
    std::cout << "结果: ";
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n⭐ 范围 for 循环最简洁、最安全" << std::endl;
}

void demonstrateValueVsReference() {
    printSeparator("值遍历 vs 引用遍历");

    std::vector<int> numbers = {1, 2, 3, 4, 5};

    std::cout << "--- 值拷贝遍历 ---" << std::endl << std::endl;

    std::cout << "for (int n : numbers)  // 值拷贝" << std::endl;
    std::cout << "修改 n 不影响原容器" << std::endl << std::endl;

    for (int n : numbers) {
        n *= 2;  // 修改的是副本
    }

    std::cout << "尝试翻倍后: ";
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << " (没变)" << std::endl;

    std::cout << "\n--- 引用遍历 ---" << std::endl << std::endl;

    std::cout << "for (int& n : numbers)  // 引用" << std::endl;
    std::cout << "修改 n 会修改原容器" << std::endl << std::endl;

    for (int& n : numbers) {
        n *= 2;  // 修改原元素
    }

    std::cout << "翻倍后: ";
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << " (改变了)" << std::endl;

    std::cout << "\n--- const 引用遍历 ---" << std::endl << std::endl;

    std::cout << "for (const int& n : numbers)  // const 引用" << std::endl;
    std::cout << "• 不拷贝（高效）" << std::endl;
    std::cout << "• 不能修改（安全）" << std::endl << std::endl;

    std::cout << "遍历: ";
    for (const int& n : numbers) {
        // n *= 2;  // 错误！const 不能修改
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n⭐ 大对象用 const 引用，需要修改用引用" << std::endl;
}

void demonstrateAutoKeyword() {
    printSeparator("使用 auto 关键字");

    std::cout << "结合 auto 让代码更简洁：" << std::endl << std::endl;

    std::vector<std::string> words = {"Hello", "World", "C++11"};

    std::cout << "std::vector<std::string> words = {...};" << std::endl << std::endl;

    std::cout << "// 不使用 auto" << std::endl;
    std::cout << "for (const std::string& word : words)" << std::endl;
    std::cout << "结果: ";
    for (const std::string& word : words) {
        std::cout << word << " ";
    }
    std::cout << std::endl;

    std::cout << "\n// 使用 auto ✅" << std::endl;
    std::cout << "for (const auto& word : words)" << std::endl;
    std::cout << "结果: ";
    for (const auto& word : words) {
        std::cout << word << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- auto 的几种形式 ---" << std::endl << std::endl;

    std::cout << "for (auto x : container)        // 值拷贝" << std::endl;
    std::cout << "for (auto& x : container)       // 引用（可修改）" << std::endl;
    std::cout << "for (const auto& x : container) // const 引用 ✅" << std::endl;
    std::cout << "for (auto&& x : container)      // 万能引用" << std::endl;

    std::cout << "\n⭐ 推荐: for (const auto& x : container)" << std::endl;
}

void demonstrateContainers() {
    printSeparator("各种容器的遍历");

    std::cout << "--- 数组 ---" << std::endl << std::endl;

    int arr[] = {10, 20, 30, 40, 50};
    std::cout << "int arr[] = {10, 20, 30, 40, 50};" << std::endl;
    std::cout << "遍历: ";
    for (int n : arr) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- std::array ---" << std::endl << std::endl;

    std::array<double, 4> stdArr = {1.1, 2.2, 3.3, 4.4};
    std::cout << "std::array<double, 4> stdArr = {...};" << std::endl;
    std::cout << "遍历: ";
    for (double d : stdArr) {
        std::cout << d << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- std::list ---" << std::endl << std::endl;

    std::list<int> lst = {100, 200, 300};
    std::cout << "std::list<int> lst = {...};" << std::endl;
    std::cout << "遍历: ";
    for (int n : lst) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- std::set ---" << std::endl << std::endl;

    std::set<int> st = {5, 3, 1, 4, 2};
    std::cout << "std::set<int> st = {5, 3, 1, 4, 2};" << std::endl;
    std::cout << "遍历（自动排序）: ";
    for (int n : st) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- std::map ---" << std::endl << std::endl;

    std::map<std::string, int> mp = {{"Alice", 25}, {"Bob", 30}, {"Charlie", 35}};
    std::cout << "std::map<std::string, int> mp = {...};" << std::endl;
    std::cout << "遍历:" << std::endl;
    for (const auto& pair : mp) {
        std::cout << "  " << pair.first << ": " << pair.second << std::endl;
    }

    std::cout << "\n--- 字符串 ---" << std::endl << std::endl;

    std::string str = "Hello";
    std::cout << "std::string str = \"Hello\";" << std::endl;
    std::cout << "遍历字符: ";
    for (char c : str) {
        std::cout << c << " ";
    }
    std::cout << std::endl;

    std::cout << "\n⭐ 范围 for 循环适用于所有标准容器" << std::endl;
}

void demonstrateInitializerList() {
    printSeparator("初始化列表遍历");

    std::cout << "可以直接遍历初始化列表：" << std::endl << std::endl;

    std::cout << "for (int n : {1, 2, 3, 4, 5})" << std::endl;
    std::cout << "遍历: ";
    for (int n : {1, 2, 3, 4, 5}) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\nfor (auto s : {\"Hello\", \"World\"})" << std::endl;
    std::cout << "遍历: ";
    for (auto s : {"Hello", "World"}) {
        std::cout << s << " ";
    }
    std::cout << std::endl;

    std::cout << "\n⭐ 非常适合快速遍历小集合" << std::endl;
}

// 自定义类型支持范围 for 循环
class Range {
public:
    class Iterator {
    public:
        Iterator(int value) : value_(value) {}

        int operator*() const { return value_; }

        Iterator& operator++() {
            ++value_;
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return value_ != other.value_;
        }

    private:
        int value_;
    };

    Range(int start, int end) : start_(start), end_(end) {}

    Iterator begin() const { return Iterator(start_); }
    Iterator end() const { return Iterator(end_); }

private:
    int start_, end_;
};

void demonstrateCustomType() {
    printSeparator("自定义类型支持");

    std::cout << "让自定义类型支持范围 for 循环：" << std::endl;
    std::cout << "• 提供 begin() 和 end() 方法" << std::endl;
    std::cout << "• 或提供全局 begin() 和 end() 函数" << std::endl << std::endl;

    std::cout << "class Range {" << std::endl;
    std::cout << "    class Iterator { ... };" << std::endl;
    std::cout << "    Iterator begin() const;" << std::endl;
    std::cout << "    Iterator end() const;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n使用自定义 Range 类：" << std::endl;
    std::cout << "for (int i : Range(1, 6))" << std::endl;
    std::cout << "遍历: ";
    for (int i : Range(1, 6)) {
        std::cout << i << " ";
    }
    std::cout << std::endl;

    std::cout << "\nfor (int i : Range(10, 15))" << std::endl;
    std::cout << "遍历: ";
    for (int i : Range(10, 15)) {
        std::cout << i << " ";
    }
    std::cout << std::endl;

    std::cout << "\n⭐ 实现 begin() 和 end() 即可支持范围 for" << std::endl;
}

void demonstratePitfalls() {
    printSeparator("常见陷阱");

    std::cout << "--- 陷阱 1: 遍历时修改容器大小 ---" << std::endl << std::endl;

    std::cout << "❌ 危险代码：" << std::endl;
    std::cout << "for (auto& elem : vec) {" << std::endl;
    std::cout << "    vec.push_back(elem);  // 危险！迭代器失效" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n✅ 安全做法：先收集，再添加" << std::endl;

    std::cout << "\n--- 陷阱 2: 遍历临时对象的引用 ---" << std::endl << std::endl;

    std::cout << "❌ 危险代码：" << std::endl;
    std::cout << "for (auto& x : getTempVector())  // 临时对象销毁" << std::endl;

    std::cout << "\n✅ 安全做法：用值或接收返回值" << std::endl;
    std::cout << "auto vec = getTempVector();" << std::endl;
    std::cout << "for (auto& x : vec)" << std::endl;

    std::cout << "\n--- 陷阱 3: 代理迭代器（如 vector<bool>）---" << std::endl << std::endl;

    std::vector<bool> flags = {true, false, true};
    std::cout << "std::vector<bool> flags = {true, false, true};" << std::endl;
    std::cout << "// auto& 可能不工作，因为 vector<bool> 返回代理" << std::endl;
    std::cout << "for (auto flag : flags)  // 用值遍历" << std::endl;
    std::cout << "遍历: ";
    for (auto flag : flags) {
        std::cout << std::boolalpha << flag << " ";
    }
    std::cout << std::endl;

    std::cout << "\n⚠️  注意这些边缘情况" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 只读遍历用 const auto&" << std::endl;
    std::cout << "   for (const auto& elem : container)" << std::endl;

    std::cout << "\n2. 需要修改用 auto&" << std::endl;
    std::cout << "   for (auto& elem : container)" << std::endl;

    std::cout << "\n3. 小的基本类型可以用值" << std::endl;
    std::cout << "   for (int n : numbers)  // int 拷贝开销小" << std::endl;

    std::cout << "\n4. 不要在遍历时修改容器大小" << std::endl;
    std::cout << "   避免 push_back, erase 等操作" << std::endl;

    std::cout << "\n5. map 遍历时可用 pair 解构" << std::endl;
    std::cout << "   for (const auto& [key, value] : map)  // C++17" << std::endl;

    std::cout << "\n\n⚠️  何时不使用范围 for：" << std::endl << std::endl;

    std::cout << "1. 需要索引时" << std::endl;
    std::cout << "   for (size_t i = 0; i < vec.size(); ++i)" << std::endl;

    std::cout << "\n2. 需要同时遍历多个容器时" << std::endl;

    std::cout << "\n3. 需要在遍历时删除元素时" << std::endl;
    std::cout << "   使用 erase-remove 惯用法" << std::endl;

    std::cout << "\n4. 需要反向遍历时" << std::endl;
    std::cout << "   使用 rbegin/rend 或 reverse 视图 (C++20)" << std::endl;

    std::cout << "\n⭐ 范围 for 循环是最常用的遍历方式！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 范围 for 循环 ===" << std::endl;

    demonstrateBasics();
    demonstrateValueVsReference();
    demonstrateAutoKeyword();
    demonstrateContainers();
    demonstrateInitializerList();
    demonstrateCustomType();
    demonstratePitfalls();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 语法: for (declaration : expression) statement" << std::endl;
    std::cout << "2. 比传统 for 循环更简洁、更安全" << std::endl;
    std::cout << "3. 只读遍历用 const auto&" << std::endl;
    std::cout << "4. 需要修改用 auto&" << std::endl;
    std::cout << "5. 适用于所有有 begin/end 的容器" << std::endl;
    std::cout << "6. 自定义类型实现 begin/end 即可支持" << std::endl;
    std::cout << "7. 不要在遍历时修改容器大小" << std::endl;
    std::cout << "8. 需要索引时使用传统 for 循环" << std::endl;
    std::cout << "\n范围 for 循环：简洁优雅的遍历方式！" << std::endl;

    return 0;
}
