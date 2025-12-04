/**
 * 示例: cpp14_return_3.cpp
 * 主题: 返回类型推导 - 多返回语句
 *
 * 知识点:
 * - 多个 return 的类型推导
 * - 类型一致性要求
 * - 条件分支中的推导
 * - 递归函数的推导
 * - 常见错误
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_return_3
 */

#include <iostream>
#include <string>
#include <vector>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("多返回语句推导");

    std::cout << "C++14 多返回语句推导规则:" << std::endl;
    std::cout << "• 所有 return 必须类型一致" << std::endl;
    std::cout << "• 从第一个 return 推导" << std::endl;
    std::cout << "• 后续 return 必须可转换" << std::endl;
    std::cout << "• 编译期检查" << std::endl;

    std::cout << "\n--- 基本规则 ---" << std::endl << std::endl;

    std::cout << "auto func() {" << std::endl;
    std::cout << "    if (condition)" << std::endl;
    std::cout << "        return 42;      // 推导为 int" << std::endl;
    std::cout << "    else" << std::endl;
    std::cout << "        return 3.14;    // 必须可转换为 int" << std::endl;
    std::cout << "}" << std::endl;
}

// ============ 基本多返回 ============

auto simpleIf(bool flag) {
    if (flag)
        return 42;    // 推导为 int
    else
        return 100;   // 也是 int，OK
}

auto mixedTypes(bool flag) {
    if (flag)
        return 42.0;    // 推导为 double
    else
        return 3.14;    // 也是 double，OK
}

void demonstrateBasicMultiReturn() {
    printSeparator("基本多返回");

    std::cout << "--- 相同类型 ---" << std::endl << std::endl;

    std::cout << "auto simpleIf(bool flag) {" << std::endl;
    std::cout << "    if (flag)" << std::endl;
    std::cout << "        return 42;" << std::endl;
    std::cout << "    else" << std::endl;
    std::cout << "        return 100;" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "simpleIf(true) = " << simpleIf(true) << std::endl;
    std::cout << "simpleIf(false) = " << simpleIf(false) << std::endl;

    std::cout << "\n--- 可转换类型 ---" << std::endl << std::endl;

    std::cout << "auto mixedTypes(bool flag) {" << std::endl;
    std::cout << "    if (flag)" << std::endl;
    std::cout << "        return 42;    // int" << std::endl;
    std::cout << "    else" << std::endl;
    std::cout << "        return 3.14;  // double → int" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "mixedTypes(true) = " << mixedTypes(true) << std::endl;
    std::cout << "mixedTypes(false) = " << mixedTypes(false) << " (截断)" << std::endl;

    std::cout << "\n第一个 return 决定类型" << std::endl;
}

// ============ Switch 语句 ============

auto categorize(int value) {
    switch (value) {
        case 0:
            return "zero";
        case 1:
            return "one";
        default:
            return "other";
    }
    // 所有分支都返回 const char*
}

auto compute(char op, int a, int b) {
    switch (op) {
        case '+':
            return a + b;
        case '-':
            return a - b;
        case '*':
            return a * b;
        case '/':
            return b != 0 ? a / b : 0;
        default:
            return 0;
    }
}

void demonstrateSwitch() {
    printSeparator("Switch 语句");

    std::cout << "--- 字符串分支 ---" << std::endl << std::endl;

    std::cout << "auto categorize(int value) {" << std::endl;
    std::cout << "    switch (value) {" << std::endl;
    std::cout << "        case 0: return \"zero\";" << std::endl;
    std::cout << "        case 1: return \"one\";" << std::endl;
    std::cout << "        default: return \"other\";" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "categorize(0) = " << categorize(0) << std::endl;
    std::cout << "categorize(1) = " << categorize(1) << std::endl;
    std::cout << "categorize(99) = " << categorize(99) << std::endl;

    std::cout << "\n--- 计算器 ---" << std::endl << std::endl;

    std::cout << "compute('+', 5, 3) = " << compute('+', 5, 3) << std::endl;
    std::cout << "compute('*', 5, 3) = " << compute('*', 5, 3) << std::endl;
    std::cout << "compute('/', 10, 2) = " << compute('/', 10, 2) << std::endl;

    std::cout << "\n所有分支类型必须一致" << std::endl;
}

// ============ 三元运算符 ============

auto maximum(int a, int b) {
    return a > b ? a : b;  // 两个分支都是 int
}

auto mixed_ternary(bool flag) {
    return flag ? 42 : 3.14;  // 返回 double (公共类型)
}

void demonstrateTernary() {
    printSeparator("三元运算符");

    std::cout << "--- 简单三元 ---" << std::endl << std::endl;

    std::cout << "auto maximum(int a, int b) {" << std::endl;
    std::cout << "    return a > b ? a : b;" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "maximum(10, 20) = " << maximum(10, 20) << std::endl;

    std::cout << "\n--- 类型提升 ---" << std::endl << std::endl;

    std::cout << "auto mixed_ternary(bool flag) {" << std::endl;
    std::cout << "    return flag ? 42 : 3.14;  // double" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    auto result = mixed_ternary(true);
    std::cout << "mixed_ternary(true) = " << result << std::endl;
    std::cout << "类型: " << (std::is_same<decltype(result), double>::value ? "double" : "other")
              << std::endl;

    std::cout << "\n三元运算符推导公共类型" << std::endl;
}

// ============ 递归函数 ============

auto factorial(int n) {
    if (n <= 1)
        return 1;         // 基础情况
    else
        return n * factorial(n - 1);  // 递归调用
}

auto fibonacci(int n) {
    if (n <= 1)
        return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

void demonstrateRecursion() {
    printSeparator("递归函数");

    std::cout << "--- 阶乘 ---" << std::endl << std::endl;

    std::cout << "auto factorial(int n) {" << std::endl;
    std::cout << "    if (n <= 1)" << std::endl;
    std::cout << "        return 1;" << std::endl;
    std::cout << "    else" << std::endl;
    std::cout << "        return n * factorial(n - 1);" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "factorial(5) = " << factorial(5) << std::endl;
    std::cout << "factorial(10) = " << factorial(10) << std::endl;

    std::cout << "\n--- 斐波那契 ---" << std::endl << std::endl;

    std::cout << "fibonacci 数列: ";
    for (int i = 0; i <= 10; ++i) {
        std::cout << fibonacci(i) << " ";
    }
    std::cout << std::endl;

    std::cout << "\n递归函数可以使用 auto" << std::endl;
    std::cout << "前提：基础情况先出现" << std::endl;
}

// ============ 常见错误 ============

void demonstrateCommonErrors() {
    printSeparator("常见错误");

    std::cout << "--- 错误 1: 不兼容类型 ---" << std::endl << std::endl;

    std::cout << "// 编译错误" << std::endl;
    std::cout << "auto bad1(bool flag) {" << std::endl;
    std::cout << "    if (flag)" << std::endl;
    std::cout << "        return 42;        // int" << std::endl;
    std::cout << "    else" << std::endl;
    std::cout << "        return \"text\";   // const char* ❌" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 错误 2: 递归但无基础情况 ---" << std::endl << std::endl;

    std::cout << "// 编译错误" << std::endl;
    std::cout << "auto bad2(int n) {" << std::endl;
    std::cout << "    return bad2(n - 1);  // ❌ 无法推导" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 错误 3: 缺少返回语句 ---" << std::endl << std::endl;

    std::cout << "// 编译错误或未定义行为" << std::endl;
    std::cout << "auto bad3(int x) {" << std::endl;
    std::cout << "    if (x > 0)" << std::endl;
    std::cout << "        return 1;" << std::endl;
    std::cout << "    // 缺少 else 分支 ❌" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 错误 4: 类型不明确 ---" << std::endl << std::endl;

    std::cout << "// 可能有歧义" << std::endl;
    std::cout << "auto bad4(bool flag) {" << std::endl;
    std::cout << "    if (flag)" << std::endl;
    std::cout << "        return std::vector<int>{1, 2};" << std::endl;
    std::cout << "    else" << std::endl;
    std::cout << "        return std::vector<int>{3, 4, 5};" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n确保所有分支类型一致" << std::endl;
}

// ============ 类型一致性 ============

auto consistent1(int x) {
    if (x > 0)
        return x;
    else if (x < 0)
        return -x;
    else
        return 0;
    // 所有分支都是 int
}

auto consistent2(bool flag) {
    std::string result;
    if (flag) {
        result = "true";
    } else {
        result = "false";
    }
    return result;  // 只有一个 return，推导为 string
}

void demonstrateConsistency() {
    printSeparator("类型一致性");

    std::cout << "--- 推荐：统一类型 ---" << std::endl << std::endl;

    std::cout << "auto consistent1(int x) {" << std::endl;
    std::cout << "    if (x > 0)" << std::endl;
    std::cout << "        return x;" << std::endl;
    std::cout << "    else if (x < 0)" << std::endl;
    std::cout << "        return -x;" << std::endl;
    std::cout << "    else" << std::endl;
    std::cout << "        return 0;" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "consistent1(5) = " << consistent1(5) << std::endl;
    std::cout << "consistent1(-5) = " << consistent1(-5) << std::endl;
    std::cout << "consistent1(0) = " << consistent1(0) << std::endl;

    std::cout << "\n--- 推荐：单一 return ---" << std::endl << std::endl;

    std::cout << "auto consistent2(bool flag) {" << std::endl;
    std::cout << "    std::string result;" << std::endl;
    std::cout << "    if (flag) {" << std::endl;
    std::cout << "        result = \"true\";" << std::endl;
    std::cout << "    } else {" << std::endl;
    std::cout << "        result = \"false\";" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "    return result;  // 明确类型" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "consistent2(true) = " << consistent2(true) << std::endl;

    std::cout << "\n单一 return 更清晰" << std::endl;
}

// ============ 实际应用 ============

auto getStatus(int code) {
    if (code >= 200 && code < 300)
        return "Success";
    else if (code >= 400 && code < 500)
        return "Client Error";
    else if (code >= 500)
        return "Server Error";
    else
        return "Unknown";
}

auto clamp(int value, int min, int max) {
    if (value < min)
        return min;
    else if (value > max)
        return max;
    else
        return value;
}

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- HTTP 状态码 ---" << std::endl << std::endl;

    std::cout << "getStatus(200) = " << getStatus(200) << std::endl;
    std::cout << "getStatus(404) = " << getStatus(404) << std::endl;
    std::cout << "getStatus(500) = " << getStatus(500) << std::endl;

    std::cout << "\n--- 范围限制 ---" << std::endl << std::endl;

    std::cout << "clamp(5, 0, 10) = " << clamp(5, 0, 10) << std::endl;
    std::cout << "clamp(-5, 0, 10) = " << clamp(-5, 0, 10) << std::endl;
    std::cout << "clamp(15, 0, 10) = " << clamp(15, 0, 10) << std::endl;

    std::cout << "\n多分支函数适合 auto" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 确保类型一致" << std::endl;
    std::cout << "   所有分支同类型" << std::endl;

    std::cout << "\n2. 递归先写基础情况" << std::endl;
    std::cout << "   让编译器能推导" << std::endl;

    std::cout << "\n3. 考虑单一 return" << std::endl;
    std::cout << "   更清晰的类型" << std::endl;

    std::cout << "\n4. 避免类型提升歧义" << std::endl;
    std::cout << "   显式转换更好" << std::endl;

    std::cout << "\n5. 复杂时显式类型" << std::endl;
    std::cout << "   提高可读性" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 第一个 return 决定类型" << std::endl;
    std::cout << "   后续必须兼容" << std::endl;

    std::cout << "\n2. 不兼容类型编译失败" << std::endl;
    std::cout << "   如 int 和 string" << std::endl;

    std::cout << "\n3. 递归需要基础情况" << std::endl;
    std::cout << "   否则无法推导" << std::endl;

    std::cout << "\n4. 所有路径必须有 return" << std::endl;
    std::cout << "   否则 UB" << std::endl;

    std::cout << "\n5. 可能降低可读性" << std::endl;
    std::cout << "   类型不明显" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 简单条件分支" << std::endl;
    std::cout << "  • 递归函数" << std::endl;
    std::cout << "  • 类型明显时" << std::endl;
    std::cout << "  • 避免重复类型" << std::endl;

    std::cout << "\n多返回语句：编译器的类型统一！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 多返回语句推导 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicMultiReturn();
    demonstrateSwitch();
    demonstrateTernary();
    demonstrateRecursion();
    demonstrateCommonErrors();
    demonstrateConsistency();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 所有 return 类型必须一致" << std::endl;
    std::cout << "2. 第一个 return 决定类型" << std::endl;
    std::cout << "3. 支持 if/switch/三元运算符" << std::endl;
    std::cout << "4. 递归函数可以使用" << std::endl;
    std::cout << "5. 类型不兼容编译失败" << std::endl;
    std::cout << "6. 需要基础情况在前" << std::endl;
    std::cout << "7. 单一 return 更清晰" << std::endl;
    std::cout << "8. 注意类型提升" << std::endl;
    std::cout << "\n多返回语句：灵活但需谨慎！" << std::endl;

    return 0;
}
