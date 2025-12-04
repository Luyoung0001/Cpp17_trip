/**
 * 示例: cpp11_move_5.cpp
 * 主题: 万能引用与引用折叠
 *
 * 知识点:
 * - 万能引用（Universal Reference / Forwarding Reference）
 * - T&& 在模板中的特殊含义
 * - 引用折叠规则（Reference Collapsing）
 * - 万能引用 vs 右值引用的区别
 * - 类型推导与引用折叠的交互
 * - 实际应用场景
 *
 * 编译运行:
 * make cpp11_move_5
 */

#include <iostream>
#include <string>
#include <vector>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateUniversalReference() {
    printSeparator("万能引用基础");

    std::cout << "什么是万能引用？" << std::endl << std::endl;

    std::cout << "定义：" << std::endl;
    std::cout << "  • 形式：T&&（其中 T 是类型参数）" << std::endl;
    std::cout << "  • 出现在类型推导的上下文中" << std::endl;
    std::cout << "  • 可以绑定到任何值类别" << std::endl;
    std::cout << "  • 左值 → 推导为左值引用" << std::endl;
    std::cout << "  • 右值 → 推导为右值引用" << std::endl;

    std::cout << "\n--- 两种 && 的区别 ---" << std::endl << std::endl;

    std::cout << "1. 右值引用（固定类型）：" << std::endl;
    std::cout << "   void func(Widget&& w);  // 只能绑定到右值" << std::endl;

    std::cout << "\n2. 万能引用（类型推导）：" << std::endl;
    std::cout << "   template<typename T>" << std::endl;
    std::cout << "   void func(T&& param);  // 可以绑定到任何值" << std::endl;

    std::cout << "\n关键区别：" << std::endl;
    std::cout << "  • 右值引用：类型固定，只接受右值" << std::endl;
    std::cout << "  • 万能引用：类型推导，接受左值和右值" << std::endl;

    std::cout << "\n--- 万能引用必须满足的条件 ---" << std::endl << std::endl;

    std::cout << "✅ 必须有类型推导：" << std::endl;
    std::cout << "   template<typename T>" << std::endl;
    std::cout << "   void func(T&& param);  // ✅ 万能引用" << std::endl;

    std::cout << "\n   auto&& var = expr;  // ✅ 万能引用" << std::endl;

    std::cout << "\n❌ 没有类型推导：" << std::endl;
    std::cout << "   void func(Widget&& w);  // ❌ 右值引用" << std::endl;

    std::cout << "\n   template<typename T>" << std::endl;
    std::cout << "   class MyClass {" << std::endl;
    std::cout << "       void func(T&& param);  // ❌ 右值引用（T已知）" << std::endl;
    std::cout << "   };" << std::endl;

    std::cout << "\n⭐ 关键：必须是 T&& 的形式，且 T 正在被推导" << std::endl;
}

// 演示函数
template<typename T>
void inspectType(T&& param) {
    std::cout << "  参数类型: ";

    if (std::is_lvalue_reference<T>::value) {
        std::cout << "左值引用 (T = " << typeid(T).name() << ")" << std::endl;
    } else if (std::is_rvalue_reference<T>::value) {
        std::cout << "右值引用 (T = " << typeid(T).name() << ")" << std::endl;
    } else {
        std::cout << "值类型 (T = " << typeid(T).name() << ")" << std::endl;
    }

    std::cout << "  decltype(param): ";
    using ParamType = decltype(param);
    if (std::is_lvalue_reference<ParamType>::value) {
        std::cout << "左值引用" << std::endl;
    } else if (std::is_rvalue_reference<ParamType>::value) {
        std::cout << "右值引用" << std::endl;
    } else {
        std::cout << "值类型" << std::endl;
    }
}

void demonstrateTypeDeduction() {
    printSeparator("万能引用的类型推导");

    std::cout << "万能引用根据传入参数推导类型：" << std::endl << std::endl;

    std::cout << "--- 传入左值 ---" << std::endl << std::endl;

    int x = 42;
    std::cout << "int x = 42;" << std::endl;
    std::cout << "inspectType(x);  // 传左值" << std::endl;
    inspectType(x);
    std::cout << "结果：T 推导为 int&" << std::endl;
    std::cout << "      param 类型是 int& && → int& (折叠)" << std::endl;

    std::cout << "\n--- 传入右值 ---" << std::endl << std::endl;

    std::cout << "inspectType(42);  // 传右值" << std::endl;
    inspectType(42);
    std::cout << "结果：T 推导为 int" << std::endl;
    std::cout << "      param 类型是 int&&" << std::endl;

    std::cout << "\n--- 传入 const 左值 ---" << std::endl << std::endl;

    const int cx = 100;
    std::cout << "const int cx = 100;" << std::endl;
    std::cout << "inspectType(cx);  // 传 const 左值" << std::endl;
    inspectType(cx);
    std::cout << "结果：T 推导为 const int&" << std::endl;
    std::cout << "      param 类型是 const int&" << std::endl;

    std::cout << "\n--- 传入 std::move ---" << std::endl << std::endl;

    std::cout << "inspectType(std::move(x));  // 显式转右值" << std::endl;
    inspectType(std::move(x));
    std::cout << "结果：T 推导为 int" << std::endl;
    std::cout << "      param 类型是 int&&" << std::endl;
}

void demonstrateReferenceCollapsing() {
    printSeparator("引用折叠规则");

    std::cout << "C++11 的引用折叠规则：" << std::endl << std::endl;

    std::cout << "当出现 \\\"引用的引用\\\" 时，按以下规则折叠：" << std::endl << std::endl;

    std::cout << "┌─────────┬─────────┬────────┐" << std::endl;
    std::cout << "│  T 类型 │  && 组合│  结果  │" << std::endl;
    std::cout << "├─────────┼─────────┼────────┤" << std::endl;
    std::cout << "│  T&     │  T& &&  │  T&    │" << std::endl;
    std::cout << "│  T&&    │  T&& && │  T&&   │" << std::endl;
    std::cout << "│  T&     │  T&  &  │  T&    │" << std::endl;
    std::cout << "│  T&&    │  T&&  & │  T&    │" << std::endl;
    std::cout << "└─────────┴─────────┴────────┘" << std::endl;

    std::cout << "\n简化记忆：" << std::endl;
    std::cout << "  ⭐ 只要有一个 & (左值引用)，结果就是 &" << std::endl;
    std::cout << "  ⭐ 两个都是 && 时，结果才是 &&" << std::endl;

    std::cout << "\n--- 实际示例 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void func(T&& param) { ... }" << std::endl;
    std::cout << std::endl;

    std::cout << "情况 1：传入左值 int x" << std::endl;
    std::cout << "  • T 推导为 int&" << std::endl;
    std::cout << "  • param 类型: int& &&" << std::endl;
    std::cout << "  • 折叠后: int&" << std::endl;

    std::cout << "\n情况 2：传入右值 42" << std::endl;
    std::cout << "  • T 推导为 int" << std::endl;
    std::cout << "  • param 类型: int&&" << std::endl;
    std::cout << "  • 不需要折叠，保持 int&&" << std::endl;

    std::cout << "\n情况 3：传入 const 左值 const int cx" << std::endl;
    std::cout << "  • T 推导为 const int&" << std::endl;
    std::cout << "  • param 类型: const int& &&" << std::endl;
    std::cout << "  • 折叠后: const int&" << std::endl;

    std::cout << "\n⭐ 引用折叠让万能引用能够同时处理左值和右值" << std::endl;
}

void demonstrateAutoUniversalReference() {
    printSeparator("auto&& - 另一种万能引用");

    std::cout << "auto&& 也是万能引用：" << std::endl << std::endl;

    std::cout << "--- 示例 1: 绑定到不同值类别 ---" << std::endl << std::endl;

    int x = 10;
    auto&& r1 = x;  // 左值，推导为 int&
    std::cout << "int x = 10;" << std::endl;
    std::cout << "auto&& r1 = x;  // 推导为 int&" << std::endl;

    auto&& r2 = 42;  // 右值，推导为 int&&
    std::cout << "auto&& r2 = 42;  // 推导为 int&&" << std::endl;

    r1 = 20;
    std::cout << "\nr1 = 20;" << std::endl;
    std::cout << "x = " << x << "  // r1 是 x 的引用" << std::endl;

    r2 = 100;
    std::cout << "\nr2 = 100;" << std::endl;
    std::cout << "r2 = " << r2 << "  // r2 绑定到临时对象" << std::endl;

    std::cout << "\n--- 示例 2: 基于范围的 for 循环 ---" << std::endl << std::endl;

    std::vector<std::string> vec{"Hello", "World", "C++11"};

    std::cout << "vector<string> vec{\"Hello\", \"World\", \"C++11\"};" << std::endl;
    std::cout << std::endl;

    std::cout << "1. 使用 auto&&（万能引用）：" << std::endl;
    std::cout << "for (auto&& s : vec) {" << std::endl;
    std::cout << "    s += \"!\";  // 可以修改" << std::endl;
    std::cout << "}" << std::endl;

    for (auto&& s : vec) {
        s += "!";
    }

    std::cout << "\n结果：";
    for (const auto& s : vec) {
        std::cout << " \"" << s << "\"";
    }
    std::cout << std::endl;

    std::cout << "\n2. auto&& 的优势：" << std::endl;
    std::cout << "   • 左值容器：绑定为左值引用" << std::endl;
    std::cout << "   • 右值容器：绑定为右值引用" << std::endl;
    std::cout << "   • 最灵活的选择" << std::endl;

    std::cout << "\n--- 示例 3: 与 decltype(auto) 比较 ---" << std::endl << std::endl;

    auto getValue = []() -> int { return 42; };

    auto v1 = getValue();        // int，拷贝
    auto&& v2 = getValue();      // int&&，延长生命周期
    // auto& v3 = getValue();    // 错误！不能绑定到右值

    std::cout << "int getValue() { return 42; }" << std::endl;
    std::cout << std::endl;
    std::cout << "auto v1 = getValue();    // int，拷贝" << std::endl;
    std::cout << "auto&& v2 = getValue();  // int&&，万能引用接受右值" << std::endl;
    std::cout << "// auto& v3 = getValue();  // 错误！" << std::endl;

    std::cout << "\nv1 = " << v1 << std::endl;
    std::cout << "v2 = " << v2 << std::endl;
}

void demonstrateCommonPitfalls() {
    printSeparator("常见陷阱");

    std::cout << "--- 陷阱 1: 类模板中的 T&& ---" << std::endl << std::endl;

    std::cout << "❌ 不是万能引用：" << std::endl;
    std::cout << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "class MyClass {" << std::endl;
    std::cout << "    void func(T&& param);  // ❌ 右值引用，不是万能引用" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;
    std::cout << "原因：T 在类实例化时已确定，func 中没有类型推导" << std::endl;

    std::cout << "\n✅ 万能引用：" << std::endl;
    std::cout << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "class MyClass {" << std::endl;
    std::cout << "    template<typename U>" << std::endl;
    std::cout << "    void func(U&& param);  // ✅ 万能引用（U 正在推导）" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 陷阱 2: const T&& ---" << std::endl << std::endl;

    std::cout << "❌ 不是万能引用：" << std::endl;
    std::cout << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void func(const T&& param);  // ❌ const 右值引用" << std::endl;
    std::cout << std::endl;
    std::cout << "原因：不是纯粹的 T&&，有额外的 const 修饰" << std::endl;

    std::cout << "\n--- 陷阱 3: std::vector<T>&& ---" << std::endl << std::endl;

    std::cout << "❌ 不是万能引用：" << std::endl;
    std::cout << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void func(std::vector<T>&& param);  // ❌ 右值引用" << std::endl;
    std::cout << std::endl;
    std::cout << "原因：不是纯粹的 T&&，是 vector<T>&&" << std::endl;

    std::cout << "\n--- 陷阱 4: 万能引用变量是左值 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void outer(T&& param) {" << std::endl;
    std::cout << "    inner(param);  // param 是左值！" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "说明：" << std::endl;
    std::cout << "  • param 虽然类型可能是右值引用" << std::endl;
    std::cout << "  • 但 param 这个变量自己是左值" << std::endl;
    std::cout << "  • 需要 std::forward<T>(param) 保持值类别" << std::endl;
}

void demonstratePracticalExamples() {
    printSeparator("实际应用场景");

    std::cout << "--- 场景 1: 工厂函数 ---" << std::endl << std::endl;

    auto createObject = [](auto&& ... args) {
        std::cout << "  创建对象，参数可以是左值或右值" << std::endl;
        // 使用完美转发创建对象
    };

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "auto createObject(Args&&... args) {" << std::endl;
    std::cout << "    return Object(std::forward<Args>(args)...);  // 完美转发" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    int x = 10;
    std::cout << "int x = 10;" << std::endl;
    std::cout << "createObject(x, 42, \"test\");  // 混合左值和右值" << std::endl;
    createObject(x, 42, "test");

    std::cout << "\n--- 场景 2: 通用包装器 ---" << std::endl << std::endl;

    std::cout << "template<typename Func, typename... Args>" << std::endl;
    std::cout << "auto wrapper(Func&& f, Args&&... args) {" << std::endl;
    std::cout << "    // 记录日志" << std::endl;
    std::cout << "    return std::forward<Func>(f)(std::forward<Args>(args)...);" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "• 接受任意函数和参数" << std::endl;
    std::cout << "• 保持参数的值类别" << std::endl;
    std::cout << "• 实现完美转发" << std::endl;

    std::cout << "\n--- 场景 3: 移动或拷贝优化 ---" << std::endl << std::endl;

    class Widget {
    public:
        std::string data_;

        template<typename T>
        void setData(T&& value) {
            data_ = std::forward<T>(value);
            std::cout << "    数据已设置" << std::endl;
        }
    };

    std::cout << "class Widget {" << std::endl;
    std::cout << "    template<typename T>" << std::endl;
    std::cout << "    void setData(T&& value) {" << std::endl;
    std::cout << "        data_ = std::forward<T>(value);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    Widget w;
    std::string s = "Hello";

    std::cout << "string s = \"Hello\";" << std::endl;
    std::cout << "widget.setData(s);  // 左值 → 拷贝" << std::endl;
    w.setData(s);

    std::cout << "widget.setData(\"World\");  // 右值 → 移动" << std::endl;
    w.setData("World");

    std::cout << "\n优势：" << std::endl;
    std::cout << "  • 一个函数处理两种情况" << std::endl;
    std::cout << "  • 左值拷贝，右值移动" << std::endl;
    std::cout << "  • 性能最优" << std::endl;
}

void demonstrateTypeTraits() {
    printSeparator("类型特征检测");

    std::cout << "如何识别万能引用？" << std::endl << std::endl;

    std::cout << "--- 检查引用类型 ---" << std::endl << std::endl;

    auto inspect = [](auto&& param) {
        using T = decltype(param);

        std::cout << "  is_lvalue_reference: "
                  << std::boolalpha << std::is_lvalue_reference<T>::value << std::endl;
        std::cout << "  is_rvalue_reference: "
                  << std::is_rvalue_reference<T>::value << std::endl;
        std::cout << "  is_reference: "
                  << std::is_reference<T>::value << std::endl;
    };

    std::cout << "传入左值：" << std::endl;
    int x = 42;
    inspect(x);

    std::cout << "\n传入右值：" << std::endl;
    inspect(100);

    std::cout << "\n--- 移除引用 ---" << std::endl << std::endl;

    std::cout << "std::remove_reference 在万能引用中的应用：" << std::endl;
    std::cout << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void func(T&& param) {" << std::endl;
    std::cout << "    using RawType = typename std::remove_reference<T>::type;" << std::endl;
    std::cout << "    // RawType 是不带引用的纯类型" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n示例：" << std::endl;
    std::cout << "  T = int&  → RawType = int" << std::endl;
    std::cout << "  T = int&& → RawType = int" << std::endl;
    std::cout << "  T = int   → RawType = int" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 使用万能引用：" << std::endl << std::endl;

    std::cout << "1. 接受任意值类别的参数" << std::endl;
    std::cout << "   template<typename T>" << std::endl;
    std::cout << "   void process(T&& param);  // 左值和右值都可以" << std::endl;

    std::cout << "\n2. 与 std::forward 配合" << std::endl;
    std::cout << "   template<typename T>" << std::endl;
    std::cout << "   void wrapper(T&& param) {" << std::endl;
    std::cout << "       inner(std::forward<T>(param));  // 完美转发" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n3. 基于范围的 for 循环" << std::endl;
    std::cout << "   for (auto&& item : container) {" << std::endl;
    std::cout << "       // 既可读又可写，最灵活" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n4. 变参模板" << std::endl;
    std::cout << "   template<typename... Args>" << std::endl;
    std::cout << "   void func(Args&&... args) {" << std::endl;
    std::cout << "       process(std::forward<Args>(args)...);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. 区分万能引用和右值引用" << std::endl;
    std::cout << "   • T&& 在类型推导上下文 → 万能引用" << std::endl;
    std::cout << "   • 固定类型的 && → 右值引用" << std::endl;

    std::cout << "\n2. 理解引用折叠" << std::endl;
    std::cout << "   • 有一个 & 就是 &" << std::endl;
    std::cout << "   • 两个 && 才是 &&" << std::endl;

    std::cout << "\n3. 万能引用变量是左值" << std::endl;
    std::cout << "   • 需要 std::forward 保持值类别" << std::endl;

    std::cout << "\n4. 不是所有 T&& 都是万能引用" << std::endl;
    std::cout << "   • const T&&：右值引用" << std::endl;
    std::cout << "   • vector<T>&&：右值引用" << std::endl;
    std::cout << "   • 类成员函数的 T&&（T是类模板参数）：右值引用" << std::endl;

    std::cout << "\n\n⭐ 记住：" << std::endl;
    std::cout << "  • 万能引用是移动语义和完美转发的基础" << std::endl;
    std::cout << "  • 引用折叠让万能引用成为可能" << std::endl;
    std::cout << "  • 配合 std::forward 实现完美转发" << std::endl;
}

int main() {
    std::cout << "=== C++11: 万能引用与引用折叠 ===" << std::endl;

    demonstrateUniversalReference();
    demonstrateTypeDeduction();
    demonstrateReferenceCollapsing();
    demonstrateAutoUniversalReference();
    demonstrateCommonPitfalls();
    demonstratePracticalExamples();
    demonstrateTypeTraits();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 万能引用：T&&（T 正在被推导）" << std::endl;
    std::cout << "2. 可以绑定到左值和右值" << std::endl;
    std::cout << "3. 引用折叠：有一个 & 就是 &，两个 && 才是 &&" << std::endl;
    std::cout << "4. auto&& 也是万能引用" << std::endl;
    std::cout << "5. 万能引用 ≠ 右值引用" << std::endl;
    std::cout << "6. 类成员函数的 T&& 通常不是万能引用" << std::endl;
    std::cout << "7. 万能引用是完美转发的基础" << std::endl;
    std::cout << "8. 万能引用变量自己是左值" << std::endl;

    return 0;
}
