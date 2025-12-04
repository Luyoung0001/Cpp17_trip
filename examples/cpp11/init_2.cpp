/**
 * 示例: cpp11_init_2.cpp
 * 主题: 统一初始化语法
 *
 * 知识点:
 * - 统一初始化的完整语法
 * - 值初始化与默认初始化
 * - 聚合类型的初始化
 * - 初始化顺序与规则
 * - 陷阱与特殊情况
 *
 * 编译运行:
 * make cpp11_init_2
 */

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <array>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateUniformSyntax() {
    printSeparator("统一初始化的完整语法");

    std::cout << "C++11 的花括号初始化可用于任何场景：" << std::endl << std::endl;

    // 1. 变量定义
    int a{10};
    std::string s{"Hello"};

    std::cout << "1. 变量定义：" << std::endl;
    std::cout << "   int a{10};" << std::endl;
    std::cout << "   std::string s{\"Hello\"};" << std::endl;

    // 2. new 表达式
    int* p = new int{20};
    std::vector<int>* pVec = new std::vector<int>{1, 2, 3};

    std::cout << "\n2. new 表达式：" << std::endl;
    std::cout << "   int* p = new int{20};" << std::endl;
    std::cout << "   std::vector<int>* pv = new std::vector<int>{1, 2, 3};" << std::endl;
    std::cout << "   *p = " << *p << std::endl;

    // 3. 构造函数初始化列表
    struct MyClass {
        int x;
        std::string name;
        MyClass() : x{42}, name{"Default"} {}
    };

    std::cout << "\n3. 构造函数初始化列表：" << std::endl;
    std::cout << "   MyClass() : x{42}, name{\"Default\"} {}" << std::endl;

    // 4. 返回语句
    auto getVec = []() -> std::vector<int> {
        return {1, 2, 3};
    };

    std::cout << "\n4. 返回语句：" << std::endl;
    std::cout << "   return {1, 2, 3};" << std::endl;

    // 5. 函数参数
    auto print = [](std::vector<int> vec) {
        for (int v : vec) std::cout << v << " ";
    };

    std::cout << "\n5. 函数参数：" << std::endl;
    std::cout << "   func({1, 2, 3});" << std::endl;
    std::cout << "   输出: ";
    print({1, 2, 3});
    std::cout << std::endl;

    // 6. 下标运算
    std::map<std::string, int> m;
    m[{"key"}] = 100;

    std::cout << "\n6. 下标运算（map）：" << std::endl;
    std::cout << "   m[{\"key\"}] = 100;" << std::endl;

    // 清理
    delete p;
    delete pVec;
}

void demonstrateValueVsDefault() {
    printSeparator("值初始化 vs 默认初始化");

    std::cout << "空的花括号 {} 表示值初始化：" << std::endl << std::endl;

    // 基本类型的值初始化（初始化为 0）
    int a{};           // 0
    double b{};        // 0.0
    bool c{};          // false
    int* p{};          // nullptr

    std::cout << "--- 基本类型值初始化（= 0/false/nullptr）---" << std::endl;
    std::cout << "int a{};      -> " << a << std::endl;
    std::cout << "double b{};   -> " << b << std::endl;
    std::cout << "bool c{};     -> " << std::boolalpha << c << std::endl;
    std::cout << "int* p{};     -> " << (p == nullptr ? "nullptr" : "not null") << std::endl;

    // 对比：默认初始化（不确定值）
    int x;  // 局部变量，未定义值

    std::cout << "\n--- 对比：默认初始化（不确定值）---" << std::endl;
    std::cout << "int x;        -> 未定义值（危险！）" << std::endl;
    std::cout << "// 读取未初始化变量是未定义行为" << std::endl;

    // 数组的值初始化
    int arr1[5]{};     // 全部为 0
    int arr2[5];       // 全部为未定义值

    std::cout << "\n--- 数组 ---" << std::endl;
    std::cout << "int arr1[5]{};  -> 全部为 0" << std::endl;
    std::cout << "arr1: ";
    for (int v : arr1) std::cout << v << " ";
    std::cout << std::endl;

    // 类类型
    struct Point {
        int x, y;
        void print() const {
            std::cout << "(" << x << ", " << y << ")" << std::endl;
        }
    };

    Point p1{};    // x=0, y=0
    // Point p2;   // x=?, y=?

    std::cout << "\n--- 聚合类型 ---" << std::endl;
    std::cout << "Point p1{}; -> ";
    p1.print();

    std::cout << "\n⭐ 建议：始终初始化变量，使用 {} 可以确保值初始化" << std::endl;
}

void demonstrateAggregateInit() {
    printSeparator("聚合类型的初始化");

    std::cout << "聚合类型可以使用花括号按成员顺序初始化" << std::endl << std::endl;

    // 1. 简单结构体
    struct Point {
        int x;
        int y;
    };

    Point p1{10, 20};
    Point p2{5};       // y = 0（值初始化）
    Point p3{};        // x = 0, y = 0

    std::cout << "--- 简单结构体 ---" << std::endl;
    std::cout << "struct Point { int x; int y; };" << std::endl << std::endl;

    std::cout << "Point p1{10, 20}; -> (" << p1.x << ", " << p1.y << ")" << std::endl;
    std::cout << "Point p2{5};      -> (" << p2.x << ", " << p2.y << ")  // y 值初始化为 0" << std::endl;
    std::cout << "Point p3{};       -> (" << p3.x << ", " << p3.y << ")  // 全部值初始化" << std::endl;

    // 2. 嵌套结构体
    struct Rect {
        Point topLeft;
        Point bottomRight;
    };

    Rect r1{{0, 0}, {100, 200}};
    Rect r2{{10, 20}};  // bottomRight = {0, 0}

    std::cout << "\n--- 嵌套结构体 ---" << std::endl;
    std::cout << "struct Rect { Point topLeft; Point bottomRight; };" << std::endl << std::endl;

    std::cout << "Rect r1{{0, 0}, {100, 200}};" << std::endl;
    std::cout << "  topLeft = (" << r1.topLeft.x << ", " << r1.topLeft.y << ")" << std::endl;
    std::cout << "  bottomRight = (" << r1.bottomRight.x << ", " << r1.bottomRight.y << ")" << std::endl;

    std::cout << "\nRect r2{{10, 20}};  // bottomRight 值初始化" << std::endl;
    std::cout << "  topLeft = (" << r2.topLeft.x << ", " << r2.topLeft.y << ")" << std::endl;
    std::cout << "  bottomRight = (" << r2.bottomRight.x << ", " << r2.bottomRight.y << ")" << std::endl;

    // 3. 数组
    int arr1[5]{1, 2, 3, 4, 5};
    int arr2[5]{1, 2};  // 后面元素为 0
    std::array<int, 5> arr3{1, 2, 3, 4, 5};

    std::cout << "\n--- 数组 ---" << std::endl;
    std::cout << "int arr1[5]{1, 2, 3, 4, 5}; -> ";
    for (int v : arr1) std::cout << v << " ";
    std::cout << std::endl;

    std::cout << "int arr2[5]{1, 2};          -> ";
    for (int v : arr2) std::cout << v << " ";
    std::cout << std::endl;

    // 4. 什么是聚合类型
    std::cout << "\n--- 什么是聚合类型（C++11）---" << std::endl;
    std::cout << "满足以下条件的类/结构体/数组：" << std::endl;
    std::cout << "  • 没有私有或保护的非静态成员" << std::endl;
    std::cout << "  • 没有用户定义的构造函数" << std::endl;
    std::cout << "  • 没有基类" << std::endl;
    std::cout << "  • 没有虚函数" << std::endl;
}

void demonstrateConstructorSelection() {
    printSeparator("构造函数选择规则");

    std::cout << "花括号初始化选择构造函数有特殊规则" << std::endl << std::endl;

    // 测试类
    struct Widget {
        int value;
        std::string name;

        Widget() : value(0), name("default") {
            std::cout << "  [默认构造函数]" << std::endl;
        }

        Widget(int v) : value(v), name("int") {
            std::cout << "  [int 构造函数: " << v << "]" << std::endl;
        }

        Widget(int v, const std::string& n) : value(v), name(n) {
            std::cout << "  [int, string 构造函数: " << v << ", " << n << "]" << std::endl;
        }

        Widget(std::initializer_list<int> il) : value(0), name("init_list") {
            std::cout << "  [initializer_list 构造函数, size=" << il.size() << "]" << std::endl;
            for (int v : il) value += v;
        }
    };

    std::cout << "--- 有 initializer_list 构造函数时 ---" << std::endl << std::endl;

    std::cout << "Widget w1{};  // 默认构造函数" << std::endl;
    Widget w1{};

    std::cout << "\nWidget w2{10};  // 优先 initializer_list，不是 int 构造函数！" << std::endl;
    Widget w2{10};

    std::cout << "\nWidget w3{10, 20};  // initializer_list" << std::endl;
    Widget w3{10, 20};

    std::cout << "\nWidget w4(10);  // 使用 () 调用 int 构造函数" << std::endl;
    Widget w4(10);

    std::cout << "\n⚠️  重要：如果类有 initializer_list 构造函数，" << std::endl;
    std::cout << "    {} 会优先匹配它，即使其他构造函数更匹配！" << std::endl;
}

void demonstrateVectorSpecialCase() {
    printSeparator("vector 的 {} 和 () 区别");

    std::cout << "std::vector 是一个典型例子：" << std::endl << std::endl;

    // 使用 ()
    std::vector<int> v1(5);      // 5 个元素，值为 0
    std::vector<int> v2(5, 10);  // 5 个元素，值为 10

    // 使用 {}
    std::vector<int> v3{5};      // 1 个元素，值为 5
    std::vector<int> v4{5, 10};  // 2 个元素：5 和 10

    std::cout << "vector<int> v1(5);      // 5 个元素，值为 0" << std::endl;
    std::cout << "  size = " << v1.size() << ", 内容: ";
    for (int v : v1) std::cout << v << " ";
    std::cout << std::endl;

    std::cout << "\nvector<int> v2(5, 10);  // 5 个元素，值为 10" << std::endl;
    std::cout << "  size = " << v2.size() << ", 内容: ";
    for (int v : v2) std::cout << v << " ";
    std::cout << std::endl;

    std::cout << "\nvector<int> v3{5};      // 1 个元素，值为 5" << std::endl;
    std::cout << "  size = " << v3.size() << ", 内容: ";
    for (int v : v3) std::cout << v << " ";
    std::cout << std::endl;

    std::cout << "\nvector<int> v4{5, 10};  // 2 个元素：5 和 10" << std::endl;
    std::cout << "  size = " << v4.size() << ", 内容: ";
    for (int v : v4) std::cout << v << " ";
    std::cout << std::endl;

    std::cout << "\n⚠️  这个区别非常重要！" << std::endl;
    std::cout << "  {} 调用 initializer_list 构造函数" << std::endl;
    std::cout << "  () 调用 size/value 构造函数" << std::endl;
}

void demonstrateMapInitialization() {
    printSeparator("map 的花括号初始化");

    std::cout << "std::map 使用嵌套花括号初始化：" << std::endl << std::endl;

    std::map<std::string, int> m1{
        {"Alice", 95},
        {"Bob", 87},
        {"Charlie", 92}
    };

    std::cout << "std::map<std::string, int> m1{" << std::endl;
    std::cout << "    {\"Alice\", 95}," << std::endl;
    std::cout << "    {\"Bob\", 87}," << std::endl;
    std::cout << "    {\"Charlie\", 92}" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    std::cout << "m1 内容：" << std::endl;
    for (const auto& pair : m1) {
        std::cout << "  " << pair.first << ": " << pair.second << std::endl;
    }

    // 嵌套 map
    std::map<std::string, std::vector<int>> m2{
        {"primes", {2, 3, 5, 7, 11}},
        {"fibonacci", {1, 1, 2, 3, 5, 8}}
    };

    std::cout << "\n--- 嵌套容器 ---" << std::endl;
    std::cout << "std::map<std::string, std::vector<int>> m2{" << std::endl;
    std::cout << "    {\"primes\", {2, 3, 5, 7, 11}}," << std::endl;
    std::cout << "    {\"fibonacci\", {1, 1, 2, 3, 5, 8}}" << std::endl;
    std::cout << "};" << std::endl;

    for (const auto& pair : m2) {
        std::cout << "\n" << pair.first << ": ";
        for (int v : pair.second) std::cout << v << " ";
    }
    std::cout << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 使用 {} 的场景：" << std::endl << std::endl;

    std::cout << "1. 聚合类型初始化（结构体、数组）" << std::endl;
    std::cout << "   Point p{10, 20};" << std::endl;
    std::cout << "   int arr[]{1, 2, 3};" << std::endl;

    std::cout << "\n2. 初始化列表语义（容器元素）" << std::endl;
    std::cout << "   vector<int> v{1, 2, 3, 4, 5};" << std::endl;
    std::cout << "   map<string, int> m{{\"a\", 1}, {\"b\", 2}};" << std::endl;

    std::cout << "\n3. 避免窄化转换" << std::endl;
    std::cout << "   int x{static_cast<int>(3.14)};  // 明确意图" << std::endl;

    std::cout << "\n4. 值初始化" << std::endl;
    std::cout << "   int x{};  // 明确初始化为 0" << std::endl;

    std::cout << "\n\n⚠️  使用 () 的场景：" << std::endl << std::endl;

    std::cout << "1. 调用特定构造函数（避免 initializer_list）" << std::endl;
    std::cout << "   vector<int> v(10);  // 10 个元素" << std::endl;
    std::cout << "   string s(5, 'A');   // \"AAAAA\"" << std::endl;

    std::cout << "\n2. make_unique/make_shared" << std::endl;
    std::cout << "   auto p = make_unique<Widget>(10);  // 调用 Widget(int)" << std::endl;

    std::cout << "\n\n⭐ 通用建议：" << std::endl;
    std::cout << "  • 默认使用 {} 进行初始化" << std::endl;
    std::cout << "  • 当需要调用特定构造函数时使用 ()" << std::endl;
    std::cout << "  • 了解你使用的类有哪些构造函数" << std::endl;
}

int main() {
    std::cout << "=== C++11: 统一初始化语法 ===" << std::endl;

    demonstrateUniformSyntax();
    demonstrateValueVsDefault();
    demonstrateAggregateInit();
    demonstrateConstructorSelection();
    demonstrateVectorSpecialCase();
    demonstrateMapInitialization();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. {} 可用于所有初始化场景" << std::endl;
    std::cout << "2. {} 表示值初始化，所有成员/元素初始化为 0/false/nullptr" << std::endl;
    std::cout << "3. 聚合类型按成员顺序初始化，缺少的成员值初始化" << std::endl;
    std::cout << "4. initializer_list 构造函数优先级最高" << std::endl;
    std::cout << "5. vector{n} 和 vector(n) 完全不同！" << std::endl;
    std::cout << "6. 默认用 {}，需要特定构造函数时用 ()" << std::endl;

    return 0;
}
