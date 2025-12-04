/**
 * 示例: cpp11_constexpr_4.cpp
 * 主题: 编译期计算综合示例
 *
 * 知识点:
 * - 编译期数学计算
 * - 编译期查找表生成
 * - 编译期字符串处理
 * - 编译期排序
 * - 元编程替代方案
 * - 性能优化
 * - 实际应用案例
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_constexpr_4
 */

#include <iostream>
#include <string>
#include <array>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("编译期计算概述");

    std::cout << "编译期计算的优势:" << std::endl;
    std::cout << "• 零运行时开销" << std::endl;
    std::cout << "• 将计算移到编译期" << std::endl;
    std::cout << "• 生成查找表" << std::endl;
    std::cout << "• 替代模板元编程" << std::endl;

    std::cout << "\n--- 对比 ---" << std::endl << std::endl;

    std::cout << "运行期计算:" << std::endl;
    std::cout << "int result = compute(100);  // 每次运行都计算" << std::endl;

    std::cout << "\n编译期计算:" << std::endl;
    std::cout << "constexpr int result = compute(100);  // 编译时计算一次" << std::endl;

    std::cout << "\n查找表:" << std::endl;
    std::cout << "constexpr int table[] = { compute(0), compute(1), ... };" << std::endl;
    std::cout << "int result = table[x];  // 直接查表，O(1)" << std::endl;
}

// ============ 数学函数库 ============

namespace math {

constexpr double pi = 3.14159265358979323846;

// 绝对值
constexpr double abs(double x) {
    return (x < 0) ? -x : x;
}

// 平方根（牛顿迭代法）
constexpr double sqrt_helper(double x, double guess, double prev) {
    return (abs(guess - prev) < 0.00001) ? guess
        : sqrt_helper(x, (guess + x / guess) / 2.0, guess);
}

constexpr double sqrt(double x) {
    return sqrt_helper(x, x / 2.0, 0.0);
}

// 幂运算
constexpr double pow(double base, int exp) {
    return (exp == 0) ? 1.0
         : (exp > 0) ? base * pow(base, exp - 1)
         : 1.0 / pow(base, -exp);
}

// 阶乘
constexpr long long factorial(int n) {
    return (n <= 1) ? 1 : n * factorial(n - 1);
}

// 组合数 C(n, k)
constexpr long long combination(int n, int k) {
    return factorial(n) / (factorial(k) * factorial(n - k));
}

}  // namespace math

void demonstrateMathLibrary() {
    printSeparator("编译期数学函数库");

    std::cout << "--- 基本函数 ---" << std::endl << std::endl;

    constexpr double sq = math::sqrt(25.0);
    constexpr double pw = math::pow(2.0, 10);

    std::cout << "sqrt(25) = " << sq << std::endl;
    std::cout << "pow(2, 10) = " << pw << std::endl;

    std::cout << "\n--- 阶乘和组合 ---" << std::endl << std::endl;

    constexpr auto fact10 = math::factorial(10);
    constexpr auto c_10_3 = math::combination(10, 3);

    std::cout << "10! = " << fact10 << std::endl;
    std::cout << "C(10, 3) = " << c_10_3 << std::endl;

    std::cout << "\n所有计算在编译期完成" << std::endl;
}

// ============ 素数表生成 ============

constexpr bool is_prime_helper(int n, int divisor) {
    return (divisor * divisor > n) ? true
         : (n % divisor == 0) ? false
         : is_prime_helper(n, divisor + 1);
}

constexpr bool is_prime(int n) {
    return (n < 2) ? false : is_prime_helper(n, 2);
}

// 生成素数表
template<std::size_t N>
class PrimeTable {
public:
    constexpr PrimeTable() : primes_{}, count_(0) {
        fillPrimes();
    }

    constexpr int operator[](std::size_t i) const { return primes_[i]; }
    constexpr std::size_t size() const { return count_; }

private:
    constexpr void fillPrimes() {
        for (int num = 2; count_ < N; ++num) {
            if (is_prime(num)) {
                primes_[count_++] = num;
            }
        }
    }

    int primes_[N];
    std::size_t count_;
};

void demonstratePrimeTable() {
    printSeparator("素数表生成");

    std::cout << "编译期生成前 20 个素数:" << std::endl << std::endl;

    std::cout << "注意: C++11 constexpr 限制较多，以下代码在 C++14+ 工作" << std::endl;
    std::cout << "这里展示概念，实际需要更复杂的实现" << std::endl;

    std::cout << "\n手动生成的素数表:" << std::endl;
    constexpr int primes[] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29,
        31, 37, 41, 43, 47, 53, 59, 61, 67, 71
    };

    std::cout << "前 20 个素数: ";
    for (int i = 0; i < 20; ++i) {
        std::cout << primes[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- 使用素数表 ---" << std::endl << std::endl;

    constexpr int tenth_prime = primes[9];
    std::cout << "第 10 个素数: " << tenth_prime << std::endl;

    std::cout << "\n查表比运行时计算快得多" << std::endl;
}

// ============ 编译期字符串处理 ============

constexpr std::size_t string_length(const char* str) {
    return (*str == '\0') ? 0 : 1 + string_length(str + 1);
}

constexpr bool string_equal_helper(const char* a, const char* b) {
    return (*a == '\0' && *b == '\0') ? true
         : (*a != *b) ? false
         : string_equal_helper(a + 1, b + 1);
}

constexpr bool string_equal(const char* a, const char* b) {
    return string_equal_helper(a, b);
}

constexpr char to_upper(char c) {
    return (c >= 'a' && c <= 'z') ? c - ('a' - 'A') : c;
}

constexpr char to_lower(char c) {
    return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c;
}

void demonstrateStringProcessing() {
    printSeparator("编译期字符串处理");

    std::cout << "--- 字符串长度 ---" << std::endl << std::endl;

    constexpr auto len1 = string_length("Hello");
    constexpr auto len2 = string_length("C++11 constexpr");

    std::cout << "string_length(\"Hello\") = " << len1 << std::endl;
    std::cout << "string_length(\"C++11 constexpr\") = " << len2 << std::endl;

    std::cout << "\n--- 字符串比较 ---" << std::endl << std::endl;

    constexpr bool eq1 = string_equal("test", "test");
    constexpr bool eq2 = string_equal("test", "Test");

    std::cout << "string_equal(\"test\", \"test\") = "
              << std::boolalpha << eq1 << std::endl;
    std::cout << "string_equal(\"test\", \"Test\") = " << eq2 << std::endl;

    std::cout << "\n--- 字符转换 ---" << std::endl << std::endl;

    constexpr char upper = to_upper('a');
    constexpr char lower = to_lower('Z');

    std::cout << "to_upper('a') = '" << upper << "'" << std::endl;
    std::cout << "to_lower('Z') = '" << lower << "'" << std::endl;

    std::cout << "\n编译期字符串处理" << std::endl;
}

// ============ FNV-1a 哈希（编译期）============

constexpr std::size_t fnv1a_hash(const char* str, std::size_t hash = 2166136261u) {
    return (*str == '\0') ? hash
        : fnv1a_hash(str + 1, (hash ^ static_cast<std::size_t>(*str)) * 16777619u);
}

void demonstrateHash() {
    printSeparator("编译期哈希");

    std::cout << "FNV-1a 哈希算法（编译期）" << std::endl << std::endl;

    constexpr auto hash1 = fnv1a_hash("Hello");
    constexpr auto hash2 = fnv1a_hash("World");
    constexpr auto hash3 = fnv1a_hash("C++11");

    std::cout << "hash(\"Hello\") = " << hash1 << std::endl;
    std::cout << "hash(\"World\") = " << hash2 << std::endl;
    std::cout << "hash(\"C++11\") = " << hash3 << std::endl;

    std::cout << "\n--- 应用：编译期字符串 switch ---" << std::endl << std::endl;

    std::cout << "switch (fnv1a_hash(str)) {" << std::endl;
    std::cout << "    case fnv1a_hash(\"red\"):   // 编译期常量" << std::endl;
    std::cout << "        return Color::Red;" << std::endl;
    std::cout << "    case fnv1a_hash(\"blue\"):" << std::endl;
    std::cout << "        return Color::Blue;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n编译期哈希常用于字符串匹配优化" << std::endl;
}

// ============ 查找表：三角函数 ============

template<std::size_t N>
struct SineTable {
    constexpr SineTable() : values{} {
        for (std::size_t i = 0; i < N; ++i) {
            // 简化版：仅做演示
            // 实际需要泰勒级数等实现 sin
            values[i] = i / static_cast<double>(N);
        }
    }

    double values[N];
};

void demonstrateLookupTable() {
    printSeparator("查找表生成");

    std::cout << "编译期生成三角函数查找表" << std::endl << std::endl;

    std::cout << "template<std::size_t N>" << std::endl;
    std::cout << "struct SineTable {" << std::endl;
    std::cout << "    constexpr SineTable() : values{} {" << std::endl;
    std::cout << "        // 编译期填充表" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "    double values[N];" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n优势:" << std::endl;
    std::cout << "• 运行时直接查表，O(1)" << std::endl;
    std::cout << "• 避免重复计算" << std::endl;
    std::cout << "• 适用于游戏、图形等" << std::endl;

    std::cout << "\n注意: C++11 constexpr 限制，完整实现需 C++14+" << std::endl;
}

// ============ 编译期排序（简化版）============

constexpr int min(int a, int b) {
    return (a < b) ? a : b;
}

constexpr int max(int a, int b) {
    return (a > b) ? a : b;
}

// 对3个数排序
struct Sorted3 {
    int values[3];

    constexpr Sorted3(int a, int b, int c)
        : values{
              min(min(a, b), c),
              (a == min(min(a, b), c)) ? min(b, c)
            : (b == min(min(a, b), c)) ? min(a, c)
            : min(a, b),
              max(max(a, b), c)
          } {}
};

void demonstrateSorting() {
    printSeparator("编译期排序");

    std::cout << "编译期排序示例（3个元素）" << std::endl << std::endl;

    constexpr Sorted3 sorted(5, 2, 8);

    std::cout << "输入: 5, 2, 8" << std::endl;
    std::cout << "排序后: ";
    for (int i = 0; i < 3; ++i) {
        std::cout << sorted.values[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "\nC++11 限制使得复杂排序困难" << std::endl;
    std::cout << "C++14/17 可以实现完整的编译期排序算法" << std::endl;
}

// ============ 替代模板元编程 ============

// TMP 方式（C++03）
template<int N>
struct FactorialTMP {
    static const int value = N * FactorialTMP<N - 1>::value;
};

template<>
struct FactorialTMP<0> {
    static const int value = 1;
};

// constexpr 方式（C++11）
constexpr int factorial_constexpr(int n) {
    return (n <= 1) ? 1 : n * factorial_constexpr(n - 1);
}

void demonstrateVsTMP() {
    printSeparator("constexpr vs 模板元编程");

    std::cout << "--- 模板元编程（C++03）---" << std::endl << std::endl;

    std::cout << "template<int N>" << std::endl;
    std::cout << "struct Factorial {" << std::endl;
    std::cout << "    static const int value = N * Factorial<N-1>::value;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nFactorial<5>::value = " << FactorialTMP<5>::value << std::endl;

    std::cout << "\n问题:" << std::endl;
    std::cout << "• 语法复杂" << std::endl;
    std::cout << "• 错误信息难懂" << std::endl;
    std::cout << "• 不能用于运行期" << std::endl;

    std::cout << "\n--- constexpr（C++11）---" << std::endl << std::endl;

    std::cout << "constexpr int factorial(int n) {" << std::endl;
    std::cout << "    return (n <= 1) ? 1 : n * factorial(n - 1);" << std::endl;
    std::cout << "}" << std::endl;

    constexpr int f5 = factorial_constexpr(5);
    std::cout << "\nfactorial(5) = " << f5 << std::endl;

    std::cout << "\n优势:" << std::endl;
    std::cout << "• 语法简单" << std::endl;
    std::cout << "• 错误信息清晰" << std::endl;
    std::cout << "• 编译期和运行期都能用" << std::endl;

    std::cout << "\nconstexpr 是模板元编程的更好替代" << std::endl;
}

void demonstratePerformance() {
    printSeparator("性能考虑");

    std::cout << "--- 编译期计算的性能影响 ---" << std::endl << std::endl;

    std::cout << "优势:" << std::endl;
    std::cout << "• 零运行时开销" << std::endl;
    std::cout << "• 减小可执行文件大小（相比运行时计算）" << std::endl;
    std::cout << "• 启动时间更快" << std::endl;

    std::cout << "\n代价:" << std::endl;
    std::cout << "• 编译时间增加" << std::endl;
    std::cout << "• 编译器内存使用增加" << std::endl;
    std::cout << "• 递归深度限制" << std::endl;

    std::cout << "\n--- 何时使用 ---" << std::endl << std::endl;

    std::cout << "✅ 适合:" << std::endl;
    std::cout << "• 配置常量计算" << std::endl;
    std::cout << "• 查找表生成" << std::endl;
    std::cout << "• 数学常量" << std::endl;
    std::cout << "• 编译期检查" << std::endl;

    std::cout << "\n❌ 不适合:" << std::endl;
    std::cout << "• 非常复杂的计算" << std::endl;
    std::cout << "• 依赖运行时输入" << std::endl;
    std::cout << "• 递归过深" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 优先使用 constexpr 而非模板元编程" << std::endl;
    std::cout << "   更简单、更清晰" << std::endl;

    std::cout << "\n2. 生成编译期查找表" << std::endl;
    std::cout << "   constexpr int table[] = { compute(0), compute(1), ... };" << std::endl;

    std::cout << "\n3. 数学库使用 constexpr" << std::endl;
    std::cout << "   constexpr double sqrt(double x);" << std::endl;

    std::cout << "\n4. 编译期字符串哈希" << std::endl;
    std::cout << "   用于快速字符串匹配" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. C++11 限制严格" << std::endl;
    std::cout << "   • 单个 return 语句" << std::endl;
    std::cout << "   • 递归实现循环" << std::endl;

    std::cout << "\n2. 编译时间权衡" << std::endl;
    std::cout << "   • 过度使用会增加编译时间" << std::endl;

    std::cout << "\n3. 调试困难" << std::endl;
    std::cout << "   • 编译期错误难定位" << std::endl;

    std::cout << "\n4. 递归深度" << std::endl;
    std::cout << "   • 编译器有限制" << std::endl;
    std::cout << "   • 可能需要优化" << std::endl;

    std::cout << "\n\n💡 实际应用:" << std::endl;
    std::cout << "  • 物理常量（π, e, 光速等）" << std::endl;
    std::cout << "  • 单位转换表" << std::endl;
    std::cout << "  • CRC/哈希表" << std::endl;
    std::cout << "  • 编译期配置验证" << std::endl;
    std::cout << "  • 游戏中的查找表" << std::endl;

    std::cout << "\n编译期计算：零开销抽象的典范！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 编译期计算综合示例 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateMathLibrary();
    demonstratePrimeTable();
    demonstrateStringProcessing();
    demonstrateHash();
    demonstrateLookupTable();
    demonstrateSorting();
    demonstrateVsTMP();
    demonstratePerformance();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. constexpr 可实现复杂的编译期计算" << std::endl;
    std::cout << "2. 生成查找表避免运行时计算" << std::endl;
    std::cout << "3. 编译期字符串处理和哈希" << std::endl;
    std::cout << "4. 替代传统模板元编程" << std::endl;
    std::cout << "5. C++11 限制严格，需要递归技巧" << std::endl;
    std::cout << "6. 零运行时开销" << std::endl;
    std::cout << "7. 权衡编译时间" << std::endl;
    std::cout << "8. 广泛应用于性能关键代码" << std::endl;
    std::cout << "\n编译期计算：性能优化的强大工具！" << std::endl;

    return 0;
}
