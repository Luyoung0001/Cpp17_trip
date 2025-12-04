/**
 * 示例: cpp11_misc_1.cpp
 * 主题: 其他特性 - static_assert 静态断言
 *
 * 知识点:
 * - static_assert 基本用法
 * - 编译期检查
 * - 与类型特征配合
 * - 模板参数验证
 * - 平台/配置检查
 * - 错误消息设计
 * - 与 assert 的区别
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_misc_1
 */

#include <iostream>
#include <string>
#include <type_traits>
#include <limits>
#include <cstdint>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("static_assert 基础");

    std::cout << "static_assert (静态断言):" << std::endl;
    std::cout << "• 编译期检查" << std::endl;
    std::cout << "• 条件为 false 时编译失败" << std::endl;
    std::cout << "• 自定义错误消息" << std::endl;
    std::cout << "• 不产生运行时代码" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "static_assert(condition, \"error message\");" << std::endl;
    std::cout << std::endl;
    std::cout << "// C++17 可以省略消息" << std::endl;
    std::cout << "// static_assert(condition);" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    // 这些在编译期检查
    static_assert(sizeof(int) >= 4, "int 至少需要 4 字节");
    static_assert(sizeof(void*) == 8 || sizeof(void*) == 4, "仅支持 32/64 位平台");

    std::cout << "static_assert(sizeof(int) >= 4, ...)  // 通过" << std::endl;
    std::cout << "static_assert(sizeof(void*) == 8 || sizeof(void*) == 4, ...)  // 通过" << std::endl;

    std::cout << "\n编译成功说明所有断言都通过" << std::endl;
}

// ============ 类型检查 ============

template<typename T>
T safeMultiply(T a, T b) {
    static_assert(std::is_arithmetic<T>::value,
                  "safeMultiply 只接受算术类型");
    return a * b;
}

template<typename T>
class IntegerContainer {
    static_assert(std::is_integral<T>::value,
                  "IntegerContainer 只接受整数类型");
public:
    void add(T value) { data_ = value; }
    T get() const { return data_; }
private:
    T data_{};
};

void demonstrateTypeCheck() {
    printSeparator("类型检查");

    std::cout << "使用 static_assert 约束类型" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "T safeMultiply(T a, T b) {" << std::endl;
    std::cout << "    static_assert(std::is_arithmetic<T>::value," << std::endl;
    std::cout << "                  \"只接受算术类型\");" << std::endl;
    std::cout << "    return a * b;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    int result1 = safeMultiply(3, 4);
    std::cout << "safeMultiply(3, 4) = " << result1 << std::endl;

    double result2 = safeMultiply(2.5, 3.0);
    std::cout << "safeMultiply(2.5, 3.0) = " << result2 << std::endl;

    // 以下会编译失败：
    // safeMultiply(std::string("a"), std::string("b"));

    std::cout << "\n--- 类模板约束 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "class IntegerContainer {" << std::endl;
    std::cout << "    static_assert(std::is_integral<T>::value," << std::endl;
    std::cout << "                  \"只接受整数类型\");" << std::endl;
    std::cout << "};" << std::endl;

    IntegerContainer<int> ic1;
    ic1.add(42);
    std::cout << "\nIntegerContainer<int> 创建成功" << std::endl;

    // 以下会编译失败：
    // IntegerContainer<double> ic2;

    std::cout << "\nstatic_assert 提供清晰的编译期错误" << std::endl;
}

// ============ 常用类型特征检查 ============

template<typename T>
void checkTypeTraits() {
    std::cout << "\n检查类型: " << typeid(T).name() << std::endl;

    // 各种类型检查示例
    static_assert(std::is_default_constructible<T>::value || true,
                  "需要默认构造函数");

    std::cout << "  is_integral: " << std::boolalpha
              << std::is_integral<T>::value << std::endl;
    std::cout << "  is_floating_point: "
              << std::is_floating_point<T>::value << std::endl;
    std::cout << "  is_pointer: "
              << std::is_pointer<T>::value << std::endl;
    std::cout << "  is_class: "
              << std::is_class<T>::value << std::endl;
}

void demonstrateCommonChecks() {
    printSeparator("常用类型特征检查");

    std::cout << "static_assert 常与 type_traits 配合" << std::endl << std::endl;

    std::cout << "常用检查:" << std::endl;
    std::cout << "• is_integral - 整数类型" << std::endl;
    std::cout << "• is_floating_point - 浮点类型" << std::endl;
    std::cout << "• is_arithmetic - 算术类型" << std::endl;
    std::cout << "• is_pointer - 指针类型" << std::endl;
    std::cout << "• is_class - 类类型" << std::endl;
    std::cout << "• is_same - 类型相同" << std::endl;
    std::cout << "• is_base_of - 继承关系" << std::endl;
    std::cout << "• is_convertible - 可转换" << std::endl;
    std::cout << "• is_trivially_copyable - 可平凡拷贝" << std::endl;

    checkTypeTraits<int>();
    checkTypeTraits<double>();
    checkTypeTraits<std::string>();

    std::cout << "\ntype_traits + static_assert 是强大的组合" << std::endl;
}

// ============ 模板参数验证 ============

template<typename T, std::size_t N>
class FixedArray {
    static_assert(N > 0, "数组大小必须大于 0");
    static_assert(N <= 1000, "数组大小不能超过 1000");
    static_assert(std::is_default_constructible<T>::value,
                  "元素类型必须可默认构造");

public:
    T& operator[](std::size_t i) { return data_[i]; }
    const T& operator[](std::size_t i) const { return data_[i]; }
    constexpr std::size_t size() const { return N; }

private:
    T data_[N];
};

template<typename T, typename U>
class Pair {
    static_assert(!std::is_same<T, void>::value, "T 不能是 void");
    static_assert(!std::is_same<U, void>::value, "U 不能是 void");

public:
    Pair(T first, U second) : first_(first), second_(second) {}

    T first() const { return first_; }
    U second() const { return second_; }

private:
    T first_;
    U second_;
};

void demonstrateTemplateValidation() {
    printSeparator("模板参数验证");

    std::cout << "验证模板参数的合法性" << std::endl << std::endl;

    std::cout << "template<typename T, size_t N>" << std::endl;
    std::cout << "class FixedArray {" << std::endl;
    std::cout << "    static_assert(N > 0, \"大小必须 > 0\");" << std::endl;
    std::cout << "    static_assert(N <= 1000, \"大小不能超过 1000\");" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    FixedArray<int, 10> arr1;
    arr1[0] = 42;
    std::cout << "FixedArray<int, 10> 创建成功" << std::endl;
    std::cout << "arr[0] = " << arr1[0] << std::endl;

    // 以下会编译失败：
    // FixedArray<int, 0> arr2;  // 大小必须 > 0
    // FixedArray<int, 2000> arr3;  // 大小不能超过 1000

    std::cout << "\n--- Pair 约束 ---" << std::endl << std::endl;

    Pair<int, std::string> p(42, "hello");
    std::cout << "Pair<int, string>: (" << p.first() << ", "
              << p.second() << ")" << std::endl;

    // 以下会编译失败：
    // Pair<void, int> p2;  // T 不能是 void

    std::cout << "\n模板约束在实例化时检查" << std::endl;
}

// ============ 平台和配置检查 ============

void demonstratePlatformCheck() {
    printSeparator("平台和配置检查");

    std::cout << "检查编译环境和配置" << std::endl << std::endl;

    // 位宽检查
    static_assert(sizeof(void*) == 8 || sizeof(void*) == 4,
                  "仅支持 32 位或 64 位平台");

    // 类型大小检查
    static_assert(sizeof(int) >= 4, "int 至少需要 4 字节");
    static_assert(sizeof(long long) >= 8, "long long 至少需要 8 字节");

    // 对齐检查
    static_assert(alignof(double) <= 16, "double 对齐不能超过 16");

    std::cout << "--- 当前平台信息 ---" << std::endl << std::endl;

    std::cout << "sizeof(void*) = " << sizeof(void*) << " ("
              << (sizeof(void*) == 8 ? "64位" : "32位") << ")" << std::endl;
    std::cout << "sizeof(int) = " << sizeof(int) << std::endl;
    std::cout << "sizeof(long) = " << sizeof(long) << std::endl;
    std::cout << "sizeof(long long) = " << sizeof(long long) << std::endl;
    std::cout << "sizeof(size_t) = " << sizeof(size_t) << std::endl;
    std::cout << "alignof(double) = " << alignof(double) << std::endl;

    std::cout << "\n--- 数值限制检查 ---" << std::endl << std::endl;

    static_assert(std::numeric_limits<int>::max() >= 2147483647,
                  "int 必须能表示 2^31 - 1");

    std::cout << "int 最大值: " << std::numeric_limits<int>::max() << std::endl;
    std::cout << "int 最小值: " << std::numeric_limits<int>::min() << std::endl;

    std::cout << "\nstatic_assert 确保代码在正确的环境运行" << std::endl;
}

// ============ 与 assert 的区别 ============

void demonstrateVsAssert() {
    printSeparator("static_assert vs assert");

    std::cout << "两种断言的区别" << std::endl << std::endl;

    std::cout << "┌────────────────────────┬───────────────┬───────────────┐" << std::endl;
    std::cout << "│      特性              │ static_assert │    assert     │" << std::endl;
    std::cout << "├────────────────────────┼───────────────┼───────────────┤" << std::endl;
    std::cout << "│ 检查时机               │    编译期     │    运行时     │" << std::endl;
    std::cout << "│ 可检查内容             │  常量表达式   │  任意表达式   │" << std::endl;
    std::cout << "│ 错误处理               │  编译失败     │   程序终止    │" << std::endl;
    std::cout << "│ 运行时开销             │     无        │     有        │" << std::endl;
    std::cout << "│ Release 版本           │   始终检查    │  可能禁用     │" << std::endl;
    std::cout << "└────────────────────────┴───────────────┴───────────────┘" << std::endl;

    std::cout << "\n--- 使用场景 ---" << std::endl << std::endl;

    std::cout << "static_assert:" << std::endl;
    std::cout << "• 类型检查" << std::endl;
    std::cout << "• 模板参数验证" << std::endl;
    std::cout << "• 编译配置检查" << std::endl;
    std::cout << "• 平台兼容性" << std::endl;

    std::cout << "\nassert:" << std::endl;
    std::cout << "• 函数参数检查" << std::endl;
    std::cout << "• 运行时状态验证" << std::endl;
    std::cout << "• 调试辅助" << std::endl;

    std::cout << "\n能用 static_assert 的地方优先使用" << std::endl;
}

// ============ 错误消息设计 ============

// 好的错误消息示例
template<typename Container>
void processContainer(const Container& c) {
    static_assert(
        std::is_same<typename Container::value_type, int>::value ||
        std::is_same<typename Container::value_type, long>::value,
        "Container::value_type 必须是 int 或 long，"
        "请检查传入的容器类型"
    );
}

void demonstrateErrorMessages() {
    printSeparator("错误消息设计");

    std::cout << "好的错误消息应该:" << std::endl;
    std::cout << "• 清晰说明问题" << std::endl;
    std::cout << "• 提示如何修复" << std::endl;
    std::cout << "• 包含上下文信息" << std::endl;

    std::cout << "\n--- 差的消息 ---" << std::endl << std::endl;

    std::cout << "static_assert(sizeof(T) == 4, \"fail\");" << std::endl;

    std::cout << "\n--- 好的消息 ---" << std::endl << std::endl;

    std::cout << "static_assert(" << std::endl;
    std::cout << "    sizeof(T) == 4," << std::endl;
    std::cout << "    \"类型 T 必须是 4 字节，\"" << std::endl;
    std::cout << "    \"请使用 int32_t 或 float 等类型\"" << std::endl;
    std::cout << ");" << std::endl;

    std::cout << "\n--- 组合条件的消息 ---" << std::endl << std::endl;

    std::cout << "static_assert(" << std::endl;
    std::cout << "    is_integral<T>::value || is_floating_point<T>::value," << std::endl;
    std::cout << "    \"T 必须是数值类型（整数或浮点数），\"" << std::endl;
    std::cout << "    \"字符串等类型不支持\"" << std::endl;
    std::cout << ");" << std::endl;

    std::cout << "\n清晰的错误消息能节省调试时间" << std::endl;
}

// ============ 实际应用示例 ============

// 序列化检查
template<typename T>
void serialize(const T& obj) {
    static_assert(std::is_trivially_copyable<T>::value,
                  "serialize 只支持 trivially copyable 类型，"
                  "复杂类型请实现自定义序列化");

    std::cout << "  序列化 " << sizeof(T) << " 字节" << std::endl;
    // 实际序列化代码...
}

// 位操作检查
template<typename T>
T rotateLeft(T value, int shift) {
    static_assert(std::is_unsigned<T>::value,
                  "rotateLeft 只支持无符号整数，"
                  "有符号整数的位操作行为未定义");

    constexpr int bits = sizeof(T) * 8;
    shift %= bits;
    return (value << shift) | (value >> (bits - shift));
}

void demonstratePracticalExamples() {
    printSeparator("实际应用示例");

    std::cout << "--- 序列化函数约束 ---" << std::endl << std::endl;

    struct SimpleData {
        int x;
        double y;
    };

    SimpleData data{42, 3.14};
    serialize(data);

    // 以下会编译失败（std::string 不是 trivially copyable）：
    // serialize(std::string("test"));

    std::cout << "\n--- 位操作函数约束 ---" << std::endl << std::endl;

    unsigned int val = 0x12345678;
    unsigned int rotated = rotateLeft(val, 8);
    std::cout << std::hex;
    std::cout << "原值: 0x" << val << std::endl;
    std::cout << "左旋 8 位: 0x" << rotated << std::endl;
    std::cout << std::dec;

    // 以下会编译失败（int 是有符号类型）：
    // rotateLeft(42, 8);

    std::cout << "\nstatic_assert 让代码更安全" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 模板参数使用 static_assert" << std::endl;
    std::cout << "   提供清晰的类型约束" << std::endl;

    std::cout << "\n2. 配合 type_traits 使用" << std::endl;
    std::cout << "   is_integral, is_class 等" << std::endl;

    std::cout << "\n3. 编写清晰的错误消息" << std::endl;
    std::cout << "   说明问题和解决方案" << std::endl;

    std::cout << "\n4. 检查平台假设" << std::endl;
    std::cout << "   sizeof, alignof 等" << std::endl;

    std::cout << "\n5. 能编译期检查就不要运行时" << std::endl;
    std::cout << "   static_assert 优于 assert" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 条件必须是常量表达式" << std::endl;
    std::cout << "   不能检查运行时变量" << std::endl;

    std::cout << "\n2. 消息必须是字符串字面量" << std::endl;
    std::cout << "   不能是变量" << std::endl;

    std::cout << "\n3. 模板中在实例化时检查" << std::endl;
    std::cout << "   未使用的模板不检查" << std::endl;

    std::cout << "\n4. C++17 可省略消息" << std::endl;
    std::cout << "   但建议始终提供" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 模板类型约束" << std::endl;
    std::cout << "  • 平台兼容性检查" << std::endl;
    std::cout << "  • 配置验证" << std::endl;
    std::cout << "  • API 约束" << std::endl;

    std::cout << "\nstatic_assert：编译期安全网！" << std::endl;
}

int main() {
    std::cout << "=== C++11: static_assert 静态断言 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateTypeCheck();
    demonstrateCommonChecks();
    demonstrateTemplateValidation();
    demonstratePlatformCheck();
    demonstrateVsAssert();
    demonstrateErrorMessages();
    demonstratePracticalExamples();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. static_assert 编译期检查" << std::endl;
    std::cout << "2. 条件必须是常量表达式" << std::endl;
    std::cout << "3. 常与 type_traits 配合" << std::endl;
    std::cout << "4. 用于模板参数验证" << std::endl;
    std::cout << "5. 检查平台和配置" << std::endl;
    std::cout << "6. 无运行时开销" << std::endl;
    std::cout << "7. 编写清晰错误消息" << std::endl;
    std::cout << "8. 优于运行时 assert" << std::endl;
    std::cout << "\nstatic_assert：让错误在编译时暴露！" << std::endl;

    return 0;
}
