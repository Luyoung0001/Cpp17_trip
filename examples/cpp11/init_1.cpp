/**
 * 示例: cpp11_init_1.cpp
 * 主题: 列表初始化基础
 *
 * 知识点:
 * - C++11 之前的初始化方式
 * - 列表初始化（花括号初始化）语法
 * - 直接列表初始化 vs 复制列表初始化
 * - 各种类型的列表初始化
 * - 优点与适用场景
 *
 * 编译运行:
 * make cpp11_init_1
 */

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <array>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateOldStyles() {
    printSeparator("C++11 之前的初始化方式");

    std::cout << "C++03 及之前有多种初始化语法，不统一：" << std::endl << std::endl;

    // 1. 直接初始化
    int a1(10);
    std::cout << "1. 直接初始化: int a(10);     -> a = " << a1 << std::endl;

    // 2. 拷贝初始化
    int a2 = 20;
    std::cout << "2. 拷贝初始化: int a = 20;    -> a = " << a2 << std::endl;

    // 3. 数组聚合初始化
    int arr[] = {1, 2, 3, 4, 5};
    std::cout << "3. 数组聚合: int arr[] = {1, 2, 3, 4, 5};" << std::endl;

    // 4. 结构体聚合初始化
    struct Point { int x, y; };
    Point p = {10, 20};
    std::cout << "4. 结构体聚合: Point p = {10, 20}; -> ("
              << p.x << ", " << p.y << ")" << std::endl;

    // 5. 类成员初始化
    std::cout << "5. 类成员: 必须在构造函数初始化列表中" << std::endl;

    std::cout << "\n问题：" << std::endl;
    std::cout << "  - 语法不统一，难以记忆" << std::endl;
    std::cout << "  - 部分类型只能用特定方式初始化" << std::endl;
    std::cout << "  - 容器初始化需要多次 push_back" << std::endl;
    std::cout << "  - 无法区分构造函数调用和函数声明（Most Vexing Parse）" << std::endl;
}

void demonstrateBraceInitialization() {
    printSeparator("列表初始化（花括号初始化）");

    std::cout << "C++11 统一使用花括号 {} 初始化任何类型！" << std::endl << std::endl;

    // 1. 基本类型
    int a{10};
    double b{3.14};
    char c{'A'};

    std::cout << "--- 基本类型 ---" << std::endl;
    std::cout << "int a{10};      -> a = " << a << std::endl;
    std::cout << "double b{3.14}; -> b = " << b << std::endl;
    std::cout << "char c{'A'};    -> c = " << c << std::endl;

    // 2. 数组
    int arr[]{1, 2, 3, 4, 5};
    std::array<int, 5> stdArr{1, 2, 3, 4, 5};

    std::cout << "\n--- 数组 ---" << std::endl;
    std::cout << "int arr[]{1, 2, 3, 4, 5};" << std::endl;
    std::cout << "std::array<int, 5> stdArr{1, 2, 3, 4, 5};" << std::endl;

    // 3. 结构体
    struct Point { int x, y; };
    Point p{10, 20};

    std::cout << "\n--- 结构体 ---" << std::endl;
    std::cout << "Point p{10, 20}; -> (" << p.x << ", " << p.y << ")" << std::endl;

    // 4. 类
    std::string s{"Hello"};
    std::cout << "\n--- 类 ---" << std::endl;
    std::cout << "std::string s{\"Hello\"}; -> s = " << s << std::endl;

    // 5. 容器
    std::vector<int> vec{1, 2, 3, 4, 5};
    std::map<std::string, int> scores{{"Alice", 95}, {"Bob", 87}};

    std::cout << "\n--- 容器 ---" << std::endl;
    std::cout << "std::vector<int> vec{1, 2, 3, 4, 5};" << std::endl;
    std::cout << "std::map<std::string, int> scores{{\"Alice\", 95}, {\"Bob\", 87}};" << std::endl;

    std::cout << "\nvec: ";
    for (int v : vec) std::cout << v << " ";
    std::cout << std::endl;

    std::cout << "scores: ";
    for (const auto& pair : scores) {
        std::cout << pair.first << "=" << pair.second << " ";
    }
    std::cout << std::endl;
}

void demonstrateDirectVsCopy() {
    printSeparator("直接列表初始化 vs 复制列表初始化");

    std::cout << "两种列表初始化语法：" << std::endl << std::endl;

    // 1. 直接列表初始化
    int a{10};
    std::vector<int> vec1{1, 2, 3};

    std::cout << "1. 直接列表初始化：" << std::endl;
    std::cout << "   int a{10};              // 使用 {} 直接初始化" << std::endl;
    std::cout << "   std::vector<int> v{1, 2, 3};" << std::endl;

    // 2. 复制列表初始化
    int b = {20};
    std::vector<int> vec2 = {4, 5, 6};
    auto vec3 = std::vector<int>{7, 8, 9};

    std::cout << "\n2. 复制列表初始化：" << std::endl;
    std::cout << "   int b = {20};           // 使用 = {} 初始化" << std::endl;
    std::cout << "   std::vector<int> v = {4, 5, 6};" << std::endl;
    std::cout << "   auto v = std::vector<int>{7, 8, 9};" << std::endl;

    std::cout << "\n区别：" << std::endl;
    std::cout << "  - 对于大多数类型，两者等价" << std::endl;
    std::cout << "  - 复制列表初始化不能调用 explicit 构造函数" << std::endl;
    std::cout << "  - 直接列表初始化可以调用 explicit 构造函数" << std::endl;

    std::cout << "\n推荐：优先使用直接列表初始化 T obj{...};" << std::endl;
}

void demonstrateExplicitConstructor() {
    printSeparator("explicit 构造函数与列表初始化");

    struct Widget {
        int value;
        explicit Widget(int v) : value(v) {
            std::cout << "Widget(" << v << ") called" << std::endl;
        }
    };

    std::cout << "struct Widget {" << std::endl;
    std::cout << "    int value;" << std::endl;
    std::cout << "    explicit Widget(int v) : value(v) { }" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    // 直接列表初始化 - OK
    Widget w1{10};
    std::cout << "\nWidget w1{10};        // OK，直接列表初始化" << std::endl;
    std::cout << "w1.value = " << w1.value << std::endl;

    // 复制列表初始化 - 编译错误（因为 explicit）
    // Widget w2 = {20};  // 错误！
    std::cout << "\n// Widget w2 = {20};  // 错误！explicit 禁止复制初始化" << std::endl;

    // 普通复制初始化也不行
    // Widget w3 = 30;  // 错误！
    std::cout << "// Widget w3 = 30;    // 错误！explicit 禁止隐式转换" << std::endl;

    std::cout << "\n说明：explicit 阻止隐式类型转换，" << std::endl;
    std::cout << "      但直接列表初始化是显式的，所以允许" << std::endl;
}

void demonstrateAutoWithBraces() {
    printSeparator("auto 与列表初始化");

    std::cout << "⚠️  auto 与花括号有特殊规则（C++11/14）" << std::endl << std::endl;

    // C++11/14 中，auto + {} 推导为 initializer_list
    auto a = {1, 2, 3};  // std::initializer_list<int>

    std::cout << "auto a = {1, 2, 3};" << std::endl;
    std::cout << "// a 的类型是 std::initializer_list<int>，不是数组！" << std::endl;
    std::cout << "a.size() = " << a.size() << std::endl;

    // 单个元素也是 initializer_list（C++11/14）
    auto b = {42};  // std::initializer_list<int>

    std::cout << "\nauto b = {42};" << std::endl;
    std::cout << "// b 的类型是 std::initializer_list<int>，不是 int！" << std::endl;
    std::cout << "b.size() = " << b.size() << std::endl;

    // 直接列表初始化（C++14 后不同）
    // auto c{42};  // C++11/14: initializer_list，C++17: int

    std::cout << "\n注意：C++17 改变了 auto c{42} 的规则" << std::endl;
    std::cout << "  - C++11/14: auto c{42} -> std::initializer_list<int>" << std::endl;
    std::cout << "  - C++17:    auto c{42} -> int" << std::endl;

    std::cout << "\n⭐ 建议：" << std::endl;
    std::cout << "  - 如果需要推导具体类型，用 auto x = value;" << std::endl;
    std::cout << "  - 如果需要 initializer_list，用 auto x = {v1, v2, ...};" << std::endl;
}

void demonstrateMostVexingParse() {
    printSeparator("Most Vexing Parse 问题");

    std::cout << "C++03 的一个著名问题：" << std::endl << std::endl;

    std::cout << "Widget w();  // 这是什么？" << std::endl;
    std::cout << std::endl;
    std::cout << "答案：这是函数声明，不是变量定义！" << std::endl;
    std::cout << "声明了一个返回 Widget、无参数的函数 w" << std::endl;

    std::cout << "\n原因：C++ 解析规则倾向于解释为声明" << std::endl;

    std::cout << "\n--- C++03 解决方案 ---" << std::endl;
    std::cout << "Widget w;        // 默认构造" << std::endl;
    std::cout << "Widget w = Widget();  // 复制构造（虽然可能被优化）" << std::endl;

    std::cout << "\n--- C++11 解决方案：列表初始化 ---" << std::endl;
    std::cout << "Widget w{};      // 明确是变量定义，使用默认构造" << std::endl;
    std::cout << "Widget w{arg};   // 明确是变量定义，传入参数" << std::endl;

    struct Widget {
        int value;
        Widget() : value(0) {}
        Widget(int v) : value(v) {}
    };

    Widget w1{};      // 默认构造
    Widget w2{42};    // 带参数构造

    std::cout << "\n实际演示：" << std::endl;
    std::cout << "Widget w1{};   -> value = " << w1.value << std::endl;
    std::cout << "Widget w2{42}; -> value = " << w2.value << std::endl;

    std::cout << "\n✅ 列表初始化永远不会被解析为函数声明！" << std::endl;
}

void demonstrateFunctionReturns() {
    printSeparator("函数返回值的列表初始化");

    struct Point {
        int x, y;
    };

    auto getPoint = []() -> Point {
        return {10, 20};  // 直接返回列表初始化
    };

    auto getVector = []() -> std::vector<int> {
        return {1, 2, 3, 4, 5};  // 直接返回列表
    };

    std::cout << "--- 返回聚合类型 ---" << std::endl;
    std::cout << "Point getPoint() {" << std::endl;
    std::cout << "    return {10, 20};  // 直接返回列表" << std::endl;
    std::cout << "}" << std::endl;

    Point p = getPoint();
    std::cout << "\nPoint p = getPoint();" << std::endl;
    std::cout << "p = (" << p.x << ", " << p.y << ")" << std::endl;

    std::cout << "\n--- 返回容器 ---" << std::endl;
    std::cout << "std::vector<int> getVector() {" << std::endl;
    std::cout << "    return {1, 2, 3, 4, 5};" << std::endl;
    std::cout << "}" << std::endl;

    auto vec = getVector();
    std::cout << "\nauto vec = getVector();" << std::endl;
    std::cout << "vec: ";
    for (int v : vec) std::cout << v << " ";
    std::cout << std::endl;

    std::cout << "\n优点：语法简洁，无需显式构造" << std::endl;
}

void demonstrateMemberInitialization() {
    printSeparator("类成员的列表初始化");

    struct MyClass {
        int a = 10;           // 默认成员初始化器
        double b{3.14};       // 也可以用花括号
        std::string s{"Hello"};
        std::vector<int> vec{1, 2, 3};

        void print() const {
            std::cout << "a = " << a << std::endl;
            std::cout << "b = " << b << std::endl;
            std::cout << "s = " << s << std::endl;
            std::cout << "vec = ";
            for (int v : vec) std::cout << v << " ";
            std::cout << std::endl;
        }
    };

    std::cout << "struct MyClass {" << std::endl;
    std::cout << "    int a = 10;           // = 语法" << std::endl;
    std::cout << "    double b{3.14};       // {} 语法" << std::endl;
    std::cout << "    std::string s{\"Hello\"};" << std::endl;
    std::cout << "    std::vector<int> vec{1, 2, 3};" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    MyClass obj;
    std::cout << "MyClass obj; // 使用默认成员初始化器" << std::endl << std::endl;
    obj.print();

    std::cout << "\n优点：" << std::endl;
    std::cout << "  ✅ 成员有默认值，减少构造函数代码" << std::endl;
    std::cout << "  ✅ 可以在多个构造函数间共享初始化逻辑" << std::endl;
    std::cout << "  ✅ 类定义清晰地显示默认值" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践总结");

    std::cout << "✅ 推荐使用列表初始化：" << std::endl << std::endl;

    std::cout << "1. 容器初始化" << std::endl;
    std::cout << "   std::vector<int> vec{1, 2, 3, 4, 5};" << std::endl;

    std::cout << "\n2. 聚合类型（结构体、数组）" << std::endl;
    std::cout << "   Point p{10, 20};" << std::endl;
    std::cout << "   int arr[]{1, 2, 3};" << std::endl;

    std::cout << "\n3. 避免 Most Vexing Parse" << std::endl;
    std::cout << "   Widget w{};  // 而不是 Widget w();" << std::endl;

    std::cout << "\n4. 函数返回值" << std::endl;
    std::cout << "   return {value1, value2};" << std::endl;

    std::cout << "\n5. 类成员默认值" << std::endl;
    std::cout << "   int count{0};" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. 小心 auto 与 {} 的交互" << std::endl;
    std::cout << "   auto x = {1};  // 是 initializer_list，不是 int！" << std::endl;

    std::cout << "\n2. 窄化转换会被禁止（后面示例详解）" << std::endl;
    std::cout << "   int x{3.14};  // 错误！double 到 int 是窄化" << std::endl;

    std::cout << "\n3. vector 的 {} 和 () 不同" << std::endl;
    std::cout << "   vector<int> v1(10);   // 10 个元素" << std::endl;
    std::cout << "   vector<int> v2{10};   // 1 个元素，值为 10" << std::endl;
}

int main() {
    std::cout << "=== C++11: 列表初始化基础 ===" << std::endl;

    demonstrateOldStyles();
    demonstrateBraceInitialization();
    demonstrateDirectVsCopy();
    demonstrateExplicitConstructor();
    demonstrateAutoWithBraces();
    demonstrateMostVexingParse();
    demonstrateFunctionReturns();
    demonstrateMemberInitialization();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 列表初始化使用 {} 可以初始化任何类型" << std::endl;
    std::cout << "2. 分直接列表初始化 T{...} 和复制列表初始化 T = {...}" << std::endl;
    std::cout << "3. explicit 构造函数只能用直接列表初始化调用" << std::endl;
    std::cout << "4. auto + {} 推导为 initializer_list（C++11/14）" << std::endl;
    std::cout << "5. 列表初始化解决 Most Vexing Parse 问题" << std::endl;
    std::cout << "6. 可用于函数返回值和类成员默认值" << std::endl;

    return 0;
}
