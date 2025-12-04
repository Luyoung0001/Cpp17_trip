/**
 * 示例: cpp11_variadic_3.cpp
 * 主题: sizeof... 运算符
 *
 * 知识点:
 * - sizeof... 获取参数包大小
 * - 编译期常量
 * - 与普通 sizeof 的区别
 * - 类型参数包 vs 函数参数包
 * - sizeof... 的应用场景
 * - 条件编译
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_variadic_3
 */

#include <iostream>
#include <string>
#include <array>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasics() {
    printSeparator("sizeof... 基础");

    std::cout << "sizeof... 运算符:" << std::endl;
    std::cout << "• 获取参数包中的元素个数" << std::endl;
    std::cout << "• 编译期常量表达式" << std::endl;
    std::cout << "• 适用于类型参数包和函数参数包" << std::endl;
    std::cout << "• C++11 引入" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void func(Args... args) {" << std::endl;
    std::cout << "    constexpr size_t typeCount = sizeof...(Args);  // 类型参数包" << std::endl;
    std::cout << "    constexpr size_t argCount = sizeof...(args);   // 函数参数包" << std::endl;
    std::cout << "    // typeCount == argCount 总是成立" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n注意: sizeof...(Args) 和 sizeof...(args) 总是返回相同的值" << std::endl;
}

// ============ 基本示例 ============

template<typename... Args>
void printCount(Args... args) {
    std::cout << "参数个数: " << sizeof...(Args) << std::endl;
    std::cout << "参数个数: " << sizeof...(args) << " (相同)" << std::endl;
}

void demonstrateBasicUsage() {
    printSeparator("基本用法");

    std::cout << "--- 获取参数个数 ---" << std::endl << std::endl;

    std::cout << "printCount():" << std::endl;
    printCount();

    std::cout << "\nprintCount(1):" << std::endl;
    printCount(1);

    std::cout << "\nprintCount(1, 2, 3):" << std::endl;
    printCount(1, 2, 3);

    std::cout << "\nprintCount(\"a\", 2, 3.14, 'x', true):" << std::endl;
    printCount("a", 2, 3.14, 'x', true);

    std::cout << "\nsizeof... 返回编译期常量" << std::endl;
}

// ============ sizeof vs sizeof... ============

template<typename... Args>
void demonstrateSizeofDifference(Args... args) {
    std::cout << "sizeof...(Args) = " << sizeof...(Args) << std::endl;
    std::cout << "sizeof...(args) = " << sizeof...(args) << std::endl;

    // sizeof(args) 会导致编译错误
    // std::cout << sizeof(args) << std::endl;  // 错误！

    std::cout << "sizeof(int) = " << sizeof(int) << " 字节" << std::endl;
}

void demonstrateSizeofComparison() {
    printSeparator("sizeof vs sizeof...");

    std::cout << "--- 区别 ---" << std::endl << std::endl;

    std::cout << "sizeof(type):     获取类型的字节大小" << std::endl;
    std::cout << "sizeof(expr):     获取表达式结果类型的字节大小" << std::endl;
    std::cout << "sizeof...(pack):  获取参数包中的元素个数" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    std::cout << "demonstrateSizeofDifference(1, 2, 3):" << std::endl;
    demonstrateSizeofDifference(1, 2, 3);

    std::cout << "\n--- 编译错误示例 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void func(Args... args) {" << std::endl;
    std::cout << "    // sizeof(Args);   // ❌ 错误！Args 是参数包" << std::endl;
    std::cout << "    // sizeof(args);   // ❌ 错误！args 是参数包" << std::endl;
    std::cout << "    sizeof...(Args);   // ✅ 正确！获取个数" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\nsizeof... 专门用于参数包" << std::endl;
}

// ============ 编译期分支 ============

template<typename... Args>
void processArgs(Args... args) {
    if constexpr (sizeof...(Args) == 0) {
        std::cout << "  (无参数)" << std::endl;
    } else if constexpr (sizeof...(Args) == 1) {
        std::cout << "  (单个参数)" << std::endl;
    } else {
        std::cout << "  (多个参数: " << sizeof...(Args) << " 个)" << std::endl;
    }
}

void demonstrateCompileTimeBranch() {
    printSeparator("编译期分支");

    std::cout << "sizeof... 是编译期常量，可用于编译期条件判断" << std::endl << std::endl;

    std::cout << "--- 使用 if constexpr (C++17) ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void processArgs(Args... args) {" << std::endl;
    std::cout << "    if constexpr (sizeof...(Args) == 0) {" << std::endl;
    std::cout << "        // 无参数分支" << std::endl;
    std::cout << "    } else if constexpr (sizeof...(Args) == 1) {" << std::endl;
    std::cout << "        // 单参数分支" << std::endl;
    std::cout << "    } else {" << std::endl;
    std::cout << "        // 多参数分支" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 调用 ---" << std::endl << std::endl;

    std::cout << "processArgs():" << std::endl;
    processArgs();

    std::cout << "processArgs(42):" << std::endl;
    processArgs(42);

    std::cout << "processArgs(1, 2, 3):" << std::endl;
    processArgs(1, 2, 3);

    std::cout << "\n编译器为每个分支生成不同的代码" << std::endl;
}

// ============ 数组大小 ============

template<typename... Args>
auto makeArray(Args... args) {
    return std::array<int, sizeof...(Args)>{args...};
}

template<typename... Args>
void demonstrateArraySize(Args... args) {
    // 使用 sizeof... 确定数组大小
    constexpr size_t count = sizeof...(Args);
    int arr[count] = {args...};

    std::cout << "创建了大小为 " << count << " 的数组: { ";
    for (size_t i = 0; i < count; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "}" << std::endl;
}

void demonstrateArrayCreation() {
    printSeparator("确定数组大小");

    std::cout << "sizeof... 可用于确定数组大小" << std::endl << std::endl;

    std::cout << "--- 创建 C 数组 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void func(Args... args) {" << std::endl;
    std::cout << "    constexpr size_t count = sizeof...(Args);" << std::endl;
    std::cout << "    int arr[count] = {args...};  // 固定大小数组" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n调用:" << std::endl;
    demonstrateArraySize(1, 2, 3, 4, 5);

    std::cout << "\n--- 创建 std::array ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "auto makeArray(Args... args) {" << std::endl;
    std::cout << "    return std::array<int, sizeof...(Args)>{args...};" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n调用:" << std::endl;
    auto arr = makeArray(10, 20, 30);
    std::cout << "auto arr = makeArray(10, 20, 30);" << std::endl;
    std::cout << "arr.size() = " << arr.size() << std::endl;
    std::cout << "arr 内容: ";
    for (int val : arr) {
        std::cout << val << " ";
    }
    std::cout << std::endl;

    std::cout << "\n编译期确定数组大小，零运行时开销" << std::endl;
}

// ============ static_assert ============

template<typename... Args>
void requireNonEmpty(Args... args) {
    static_assert(sizeof...(Args) > 0, "至少需要一个参数！");
    std::cout << "  接收到 " << sizeof...(Args) << " 个参数" << std::endl;
}

template<typename... Args>
void requireExactly3(Args... args) {
    static_assert(sizeof...(Args) == 3, "必须恰好3个参数！");
    std::cout << "  接收到正确数量的参数" << std::endl;
}

template<size_t N, typename... Args>
void requireAtLeast(Args... args) {
    static_assert(sizeof...(Args) >= N, "参数数量不足！");
    std::cout << "  参数数量满足要求: " << sizeof...(Args) << " >= " << N << std::endl;
}

void demonstrateStaticAssert() {
    printSeparator("static_assert 验证");

    std::cout << "sizeof... 配合 static_assert 进行编译期检查" << std::endl << std::endl;

    std::cout << "--- 要求非空 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void requireNonEmpty(Args... args) {" << std::endl;
    std::cout << "    static_assert(sizeof...(Args) > 0, \"至少需要一个参数！\");" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\nrequireNonEmpty(1, 2):" << std::endl;
    requireNonEmpty(1, 2);

    std::cout << "\n// requireNonEmpty();  // ❌ 编译错误：至少需要一个参数！" << std::endl;

    std::cout << "\n--- 要求恰好N个参数 ---" << std::endl << std::endl;

    std::cout << "requireExactly3(1, 2, 3):" << std::endl;
    requireExactly3(1, 2, 3);

    std::cout << "\n// requireExactly3(1, 2);  // ❌ 编译错误：必须恰好3个参数！" << std::endl;

    std::cout << "\n--- 要求至少N个参数 ---" << std::endl << std::endl;

    std::cout << "requireAtLeast<2>(1, 2, 3):" << std::endl;
    requireAtLeast<2>(1, 2, 3);

    std::cout << "\n// requireAtLeast<5>(1, 2);  // ❌ 编译错误：参数数量不足！" << std::endl;

    std::cout << "\n编译期验证，零运行时开销" << std::endl;
}

// ============ 递归终止条件 ============

// 基础情况：0个参数
void printRecursive() {
    std::cout << "(完成)" << std::endl;
}

// 递归情况：至少1个参数
template<typename T, typename... Args>
void printRecursive(T first, Args... rest) {
    std::cout << first;
    if (sizeof...(rest) > 0) {
        std::cout << ", ";
    }
    printRecursive(rest...);
}

void demonstrateRecursionTermination() {
    printSeparator("递归终止条件");

    std::cout << "sizeof... 用于判断是否还有更多参数" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "void printRecursive(T first, Args... rest) {" << std::endl;
    std::cout << "    std::cout << first;" << std::endl;
    std::cout << "    if (sizeof...(rest) > 0) {  // 检查是否还有参数" << std::endl;
    std::cout << "        std::cout << \", \";" << std::endl;
    std::cout << "        printRecursive(rest...);  // 递归" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 调用 ---" << std::endl << std::endl;

    std::cout << "printRecursive(1, 2, 3, 4, 5): ";
    printRecursive(1, 2, 3, 4, 5);

    std::cout << "printRecursive(\"a\", \"b\", \"c\"): ";
    printRecursive("a", "b", "c");

    std::cout << "\nsizeof...(rest) 用于判断递归是否结束" << std::endl;
}

// ============ 类型检查 ============

template<typename... Args>
struct AllSameSize {
    static constexpr bool value = true;
};

template<typename T1, typename T2, typename... Rest>
struct AllSameSize<T1, T2, Rest...> {
    static constexpr bool value =
        (sizeof(T1) == sizeof(T2)) && AllSameSize<T2, Rest...>::value;
};

template<typename... Args>
void checkSizes(Args... args) {
    std::cout << "参数个数: " << sizeof...(Args) << std::endl;

    if constexpr (sizeof...(Args) > 1) {
        std::cout << "所有类型大小相同: "
                  << std::boolalpha << AllSameSize<Args...>::value << std::endl;
    }
}

void demonstrateTypeChecking() {
    printSeparator("类型检查");

    std::cout << "sizeof... 配合模板元编程进行类型检查" << std::endl << std::endl;

    std::cout << "--- 检查类型数量 ---" << std::endl << std::endl;

    std::cout << "checkSizes(1, 2, 3):" << std::endl;
    checkSizes(1, 2, 3);

    std::cout << "\ncheckSizes(1, 2.0, 3L):" << std::endl;
    checkSizes(1, 2.0, 3L);

    std::cout << "\ncheckSizes(char(), int(), long()):" << std::endl;
    checkSizes(char(), int(), long());

    std::cout << "\n可以在编译期检查类型属性" << std::endl;
}

// ============ 条件分发 ============

// 空参数情况
template<typename... Args>
std::enable_if_t<sizeof...(Args) == 0>
dispatch(Args... args) {
    std::cout << "  无参数版本" << std::endl;
}

// 单参数情况
template<typename... Args>
std::enable_if_t<sizeof...(Args) == 1>
dispatch(Args... args) {
    std::cout << "  单参数版本" << std::endl;
}

// 多参数情况
template<typename... Args>
std::enable_if_t<(sizeof...(Args) > 1)>
dispatch(Args... args) {
    std::cout << "  多参数版本 (" << sizeof...(Args) << " 个)" << std::endl;
}

void demonstrateEnableIf() {
    printSeparator("条件分发 (C++11)");

    std::cout << "使用 std::enable_if 和 sizeof... 实现重载" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "// 无参数版本" << std::endl;
    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "std::enable_if_t<sizeof...(Args) == 0>" << std::endl;
    std::cout << "dispatch(Args... args);" << std::endl;

    std::cout << "\n// 单参数版本" << std::endl;
    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "std::enable_if_t<sizeof...(Args) == 1>" << std::endl;
    std::cout << "dispatch(Args... args);" << std::endl;

    std::cout << "\n// 多参数版本" << std::endl;
    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "std::enable_if_t<(sizeof...(Args) > 1)>" << std::endl;
    std::cout << "dispatch(Args... args);" << std::endl;

    std::cout << "\n--- 调用 ---" << std::endl << std::endl;

    std::cout << "dispatch():" << std::endl;
    dispatch();

    std::cout << "dispatch(42):" << std::endl;
    dispatch(42);

    std::cout << "dispatch(1, 2, 3):" << std::endl;
    dispatch(1, 2, 3);

    std::cout << "\nC++17 后可用 if constexpr 替代" << std::endl;
}

// ============ 元组大小 ============

template<typename... Types>
class SimpleTuple;

template<>
class SimpleTuple<> {
public:
    static constexpr size_t size = 0;
};

template<typename Head, typename... Tail>
class SimpleTuple<Head, Tail...> : public SimpleTuple<Tail...> {
public:
    static constexpr size_t size = 1 + sizeof...(Tail);

    SimpleTuple(Head head, Tail... tail)
        : SimpleTuple<Tail...>(tail...), head_(head) {}

    Head head() const { return head_; }

private:
    Head head_;
};

void demonstrateTupleSize() {
    printSeparator("元组大小");

    std::cout << "sizeof... 用于实现元组大小" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename Head, typename... Tail>" << std::endl;
    std::cout << "class SimpleTuple<Head, Tail...> {" << std::endl;
    std::cout << "    static constexpr size_t size = 1 + sizeof...(Tail);" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    SimpleTuple<int, double, std::string> tuple1(42, 3.14, "hello");
    std::cout << "SimpleTuple<int, double, std::string> tuple1(...);" << std::endl;
    std::cout << "tuple1.size = " << decltype(tuple1)::size << std::endl;

    SimpleTuple<char, bool> tuple2('A', true);
    std::cout << "\nSimpleTuple<char, bool> tuple2(...);" << std::endl;
    std::cout << "tuple2.size = " << decltype(tuple2)::size << std::endl;

    SimpleTuple<> tuple3;
    std::cout << "\nSimpleTuple<> tuple3;" << std::endl;
    std::cout << "tuple3.size = " << decltype(tuple3)::size << std::endl;

    std::cout << "\nstd::tuple 也使用 sizeof... 实现" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 使用 sizeof... 进行编译期检查" << std::endl;
    std::cout << "   static_assert(sizeof...(Args) > 0, \"需要至少一个参数\");" << std::endl;

    std::cout << "\n2. 确定数组/容器大小" << std::endl;
    std::cout << "   std::array<T, sizeof...(Args)> arr{args...};" << std::endl;

    std::cout << "\n3. 递归终止条件" << std::endl;
    std::cout << "   if (sizeof...(rest) > 0) {" << std::endl;
    std::cout << "       // 继续递归" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n4. 条件编译（C++17）" << std::endl;
    std::cout << "   if constexpr (sizeof...(Args) == 1) {" << std::endl;
    std::cout << "       // 单参数分支" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. sizeof... 是编译期常量" << std::endl;
    std::cout << "   • 可用于 constexpr 上下文" << std::endl;
    std::cout << "   • 可用于模板参数" << std::endl;

    std::cout << "\n2. 只能用于参数包" << std::endl;
    std::cout << "   • sizeof...(Args) ✅" << std::endl;
    std::cout << "   • sizeof(Args) ❌" << std::endl;

    std::cout << "\n3. 类型参数包和函数参数包" << std::endl;
    std::cout << "   • sizeof...(Args) 和 sizeof...(args) 相同" << std::endl;
    std::cout << "   • 使用哪个都可以" << std::endl;

    std::cout << "\n4. 零大小参数包" << std::endl;
    std::cout << "   • sizeof...(Args) 可以为 0" << std::endl;
    std::cout << "   • 需要处理空包情况" << std::endl;

    std::cout << "\n\n💡 应用场景:" << std::endl;
    std::cout << "  • 编译期参数验证" << std::endl;
    std::cout << "  • 确定数组大小" << std::endl;
    std::cout << "  • 递归终止判断" << std::endl;
    std::cout << "  • 元组/变体实现" << std::endl;
    std::cout << "  • 条件模板特化" << std::endl;

    std::cout << "\nsizeof... 是参数包操作的基础！" << std::endl;
}

int main() {
    std::cout << "=== C++11: sizeof... 运算符 ===" << std::endl;

    demonstrateBasics();
    demonstrateBasicUsage();
    demonstrateSizeofComparison();
    demonstrateCompileTimeBranch();
    demonstrateArrayCreation();
    demonstrateStaticAssert();
    demonstrateRecursionTermination();
    demonstrateTypeChecking();
    demonstrateEnableIf();
    demonstrateTupleSize();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. sizeof...(pack) 获取参数包中的元素个数" << std::endl;
    std::cout << "2. 返回值是编译期常量 (constexpr)" << std::endl;
    std::cout << "3. 适用于类型参数包和函数参数包" << std::endl;
    std::cout << "4. sizeof...(Args) == sizeof...(args)" << std::endl;
    std::cout << "5. 可用于 static_assert 编译期验证" << std::endl;
    std::cout << "6. 可用于确定数组大小" << std::endl;
    std::cout << "7. 可用于递归终止条件判断" << std::endl;
    std::cout << "8. 配合 enable_if 或 if constexpr 实现条件编译" << std::endl;
    std::cout << "\nsizeof... 是可变参数模板的重要工具！" << std::endl;

    return 0;
}
