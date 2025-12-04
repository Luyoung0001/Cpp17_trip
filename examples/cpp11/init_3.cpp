/**
 * 示例: cpp11_init_3.cpp
 * 主题: initializer_list 详解
 *
 * 知识点:
 * - std::initializer_list 是什么
 * - initializer_list 构造函数
 * - 高优先级问题
 * - 自定义类支持 initializer_list
 * - 实际应用场景
 *
 * 编译运行:
 * make cpp11_init_3
 */

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <initializer_list>
#include <algorithm>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateWhatIs() {
    printSeparator("std::initializer_list 是什么");

    std::cout << "std::initializer_list<T> 是一个轻量级的代理类：" << std::endl << std::endl;

    std::cout << "特点：" << std::endl;
    std::cout << "  • 包装了 const T[] 数组" << std::endl;
    std::cout << "  • 拷贝成本极低（只拷贝指针和大小）" << std::endl;
    std::cout << "  • 元素是 const 的，不能修改" << std::endl;
    std::cout << "  • 支持 begin/end 迭代器" << std::endl;
    std::cout << "  • 支持 size() 查询大小" << std::endl;

    std::cout << "\n基本使用：" << std::endl << std::endl;

    std::initializer_list<int> il = {1, 2, 3, 4, 5};

    std::cout << "std::initializer_list<int> il = {1, 2, 3, 4, 5};" << std::endl;
    std::cout << "il.size() = " << il.size() << std::endl;
    std::cout << "内容: ";
    for (int v : il) std::cout << v << " ";
    std::cout << std::endl;

    // 元素是 const 的
    // *il.begin() = 10;  // 错误！元素是 const

    std::cout << "\n// *il.begin() = 10;  // 错误！元素是 const" << std::endl;

    std::cout << "\n拷贝成本低：" << std::endl;
    auto il2 = il;  // 极低成本，只拷贝指针
    std::cout << "auto il2 = il;  // 极低成本，只拷贝指针和大小" << std::endl;
    std::cout << "il2.size() = " << il2.size() << std::endl;
}

void demonstrateAsParameter() {
    printSeparator("作为函数参数");

    auto printList = [](std::initializer_list<int> il) {
        std::cout << "列表内容: ";
        for (int v : il) std::cout << v << " ";
        std::cout << std::endl;
    };

    std::cout << "void printList(std::initializer_list<int> il);" << std::endl << std::endl;

    std::cout << "调用方式 1: printList({1, 2, 3});" << std::endl;
    printList({1, 2, 3});

    std::cout << "\n调用方式 2: 传递变量" << std::endl;
    std::initializer_list<int> myList = {4, 5, 6, 7, 8};
    std::cout << "printList(myList);" << std::endl;
    printList(myList);

    // 计算和
    auto sum = [](std::initializer_list<double> values) -> double {
        double total = 0;
        for (double v : values) total += v;
        return total;
    };

    std::cout << "\n--- 计算和 ---" << std::endl;
    std::cout << "sum({1.5, 2.5, 3.5, 4.5}) = "
              << sum({1.5, 2.5, 3.5, 4.5}) << std::endl;

    // 找最大值
    auto findMax = [](std::initializer_list<int> values) -> int {
        return *std::max_element(values.begin(), values.end());
    };

    std::cout << "\nfindMax({3, 7, 2, 9, 4}) = "
              << findMax({3, 7, 2, 9, 4}) << std::endl;
}

void demonstrateStdContainers() {
    printSeparator("标准容器的 initializer_list 支持");

    std::cout << "所有标准容器都支持 initializer_list 构造：" << std::endl << std::endl;

    // vector
    std::vector<int> vec{1, 2, 3, 4, 5};
    std::cout << "std::vector<int> vec{1, 2, 3, 4, 5};" << std::endl;

    // string
    std::string s{'H', 'e', 'l', 'l', 'o'};
    std::cout << "std::string s{'H', 'e', 'l', 'l', 'o'}; -> " << s << std::endl;

    // map
    std::map<std::string, int> m{
        {"Alice", 95},
        {"Bob", 87}
    };
    std::cout << "std::map<string, int> m{{\"Alice\", 95}, {\"Bob\", 87}};" << std::endl;

    // 容器的 assign 方法
    std::vector<int> v2;
    v2.assign({10, 20, 30});

    std::cout << "\n--- assign 方法 ---" << std::endl;
    std::cout << "v2.assign({10, 20, 30});" << std::endl;
    std::cout << "v2: ";
    for (int v : v2) std::cout << v << " ";
    std::cout << std::endl;

    // 容器的 insert 方法
    std::vector<int> v3{1, 2};
    v3.insert(v3.end(), {3, 4, 5});

    std::cout << "\n--- insert 方法 ---" << std::endl;
    std::cout << "v3.insert(v3.end(), {3, 4, 5});" << std::endl;
    std::cout << "v3: ";
    for (int v : v3) std::cout << v << " ";
    std::cout << std::endl;
}

void demonstrateCustomClass() {
    printSeparator("自定义类支持 initializer_list");

    class MyVector {
    private:
        std::vector<int> data;

    public:
        // initializer_list 构造函数
        MyVector(std::initializer_list<int> il) : data(il) {
            std::cout << "  [initializer_list 构造函数调用, size="
                      << il.size() << "]" << std::endl;
        }

        // 也可以有其他构造函数
        MyVector(size_t n, int value = 0) : data(n, value) {
            std::cout << "  [size, value 构造函数调用: "
                      << n << ", " << value << "]" << std::endl;
        }

        void print() const {
            std::cout << "  内容: ";
            for (int v : data) std::cout << v << " ";
            std::cout << std::endl;
        }

        // 支持 initializer_list 赋值
        MyVector& operator=(std::initializer_list<int> il) {
            std::cout << "  [initializer_list 赋值运算符调用]" << std::endl;
            data.assign(il);
            return *this;
        }
    };

    std::cout << "class MyVector {" << std::endl;
    std::cout << "    MyVector(std::initializer_list<int> il);" << std::endl;
    std::cout << "    MyVector(size_t n, int value = 0);" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    std::cout << "MyVector v1{1, 2, 3, 4, 5};" << std::endl;
    MyVector v1{1, 2, 3, 4, 5};
    v1.print();

    std::cout << "\nMyVector v2(5, 10);" << std::endl;
    MyVector v2(5, 10);
    v2.print();

    std::cout << "\nv2 = {20, 30, 40};" << std::endl;
    v2 = {20, 30, 40};
    v2.print();
}

void demonstratePriorityProblem() {
    printSeparator("initializer_list 的高优先级问题");

    class Widget {
    public:
        int value;

        Widget(int v) : value(v) {
            std::cout << "  [int 构造函数: " << v << "]" << std::endl;
        }

        Widget(int v1, int v2) : value(v1 + v2) {
            std::cout << "  [int, int 构造函数: " << v1 << ", " << v2 << "]" << std::endl;
        }

        Widget(std::initializer_list<int> il) : value(0) {
            std::cout << "  [initializer_list 构造函数, size=" << il.size() << "]" << std::endl;
            for (int v : il) value += v;
        }
    };

    std::cout << "class Widget {" << std::endl;
    std::cout << "    Widget(int v);" << std::endl;
    std::cout << "    Widget(int v1, int v2);" << std::endl;
    std::cout << "    Widget(std::initializer_list<int> il);" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    std::cout << "Widget w1{10};  // 会调用哪个构造函数？" << std::endl;
    Widget w1{10};
    std::cout << "结果：调用 initializer_list 构造函数！" << std::endl;
    std::cout << "w1.value = " << w1.value << std::endl;

    std::cout << "\nWidget w2{10, 20};  // 会调用哪个构造函数？" << std::endl;
    Widget w2{10, 20};
    std::cout << "结果：仍然调用 initializer_list 构造函数！" << std::endl;
    std::cout << "w2.value = " << w2.value << std::endl;

    std::cout << "\nWidget w3(10);  // 使用 () 调用特定构造函数" << std::endl;
    Widget w3(10);
    std::cout << "w3.value = " << w3.value << std::endl;

    std::cout << "\n⚠️  重要：" << std::endl;
    std::cout << "  • {} 会优先匹配 initializer_list 构造函数" << std::endl;
    std::cout << "  • 即使其他构造函数看起来更匹配" << std::endl;
    std::cout << "  • 只有无法转换时才会考虑其他构造函数" << std::endl;
    std::cout << "  • 使用 () 可以避免 initializer_list 构造函数" << std::endl;
}

void demonstrateConversionIssues() {
    printSeparator("类型转换问题");

    class Widget {
    public:
        int value;

        Widget(std::initializer_list<int> il) : value(0) {
            std::cout << "  [int initializer_list]" << std::endl;
            for (int v : il) value += v;
        }

        Widget(std::initializer_list<double> il) : value(0) {
            std::cout << "  [double initializer_list]" << std::endl;
            for (double v : il) value += static_cast<int>(v);
        }

        Widget(int v) : value(v) {
            std::cout << "  [int 构造函数]" << std::endl;
        }
    };

    std::cout << "class Widget {" << std::endl;
    std::cout << "    Widget(std::initializer_list<int> il);" << std::endl;
    std::cout << "    Widget(std::initializer_list<double> il);" << std::endl;
    std::cout << "    Widget(int v);" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    std::cout << "Widget w1{10};  // int -> int initializer_list" << std::endl;
    Widget w1{10};

    std::cout << "\nWidget w2{3.14};  // double -> double initializer_list" << std::endl;
    Widget w2{3.14};

    // 如果没有合适的 initializer_list，才会调用其他构造函数
    class Widget2 {
    public:
        int value;

        Widget2(std::initializer_list<std::string> il) : value(0) {
            std::cout << "  [string initializer_list]" << std::endl;
        }

        Widget2(int v) : value(v) {
            std::cout << "  [int 构造函数]" << std::endl;
        }
    };

    std::cout << "\n--- 无法转换时的情况 ---" << std::endl;
    std::cout << "Widget2 w3{10};  // int 无法转换为 string" << std::endl;
    Widget2 w3{10};
    std::cout << "结果：调用 int 构造函数" << std::endl;
}

void demonstratePracticalExamples() {
    printSeparator("实际应用示例");

    // 示例 1: 可变参数求和
    auto sum = [](std::initializer_list<double> values) -> double {
        double total = 0;
        for (double v : values) total += v;
        return total;
    };

    std::cout << "--- 示例 1: 可变参数求和 ---" << std::endl;
    std::cout << "sum({1, 2, 3, 4, 5}) = " << sum({1, 2, 3, 4, 5}) << std::endl;
    std::cout << "sum({1.1, 2.2, 3.3}) = " << sum({1.1, 2.2, 3.3}) << std::endl;

    // 示例 2: 范围检查
    auto inRange = [](int value, std::initializer_list<int> validValues) -> bool {
        for (int v : validValues) {
            if (value == v) return true;
        }
        return false;
    };

    std::cout << "\n--- 示例 2: 范围检查 ---" << std::endl;
    int code = 200;
    bool valid = inRange(code, {200, 201, 202, 204});
    std::cout << "inRange(200, {200, 201, 202, 204}) = "
              << std::boolalpha << valid << std::endl;

    // 示例 3: 配置类
    class Config {
    private:
        std::vector<std::string> options;

    public:
        Config(std::initializer_list<std::string> opts) : options(opts) {}

        void print() const {
            std::cout << "配置选项: ";
            for (const auto& opt : options) std::cout << opt << " ";
            std::cout << std::endl;
        }
    };

    std::cout << "\n--- 示例 3: 配置类 ---" << std::endl;
    Config config{"verbose", "debug", "log-to-file"};
    config.print();
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 何时提供 initializer_list 构造函数：" << std::endl << std::endl;

    std::cout << "1. 容器类（存储同类型元素的集合）" << std::endl;
    std::cout << "   class MyVector {" << std::endl;
    std::cout << "       MyVector(std::initializer_list<T> il);" << std::endl;
    std::cout << "   };" << std::endl;

    std::cout << "\n2. 聚合多个相同类型值的类" << std::endl;
    std::cout << "   class Statistics {" << std::endl;
    std::cout << "       Statistics(std::initializer_list<double> data);" << std::endl;
    std::cout << "   };" << std::endl;

    std::cout << "\n3. 需要可变数量参数的场景" << std::endl;
    std::cout << "   double sum(std::initializer_list<double> values);" << std::endl;

    std::cout << "\n\n⚠️  何时不要提供 initializer_list 构造函数：" << std::endl << std::endl;

    std::cout << "1. 类不是容器，没有聚合语义" << std::endl;
    std::cout << "   - initializer_list 可能让人困惑" << std::endl;

    std::cout << "\n2. 会与其他构造函数冲突" << std::endl;
    std::cout << "   class Widget {" << std::endl;
    std::cout << "       Widget(int size, int value);  // 尺寸和值" << std::endl;
    std::cout << "       Widget(std::initializer_list<int>);  // 会抢夺调用！" << std::endl;
    std::cout << "   };" << std::endl;

    std::cout << "\n3. 参数类型不同" << std::endl;
    std::cout << "   Widget(int x, double y, std::string s);  // 用普通构造函数" << std::endl;

    std::cout << "\n\n⭐ 设计建议：" << std::endl;
    std::cout << "  • initializer_list 优先级很高，考虑是否会导致意外" << std::endl;
    std::cout << "  • 提供文档说明 {} 和 () 的区别（如 vector）" << std::endl;
    std::cout << "  • 如果有 initializer_list，确保其他构造函数仍可访问" << std::endl;
}

int main() {
    std::cout << "=== C++11: std::initializer_list 详解 ===" << std::endl;

    demonstrateWhatIs();
    demonstrateAsParameter();
    demonstrateStdContainers();
    demonstrateCustomClass();
    demonstratePriorityProblem();
    demonstrateConversionIssues();
    demonstratePracticalExamples();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. initializer_list 是轻量级代理，包装 const T[]" << std::endl;
    std::cout << "2. 所有标准容器都支持 initializer_list 构造" << std::endl;
    std::cout << "3. {} 会优先匹配 initializer_list 构造函数" << std::endl;
    std::cout << "4. 自定义容器类应提供 initializer_list 支持" << std::endl;
    std::cout << "5. 小心 initializer_list 的高优先级可能导致意外" << std::endl;
    std::cout << "6. 使用 () 可以避免 initializer_list 构造函数" << std::endl;

    return 0;
}
