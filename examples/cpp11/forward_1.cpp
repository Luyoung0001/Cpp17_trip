/**
 * 示例: cpp11_forward_1.cpp
 * 主题: std::forward 基础
 *
 * 知识点:
 * - 什么是完美转发
 * - std::forward 的作用
 * - std::forward vs std::move
 * - 保持值类别
 * - 基本使用场景
 *
 * 编译运行:
 * make cpp11_forward_1
 */

#include <iostream>
#include <string>
#include <utility>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateForwardingProblem() {
    printSeparator("转发问题");

    std::cout << "场景：编写一个包装函数，转发参数给另一个函数" << std::endl << std::endl;

    std::cout << "--- 问题展示 ---" << std::endl << std::endl;

    std::cout << "void process(int& x)  { cout << \"左值引用\" << endl; }" << std::endl;
    std::cout << "void process(int&& x) { cout << \"右值引用\" << endl; }" << std::endl;
    std::cout << std::endl;

    std::cout << "// 尝试写一个包装函数" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void wrapper(T&& param) {" << std::endl;
    std::cout << "    process(param);  // ❌ param 总是左值！" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    std::cout << "问题：" << std::endl;
    std::cout << "  • wrapper(42); 传入右值" << std::endl;
    std::cout << "  • 但 param 作为变量名是左值" << std::endl;
    std::cout << "  • process(param) 调用左值版本" << std::endl;
    std::cout << "  • 丢失了原始的值类别信息！" << std::endl;

    std::cout << "\n--- 根本原因 ---" << std::endl << std::endl;

    std::cout << "⚠️ 关键理解：" << std::endl;
    std::cout << "  • int&& rref = 42;  // rref 绑定到右值 42" << std::endl;
    std::cout << "  • 但 rref 本身是一个左值（有名字，有地址）" << std::endl;
    std::cout << "  • 传递 rref 时，传递的是左值" << std::endl;

    std::cout << "\n这就是 \"转发问题\"：" << std::endl;
    std::cout << "  如何保持参数原始的值类别？" << std::endl;
}

void demonstrateStdForward() {
    printSeparator("std::forward 介绍");

    std::cout << "std::forward 的作用：" << std::endl << std::endl;

    std::cout << "定义：" << std::endl;
    std::cout << "  • 条件性地转换为右值引用" << std::endl;
    std::cout << "  • 保持参数原始的值类别" << std::endl;
    std::cout << "  • 只在万能引用中使用" << std::endl;

    std::cout << "\n--- 简化实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "T&& forward(remove_reference_t<T>& t) noexcept {" << std::endl;
    std::cout << "    return static_cast<T&&>(t);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 工作原理 ---" << std::endl << std::endl;

    std::cout << "情况 1：传入左值 int x" << std::endl;
    std::cout << "  • T 推导为 int&" << std::endl;
    std::cout << "  • forward<int&>(param)" << std::endl;
    std::cout << "  • 返回 int& && → int& (引用折叠)" << std::endl;
    std::cout << "  • 结果：左值引用" << std::endl;

    std::cout << "\n情况 2：传入右值 42" << std::endl;
    std::cout << "  • T 推导为 int" << std::endl;
    std::cout << "  • forward<int>(param)" << std::endl;
    std::cout << "  • 返回 int&&" << std::endl;
    std::cout << "  • 结果：右值引用" << std::endl;

    std::cout << "\n⭐ 关键：forward 根据 T 的类型决定返回左值还是右值" << std::endl;
}

// 目标函数
void process(int& x) {
    std::cout << "  process(int&) - 左值引用，值: " << x << std::endl;
}

void process(int&& x) {
    std::cout << "  process(int&&) - 右值引用，值: " << x << std::endl;
}

// 不完美的包装
template<typename T>
void badWrapper(T&& param) {
    std::cout << "  badWrapper 调用 process(param):" << std::endl;
    process(param);  // param 总是左值
}

// 完美转发的包装
template<typename T>
void goodWrapper(T&& param) {
    std::cout << "  goodWrapper 调用 process(std::forward<T>(param)):" << std::endl;
    process(std::forward<T>(param));  // 保持值类别
}

void demonstrateComparison() {
    printSeparator("对比演示");

    std::cout << "--- 不完美的转发 ---" << std::endl << std::endl;

    int x = 42;
    std::cout << "int x = 42;" << std::endl;
    std::cout << std::endl;

    std::cout << "badWrapper(x);  // 传左值" << std::endl;
    badWrapper(x);

    std::cout << "\nbadWrapper(100);  // 传右值" << std::endl;
    badWrapper(100);

    std::cout << "\n⚠️  问题：两次都调用了左值版本！" << std::endl;

    std::cout << "\n--- 完美转发 ---" << std::endl << std::endl;

    std::cout << "goodWrapper(x);  // 传左值" << std::endl;
    goodWrapper(x);

    std::cout << "\ngoodWrapper(100);  // 传右值" << std::endl;
    goodWrapper(100);

    std::cout << "\n✅ 正确：值类别被完美保持！" << std::endl;
}

void demonstrateForwardVsMove() {
    printSeparator("std::forward vs std::move");

    std::cout << "std::move：" << std::endl;
    std::cout << "  • 无条件转换为右值引用" << std::endl;
    std::cout << "  • 总是返回 T&&" << std::endl;
    std::cout << "  • 用于显式转移所有权" << std::endl;

    std::cout << "\nstd::forward<T>：" << std::endl;
    std::cout << "  • 条件性转换" << std::endl;
    std::cout << "  • 根据 T 决定返回 T& 或 T&&" << std::endl;
    std::cout << "  • 用于完美转发" << std::endl;

    std::cout << "\n--- 使用场景 ---" << std::endl << std::endl;

    std::cout << "使用 std::move：" << std::endl;
    std::cout << "  string s = \"Hello\";" << std::endl;
    std::cout << "  vec.push_back(std::move(s));  // 转移 s" << std::endl;

    std::cout << "\n使用 std::forward：" << std::endl;
    std::cout << "  template<typename T>" << std::endl;
    std::cout << "  void wrapper(T&& param) {" << std::endl;
    std::cout << "      process(std::forward<T>(param));  // 转发 param" << std::endl;
    std::cout << "  }" << std::endl;

    std::cout << "\n--- 代码对比 ---" << std::endl << std::endl;

    std::cout << "// move 实现" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "remove_reference_t<T>&& move(T&& t) noexcept {" << std::endl;
    std::cout << "    return static_cast<remove_reference_t<T>&&>(t);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n// forward 实现" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "T&& forward(remove_reference_t<T>& t) noexcept {" << std::endl;
    std::cout << "    return static_cast<T&&>(t);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n⭐ 关键区别：" << std::endl;
    std::cout << "  • move: 返回 remove_reference_t<T>&&（总是右值引用）" << std::endl;
    std::cout << "  • forward: 返回 T&&（可能折叠为左值或右值引用）" << std::endl;
}

// 演示 const 保持
void processStr(std::string& s) {
    std::cout << "  string& - 可修改" << std::endl;
}

void processStr(const std::string& s) {
    std::cout << "  const string& - 不可修改" << std::endl;
}

void processStr(std::string&& s) {
    std::cout << "  string&& - 右值引用" << std::endl;
}

template<typename T>
void forwardStr(T&& param) {
    processStr(std::forward<T>(param));
}

void demonstrateConstPreservation() {
    printSeparator("保持 const 性质");

    std::cout << "std::forward 也保持 const 属性：" << std::endl << std::endl;

    std::string s1 = "Hello";
    const std::string s2 = "World";

    std::cout << "string s1 = \"Hello\";" << std::endl;
    std::cout << "forwardStr(s1);" << std::endl;
    forwardStr(s1);

    std::cout << "\nconst string s2 = \"World\";" << std::endl;
    std::cout << "forwardStr(s2);" << std::endl;
    forwardStr(s2);

    std::cout << "\nforwardStr(string(\"Temp\"));" << std::endl;
    forwardStr(std::string("Temp"));

    std::cout << "\n✅ const 和值类别都被完美保持！" << std::endl;
}

void demonstrateVariadicForward() {
    printSeparator("变参完美转发");

    std::cout << "完美转发配合变参模板：" << std::endl << std::endl;

    std::cout << "template<typename Func, typename... Args>" << std::endl;
    std::cout << "auto invoke(Func&& f, Args&&... args)" << std::endl;
    std::cout << "    -> decltype(f(std::forward<Args>(args)...)) {" << std::endl;
    std::cout << "    return f(std::forward<Args>(args)...);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    auto add = [](int a, int b) { return a + b; };
    auto print = [](const std::string& msg) {
        std::cout << "  消息: " << msg << std::endl;
    };

    // 简单的 invoke 实现
    auto invoke = [](auto&& f, auto&&... args) {
        return std::forward<decltype(f)>(f)(std::forward<decltype(args)>(args)...);
    };

    std::cout << "invoke(add, 1, 2) = " << invoke(add, 1, 2) << std::endl;
    std::cout << "invoke(print, \"Hello\"):" << std::endl;
    invoke(print, std::string("Hello"));

    std::cout << "\n⭐ 变参完美转发是很多库函数的基础" << std::endl;
    std::cout << "   如：make_unique, make_shared, emplace 系列" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 使用 std::forward：" << std::endl << std::endl;

    std::cout << "1. 只在万能引用 (T&&) 中使用" << std::endl;
    std::cout << "   template<typename T>" << std::endl;
    std::cout << "   void func(T&& param) {" << std::endl;
    std::cout << "       other(std::forward<T>(param));  // ✅" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n2. 必须指定模板参数 <T>" << std::endl;
    std::cout << "   std::forward<T>(param);  // ✅ 显式指定" << std::endl;
    std::cout << "   // std::forward(param);  // ❌ 不能推导" << std::endl;

    std::cout << "\n3. 只对参数最后一次使用" << std::endl;
    std::cout << "   template<typename T>" << std::endl;
    std::cout << "   void func(T&& param) {" << std::endl;
    std::cout << "       doSomething(param);  // 第一次：用左值" << std::endl;
    std::cout << "       finish(std::forward<T>(param));  // 最后：转发" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n4. 配合 auto&& 使用" << std::endl;
    std::cout << "   auto&& x = getValue();" << std::endl;
    std::cout << "   process(std::forward<decltype(x)>(x));" << std::endl;

    std::cout << "\n\n❌ 常见错误：" << std::endl << std::endl;

    std::cout << "1. 在右值引用中使用 forward（应该用 move）" << std::endl;
    std::cout << "   void func(Widget&& w) {" << std::endl;
    std::cout << "       // std::forward<Widget>(w);  // ❌ 过度复杂" << std::endl;
    std::cout << "       std::move(w);  // ✅ 使用 move" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n2. 混淆 move 和 forward" << std::endl;
    std::cout << "   • move：已知要转移所有权" << std::endl;
    std::cout << "   • forward：保持原始值类别" << std::endl;

    std::cout << "\n3. 多次转发同一参数" << std::endl;
    std::cout << "   • forward 后参数可能被移动" << std::endl;
    std::cout << "   • 之后不能再使用" << std::endl;

    std::cout << "\n\n⭐ 记住：" << std::endl;
    std::cout << "  • std::forward 只在万能引用中使用" << std::endl;
    std::cout << "  • 必须显式指定模板参数" << std::endl;
    std::cout << "  • 完美转发 = 万能引用 + std::forward" << std::endl;
}

int main() {
    std::cout << "=== C++11: std::forward 基础 ===" << std::endl;

    demonstrateForwardingProblem();
    demonstrateStdForward();
    demonstrateComparison();
    demonstrateForwardVsMove();
    demonstrateConstPreservation();
    demonstrateVariadicForward();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 完美转发解决参数值类别丢失问题" << std::endl;
    std::cout << "2. std::forward 条件性地转换值类别" << std::endl;
    std::cout << "3. 根据 T 的类型决定返回 T& 或 T&&" << std::endl;
    std::cout << "4. 只在万能引用 (T&&) 中使用" << std::endl;
    std::cout << "5. 必须显式指定模板参数 <T>" << std::endl;
    std::cout << "6. std::move 无条件转右值，forward 条件转换" << std::endl;
    std::cout << "7. 完美转发同时保持 const 属性" << std::endl;
    std::cout << "8. 常与变参模板配合使用" << std::endl;

    return 0;
}
