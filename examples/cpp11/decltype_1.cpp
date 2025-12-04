/**
 * 示例: cpp11_decltype_1.cpp
 * 主题: decltype 类型推导
 *
 * 知识点:
 * - decltype 的基本语法和用法
 * - decltype 与 auto 的区别
 * - decltype 推导规则
 * - decltype 在模板编程中的应用
 * - 实际应用场景
 *
 * 编译运行:
 * make cpp11_decltype_1
 */

#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <typeinfo>

// 用于演示的辅助函数
void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicDecltype() {
    printSeparator("decltype 基础用法");

    std::cout << "decltype 作用：查询表达式的类型" << std::endl;
    std::cout << "语法：decltype(expression)" << std::endl;
    std::cout << std::endl;

    // 基本用法
    int x = 10;
    decltype(x) y = 20;  // y 的类型与 x 相同，即 int

    std::cout << "int x = 10;" << std::endl;
    std::cout << "decltype(x) y = 20;  // y 是 int" << std::endl;
    std::cout << "x = " << x << ", y = " << y << std::endl;

    // decltype 可以推导复杂类型
    std::vector<int> vec;
    decltype(vec) vec2;  // vec2 的类型与 vec 相同

    std::cout << "\nstd::vector<int> vec;" << std::endl;
    std::cout << "decltype(vec) vec2;  // vec2 也是 std::vector<int>" << std::endl;

    // 从函数调用推导
    auto getValue = []() -> int { return 42; };
    decltype(getValue()) result = 100;  // result 是 int

    std::cout << "\nauto getValue = []() -> int { return 42; };" << std::endl;
    std::cout << "decltype(getValue()) result = 100;  // result 是 int" << std::endl;
    std::cout << "result = " << result << std::endl;

    std::cout << "\n⭐ 关键：decltype 不会计算表达式，只推导类型" << std::endl;
}

void demonstrateDecltypeVsAuto() {
    printSeparator("decltype 与 auto 的区别");

    std::cout << "对比表：" << std::endl;
    std::cout << "┌─────────────────┬──────────┬─────────────┐" << std::endl;
    std::cout << "│    特性          │   auto   │  decltype   │" << std::endl;
    std::cout << "├─────────────────┼──────────┼─────────────┤" << std::endl;
    std::cout << "│ 保留 const       │   否     │     是      │" << std::endl;
    std::cout << "│ 保留引用         │   否     │     是      │" << std::endl;
    std::cout << "│ 需要初始化       │   是     │     否      │" << std::endl;
    std::cout << "│ 用途            │  变量声明 │ 类型查询    │" << std::endl;
    std::cout << "└─────────────────┴──────────┴─────────────┘" << std::endl;

    std::cout << "\n--- 示例 1: const 处理 ---" << std::endl << std::endl;

    const int x = 10;

    auto a = x;      // a 是 int（丢弃 const）
    decltype(x) b = x;  // b 是 const int（保留 const）

    std::cout << "const int x = 10;" << std::endl;
    std::cout << "auto a = x;         // a 是 int" << std::endl;
    std::cout << "decltype(x) b = x;  // b 是 const int" << std::endl;
    std::cout << std::endl;

    a = 20;  // OK
    // b = 20;  // 错误！b 是 const

    std::cout << "a = 20;  // OK" << std::endl;
    std::cout << "// b = 20;  // 错误！b 是 const" << std::endl;

    std::cout << "\n--- 示例 2: 引用处理 ---" << std::endl << std::endl;

    int y = 100;
    int& ref = y;

    auto c = ref;       // c 是 int（丢弃引用）
    decltype(ref) d = y;  // d 是 int&（保留引用）

    std::cout << "int y = 100;" << std::endl;
    std::cout << "int& ref = y;" << std::endl;
    std::cout << "auto c = ref;        // c 是 int" << std::endl;
    std::cout << "decltype(ref) d = y; // d 是 int&" << std::endl;
    std::cout << std::endl;

    c = 200;  // 修改 c，不影响 y
    d = 300;  // 修改 d，会修改 y

    std::cout << "c = 200;  // 修改 c，y = " << y << std::endl;
    std::cout << "d = 300;  // 修改 d，y = " << y << std::endl;

    std::cout << "\n⭐ 关键区别：decltype 完整保留类型信息，auto 会做类型退化" << std::endl;
}

void demonstrateDecltypeRules() {
    printSeparator("decltype 推导规则");

    std::cout << "规则 1: decltype(变量名) - 产生变量的声明类型" << std::endl << std::endl;

    int x = 10;
    const int& ref = x;

    decltype(x) a = 5;    // int
    decltype(ref) b = x;  // const int&

    std::cout << "int x = 10;" << std::endl;
    std::cout << "const int& ref = x;" << std::endl;
    std::cout << "decltype(x) a = 5;    // a 是 int" << std::endl;
    std::cout << "decltype(ref) b = x;  // b 是 const int&" << std::endl;

    std::cout << "\n规则 2: decltype(表达式) - 根据表达式的值类别推导" << std::endl << std::endl;

    int y = 20;

    decltype(y) c = 1;      // int（变量名）
    decltype((y)) d = y;    // int&（表达式）注意括号！

    std::cout << "int y = 20;" << std::endl;
    std::cout << "decltype(y) c = 1;    // c 是 int（变量名）" << std::endl;
    std::cout << "decltype((y)) d = y;  // d 是 int&（表达式，有括号！）" << std::endl;
    std::cout << std::endl;

    c = 100;  // 修改 c，不影响 y
    d = 200;  // 修改 d，会修改 y

    std::cout << "c = 100;  // 修改 c，y = " << y << std::endl;
    std::cout << "d = 200;  // 修改 d，y = " << y << std::endl;

    std::cout << "\n⚠️  重要：decltype(x) 和 decltype((x)) 可能完全不同！" << std::endl;
    std::cout << "    - decltype(x)   产生变量的类型" << std::endl;
    std::cout << "    - decltype((x)) 产生左值引用类型" << std::endl;

    std::cout << "\n规则 3: 表达式值类别决定类型" << std::endl << std::endl;

    int arr[5] = {1, 2, 3, 4, 5};

    decltype(arr[0]) e = arr[1];  // int&（arr[0] 是左值）
    e = 999;

    std::cout << "int arr[5] = {1, 2, 3, 4, 5};" << std::endl;
    std::cout << "decltype(arr[0]) e = arr[1];  // e 是 int&" << std::endl;
    std::cout << "e = 999;  // 修改 arr[1]" << std::endl;
    std::cout << "arr[1] = " << arr[1] << std::endl;
}

void demonstrateDecltypeWithFunctions() {
    printSeparator("decltype 与函数");

    std::cout << "--- 函数返回类型推导 ---" << std::endl << std::endl;

    auto getInt = []() -> int { return 42; };
    auto getRef = []() -> int& { static int x = 100; return x; };

    decltype(getInt()) a = 10;   // int
    decltype(getRef()) b = a;    // int&

    std::cout << "auto getInt = []() -> int { return 42; };" << std::endl;
    std::cout << "auto getRef = []() -> int& { static int x = 100; return x; };" << std::endl;
    std::cout << std::endl;

    std::cout << "decltype(getInt()) a = 10;  // a 是 int" << std::endl;
    std::cout << "decltype(getRef()) b = a;   // b 是 int&" << std::endl;
    std::cout << std::endl;

    b = 20;
    std::cout << "b = 20;  // 修改 a" << std::endl;
    std::cout << "a = " << a << std::endl;

    std::cout << "\n--- 函数类型推导 ---" << std::endl << std::endl;

    int add(int, int);  // 前置声明

    decltype(add) funcType;  // funcType 的类型是 int(int, int)
    // 但不能直接使用，需要函数指针

    decltype(add)* funcPtr = nullptr;  // int(*)(int, int)

    std::cout << "int add(int, int);  // 函数声明" << std::endl;
    std::cout << "decltype(add)* funcPtr;  // funcPtr 是函数指针" << std::endl;
    std::cout << "类型：int(*)(int, int)" << std::endl;

    std::cout << "\n提示：decltype(函数名) 产生函数类型，不是函数指针类型" << std::endl;
}

void demonstrateDecltypeInTemplates() {
    printSeparator("decltype 在模板中的应用");

    std::cout << "场景：编写泛型函数，需要推导返回类型" << std::endl << std::endl;

    // C++11 之前无法优雅地解决这个问题
    // C++11 使用尾置返回类型 + decltype

    auto add = [](auto a, auto b) -> decltype(a + b) {
        return a + b;
    };

    std::cout << "// 泛型加法函数，返回类型根据参数推导" << std::endl;
    std::cout << "auto add = [](auto a, auto b) -> decltype(a + b) {" << std::endl;
    std::cout << "    return a + b;" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    auto r1 = add(3, 4);        // int + int = int
    auto r2 = add(3.5, 4.2);    // double + double = double
    auto r3 = add(3, 4.5);      // int + double = double

    std::cout << "add(3, 4) = " << r1 << "  (int)" << std::endl;
    std::cout << "add(3.5, 4.2) = " << r2 << "  (double)" << std::endl;
    std::cout << "add(3, 4.5) = " << r3 << "  (double)" << std::endl;

    // 容器访问
    std::cout << "\n--- 容器元素类型推导 ---" << std::endl << std::endl;

    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::map<std::string, double> scores = {{"Alice", 95.5}, {"Bob", 87.3}};

    decltype(vec)::value_type vecElement = 10;  // int
    decltype(scores)::mapped_type scoreValue = 100.0;  // double

    std::cout << "std::vector<int> vec;" << std::endl;
    std::cout << "decltype(vec)::value_type element;  // int" << std::endl;
    std::cout << std::endl;

    std::cout << "std::map<std::string, double> scores;" << std::endl;
    std::cout << "decltype(scores)::mapped_type value;  // double" << std::endl;

    std::cout << "\n提示：结合容器的类型成员使用 decltype 很强大" << std::endl;
}

void demonstratePracticalExamples() {
    printSeparator("实际应用示例");

    std::cout << "--- 示例 1: 声明与某个复杂表达式相同类型的变量 ---" << std::endl << std::endl;

    std::map<std::string, std::vector<int>> data = {
        {"primes", {2, 3, 5, 7, 11}},
        {"fibonacci", {1, 1, 2, 3, 5, 8}}
    };

    // 不使用 decltype - 类型很长
    // std::map<std::string, std::vector<int>>::iterator it = data.begin();

    // 使用 decltype - 更清晰
    decltype(data.begin()) it = data.begin();

    std::cout << "std::map<std::string, std::vector<int>> data;" << std::endl;
    std::cout << std::endl;
    std::cout << "// 传统方式（类型很长）：" << std::endl;
    std::cout << "std::map<std::string, std::vector<int>>::iterator it;" << std::endl;
    std::cout << std::endl;
    std::cout << "// 使用 decltype：" << std::endl;
    std::cout << "decltype(data.begin()) it = data.begin();" << std::endl;
    std::cout << std::endl;
    std::cout << "// 或者直接用 auto（更简单）：" << std::endl;
    std::cout << "auto it = data.begin();" << std::endl;

    std::cout << "\n--- 示例 2: 保持类型完整性 ---" << std::endl << std::endl;

    const std::vector<int> constVec = {1, 2, 3};

    auto a = constVec;         // a 是 std::vector<int>（丢失 const）
    decltype(constVec) b = constVec;  // b 是 const std::vector<int>

    std::cout << "const std::vector<int> constVec = {1, 2, 3};" << std::endl;
    std::cout << std::endl;
    std::cout << "auto a = constVec;            // a 是 vector<int>" << std::endl;
    std::cout << "decltype(constVec) b = constVec;  // b 是 const vector<int>" << std::endl;
    std::cout << std::endl;

    a.push_back(4);  // OK
    // b.push_back(4);  // 错误！b 是 const

    std::cout << "a.push_back(4);  // OK" << std::endl;
    std::cout << "// b.push_back(4);  // 错误！b 是 const" << std::endl;

    std::cout << "\n--- 示例 3: 在模板中传递精确类型 ---" << std::endl << std::endl;

    std::cout << "template<typename Container>" << std::endl;
    std::cout << "void process(Container& c) {" << std::endl;
    std::cout << "    // 声明与容器元素类型相同的变量" << std::endl;
    std::cout << "    decltype(c[0]) element = c[0];  // 保持引用！" << std::endl;
    std::cout << "    // ..." << std::endl;
    std::cout << "}" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 何时使用 decltype：" << std::endl << std::endl;

    std::cout << "1. 需要保持完整类型信息（const、引用等）" << std::endl;
    std::cout << "   decltype(x) y = x;  // 保留 x 的所有类型特性" << std::endl;

    std::cout << "\n2. 推导复杂表达式的类型" << std::endl;
    std::cout << "   decltype(container[0] + func()) result;" << std::endl;

    std::cout << "\n3. 模板编程中推导返回类型" << std::endl;
    std::cout << "   template<typename T, typename U>" << std::endl;
    std::cout << "   auto add(T a, U b) -> decltype(a + b);" << std::endl;

    std::cout << "\n4. 声明与已有变量完全相同类型的变量" << std::endl;
    std::cout << "   decltype(complexVariable) anotherOne;" << std::endl;

    std::cout << "\n\n❌ 何时不用 decltype：" << std::endl << std::endl;

    std::cout << "1. 简单的变量声明（用 auto）" << std::endl;
    std::cout << "   auto x = getValue();  // 比 decltype(getValue()) x 简单" << std::endl;

    std::cout << "\n2. 不需要保留 const/引用时（用 auto）" << std::endl;
    std::cout << "   auto copy = original;  // 通常这样就够了" << std::endl;

    std::cout << "\n\n⭐ 记忆要点：" << std::endl;
    std::cout << "  • auto   用于类型推导，会做类型退化" << std::endl;
    std::cout << "  • decltype 用于类型查询，保持完整类型" << std::endl;
    std::cout << "  • C++14 有 decltype(auto)，兼具两者优点" << std::endl;
}

void demonstrateCommonPitfalls() {
    printSeparator("常见陷阱");

    std::cout << "陷阱 1: decltype(x) 和 decltype((x)) 的区别" << std::endl << std::endl;

    int x = 10;
    decltype(x) a = 5;    // int
    decltype((x)) b = x;  // int&（注意括号！）

    std::cout << "int x = 10;" << std::endl;
    std::cout << "decltype(x) a = 5;    // a 是 int" << std::endl;
    std::cout << "decltype((x)) b = x;  // b 是 int&（有括号！）" << std::endl;
    std::cout << std::endl;
    std::cout << "⚠️  多加一层括号，结果完全不同！" << std::endl;

    std::cout << "\n陷阱 2: 以为 decltype 会计算表达式" << std::endl << std::endl;

    int y = 5;
    decltype(y++) z = 1;  // z 是 int，但 y++ 不会执行！

    std::cout << "int y = 5;" << std::endl;
    std::cout << "decltype(y++) z = 1;  // decltype 只推导类型，不计算" << std::endl;
    std::cout << "y = " << y << " (y 仍然是 5)" << std::endl;
    std::cout << std::endl;
    std::cout << "⚠️  decltype 只分析类型，不执行表达式！" << std::endl;

    std::cout << "\n陷阱 3: 函数名和函数调用的区别" << std::endl << std::endl;

    auto func = []() -> int { return 42; };

    // decltype(func) 是 lambda 类型
    // decltype(func()) 是 int

    std::cout << "auto func = []() -> int { return 42; };" << std::endl;
    std::cout << "decltype(func)   // lambda 类型（不常用）" << std::endl;
    std::cout << "decltype(func()) // int（函数返回类型）" << std::endl;
}

int main() {
    std::cout << "=== C++11: decltype 类型推导 ===" << std::endl;

    demonstrateBasicDecltype();
    demonstrateDecltypeVsAuto();
    demonstrateDecltypeRules();
    demonstrateDecltypeWithFunctions();
    demonstrateDecltypeInTemplates();
    demonstratePracticalExamples();
    demonstrateBestPractices();
    demonstrateCommonPitfalls();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. decltype 查询表达式类型，不计算表达式" << std::endl;
    std::cout << "2. decltype 保留完整类型信息（const、引用等）" << std::endl;
    std::cout << "3. decltype(变量) 和 decltype((变量)) 结果可能不同" << std::endl;
    std::cout << "4. 在模板编程中配合尾置返回类型使用" << std::endl;
    std::cout << "5. auto 简化，decltype 精确" << std::endl;

    return 0;
}
