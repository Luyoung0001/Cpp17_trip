/**
 * 示例: cpp11_decltype_2.cpp
 * 主题: decltype(auto) - C++14 预告
 *
 * 知识点:
 * - C++11 的返回类型推导局限
 * - decltype(auto) 解决的问题
 * - C++11 中的变通方法
 * - 完美转发返回类型
 * - 为 C++14 做准备
 *
 * 编译运行:
 * make cpp11_decltype_2
 *
 * 注意：本示例在 C++11 中展示问题，实际 decltype(auto) 需要 C++14
 */

#include <iostream>
#include <vector>
#include <string>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateTheProblem() {
    printSeparator("C++11 的问题：返回类型推导");

    std::cout << "场景：编写一个泛型包装函数，想要完美转发返回类型" << std::endl << std::endl;

    std::cout << "--- 问题 1: auto 丢失 const 和引用 ---" << std::endl << std::endl;

    std::cout << "std::vector<int> vec = {1, 2, 3};" << std::endl;
    std::cout << std::endl;
    std::cout << "// 想要返回对元素的引用" << std::endl;
    std::cout << "auto getElement(std::vector<int>& v, size_t i) {" << std::endl;
    std::cout << "    return v[i];  // 返回 int，不是 int&！" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    std::vector<int> vec = {1, 2, 3, 4, 5};

    // C++11 中，auto 返回类型会丢失引用
    auto getByValue = [](std::vector<int>& v, size_t i) -> auto {
        return v[i];  // 返回值，不是引用
    };

    auto val = getByValue(vec, 0);
    val = 999;  // 修改的是副本，不是 vec[0]

    std::cout << "auto val = getElement(vec, 0);" << std::endl;
    std::cout << "val = 999;  // 修改的是副本！" << std::endl;
    std::cout << "vec[0] = " << vec[0] << " (未改变)" << std::endl;

    std::cout << "\n--- 问题 2: 手动指定返回类型太繁琐 ---" << std::endl << std::endl;

    std::cout << "// 如果要返回引用，必须手动指定" << std::endl;
    std::cout << "template<typename Container>" << std::endl;
    std::cout << "typename Container::value_type& getElement(Container& c, size_t i) {" << std::endl;
    std::cout << "    return c[i];" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "问题：" << std::endl;
    std::cout << "  - 类型声明冗长" << std::endl;
    std::cout << "  - 无法处理 c[i] 返回其他类型的情况" << std::endl;
    std::cout << "  - 不够通用" << std::endl;
}

void demonstrateCpp11Solutions() {
    printSeparator("C++11 的解决方案：尾置返回类型 + decltype");

    std::cout << "解决方案：使用尾置返回类型（trailing return type）" << std::endl << std::endl;

    std::cout << "template<typename Container>" << std::endl;
    std::cout << "auto getElement(Container& c, size_t i) -> decltype(c[i]) {" << std::endl;
    std::cout << "    return c[i];" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    // 实际实现
    auto getElement = [](std::vector<int>& v, size_t i) -> decltype(v[i]) {
        return v[i];
    };

    std::vector<int> vec = {1, 2, 3, 4, 5};

    decltype(getElement(vec, 0)) ref = getElement(vec, 0);  // int&
    ref = 999;

    std::cout << "std::vector<int> vec = {1, 2, 3, 4, 5};" << std::endl;
    std::cout << "auto ref = getElement(vec, 0);  // ref 是 int&" << std::endl;
    std::cout << "ref = 999;  // 修改 vec[0]" << std::endl;
    std::cout << "vec[0] = " << vec[0] << " (已修改！)" << std::endl;

    std::cout << "\n优点：" << std::endl;
    std::cout << "  ✅ 完美转发返回类型" << std::endl;
    std::cout << "  ✅ 保留 const 和引用" << std::endl;
    std::cout << "  ✅ 适用于任何表达式" << std::endl;

    std::cout << "\n缺点：" << std::endl;
    std::cout << "  ❌ 语法冗长：要写两次表达式" << std::endl;
    std::cout << "  ❌ 不够直观：-> decltype(...) 很繁琐" << std::endl;
}

void demonstrateComplexExamples() {
    printSeparator("复杂场景下的应用");

    std::cout << "--- 场景 1: 条件返回不同类型 ---" << std::endl << std::endl;

    std::cout << "// 根据条件返回不同类型" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "auto process(T& value, bool useRef)" << std::endl;
    std::cout << "    -> decltype(useRef ? value : T()) {" << std::endl;
    std::cout << "    return useRef ? value : T();" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "问题：decltype 表达式很复杂，容易出错" << std::endl;

    std::cout << "\n--- 场景 2: 链式调用 ---" << std::endl << std::endl;

    std::cout << "// 包装一个链式调用" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "auto transform(T& container)" << std::endl;
    std::cout << "    -> decltype(container.begin()->getData()) {" << std::endl;
    std::cout << "    return container.begin()->getData();" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "问题：返回类型表达式必须重复函数体逻辑" << std::endl;

    std::cout << "\n--- 场景 3: 完美转发包装器 ---" << std::endl << std::endl;

    std::cout << "// 包装另一个函数，转发返回类型" << std::endl;
    std::cout << "template<typename Func, typename... Args>" << std::endl;
    std::cout << "auto wrapper(Func f, Args&&... args)" << std::endl;
    std::cout << "    -> decltype(f(std::forward<Args>(args)...)) {" << std::endl;
    std::cout << "    std::cout << \"Calling function...\\n\";" << std::endl;
    std::cout << "    return f(std::forward<Args>(args)...);" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "问题：decltype 和 return 语句几乎一模一样" << std::endl;
}

void demonstrateCpp14Preview() {
    printSeparator("C++14 解决方案预告：decltype(auto)");

    std::cout << "C++14 引入了 decltype(auto)，完美解决这个问题！" << std::endl << std::endl;

    std::cout << "语法：decltype(auto) 变量名 = 表达式;" << std::endl;
    std::cout << "含义：用 decltype 的规则推导 auto" << std::endl;
    std::cout << std::endl;

    std::cout << "--- C++11 vs C++14 ---" << std::endl << std::endl;

    std::cout << "// C++11：冗长" << std::endl;
    std::cout << "template<typename Container>" << std::endl;
    std::cout << "auto getElement(Container& c, size_t i)" << std::endl;
    std::cout << "    -> decltype(c[i]) {" << std::endl;
    std::cout << "    return c[i];" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    std::cout << "// C++14：简洁（需要 C++14 编译）" << std::endl;
    std::cout << "template<typename Container>" << std::endl;
    std::cout << "decltype(auto) getElement(Container& c, size_t i) {" << std::endl;
    std::cout << "    return c[i];  // 完美转发类型！" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    std::cout << "优点：" << std::endl;
    std::cout << "  ✅ 语法简洁：不需要尾置返回类型" << std::endl;
    std::cout << "  ✅ 避免重复：不需要重复写表达式" << std::endl;
    std::cout << "  ✅ 保留类型：像 decltype 一样精确" << std::endl;
    std::cout << "  ✅ 直观易读：意图清晰" << std::endl;
}

void demonstrateDecltypeAutoRules() {
    printSeparator("decltype(auto) 推导规则预览");

    std::cout << "decltype(auto) 结合了两者的特点：" << std::endl << std::endl;

    std::cout << "规则：" << std::endl;
    std::cout << "  - 像 auto 一样，从初始化表达式推导类型" << std::endl;
    std::cout << "  - 像 decltype 一样，保留完整类型信息" << std::endl;
    std::cout << std::endl;

    std::cout << "对比表：" << std::endl;
    std::cout << "┌─────────────────────┬───────────┬───────────────┐" << std::endl;
    std::cout << "│   初始化表达式       │   auto    │ decltype(auto)│" << std::endl;
    std::cout << "├─────────────────────┼───────────┼───────────────┤" << std::endl;
    std::cout << "│ int x = 10; ... x   │   int     │     int       │" << std::endl;
    std::cout << "│ int& ref = x; ... ref│  int     │     int&      │" << std::endl;
    std::cout << "│ const int y = 5; ... y│ int     │  const int    │" << std::endl;
    std::cout << "│ arr[0]              │   int     │     int&      │" << std::endl;
    std::cout << "│ (x)（带括号）        │   int     │     int&      │" << std::endl;
    std::cout << "└─────────────────────┴───────────┴───────────────┘" << std::endl;

    std::cout << "\n示例（需要 C++14）：" << std::endl << std::endl;

    std::cout << "int x = 10;" << std::endl;
    std::cout << "const int y = 20;" << std::endl;
    std::cout << "int& ref = x;" << std::endl;
    std::cout << std::endl;

    std::cout << "auto a1 = x;            // int" << std::endl;
    std::cout << "decltype(auto) a2 = x;  // int" << std::endl;
    std::cout << std::endl;

    std::cout << "auto b1 = y;            // int（丢失 const）" << std::endl;
    std::cout << "decltype(auto) b2 = y;  // const int（保留 const）" << std::endl;
    std::cout << std::endl;

    std::cout << "auto c1 = ref;          // int（丢失引用）" << std::endl;
    std::cout << "decltype(auto) c2 = ref;// int&（保留引用）" << std::endl;
    std::cout << std::endl;

    std::cout << "⚠️  注意括号的影响：" << std::endl;
    std::cout << "decltype(auto) d1 = x;   // int" << std::endl;
    std::cout << "decltype(auto) d2 = (x); // int&（括号导致左值表达式）" << std::endl;
}

void demonstratePracticalUseCases() {
    printSeparator("实际使用场景");

    std::cout << "场景 1: 容器元素访问包装" << std::endl << std::endl;

    std::cout << "// C++14 代码" << std::endl;
    std::cout << "template<typename Container>" << std::endl;
    std::cout << "decltype(auto) get(Container&& c, size_t index) {" << std::endl;
    std::cout << "    return std::forward<Container>(c)[index];" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "用途：完美转发容器访问，保留所有类型信息" << std::endl;

    std::cout << "\n场景 2: Lambda 返回类型" << std::endl << std::endl;

    std::cout << "// C++14 代码" << std::endl;
    std::cout << "auto lambda = [](auto& container) -> decltype(auto) {" << std::endl;
    std::cout << "    return container.front();" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;
    std::cout << "用途：泛型 lambda 返回类型推导" << std::endl;

    std::cout << "\n场景 3: 转发包装器" << std::endl << std::endl;

    std::cout << "// C++14 代码" << std::endl;
    std::cout << "template<typename Func, typename... Args>" << std::endl;
    std::cout << "decltype(auto) invoke(Func&& f, Args&&... args) {" << std::endl;
    std::cout << "    // 日志、计时等" << std::endl;
    std::cout << "    return std::forward<Func>(f)(" << std::endl;
    std::cout << "        std::forward<Args>(args)...);" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "用途：包装函数调用，完美转发返回类型" << std::endl;
}

void demonstrateWhenToUse() {
    printSeparator("何时使用（C++14）");

    std::cout << "✅ 使用 decltype(auto) 的场景：" << std::endl << std::endl;

    std::cout << "1. 需要完美转发返回类型" << std::endl;
    std::cout << "   - 模板函数包装器" << std::endl;
    std::cout << "   - 泛型容器访问" << std::endl;
    std::cout << "   - 完美转发工具函数" << std::endl;

    std::cout << "\n2. 返回引用很重要" << std::endl;
    std::cout << "   - 返回容器元素" << std::endl;
    std::cout << "   - 链式调用" << std::endl;
    std::cout << "   - 代理对象" << std::endl;

    std::cout << "\n3. 需要保留 const" << std::endl;
    std::cout << "   - const 正确性很重要" << std::endl;
    std::cout << "   - 转发 const 对象成员" << std::endl;

    std::cout << "\n\n❌ 不需要 decltype(auto) 的场景：" << std::endl << std::endl;

    std::cout << "1. 简单的值返回" << std::endl;
    std::cout << "   auto getValue() { return 42; }  // 够了" << std::endl;

    std::cout << "\n2. 明确知道返回类型" << std::endl;
    std::cout << "   int calculate() { ... }  // 明确写出更清晰" << std::endl;

    std::cout << "\n3. 返回值类型是 API 的一部分" << std::endl;
    std::cout << "   // 公开 API 应该明确类型" << std::endl;
    std::cout << "   std::string getName() const;" << std::endl;
}

void demonstrateCpp11Alternatives() {
    printSeparator("C++11 中的变通方法总结");

    std::cout << "在 C++11 中，如果需要完美转发返回类型：" << std::endl << std::endl;

    std::cout << "方法 1: 尾置返回类型 + decltype ✅" << std::endl;
    std::cout << "auto func() -> decltype(expression) {" << std::endl;
    std::cout << "    return expression;" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << "优点：通用，适用于所有情况" << std::endl;
    std::cout << "缺点：冗长，重复表达式" << std::endl;

    std::cout << "\n方法 2: 显式指定类型" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "typename std::result_of<T()>::type func(T t) {" << std::endl;
    std::cout << "    return t();" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << "优点：类型明确" << std::endl;
    std::cout << "缺点：更冗长，可读性差" << std::endl;

    std::cout << "\n方法 3: 使用 traits" << std::endl;
    std::cout << "template<typename Container>" << std::endl;
    std::cout << "typename Container::reference get(Container& c) {" << std::endl;
    std::cout << "    return c[0];" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << "优点：语义清晰" << std::endl;
    std::cout << "缺点：受限于容器提供的 traits" << std::endl;

    std::cout << "\n\n⭐ 升级到 C++14 后，推荐使用 decltype(auto)" << std::endl;
}

int main() {
    std::cout << "=== C++11/14: decltype(auto) 预告 ===" << std::endl;
    std::cout << "（注：decltype(auto) 需要 C++14，本示例展示概念）" << std::endl;

    demonstrateTheProblem();
    demonstrateCpp11Solutions();
    demonstrateComplexExamples();
    demonstrateCpp14Preview();
    demonstrateDecltypeAutoRules();
    demonstratePracticalUseCases();
    demonstrateWhenToUse();
    demonstrateCpp11Alternatives();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. C++11 用 auto + 尾置返回类型 + decltype 转发返回类型" << std::endl;
    std::cout << "2. 这种方式冗长，需要重复表达式" << std::endl;
    std::cout << "3. C++14 的 decltype(auto) 完美解决这个问题" << std::endl;
    std::cout << "4. decltype(auto) = auto 的便利 + decltype 的精确" << std::endl;
    std::cout << "5. 主要用于模板编程和完美转发场景" << std::endl;

    return 0;
}
