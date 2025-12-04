/**
 * 示例: cpp14_return_1.cpp
 * 主题: 返回类型推导 - auto 返回类型
 *
 * 知识点:
 * - auto 返回类型推导
 * - 推导规则
 * - 与尾置返回类型对比
 * - 简化函数声明
 * - Lambda 推导
 * - 模板函数推导
 * - 限制和注意事项
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_return_1
 */

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("auto 返回类型基础");

    std::cout << "C++14 auto 返回类型推导:" << std::endl;
    std::cout << "• 从 return 语句推导" << std::endl;
    std::cout << "• 不需要尾置返回类型" << std::endl;
    std::cout << "• 简化函数声明" << std::endl;
    std::cout << "• 编译期确定" << std::endl;

    std::cout << "\n--- C++11 vs C++14 ---" << std::endl << std::endl;

    std::cout << "C++11 需要尾置返回类型:" << std::endl;
    std::cout << "auto add(int a, int b) -> int {" << std::endl;
    std::cout << "    return a + b;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\nC++14 自动推导:" << std::endl;
    std::cout << "auto add(int a, int b) {" << std::endl;
    std::cout << "    return a + b;  // 推导为 int" << std::endl;
    std::cout << "}" << std::endl;
}

// ============ 基本推导 ============

auto simpleAdd(int a, int b) {
    return a + b;  // 推导为 int
}

auto concat(const std::string& a, const std::string& b) {
    return a + b;  // 推导为 std::string
}

auto makeVector() {
    return std::vector<int>{1, 2, 3, 4, 5};  // 推导为 vector<int>
}

void demonstrateBasicDeduction() {
    printSeparator("基本推导");

    std::cout << "--- 简单类型 ---" << std::endl << std::endl;

    std::cout << "auto simpleAdd(int a, int b) {" << std::endl;
    std::cout << "    return a + b;" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    auto result1 = simpleAdd(3, 4);
    std::cout << "simpleAdd(3, 4) = " << result1 << std::endl;
    std::cout << "类型: int" << std::endl;

    std::cout << "\n--- 字符串 ---" << std::endl << std::endl;

    auto result2 = concat("Hello", " World");
    std::cout << "concat(\"Hello\", \" World\") = " << result2 << std::endl;
    std::cout << "类型: std::string" << std::endl;

    std::cout << "\n--- 容器 ---" << std::endl << std::endl;

    auto vec = makeVector();
    std::cout << "makeVector(): ";
    for (int x : vec) std::cout << x << " ";
    std::cout << std::endl;
    std::cout << "类型: std::vector<int>" << std::endl;

    std::cout << "\n编译器从 return 推导类型" << std::endl;
}

// ============ 推导规则 ============

auto getInt() {
    int x = 42;
    return x;  // 返回 int (按值)
}

auto getRef() {
    static int x = 42;
    return x;  // 返回 int (auto 去除引用)
}

auto getConstInt() {
    const int x = 42;
    return x;  // 返回 int (auto 去除顶层 const)
}

void demonstrateDeductionRules() {
    printSeparator("推导规则");

    std::cout << "--- auto 去除引用 ---" << std::endl << std::endl;

    std::cout << "auto getRef() {" << std::endl;
    std::cout << "    static int x = 42;" << std::endl;
    std::cout << "    return x;  // 返回 int，不是 int&" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    auto copy = getRef();
    copy = 100;
    std::cout << "copy = 100;" << std::endl;
    std::cout << "getRef() = " << getRef() << " (未改变)" << std::endl;

    std::cout << "\n--- auto 去除顶层 const ---" << std::endl << std::endl;

    std::cout << "auto getConstInt() {" << std::endl;
    std::cout << "    const int x = 42;" << std::endl;
    std::cout << "    return x;  // 返回 int，不是 const int" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    auto non_const = getConstInt();
    non_const = 200;
    std::cout << "non_const = 200;  // OK" << std::endl;

    std::cout << "\nauto 按值推导，去除引用和顶层 const" << std::endl;
}

// ============ Lambda 推导 ============

void demonstrateLambdaDeduction() {
    printSeparator("Lambda 推导");

    std::cout << "--- Lambda 返回类型 ---" << std::endl << std::endl;

    std::cout << "C++11 需要显式指定:" << std::endl;
    std::cout << "auto lambda = [](int x) -> int { return x * 2; };" << std::endl;

    std::cout << "\nC++14 自动推导:" << std::endl;
    std::cout << "auto lambda = [](int x) { return x * 2; };" << std::endl << std::endl;

    auto doubler = [](int x) {
        return x * 2;  // 推导为 int
    };

    std::cout << "doubler(5) = " << doubler(5) << std::endl;

    std::cout << "\n--- 复杂返回类型 ---" << std::endl << std::endl;

    auto maker = []() {
        return std::vector<std::string>{"hello", "world"};
    };

    auto vec = maker();
    std::cout << "maker(): ";
    for (const auto& s : vec) std::cout << s << " ";
    std::cout << std::endl;

    std::cout << "\nLambda 也支持 auto 返回类型" << std::endl;
}

// ============ 模板函数 ============

template<typename T>
auto multiply(T a, T b) {
    return a * b;  // 推导为 T
}

template<typename T, typename U>
auto add_mixed(T a, U b) {
    return a + b;  // 推导为两者的公共类型
}

void demonstrateTemplateDeduction() {
    printSeparator("模板函数推导");

    std::cout << "--- 单类型模板 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "auto multiply(T a, T b) {" << std::endl;
    std::cout << "    return a * b;" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "multiply(3, 4) = " << multiply(3, 4) << "       // int" << std::endl;
    std::cout << "multiply(2.5, 3.0) = " << multiply(2.5, 3.0) << " // double" << std::endl;

    std::cout << "\n--- 混合类型模板 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename U>" << std::endl;
    std::cout << "auto add_mixed(T a, U b) {" << std::endl;
    std::cout << "    return a + b;" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    auto result = add_mixed(1, 2.5);
    std::cout << "add_mixed(1, 2.5) = " << result << std::endl;
    std::cout << "类型: " << (std::is_same<decltype(result), double>::value ? "double" : "other")
              << std::endl;

    std::cout << "\n模板参数 + auto 返回类型" << std::endl;
}

// ============ 与尾置返回类型对比 ============

// C++11 方式
auto cpp11_style(int x) -> decltype(x * 2) {
    return x * 2;
}

// C++14 方式
auto cpp14_style(int x) {
    return x * 2;
}

void demonstrateTrailingReturn() {
    printSeparator("与尾置返回类型对比");

    std::cout << "--- C++11 尾置返回类型 ---" << std::endl << std::endl;

    std::cout << "auto func(int x) -> decltype(x * 2) {" << std::endl;
    std::cout << "    return x * 2;" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "优点: 可以使用参数推导类型" << std::endl;
    std::cout << "缺点: 语法啰嗦" << std::endl;

    std::cout << "\n--- C++14 auto 推导 ---" << std::endl << std::endl;

    std::cout << "auto func(int x) {" << std::endl;
    std::cout << "    return x * 2;" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "优点: 简洁" << std::endl;
    std::cout << "缺点: 不能前向引用" << std::endl;

    std::cout << "\n--- 何时仍需尾置返回类型 ---" << std::endl << std::endl;

    std::cout << "1. 需要 decltype 精确类型时" << std::endl;
    std::cout << "2. 完美转发返回类型时" << std::endl;
    std::cout << "3. SFINAE 场景" << std::endl;

    std::cout << "\n大多数情况用 auto 即可" << std::endl;
}

// ============ 实际应用 ============

auto findValue(const std::map<std::string, int>& m, const std::string& key) {
    auto it = m.find(key);
    if (it != m.end()) {
        return it->second;
    }
    return 0;
}

auto processData(const std::vector<int>& data) {
    std::vector<int> result;
    for (int x : data) {
        if (x > 0) {
            result.push_back(x * 2);
        }
    }
    return result;
}

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- Map 查找 ---" << std::endl << std::endl;

    std::map<std::string, int> scores = {
        {"Alice", 95},
        {"Bob", 87},
        {"Charlie", 92}
    };

    std::cout << "findValue(scores, \"Alice\") = " << findValue(scores, "Alice") << std::endl;
    std::cout << "findValue(scores, \"David\") = " << findValue(scores, "David") << std::endl;

    std::cout << "\n--- 数据处理 ---" << std::endl << std::endl;

    std::vector<int> data = {-1, 2, -3, 4, 5, -6};

    std::cout << "原始数据: ";
    for (int x : data) std::cout << x << " ";
    std::cout << std::endl;

    auto processed = processData(data);

    std::cout << "处理后: ";
    for (int x : processed) std::cout << x << " ";
    std::cout << std::endl;

    std::cout << "\nauto 返回类型简化代码" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 类型明显时使用 auto" << std::endl;
    std::cout << "   简化声明" << std::endl;

    std::cout << "\n2. 模板函数使用 auto" << std::endl;
    std::cout << "   避免复杂推导" << std::endl;

    std::cout << "\n3. Lambda 返回类型推导" << std::endl;
    std::cout << "   更简洁" << std::endl;

    std::cout << "\n4. 单一 return 语句" << std::endl;
    std::cout << "   类型清晰" << std::endl;

    std::cout << "\n5. 配合 decltype(auto)" << std::endl;
    std::cout << "   需要引用时" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. auto 去除引用" << std::endl;
    std::cout << "   返回引用需用 auto&" << std::endl;

    std::cout << "\n2. auto 去除顶层 const" << std::endl;
    std::cout << "   需要时显式指定" << std::endl;

    std::cout << "\n3. 递归函数要小心" << std::endl;
    std::cout << "   基础情况在前" << std::endl;

    std::cout << "\n4. 降低可读性" << std::endl;
    std::cout << "   类型不明显时" << std::endl;

    std::cout << "\n5. 声明和定义分离限制" << std::endl;
    std::cout << "   在头文件中可能有问题" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 简单函数" << std::endl;
    std::cout << "  • Lambda 表达式" << std::endl;
    std::cout << "  • 模板函数" << std::endl;
    std::cout << "  • 类型推导明显" << std::endl;

    std::cout << "\n\n💡 避免使用:" << std::endl;
    std::cout << "  • API 接口函数" << std::endl;
    std::cout << "  • 类型不明显" << std::endl;
    std::cout << "  • 需要明确文档" << std::endl;

    std::cout << "\nauto 返回类型：简化但需谨慎！" << std::endl;
}

int main() {
    std::cout << "=== C++14: auto 返回类型推导 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicDeduction();
    demonstrateDeductionRules();
    demonstrateLambdaDeduction();
    demonstrateTemplateDeduction();
    demonstrateTrailingReturn();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. auto 从 return 推导类型" << std::endl;
    std::cout << "2. 去除引用和顶层 const" << std::endl;
    std::cout << "3. 简化函数声明" << std::endl;
    std::cout << "4. Lambda 也支持" << std::endl;
    std::cout << "5. 模板函数友好" << std::endl;
    std::cout << "6. 不需要尾置返回类型" << std::endl;
    std::cout << "7. 多返回需类型一致" << std::endl;
    std::cout << "8. 注意可读性" << std::endl;
    std::cout << "\nauto 返回类型：现代 C++ 的简洁之道！" << std::endl;

    return 0;
}
