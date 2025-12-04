/**
 * 示例: cpp11_forward_4.cpp
 * 主题: 完美转发最佳实践与陷阱
 *
 * 知识点:
 * - 完美转发常见陷阱详解
 * - 模板元编程中的完美转发
 * - SFINAE 与完美转发结合
 * - 性能优化技巧
 * - 调试技巧
 * - 完美转发设计模式总结
 *
 * 编译运行:
 * make cpp11_forward_4
 */

#include <iostream>
#include <string>
#include <vector>
#include <utility>
<parameter name="type_traits">
#include <initializer_list>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBraceInitProblem() {
    printSeparator("陷阱 1: 大括号初始化");

    std::cout << "问题：大括号初始化不能被模板推导" << std::endl << std::endl;

    std::cout << "--- 问题演示 ---" << std::endl << std::endl;

    std::cout << "void processVector(const vector<int>& v) {" << std::endl;
    std::cout << "    // 处理 vector" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    std::cout << "直接调用：" << std::endl;
    std::cout << "processVector({1, 2, 3});  // ✅ OK" << std::endl;

    std::cout << "\n通过完美转发：" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void wrapper(T&& arg) {" << std::endl;
    std::cout << "    processVector(std::forward<T>(arg));" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "// wrapper({1, 2, 3});  // ❌ 错误！不能推导" << std::endl;

    std::cout << "\n--- 解决方案 ---" << std::endl << std::endl;

    std::cout << "方案 1：显式创建对象" << std::endl;
    std::cout << "wrapper(vector<int>{1, 2, 3});  // ✅ OK" << std::endl;

    std::cout << "\n方案 2：使用 auto" << std::endl;
    std::cout << "auto v = {1, 2, 3};  // initializer_list<int>" << std::endl;
    std::cout << "// wrapper(v);  // 但这会传递 initializer_list，不是 vector" << std::endl;

    std::cout << "\n方案 3：特化处理 initializer_list" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void wrapper(initializer_list<T> il) {" << std::endl;
    std::cout << "    processVector(vector<T>(il));" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n⭐ 大括号初始化是完美转发的天然限制" << std::endl;
}

void demonstrateOverloadProblem() {
    printSeparator("陷阱 2: 重载函数");

    std::cout << "问题：重载函数名有歧义" << std::endl << std::endl;

    std::cout << "--- 问题演示 ---" << std::endl << std::endl;

    std::cout << "void process(int x);      // 重载 1" << std::endl;
    std::cout << "void process(double x);   // 重载 2" << std::endl;
    std::cout << std::endl;

    std::cout << "直接调用：" << std::endl;
    std::cout << "process(42);  // ✅ 调用 int 版本" << std::endl;

    std::cout << "\n通过完美转发：" << std::endl;
    std::cout << "template<typename Func, typename... Args>" << std::endl;
    std::cout << "void invoke(Func&& f, Args&&... args) {" << std::endl;
    std::cout << "    std::forward<Func>(f)(std::forward<Args>(args)...);" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "// invoke(process, 42);  // ❌ process 有歧义" << std::endl;

    std::cout << "\n--- 解决方案 ---" << std::endl << std::endl;

    std::cout << "方案 1：使用 lambda" << std::endl;
    std::cout << "invoke([](int x) { process(x); }, 42);  // ✅ OK" << std::endl;

    std::cout << "\n方案 2：显式指定函数指针" << std::endl;
    std::cout << "void (*fp)(int) = process;" << std::endl;
    std::cout << "invoke(fp, 42);  // ✅ OK" << std::endl;

    std::cout << "\n方案 3：使用 static_cast" << std::endl;
    std::cout << "invoke(static_cast<void(*)(int)>(process), 42);  // ✅ OK" << std::endl;

    std::cout << "\n⭐ 重载函数需要明确指定调用哪个版本" << std::endl;
}

void demonstrateBitfieldProblem() {
    printSeparator("陷阱 3: 位域");

    std::cout << "问题：位域不能绑定到引用" << std::endl << std::endl;

    std::cout << "--- 问题演示 ---" << std::endl << std::endl;

    std::cout << "struct Flags {" << std::endl;
    std::cout << "    unsigned int flag1 : 1;" << std::endl;
    std::cout << "    unsigned int flag2 : 1;" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    std::cout << "void setFlag(unsigned int& flag) {" << std::endl;
    std::cout << "    flag = 1;" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    std::cout << "Flags flags;" << std::endl;
    std::cout << "// setFlag(flags.flag1);  // ❌ 位域不能取地址" << std::endl;

    std::cout << "\n通过完美转发：" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void wrapper(T&& arg) {" << std::endl;
    std::cout << "    setFlag(std::forward<T>(arg));" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "// wrapper(flags.flag1);  // ❌ 同样错误" << std::endl;

    std::cout << "\n--- 解决方案 ---" << std::endl << std::endl;

    std::cout << "方案：拷贝位域值" << std::endl;
    std::cout << "unsigned int value = flags.flag1;" << std::endl;
    std::cout << "wrapper(value);  // ✅ OK" << std::endl;

    std::cout << "\n⭐ 位域的限制来自 C++ 语言本身" << std::endl;
}

// 演示 SFINAE 与完美转发
template<typename T,
         typename = std::enable_if_t<std::is_integral<std::decay_t<T>>::value>>
void processIntegral(T&& value) {
    std::cout << "  处理整数: " << std::forward<T>(value) << std::endl;
}

template<typename T,
         typename = std::enable_if_t<std::is_floating_point<std::decay_t<T>>::value>,
         typename = void>  // 额外的模板参数避免歧义
void processIntegral(T&& value) {
    std::cout << "  处理浮点数: " << std::forward<T>(value) << std::endl;
}

void demonstrateSFINAE() {
    printSeparator("SFINAE 与完美转发");

    std::cout << "场景：根据类型特征选择不同的实现" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T," << std::endl;
    std::cout << "         typename = enable_if_t<is_integral_v<decay_t<T>>>>" << std::endl;
    std::cout << "void processIntegral(T&& value) {" << std::endl;
    std::cout << "    // 处理整数" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\ntemplate<typename T," << std::endl;
    std::cout << "         typename = enable_if_t<is_floating_point_v<decay_t<T>>>," << std::endl;
    std::cout << "         typename = void>" << std::endl;
    std::cout << "void processIntegral(T&& value) {" << std::endl;
    std::cout << "    // 处理浮点数" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    std::cout << "processIntegral(42);" << std::endl;
    processIntegral(42);

    std::cout << "\nprocessIntegral(3.14);" << std::endl;
    processIntegral(3.14);

    std::cout << "\n⭐ SFINAE + 完美转发实现编译时多态" << std::endl;
}

// if constexpr 的未来改进 (C++17)
template<typename T>
void processValue(T&& value) {
    using DecayT = std::decay_t<T>;

    if (std::is_integral<DecayT>::value) {
        std::cout << "  处理整数 (C++11 方式): " << std::forward<T>(value) << std::endl;
    } else if (std::is_floating_point<DecayT>::value) {
        std::cout << "  处理浮点数 (C++11 方式): " << std::forward<T>(value) << std::endl;
    } else {
        std::cout << "  处理其他类型" << std::endl;
    }
}

void demonstrateIfConstexpr() {
    printSeparator("编译时分支");

    std::cout << "C++11 方式：运行时检查" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void processValue(T&& value) {" << std::endl;
    std::cout << "    if (is_integral<decay_t<T>>::value) {" << std::endl;
    std::cout << "        // 整数处理" << std::endl;
    std::cout << "    } else if (is_floating_point<decay_t<T>>::value) {" << std::endl;
    std::cout << "        // 浮点处理" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    std::cout << "processValue(100);" << std::endl;
    processValue(100);

    std::cout << "\nprocessValue(3.14);" << std::endl;
    processValue(3.14);

    std::cout << "\n⚠️  注意：这是运行时检查，不是真正的编译时分支" << std::endl;
    std::cout << "C++17 的 if constexpr 提供真正的编译时分支" << std::endl;
}

// 性能优化：避免不必要的转发
template<typename T>
void processMultipleTimes(T&& value) {
    // 第一次使用：作为左值
    std::cout << "  第一次使用: " << value << std::endl;

    // 第二次使用：作为左值
    std::cout << "  第二次使用: " << value << std::endl;

    // 最后一次使用：转发
    std::cout << "  最后一次使用: " << std::forward<T>(value) << std::endl;
}

void demonstratePerformanceOptimization() {
    printSeparator("性能优化技巧");

    std::cout << "原则：只在最后一次使用时转发" << std::endl << std::endl;

    std::cout << "--- 正确模式 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void processMultipleTimes(T&& value) {" << std::endl;
    std::cout << "    // 前几次：作为左值使用" << std::endl;
    std::cout << "    doSomething(value);" << std::endl;
    std::cout << "    doMore(value);" << std::endl;
    std::cout << std::endl;
    std::cout << "    // 最后一次：转发" << std::endl;
    std::cout << "    finish(std::forward<T>(value));" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    std::string str = "Hello";
    std::cout << "processMultipleTimes(str):" << std::endl;
    processMultipleTimes(str);
    std::cout << "str 仍然有效: \"" << str << "\"" << std::endl;

    std::cout << "\nprocessMultipleTimes(\"World\"):" << std::endl;
    processMultipleTimes("World");

    std::cout << "\n⭐ 避免过早转发，保持灵活性" << std::endl;
}

void demonstrateDebugTechniques() {
    printSeparator("调试技巧");

    std::cout << "完美转发的调试挑战：" << std::endl << std::endl;

    std::cout << "1. 类型难以理解" << std::endl;
    std::cout << "   • T&& 可能是 int&, int&&, const int& 等" << std::endl;
    std::cout << "   • 使用类型特征查询" << std::endl;

    std::cout << "\n2. 错误消息复杂" << std::endl;
    std::cout << "   • 模板实例化错误冗长" << std::endl;
    std::cout << "   • 需要理解引用折叠" << std::endl;

    std::cout << "\n--- 调试辅助工具 ---" << std::endl << std::endl;

    std::cout << "1. 类型打印" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void printType(T&& value) {" << std::endl;
    std::cout << "    using DecayT = decay_t<T>;" << std::endl;
    std::cout << "    cout << \"T: \" << typeid(T).name() << endl;" << std::endl;
    std::cout << "    cout << \"DecayT: \" << typeid(DecayT).name() << endl;" << std::endl;
    std::cout << "    cout << \"is_lvalue_reference: \" << is_lvalue_reference_v<T> << endl;" << std::endl;
    std::cout << "    cout << \"is_rvalue_reference: \" << is_rvalue_reference_v<T> << endl;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n2. 静态断言" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void process(T&& value) {" << std::endl;
    std::cout << "    static_assert(is_move_constructible_v<decay_t<T>>," << std::endl;
    std::cout << "                  \"Type must be move constructible\");" << std::endl;
    std::cout << "    // ..." << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n3. 编译器诊断" << std::endl;
    std::cout << "   • -ftemplate-backtrace-limit=0 (GCC/Clang)" << std::endl;
    std::cout << "   • 查看完整的模板实例化链" << std::endl;

    std::cout << "\n⭐ 善用工具，理解机制" << std::endl;
}

void demonstrateCommonPatterns() {
    printSeparator("常见设计模式");

    std::cout << "完美转发的典型应用模式：" << std::endl << std::endl;

    std::cout << "--- 模式 1: 包装器 ---" << std::endl << std::endl;

    std::cout << "template<typename Func, typename... Args>" << std::endl;
    std::cout << "auto measure_time(Func&& f, Args&&... args) {" << std::endl;
    std::cout << "    auto start = now();" << std::endl;
    std::cout << "    auto result = std::forward<Func>(f)(std::forward<Args>(args)...);" << std::endl;
    std::cout << "    auto end = now();" << std::endl;
    std::cout << "    log(end - start);" << std::endl;
    std::cout << "    return result;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 模式 2: 转发构造 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "class Wrapper {" << std::endl;
    std::cout << "    template<typename... Args>" << std::endl;
    std::cout << "    explicit Wrapper(Args&&... args)" << std::endl;
    std::cout << "        : data_(std::forward<Args>(args)...) {}" << std::endl;
    std::cout << "    T data_;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 模式 3: 工厂函数 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "unique_ptr<T> create(Args&&... args) {" << std::endl;
    std::cout << "    return make_unique<T>(std::forward<Args>(args)...);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 模式 4: 就地构造 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "class Container {" << std::endl;
    std::cout << "    template<typename... Args>" << std::endl;
    std::cout << "    void emplace(Args&&... args) {" << std::endl;
    std::cout << "        data_.emplace_back(std::forward<Args>(args)...);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 模式 5: 回调包装 ---" << std::endl << std::endl;

    std::cout << "template<typename Callback, typename... Args>" << std::endl;
    std::cout << "void async_invoke(Callback&& cb, Args&&... args) {" << std::endl;
    std::cout << "    thread([cb = std::forward<Callback>(cb)," << std::endl;
    std::cout << "            ... args = std::forward<Args>(args)]() mutable {" << std::endl;
    std::cout << "        std::forward<Callback>(cb)(std::forward<Args>(args)...);" << std::endl;
    std::cout << "    }).detach();" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n⭐ 这些模式覆盖了大部分使用场景" << std::endl;
}

void demonstrateBestPracticesSummary() {
    printSeparator("最佳实践总结");

    std::cout << "✅ 完美转发最佳实践：" << std::endl << std::endl;

    std::cout << "1. 何时使用完美转发" << std::endl;
    std::cout << "   • 包装函数，转发所有参数" << std::endl;
    std::cout << "   • 构造函数，传递给成员" << std::endl;
    std::cout << "   • 工厂函数，创建对象" << std::endl;
    std::cout << "   • 容器，就地构造元素" << std::endl;

    std::cout << "\n2. 正确的语法" << std::endl;
    std::cout << "   • 万能引用：T&&（T 正在推导）" << std::endl;
    std::cout << "   • 显式转发：std::forward<T>(param)" << std::endl;
    std::cout << "   • 变参展开：std::forward<Args>(args)..." << std::endl;

    std::cout << "\n3. 避免陷阱" << std::endl;
    std::cout << "   • 大括号初始化：显式创建对象" << std::endl;
    std::cout << "   • 重载函数：用 lambda 包装" << std::endl;
    std::cout << "   • 位域：先拷贝值" << std::endl;
    std::cout << "   • NULL：使用 nullptr" << std::endl;

    std::cout << "\n4. 性能优化" << std::endl;
    std::cout << "   • 只在最后一次使用时转发" << std::endl;
    std::cout << "   • 前面的使用保持为左值" << std::endl;
    std::cout << "   • 使用 decay_t 去除引用和 const" << std::endl;

    std::cout << "\n5. 类型约束" << std::endl;
    std::cout << "   • 使用 SFINAE 限制模板实例化" << std::endl;
    std::cout << "   • static_assert 检查类型特征" << std::endl;
    std::cout << "   • enable_if 选择重载" << std::endl;

    std::cout << "\n6. 调试技巧" << std::endl;
    std::cout << "   • 打印类型信息" << std::endl;
    std::cout << "   • 使用类型特征查询" << std::endl;
    std::cout << "   • 理解错误消息" << std::endl;

    std::cout << "\n7. 文档说明" << std::endl;
    std::cout << "   • 注释模板参数含义" << std::endl;
    std::cout << "   • 说明参数被转发" << std::endl;
    std::cout << "   • 标注可能的陷阱" << std::endl;

    std::cout << "\n\n⚠️  常见错误：" << std::endl << std::endl;

    std::cout << "1. 混淆万能引用和右值引用" << std::endl;
    std::cout << "   • Widget&& w 是右值引用" << std::endl;
    std::cout << "   • T&& param 可能是万能引用" << std::endl;

    std::cout << "\n2. 忘记 std::forward" << std::endl;
    std::cout << "   • 不转发 → 丢失值类别" << std::endl;
    std::cout << "   • 总是拷贝，失去性能优势" << std::endl;

    std::cout << "\n3. 过度使用 std::forward" << std::endl;
    std::cout << "   • 不是所有参数都需要转发" << std::endl;
    std::cout << "   • 只在传递给其他函数时转发" << std::endl;

    std::cout << "\n4. 多次转发同一参数" << std::endl;
    std::cout << "   • forward 后可能被移动" << std::endl;
    std::cout << "   • 只在最后一次使用时转发" << std::endl;

    std::cout << "\n5. 转发时丢失 const" << std::endl;
    std::cout << "   • 确保 const 被正确传递" << std::endl;
    std::cout << "   • forward 会保持 const" << std::endl;

    std::cout << "\n\n⭐ 核心原则：" << std::endl;
    std::cout << "  • 完美转发 = 万能引用 + std::forward<T>" << std::endl;
    std::cout << "  • 保持参数的值类别和 const 属性" << std::endl;
    std::cout << "  • 只在参数转发时使用" << std::endl;
    std::cout << "  • 了解局限性，避开陷阱" << std::endl;
    std::cout << "  • 完美转发是泛型编程的基石" << std::endl;

    std::cout << "\n\n⭐ 完美转发让 C++ 泛型编程" << std::endl;
    std::cout << "   既高效又灵活，是现代 C++ 的核心特性！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 完美转发最佳实践与陷阱 ===" << std::endl;

    demonstrateBraceInitProblem();
    demonstrateOverloadProblem();
    demonstrateBitfieldProblem();
    demonstrateSFINAE();
    demonstrateIfConstexpr();
    demonstratePerformanceOptimization();
    demonstrateDebugTechniques();
    demonstrateCommonPatterns();
    demonstrateBestPracticesSummary();

    std::cout << "\n\n=== 完美转发完整总结 ===" << std::endl;
    std::cout << "1. 完美转发解决参数传递的值类别保持问题" << std::endl;
    std::cout << "2. 大括号初始化、重载函数、位域是主要陷阱" << std::endl;
    std::cout << "3. SFINAE 实现编译时类型选择" << std::endl;
    std::cout << "4. 只在最后一次使用参数时转发" << std::endl;
    std::cout << "5. 类型特征和静态断言帮助调试" << std::endl;
    std::cout << "6. 包装器、构造、工厂是典型模式" << std::endl;
    std::cout << "7. 完美转发是现代 C++ 泛型编程的核心" << std::endl;
    std::cout << "8. 理解原理，避开陷阱，灵活运用" << std::endl;
    std::cout << "\n恭喜！你已经完全掌握了 C++11 的完美转发！" << std::endl;

    return 0;
}
