/**
 * 示例: cpp11_constexpr_2.cpp
 * 主题: constexpr 函数
 *
 * 知识点:
 * - constexpr 函数的定义
 * - 编译期求值条件
 * - 递归 constexpr 函数
 * - constexpr 与普通函数的区别
 * - C++11 constexpr 函数限制
 * - 实际应用场景
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_constexpr_2
 */

#include <iostream>
#include <string>
#include <array>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("constexpr 函数基础");

    std::cout << "constexpr 函数:" << std::endl;
    std::cout << "• 可以在编译期求值" << std::endl;
    std::cout << "• 也可以在运行期调用" << std::endl;
    std::cout << "• 必须满足特定限制" << std::endl;
    std::cout << "• C++11 限制较严格" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "constexpr int square(int x) {" << std::endl;
    std::cout << "    return x * x;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 两种调用方式 ---" << std::endl << std::endl;

    std::cout << "// 编译期求值" << std::endl;
    std::cout << "constexpr int a = square(5);  // 编译期计算" << std::endl;
    std::cout << "int arr[square(4)];           // 数组大小需要编译期常量" << std::endl;

    std::cout << "\n// 运行期求值" << std::endl;
    std::cout << "int x = getUserInput();" << std::endl;
    std::cout << "int result = square(x);  // 运行期计算" << std::endl;
}

// ============ 简单 constexpr 函数 ============

constexpr int square(int x) {
    return x * x;
}

constexpr int cube(int x) {
    return x * x * x;
}

constexpr int add(int a, int b) {
    return a + b;
}

void demonstrateSimpleFunctions() {
    printSeparator("简单 constexpr 函数");

    std::cout << "--- 编译期计算 ---" << std::endl << std::endl;

    constexpr int sq5 = square(5);
    constexpr int cb3 = cube(3);
    constexpr int sum = add(10, 20);

    std::cout << "constexpr int sq5 = square(5);  // " << sq5 << std::endl;
    std::cout << "constexpr int cb3 = cube(3);    // " << cb3 << std::endl;
    std::cout << "constexpr int sum = add(10, 20); // " << sum << std::endl;

    std::cout << "\n--- 用于数组大小 ---" << std::endl << std::endl;

    int arr1[square(4)];
    int arr2[cube(2)];

    std::cout << "int arr1[square(4)];  // 大小 = " << square(4) << std::endl;
    std::cout << "int arr2[cube(2)];    // 大小 = " << cube(2) << std::endl;

    std::cout << "\n--- 运行期使用 ---" << std::endl << std::endl;

    int x = 7;
    int runtime_result = square(x);

    std::cout << "int x = 7;" << std::endl;
    std::cout << "int result = square(x);  // " << runtime_result << " (运行期)" << std::endl;

    std::cout << "\n同一个函数，两种求值时机" << std::endl;
}

// ============ 递归 constexpr 函数 ============

constexpr int factorial(int n) {
    return (n <= 1) ? 1 : n * factorial(n - 1);
}

constexpr int fibonacci(int n) {
    return (n <= 1) ? n : fibonacci(n - 1) + fibonacci(n - 2);
}

constexpr int power(int base, int exp) {
    return (exp == 0) ? 1 : base * power(base, exp - 1);
}

void demonstrateRecursiveFunctions() {
    printSeparator("递归 constexpr 函数");

    std::cout << "constexpr 函数可以递归" << std::endl << std::endl;

    std::cout << "--- 阶乘 ---" << std::endl << std::endl;

    std::cout << "constexpr int factorial(int n) {" << std::endl;
    std::cout << "    return (n <= 1) ? 1 : n * factorial(n - 1);" << std::endl;
    std::cout << "}" << std::endl;

    constexpr int fact5 = factorial(5);
    constexpr int fact10 = factorial(10);

    std::cout << "\nfactorial(5)  = " << fact5 << std::endl;
    std::cout << "factorial(10) = " << fact10 << std::endl;

    std::cout << "\n--- 斐波那契数列 ---" << std::endl << std::endl;

    constexpr int fib10 = fibonacci(10);
    constexpr int fib15 = fibonacci(15);

    std::cout << "fibonacci(10) = " << fib10 << std::endl;
    std::cout << "fibonacci(15) = " << fib15 << std::endl;

    std::cout << "\n--- 幂运算 ---" << std::endl << std::endl;

    constexpr int pow_2_8 = power(2, 8);
    constexpr int pow_3_5 = power(3, 5);

    std::cout << "power(2, 8) = " << pow_2_8 << std::endl;
    std::cout << "power(3, 5) = " << pow_3_5 << std::endl;

    std::cout << "\n所有计算在编译期完成" << std::endl;
}

// ============ C++11 限制 ============

void demonstrateCpp11Restrictions() {
    printSeparator("C++11 constexpr 函数限制");

    std::cout << "C++11 对 constexpr 函数有严格限制：" << std::endl << std::endl;

    std::cout << "✅ 允许:" << std::endl;
    std::cout << "• 单个 return 语句" << std::endl;
    std::cout << "• 条件运算符 ?:" << std::endl;
    std::cout << "• 递归调用" << std::endl;
    std::cout << "• typedef 和 using" << std::endl;
    std::cout << "• static_assert" << std::endl;

    std::cout << "\n❌ 不允许:" << std::endl;
    std::cout << "• 局部变量" << std::endl;
    std::cout << "• if/switch 语句" << std::endl;
    std::cout << "• for/while 循环" << std::endl;
    std::cout << "• try-catch" << std::endl;
    std::cout << "• 多个 return 语句" << std::endl;

    std::cout << "\n--- 合法的 C++11 constexpr 函数 ---" << std::endl << std::endl;

    std::cout << "// ✅ 单个 return" << std::endl;
    std::cout << "constexpr int square(int x) { return x * x; }" << std::endl;

    std::cout << "\n// ✅ 条件运算符" << std::endl;
    std::cout << "constexpr int abs(int x) { return (x < 0) ? -x : x; }" << std::endl;

    std::cout << "\n// ✅ 递归" << std::endl;
    std::cout << "constexpr int factorial(int n) {" << std::endl;
    std::cout << "    return (n <= 1) ? 1 : n * factorial(n - 1);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 不合法的 C++11 constexpr 函数 ---" << std::endl << std::endl;

    std::cout << "// ❌ 局部变量" << std::endl;
    std::cout << "constexpr int bad1(int x) {" << std::endl;
    std::cout << "    int temp = x * 2;  // 错误！" << std::endl;
    std::cout << "    return temp;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n// ❌ if 语句" << std::endl;
    std::cout << "constexpr int bad2(int x) {" << std::endl;
    std::cout << "    if (x < 0)         // 错误！" << std::endl;
    std::cout << "        return -x;" << std::endl;
    std::cout << "    return x;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n注意: C++14 放宽了这些限制" << std::endl;
}

// ============ 条件运算符技巧 ============

constexpr int max3(int a, int b, int c) {
    return (a > b) ? ((a > c) ? a : c) : ((b > c) ? b : c);
}

constexpr int min(int a, int b) {
    return (a < b) ? a : b;
}

constexpr int clamp(int value, int lo, int hi) {
    return (value < lo) ? lo : ((value > hi) ? hi : value);
}

void demonstrateConditionalOperator() {
    printSeparator("条件运算符技巧");

    std::cout << "C++11 constexpr 必须用 ?: 替代 if" << std::endl << std::endl;

    std::cout << "--- 最大值 ---" << std::endl << std::endl;

    std::cout << "constexpr int max3(int a, int b, int c) {" << std::endl;
    std::cout << "    return (a > b) ? ((a > c) ? a : c)" << std::endl;
    std::cout << "                   : ((b > c) ? b : c);" << std::endl;
    std::cout << "}" << std::endl;

    constexpr int m = max3(10, 25, 15);
    std::cout << "\nmax3(10, 25, 15) = " << m << std::endl;

    std::cout << "\n--- 限制范围 ---" << std::endl << std::endl;

    std::cout << "constexpr int clamp(int value, int lo, int hi) {" << std::endl;
    std::cout << "    return (value < lo) ? lo : ((value > hi) ? hi : value);" << std::endl;
    std::cout << "}" << std::endl;

    constexpr int c1 = clamp(5, 10, 20);
    constexpr int c2 = clamp(15, 10, 20);
    constexpr int c3 = clamp(25, 10, 20);

    std::cout << "\nclamp(5, 10, 20)  = " << c1 << std::endl;
    std::cout << "clamp(15, 10, 20) = " << c2 << std::endl;
    std::cout << "clamp(25, 10, 20) = " << c3 << std::endl;

    std::cout << "\n嵌套 ?: 可以实现复杂逻辑" << std::endl;
}

// ============ 字符串长度（编译期）============

constexpr std::size_t string_length(const char* str) {
    return (*str == '\0') ? 0 : 1 + string_length(str + 1);
}

void demonstrateStringLength() {
    printSeparator("编译期字符串处理");

    std::cout << "递归计算字符串长度" << std::endl << std::endl;

    std::cout << "constexpr std::size_t string_length(const char* str) {" << std::endl;
    std::cout << "    return (*str == '\\0') ? 0 : 1 + string_length(str + 1);" << std::endl;
    std::cout << "}" << std::endl;

    constexpr auto len1 = string_length("Hello");
    constexpr auto len2 = string_length("C++11");
    constexpr auto len3 = string_length("");

    std::cout << "\nstring_length(\"Hello\") = " << len1 << std::endl;
    std::cout << "string_length(\"C++11\") = " << len2 << std::endl;
    std::cout << "string_length(\"\")      = " << len3 << std::endl;

    std::cout << "\n--- 用于数组大小 ---" << std::endl << std::endl;

    char buffer[string_length("Hello") + 1];

    std::cout << "char buffer[string_length(\"Hello\") + 1];" << std::endl;
    std::cout << "大小 = " << sizeof(buffer) << std::endl;

    std::cout << "\n编译期计算字符串长度" << std::endl;
}

// ============ 实际应用 ============

// 编译期判断是否为质数
constexpr bool is_prime_helper(int n, int divisor) {
    return (divisor * divisor > n) ? true
         : (n % divisor == 0) ? false
         : is_prime_helper(n, divisor + 1);
}

constexpr bool is_prime(int n) {
    return (n < 2) ? false : is_prime_helper(n, 2);
}

// 编译期计算最大公约数
constexpr int gcd(int a, int b) {
    return (b == 0) ? a : gcd(b, a % b);
}

void demonstratePracticalExamples() {
    printSeparator("实际应用示例");

    std::cout << "--- 质数判断 ---" << std::endl << std::endl;

    constexpr bool p7 = is_prime(7);
    constexpr bool p10 = is_prime(10);
    constexpr bool p17 = is_prime(17);

    std::cout << "is_prime(7)  = " << std::boolalpha << p7 << std::endl;
    std::cout << "is_prime(10) = " << p10 << std::endl;
    std::cout << "is_prime(17) = " << p17 << std::endl;

    std::cout << "\n--- 最大公约数 ---" << std::endl << std::endl;

    constexpr int g1 = gcd(48, 18);
    constexpr int g2 = gcd(100, 35);

    std::cout << "gcd(48, 18)  = " << g1 << std::endl;
    std::cout << "gcd(100, 35) = " << g2 << std::endl;

    std::cout << "\n--- 编译期数组生成 ---" << std::endl << std::endl;

    // 生成斐波那契数组
    constexpr int fib_arr[] = {
        fibonacci(0), fibonacci(1), fibonacci(2),
        fibonacci(3), fibonacci(4), fibonacci(5),
        fibonacci(6), fibonacci(7), fibonacci(8)
    };

    std::cout << "斐波那契数列前 9 项: ";
    for (int i = 0; i < 9; ++i) {
        std::cout << fib_arr[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "\n所有值在编译期计算完成" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 优先使用 constexpr 函数而非宏" << std::endl;
    std::cout << "   // ❌ #define SQUARE(x) ((x) * (x))" << std::endl;
    std::cout << "   // ✅ constexpr int square(int x) { return x * x; }" << std::endl;

    std::cout << "\n2. 使用递归替代循环（C++11）" << std::endl;
    std::cout << "   constexpr int sum(int n) {" << std::endl;
    std::cout << "       return (n <= 0) ? 0 : n + sum(n - 1);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n3. 使用条件运算符替代 if" << std::endl;
    std::cout << "   return (condition) ? value1 : value2;" << std::endl;

    std::cout << "\n4. 声明为 constexpr 即使不总在编译期调用" << std::endl;
    std::cout << "   // 编译器会自动选择合适的时机" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. C++11 限制严格" << std::endl;
    std::cout << "   • 只能有单个 return 语句" << std::endl;
    std::cout << "   • 不能有局部变量" << std::endl;

    std::cout << "\n2. 递归深度限制" << std::endl;
    std::cout << "   • 编译器可能限制递归深度" << std::endl;
    std::cout << "   • 过深的递归会导致编译错误" << std::endl;

    std::cout << "\n3. 编译期 vs 运行期" << std::endl;
    std::cout << "   • 参数是常量 → 编译期求值" << std::endl;
    std::cout << "   • 参数是变量 → 运行期求值" << std::endl;

    std::cout << "\n4. constexpr 不保证编译期求值" << std::endl;
    std::cout << "   • 只是允许编译期求值" << std::endl;
    std::cout << "   • 使用 constexpr 变量强制编译期" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 数组大小" << std::endl;
    std::cout << "  • 模板参数" << std::endl;
    std::cout << "  • case 标签" << std::endl;
    std::cout << "  • 编译期常量计算" << std::endl;
    std::cout << "  • 性能优化" << std::endl;

    std::cout << "\nconstexpr 函数：编译期与运行期的桥梁！" << std::endl;
}

int main() {
    std::cout << "=== C++11: constexpr 函数 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateSimpleFunctions();
    demonstrateRecursiveFunctions();
    demonstrateCpp11Restrictions();
    demonstrateConditionalOperator();
    demonstrateStringLength();
    demonstratePracticalExamples();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. constexpr 函数可以在编译期求值" << std::endl;
    std::cout << "2. 也可以在运行期正常调用" << std::endl;
    std::cout << "3. C++11 只允许单个 return 语句" << std::endl;
    std::cout << "4. 可以使用递归实现循环" << std::endl;
    std::cout << "5. 使用 ?: 替代 if/switch" << std::endl;
    std::cout << "6. 编译期常量参数才会编译期求值" << std::endl;
    std::cout << "7. 可以用于数组大小、模板参数等" << std::endl;
    std::cout << "8. constexpr 函数优于宏" << std::endl;
    std::cout << "\nconstexpr 函数：类型安全的编译期计算！" << std::endl;

    return 0;
}
