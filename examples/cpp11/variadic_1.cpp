/**
 * 示例: cpp11_variadic_1.cpp
 * 主题: 可变参数模板基础 - 参数包
 *
 * 知识点:
 * - 可变参数模板的概念
 * - 参数包 (Parameter Pack)
 * - 包展开 (Pack Expansion)
 * - sizeof... 运算符
 * - 递归展开模式
 * - 基本应用场景
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_variadic_1
 */

#include <iostream>
#include <string>
#include <typeinfo>
#include <cxxabi.h>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// 辅助函数：获取类型名称
template<typename T>
std::string getTypeName() {
    int status;
    char* demangled = abi::__cxa_demangle(typeid(T).name(), nullptr, nullptr, &status);
    std::string result = (status == 0) ? demangled : typeid(T).name();
    free(demangled);
    return result;
}

void demonstrateBasicConcept() {
    printSeparator("可变参数模板基础概念");

    std::cout << "可变参数模板 (Variadic Templates):" << std::endl;
    std::cout << "• 允许模板接受任意数量的参数" << std::endl;
    std::cout << "• C++11 重要新特性" << std::endl;
    std::cout << "• 替代 C 风格可变参数（...）" << std::endl;
    std::cout << "• 类型安全" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>  // 模板参数包" << std::endl;
    std::cout << "void func(Args... args);    // 函数参数包" << std::endl;

    std::cout << "\n术语解释:" << std::endl;
    std::cout << "• typename... Args  模板参数包 (Template Parameter Pack)" << std::endl;
    std::cout << "• Args... args      函数参数包 (Function Parameter Pack)" << std::endl;
    std::cout << "• args...           包展开 (Pack Expansion)" << std::endl;
    std::cout << "• sizeof...(Args)   获取参数个数" << std::endl;

    std::cout << "\n--- 与 C 风格可变参数对比 ---" << std::endl << std::endl;

    std::cout << "C 风格（不安全）:" << std::endl;
    std::cout << "int printf(const char* fmt, ...);  // 无类型检查" << std::endl;

    std::cout << "\nC++11 可变参数模板（安全）:" << std::endl;
    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void print(Args... args);  // 类型安全" << std::endl;

    std::cout << "\n优势:" << std::endl;
    std::cout << "• 编译期类型检查" << std::endl;
    std::cout << "• 可以获取每个参数的类型" << std::endl;
    std::cout << "• 不需要格式字符串" << std::endl;
    std::cout << "• 支持任意类型" << std::endl;
}

// ============ 基本示例：print 函数 ============

// 基础情况（递归终止）
void print() {
    std::cout << std::endl;
}

// 递归情况
template<typename T, typename... Args>
void print(T first, Args... rest) {
    std::cout << first;
    if (sizeof...(rest) > 0) {
        std::cout << ", ";
    }
    print(rest...);  // 递归调用，展开剩余参数
}

void demonstrateRecursiveUnpacking() {
    printSeparator("递归展开模式");

    std::cout << "最常见的可变参数处理方式：递归展开" << std::endl << std::endl;

    std::cout << "// 基础情况（递归终止）" << std::endl;
    std::cout << "void print() {" << std::endl;
    std::cout << "    std::cout << std::endl;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n// 递归情况" << std::endl;
    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "void print(T first, Args... rest) {" << std::endl;
    std::cout << "    std::cout << first;" << std::endl;
    std::cout << "    print(rest...);  // 递归调用" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 调用过程分析 ---" << std::endl << std::endl;

    std::cout << "print(1, \"hello\", 3.14);" << std::endl;
    std::cout << "展开过程:" << std::endl;
    std::cout << "1. print(1, \"hello\", 3.14)" << std::endl;
    std::cout << "   first=1, rest={\"hello\", 3.14}" << std::endl;
    std::cout << "2. print(\"hello\", 3.14)" << std::endl;
    std::cout << "   first=\"hello\", rest={3.14}" << std::endl;
    std::cout << "3. print(3.14)" << std::endl;
    std::cout << "   first=3.14, rest={}" << std::endl;
    std::cout << "4. print()  // 调用基础情况" << std::endl;

    std::cout << "\n实际输出: ";
    print(1, "hello", 3.14);

    std::cout << "\n--- 更多示例 ---" << std::endl << std::endl;

    std::cout << "print(42): ";
    print(42);

    std::cout << "print(\"a\", \"b\", \"c\"): ";
    print("a", "b", "c");

    std::cout << "print(1, 2, 3, 4, 5): ";
    print(1, 2, 3, 4, 5);

    std::cout << "\n递归展开是最基本也是最常用的模式" << std::endl;
}

void demonstrateSizeofPack() {
    printSeparator("sizeof... 运算符");

    std::cout << "sizeof...(pack): 获取参数包中的参数个数" << std::endl << std::endl;

    // 定义获取参数数量的函数
    auto countArgs = [](auto... args) {
        return sizeof...(args);
    };

    std::cout << "auto countArgs = [](auto... args) {" << std::endl;
    std::cout << "    return sizeof...(args);" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    std::cout << "countArgs()           = " << countArgs() << std::endl;
    std::cout << "countArgs(1)          = " << countArgs(1) << std::endl;
    std::cout << "countArgs(1, 2)       = " << countArgs(1, 2) << std::endl;
    std::cout << "countArgs(1, 2, 3)    = " << countArgs(1, 2, 3) << std::endl;
    std::cout << "countArgs(1, \"a\", 3.0)= " << countArgs(1, "a", 3.0) << std::endl;

    std::cout << "\n--- 模板中使用 sizeof... ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void func(Args... args) {" << std::endl;
    std::cout << "    constexpr size_t typeCount = sizeof...(Args);  // 类型参数个数" << std::endl;
    std::cout << "    constexpr size_t argCount = sizeof...(args);   // 函数参数个数" << std::endl;
    std::cout << "    // typeCount == argCount" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n注意: sizeof...(Args) 和 sizeof...(args) 返回相同的值" << std::endl;
}

// ============ 包展开示例 ============

template<typename... Args>
void demonstratePackExpansion(Args... args) {
    std::cout << "参数个数: " << sizeof...(args) << std::endl;
}

// 展开为数组初始化
template<typename... Args>
void expandToArray(Args... args) {
    // 将参数展开为数组
    int arr[] = { args... };
    std::cout << "数组内容: ";
    for (int i = 0; i < sizeof...(args); ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

// 展开时应用表达式
template<typename... Args>
void expandWithExpression(Args... args) {
    // 每个参数乘以2
    int arr[] = { (args * 2)... };
    std::cout << "每个参数 *2: ";
    for (int i = 0; i < sizeof...(args); ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

void demonstratePackExpansionPatterns() {
    printSeparator("包展开模式");

    std::cout << "包展开 (Pack Expansion): 将参数包展开为逗号分隔的列表" << std::endl;
    std::cout << "语法: pattern..." << std::endl << std::endl;

    std::cout << "--- 基本展开 ---" << std::endl << std::endl;

    std::cout << "args...    展开为: arg1, arg2, arg3, ..." << std::endl;
    std::cout << "&args...   展开为: &arg1, &arg2, &arg3, ..." << std::endl;
    std::cout << "f(args)... 展开为: f(arg1), f(arg2), f(arg3), ..." << std::endl;

    std::cout << "\n--- 展开为数组 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void expandToArray(Args... args) {" << std::endl;
    std::cout << "    int arr[] = { args... };  // 展开为初始化列表" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\nexpandToArray(1, 2, 3, 4, 5):" << std::endl;
    expandToArray(1, 2, 3, 4, 5);

    std::cout << "\n--- 展开时应用表达式 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void expandWithExpression(Args... args) {" << std::endl;
    std::cout << "    int arr[] = { (args * 2)... };  // 每个参数乘2" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\nexpandWithExpression(1, 2, 3, 4, 5):" << std::endl;
    expandWithExpression(1, 2, 3, 4, 5);

    std::cout << "\n展开模式是可变参数模板的核心" << std::endl;
}

// ============ 求和函数 ============

// 递归终止
template<typename T>
T sum(T value) {
    return value;
}

// 递归情况
template<typename T, typename... Args>
T sum(T first, Args... rest) {
    return first + sum(rest...);
}

// ============ 求最大值 ============

template<typename T>
T maximum(T value) {
    return value;
}

template<typename T, typename... Args>
T maximum(T first, Args... rest) {
    T restMax = maximum(rest...);
    return (first > restMax) ? first : restMax;
}

// ============ 求最小值 ============

template<typename T>
T minimum(T value) {
    return value;
}

template<typename T, typename... Args>
T minimum(T first, Args... rest) {
    T restMin = minimum(rest...);
    return (first < restMin) ? first : restMin;
}

void demonstrateArithmeticFunctions() {
    printSeparator("算术函数示例");

    std::cout << "--- 求和函数 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "T sum(T value) { return value; }  // 终止" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "T sum(T first, Args... rest) {" << std::endl;
    std::cout << "    return first + sum(rest...);  // 递归" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n调用示例:" << std::endl;
    std::cout << "sum(1, 2, 3)       = " << sum(1, 2, 3) << std::endl;
    std::cout << "sum(1, 2, 3, 4, 5) = " << sum(1, 2, 3, 4, 5) << std::endl;
    std::cout << "sum(1.1, 2.2, 3.3) = " << sum(1.1, 2.2, 3.3) << std::endl;

    std::cout << "\n--- 求最大值 ---" << std::endl << std::endl;

    std::cout << "maximum(3, 1, 4, 1, 5, 9) = " << maximum(3, 1, 4, 1, 5, 9) << std::endl;
    std::cout << "maximum(10, 20, 15)       = " << maximum(10, 20, 15) << std::endl;

    std::cout << "\n--- 求最小值 ---" << std::endl << std::endl;

    std::cout << "minimum(3, 1, 4, 1, 5, 9) = " << minimum(3, 1, 4, 1, 5, 9) << std::endl;
    std::cout << "minimum(10, 20, 15)       = " << minimum(10, 20, 15) << std::endl;

    std::cout << "\n递归展开可以实现各种聚合操作" << std::endl;
}

// ============ 打印类型信息 ============

void printTypes() {
    std::cout << "(无参数)" << std::endl;
}

template<typename T, typename... Args>
void printTypes() {
    std::cout << getTypeName<T>();
    if (sizeof...(Args) > 0) {
        std::cout << ", ";
    }
    printTypes<Args...>();
}

// 打印值和类型
void printValuesAndTypes() {
    std::cout << std::endl;
}

template<typename T, typename... Args>
void printValuesAndTypes(T first, Args... rest) {
    std::cout << "  值: " << first << ", 类型: " << getTypeName<T>() << std::endl;
    printValuesAndTypes(rest...);
}

void demonstrateTypeInspection() {
    printSeparator("类型检查");

    std::cout << "可变参数模板可以在编译期获取每个参数的类型" << std::endl << std::endl;

    std::cout << "--- 打印类型列表 ---" << std::endl << std::endl;

    std::cout << "printTypes<int, double, std::string>():" << std::endl;
    std::cout << "  ";
    printTypes<int, double, std::string>();

    std::cout << "\nprintTypes<char, bool, float, long>():" << std::endl;
    std::cout << "  ";
    printTypes<char, bool, float, long>();

    std::cout << "\n--- 打印值和类型 ---" << std::endl << std::endl;

    std::cout << "printValuesAndTypes(42, 3.14, \"hello\", true):" << std::endl;
    printValuesAndTypes(42, 3.14, "hello", true);

    std::cout << "\n与 C 风格可变参数不同，这里完全类型安全" << std::endl;
}

// ============ 类模板中的可变参数 ============

// 元组类（简化版）
template<typename... Types>
class SimpleTuple;

// 空元组
template<>
class SimpleTuple<> {
public:
    void print() const {
        std::cout << "(空元组)";
    }
};

// 递归定义
template<typename Head, typename... Tail>
class SimpleTuple<Head, Tail...> : public SimpleTuple<Tail...> {
public:
    SimpleTuple(Head head, Tail... tail)
        : SimpleTuple<Tail...>(tail...), head_(head) {}

    Head head() const { return head_; }

    void print() const {
        std::cout << head_;
        if (sizeof...(Tail) > 0) {
            std::cout << ", ";
        }
        SimpleTuple<Tail...>::print();
    }

private:
    Head head_;
};

void demonstrateClassTemplate() {
    printSeparator("类模板中的可变参数");

    std::cout << "可变参数模板也可以用于类模板" << std::endl << std::endl;

    std::cout << "--- 简化版元组 ---" << std::endl << std::endl;

    std::cout << "template<typename... Types>" << std::endl;
    std::cout << "class SimpleTuple;" << std::endl << std::endl;

    std::cout << "// 空元组（基础情况）" << std::endl;
    std::cout << "template<>" << std::endl;
    std::cout << "class SimpleTuple<> { };" << std::endl << std::endl;

    std::cout << "// 递归定义" << std::endl;
    std::cout << "template<typename Head, typename... Tail>" << std::endl;
    std::cout << "class SimpleTuple<Head, Tail...>" << std::endl;
    std::cout << "    : public SimpleTuple<Tail...> {" << std::endl;
    std::cout << "    Head head_;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    SimpleTuple<int, double, std::string> tuple1(42, 3.14, "hello");
    std::cout << "SimpleTuple<int, double, std::string> tuple1(42, 3.14, \"hello\");" << std::endl;
    std::cout << "tuple1.print(): ";
    tuple1.print();
    std::cout << std::endl;

    SimpleTuple<char, bool> tuple2('A', true);
    std::cout << "\nSimpleTuple<char, bool> tuple2('A', true);" << std::endl;
    std::cout << "tuple2.print(): ";
    tuple2.print();
    std::cout << std::endl;

    std::cout << "\nstd::tuple 就是基于这种技术实现的" << std::endl;
}

// ============ 实用工具函数 ============

// 检查所有参数是否相等
template<typename T>
bool allEqual(T value) {
    return true;
}

template<typename T, typename... Args>
bool allEqual(T first, T second, Args... rest) {
    return (first == second) && allEqual(second, rest...);
}

// 检查是否包含某个值
template<typename T>
bool contains(T target, T value) {
    return target == value;
}

template<typename T, typename... Args>
bool contains(T target, T first, Args... rest) {
    return (target == first) || contains(target, rest...);
}

// 统计满足条件的参数个数
template<typename Pred>
int countIf(Pred) {
    return 0;
}

template<typename Pred, typename T, typename... Args>
int countIf(Pred pred, T first, Args... rest) {
    return (pred(first) ? 1 : 0) + countIf(pred, rest...);
}

void demonstrateUtilityFunctions() {
    printSeparator("实用工具函数");

    std::cout << "--- allEqual: 检查所有参数是否相等 ---" << std::endl << std::endl;

    std::cout << "allEqual(1, 1, 1)       = " << std::boolalpha << allEqual(1, 1, 1) << std::endl;
    std::cout << "allEqual(1, 2, 1)       = " << allEqual(1, 2, 1) << std::endl;
    std::cout << "allEqual(5, 5, 5, 5, 5) = " << allEqual(5, 5, 5, 5, 5) << std::endl;

    std::cout << "\n--- contains: 检查是否包含某值 ---" << std::endl << std::endl;

    std::cout << "contains(3, 1, 2, 3, 4, 5) = " << contains(3, 1, 2, 3, 4, 5) << std::endl;
    std::cout << "contains(6, 1, 2, 3, 4, 5) = " << contains(6, 1, 2, 3, 4, 5) << std::endl;

    std::cout << "\n--- countIf: 统计满足条件的个数 ---" << std::endl << std::endl;

    auto isPositive = [](int x) { return x > 0; };
    auto isEven = [](int x) { return x % 2 == 0; };

    std::cout << "正数个数 in (-1, 0, 1, 2, 3): "
              << countIf(isPositive, -1, 0, 1, 2, 3) << std::endl;
    std::cout << "偶数个数 in (1, 2, 3, 4, 5, 6): "
              << countIf(isEven, 1, 2, 3, 4, 5, 6) << std::endl;

    std::cout << "\n可变参数模板让这些工具函数变得简洁优雅" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "推荐做法:" << std::endl << std::endl;

    std::cout << "1. 提供明确的基础情况" << std::endl;
    std::cout << "   void print() { }  // 空参数版本" << std::endl;
    std::cout << "   template<typename T>" << std::endl;
    std::cout << "   T sum(T value) { return value; }  // 单参数版本" << std::endl;

    std::cout << "\n2. 使用 sizeof... 检查参数个数" << std::endl;
    std::cout << "   if (sizeof...(args) > 0) {" << std::endl;
    std::cout << "       // 有更多参数" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n3. 分离第一个参数和其余参数" << std::endl;
    std::cout << "   template<typename T, typename... Args>" << std::endl;
    std::cout << "   void func(T first, Args... rest);" << std::endl;

    std::cout << "\n4. 使用完美转发（下一节详细讲解）" << std::endl;
    std::cout << "   template<typename... Args>" << std::endl;
    std::cout << "   void wrapper(Args&&... args) {" << std::endl;
    std::cout << "       func(std::forward<Args>(args)...);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n\n注意事项:" << std::endl << std::endl;

    std::cout << "1. 确保递归终止" << std::endl;
    std::cout << "   • 必须有处理0参数或1参数的基础情况" << std::endl;
    std::cout << "   • 否则会无限递归导致编译错误" << std::endl;

    std::cout << "\n2. 避免模板展开过深" << std::endl;
    std::cout << "   • 每次递归产生新的模板实例" << std::endl;
    std::cout << "   • 参数过多会增加编译时间" << std::endl;

    std::cout << "\n3. 参数类型一致性" << std::endl;
    std::cout << "   • sum(1, 2.5, 3) 可能有类型转换问题" << std::endl;
    std::cout << "   • 必要时使用 static_cast" << std::endl;

    std::cout << "\n4. C++17 有更简洁的语法" << std::endl;
    std::cout << "   • 折叠表达式 (Fold Expression)" << std::endl;
    std::cout << "   • if constexpr" << std::endl;

    std::cout << "\n\n可变参数模板是现代C++的重要特性！" << std::endl;
}

void demonstrateComparisonWithC() {
    printSeparator("与 C 风格可变参数对比");

    std::cout << "--- C 风格（不推荐）---" << std::endl << std::endl;

    std::cout << "#include <cstdarg>" << std::endl;
    std::cout << "int sum_c(int count, ...) {" << std::endl;
    std::cout << "    va_list args;" << std::endl;
    std::cout << "    va_start(args, count);" << std::endl;
    std::cout << "    int total = 0;" << std::endl;
    std::cout << "    for (int i = 0; i < count; ++i) {" << std::endl;
    std::cout << "        total += va_arg(args, int);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "    va_end(args);" << std::endl;
    std::cout << "    return total;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n问题:" << std::endl;
    std::cout << "• 必须手动指定参数个数" << std::endl;
    std::cout << "• 无类型检查" << std::endl;
    std::cout << "• 不支持非 POD 类型" << std::endl;
    std::cout << "• 容易出错" << std::endl;

    std::cout << "\n--- C++11 风格（推荐）---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "auto sum_cpp(Args... args) {" << std::endl;
    std::cout << "    return (args + ...);  // C++17 折叠表达式" << std::endl;
    std::cout << "    // 或使用递归展开（C++11）" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n优势:" << std::endl;
    std::cout << "• 自动推导参数个数" << std::endl;
    std::cout << "• 编译期类型检查" << std::endl;
    std::cout << "• 支持任何类型" << std::endl;
    std::cout << "• 类型安全" << std::endl;

    std::cout << "\n实际调用:" << std::endl;
    std::cout << "sum(1, 2, 3, 4, 5) = " << sum(1, 2, 3, 4, 5) << std::endl;

    std::cout << "\n永远优先使用可变参数模板！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 可变参数模板基础 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateRecursiveUnpacking();
    demonstrateSizeofPack();
    demonstratePackExpansionPatterns();
    demonstrateArithmeticFunctions();
    demonstrateTypeInspection();
    demonstrateClassTemplate();
    demonstrateUtilityFunctions();
    demonstrateComparisonWithC();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. typename... Args 定义模板参数包" << std::endl;
    std::cout << "2. Args... args 定义函数参数包" << std::endl;
    std::cout << "3. args... 展开参数包" << std::endl;
    std::cout << "4. sizeof...(args) 获取参数个数" << std::endl;
    std::cout << "5. 递归展开是最常见的处理模式" << std::endl;
    std::cout << "6. 必须提供递归终止条件（基础情况）" << std::endl;
    std::cout << "7. 可变参数模板是类型安全的" << std::endl;
    std::cout << "8. 替代 C 风格可变参数" << std::endl;
    std::cout << "\n可变参数模板：类型安全的可变参数！" << std::endl;

    return 0;
}
