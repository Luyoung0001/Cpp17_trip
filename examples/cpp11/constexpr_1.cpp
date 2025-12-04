/**
 * 示例: cpp11_constexpr_1.cpp
 * 主题: constexpr 基础与编译期计算
 *
 * 知识点:
 * - constexpr 变量的定义
 * - constexpr 函数的基本规则
 * - 编译期常量表达式
 * - constexpr 与 const 的区别
 * - 编译期计算的优势
 * - constexpr 的限制（C++11）
 * - 实际应用场景
 * - 编译期优化
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_constexpr_1
 */

#include <iostream>
#include <array>
#include <string>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateConstexprBasics() {
    printSeparator("constexpr 基础");

    std::cout << "constexpr: 声明编译期常量表达式" << std::endl;
    std::cout << "• 在编译期计算结果" << std::endl;
    std::cout << "• 提升运行时性能" << std::endl;
    std::cout << "• 可用于模板参数和数组大小" << std::endl;

    std::cout << "\n--- constexpr 变量 ---" << std::endl << std::endl;

    constexpr int a = 42;
    constexpr int b = a + 8;
    constexpr int c = b * 2;

    std::cout << "constexpr int a = 42;              // a = " << a << std::endl;
    std::cout << "constexpr int b = a + 8;           // b = " << b << std::endl;
    std::cout << "constexpr int c = b * 2;           // c = " << c << std::endl;

    std::cout << "\n这些值在编译期计算，零运行时开销" << std::endl;

    std::cout << "\n--- 用于数组大小 ---" << std::endl << std::endl;

    constexpr int size = 10;
    int arr[size];  // OK，size 是编译期常量

    std::cout << "constexpr int size = 10;" << std::endl;
    std::cout << "int arr[size];  // OK" << std::endl;
    std::cout << "数组大小: " << sizeof(arr) / sizeof(int) << std::endl;

    std::cout << "\n--- 用于 std::array ---" << std::endl << std::endl;

    constexpr int arraySize = 5;
    std::array<int, arraySize> stdArr = {1, 2, 3, 4, 5};

    std::cout << "std::array<int, arraySize> stdArr = {1, 2, 3, 4, 5};" << std::endl;
    std::cout << "元素: ";
    for (int n : stdArr) {
        std::cout << n << " ";
    }
    std::cout << std::endl;
}

// constexpr 函数
constexpr int square(int x) {
    return x * x;
}

constexpr int cube(int x) {
    return x * x * x;
}

// 更复杂的 constexpr 函数
constexpr int factorial(int n) {
    return (n <= 1) ? 1 : n * factorial(n - 1);
}

constexpr int fibonacci(int n) {
    return (n <= 2) ? 1 : fibonacci(n - 1) + fibonacci(n - 2);
}

void demonstrateConstexprFunctions() {
    printSeparator("constexpr 函数");

    std::cout << "constexpr 函数：可以在编译期执行" << std::endl;
    std::cout << "• 必须有返回值" << std::endl;
    std::cout << "• C++11 中只能有一个 return 语句" << std::endl;
    std::cout << "• 参数和返回值必须是字面类型" << std::endl;

    std::cout << "\n--- 简单函数 ---" << std::endl << std::endl;

    std::cout << "constexpr int square(int x) { return x * x; }" << std::endl << std::endl;

    constexpr int result1 = square(5);  // 编译期计算
    std::cout << "constexpr int result1 = square(5);  // = " << result1 << std::endl;

    int value = 10;
    int result2 = square(value);  // 运行期计算（value 不是 constexpr）
    std::cout << "int value = 10;" << std::endl;
    std::cout << "int result2 = square(value);        // = " << result2 << std::endl;

    std::cout << "\n⭐ constexpr 函数可以在编译期或运行期调用" << std::endl;

    std::cout << "\n--- 递归函数 ---" << std::endl << std::endl;

    std::cout << "constexpr int factorial(int n) {" << std::endl;
    std::cout << "    return (n <= 1) ? 1 : n * factorial(n - 1);" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    constexpr int fact5 = factorial(5);
    constexpr int fact10 = factorial(10);

    std::cout << "factorial(5)  = " << fact5 << "  (编译期计算)" << std::endl;
    std::cout << "factorial(10) = " << fact10 << " (编译期计算)" << std::endl;

    std::cout << "\n--- 斐波那契数列 ---" << std::endl << std::endl;

    constexpr int fib10 = fibonacci(10);
    constexpr int fib15 = fibonacci(15);

    std::cout << "fibonacci(10) = " << fib10 << std::endl;
    std::cout << "fibonacci(15) = " << fib15 << std::endl;

    std::cout << "\n⚠️  注意：编译期递归有深度限制" << std::endl;
}

// 判断素数
constexpr bool isPrime(int n) {
    return (n <= 1) ? false :
           (n == 2) ? true :
           (n % 2 == 0) ? false :
           isPrimeHelper(n, 3);
}

constexpr bool isPrimeHelper(int n, int divisor) {
    return (divisor * divisor > n) ? true :
           (n % divisor == 0) ? false :
           isPrimeHelper(n, divisor + 2);
}

void demonstrateComplexConstexpr() {
    printSeparator("复杂 constexpr 计算");

    std::cout << "使用 constexpr 实现素数判断：" << std::endl << std::endl;

    std::cout << "constexpr bool isPrime(int n) { ... }" << std::endl << std::endl;

    constexpr bool is17Prime = isPrime(17);
    constexpr bool is20Prime = isPrime(20);
    constexpr bool is97Prime = isPrime(97);

    std::cout << "isPrime(17) = " << std::boolalpha << is17Prime << std::endl;
    std::cout << "isPrime(20) = " << is20Prime << std::endl;
    std::cout << "isPrime(97) = " << is97Prime << std::endl;

    std::cout << "\n--- 编译期数组初始化 ---" << std::endl << std::endl;

    // 编译期生成素数表
    constexpr int primes[] = {
        2, 3, 5, 7, 11, 13, 17, 19, 23, 29
    };

    std::cout << "前 10 个素数: ";
    for (int p : primes) {
        std::cout << p << " ";
    }
    std::cout << std::endl;

    std::cout << "\n⭐ 复杂计算在编译期完成，零运行时成本" << std::endl;
}

void demonstrateConstVsConstexpr() {
    printSeparator("const vs constexpr");

    std::cout << "const: 运行时常量或编译期常量" << std::endl;
    std::cout << "constexpr: 保证编译期常量" << std::endl << std::endl;

    std::cout << "--- const 可能运行期初始化 ---" << std::endl << std::endl;

    int value = 42;
    const int a = value;  // 运行期常量
    // int arr[a];  // 错误！a 不是编译期常量

    std::cout << "int value = 42;" << std::endl;
    std::cout << "const int a = value;  // 运行期常量" << std::endl;
    std::cout << "// int arr[a];  // 错误！" << std::endl;

    std::cout << "\n--- constexpr 必须编译期初始化 ---" << std::endl << std::endl;

    constexpr int b = 42;
    int arr[b];  // OK，b 是编译期常量

    std::cout << "constexpr int b = 42;" << std::endl;
    std::cout << "int arr[b];  // OK" << std::endl;

    // constexpr int c = value;  // 错误！value 不是 constexpr

    std::cout << "// constexpr int c = value;  // 错误！" << std::endl;

    std::cout << "\n--- const 和 constexpr 函数 ---" << std::endl << std::endl;

    std::cout << "const 函数（成员函数）：不修改对象状态" << std::endl;
    std::cout << "constexpr 函数：可以在编译期执行" << std::endl << std::endl;

    std::cout << "// const 成员函数" << std::endl;
    std::cout << "class Widget {" << std::endl;
    std::cout << "    int getValue() const { return value_; }" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "// constexpr 函数" << std::endl;
    std::cout << "constexpr int square(int x) { return x * x; }" << std::endl;

    std::cout << "\n⭐ constexpr 更强：保证编译期求值" << std::endl;
}

// C++11 constexpr 的限制
constexpr int limitedFunction(int x) {
    // C++11 限制：
    // - 只能有一个 return 语句
    // - 不能有 if, for, while（必须用三元运算符和递归）
    // - 不能有局部变量
    return x > 0 ? x : -x;  // 必须用三元运算符
}

void demonstrateLimitations() {
    printSeparator("C++11 constexpr 限制");

    std::cout << "C++11 中 constexpr 函数的限制：" << std::endl << std::endl;

    std::cout << "✅ 允许：" << std::endl;
    std::cout << "• 单个 return 语句" << std::endl;
    std::cout << "• 三元运算符 ?:" << std::endl;
    std::cout << "• 递归调用" << std::endl;
    std::cout << "• 其他 constexpr 函数调用" << std::endl;

    std::cout << "\n❌ 不允许：" << std::endl;
    std::cout << "• 多个语句" << std::endl;
    std::cout << "• 局部变量" << std::endl;
    std::cout << "• if/for/while 语句" << std::endl;
    std::cout << "• try-catch" << std::endl;
    std::cout << "• 非 constexpr 函数调用" << std::endl;

    std::cout << "\n--- C++11 限制示例 ---" << std::endl << std::endl;

    std::cout << "❌ C++11 不允许：" << std::endl;
    std::cout << "constexpr int badFunc(int x) {" << std::endl;
    std::cout << "    int result = 0;  // 局部变量不允许" << std::endl;
    std::cout << "    if (x > 0) {     // if 语句不允许" << std::endl;
    std::cout << "        result = x;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "    return result;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n✅ C++11 允许：" << std::endl;
    std::cout << "constexpr int goodFunc(int x) {" << std::endl;
    std::cout << "    return x > 0 ? x : 0;  // 三元运算符" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n⭐ C++14 大幅放宽了这些限制！" << std::endl;
}

// 实际应用：编译期配置
constexpr int BUFFER_SIZE = 1024;
constexpr int MAX_CONNECTIONS = 100;
constexpr double PI = 3.14159265359;

constexpr double circleArea(double radius) {
    return PI * radius * radius;
}

void demonstratePracticalUse() {
    printSeparator("实际应用");

    std::cout << "constexpr 的实际应用场景：" << std::endl << std::endl;

    std::cout << "--- 1. 配置常量 ---" << std::endl << std::endl;

    std::cout << "constexpr int BUFFER_SIZE = 1024;" << std::endl;
    std::cout << "constexpr int MAX_CONNECTIONS = 100;" << std::endl << std::endl;

    char buffer[BUFFER_SIZE];
    std::cout << "char buffer[BUFFER_SIZE];  // 编译期确定大小" << std::endl;
    std::cout << "缓冲区大小: " << sizeof(buffer) << " 字节" << std::endl;

    std::cout << "\n--- 2. 数学常量和计算 ---" << std::endl << std::endl;

    constexpr double area1 = circleArea(5.0);
    constexpr double area2 = circleArea(10.0);

    std::cout << "圆的面积计算（编译期）:" << std::endl;
    std::cout << "  radius = 5.0:  area = " << area1 << std::endl;
    std::cout << "  radius = 10.0: area = " << area2 << std::endl;

    std::cout << "\n--- 3. 查找表生成 ---" << std::endl << std::endl;

    constexpr int squares[] = {
        square(0), square(1), square(2), square(3), square(4),
        square(5), square(6), square(7), square(8), square(9)
    };

    std::cout << "平方数查找表（编译期生成）:" << std::endl;
    std::cout << "  ";
    for (int s : squares) {
        std::cout << s << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- 4. 模板参数 ---" << std::endl << std::endl;

    constexpr int N = 5;
    std::array<int, factorial(N)> bigArray;  // 编译期计算大小

    std::cout << "std::array<int, factorial(5)> bigArray;" << std::endl;
    std::cout << "数组大小: " << bigArray.size() << " (5! = 120)" << std::endl;

    std::cout << "\n⭐ constexpr 让代码更高效、更类型安全" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 尽可能使用 constexpr 声明常量" << std::endl;
    std::cout << "   constexpr int SIZE = 100;  // 优于 #define" << std::endl;

    std::cout << "\n2. 数学计算函数使用 constexpr" << std::endl;
    std::cout << "   constexpr double square(double x) { return x * x; }" << std::endl;

    std::cout << "\n3. 查找表生成" << std::endl;
    std::cout << "   constexpr int table[] = { f(0), f(1), f(2), ... };" << std::endl;

    std::cout << "\n4. 配置参数" << std::endl;
    std::cout << "   constexpr size_t BUFFER_SIZE = 1024;" << std::endl;

    std::cout << "\n5. 类型安全的常量" << std::endl;
    std::cout << "   constexpr有类型检查，优于宏" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. C++11 constexpr 函数限制很多" << std::endl;
    std::cout << "   • 只能一个 return 语句" << std::endl;
    std::cout << "   • 使用递归代替循环" << std::endl;

    std::cout << "\n2. 编译时间可能增加" << std::endl;
    std::cout << "   • 复杂计算会延长编译" << std::endl;

    std::cout << "\n3. 调试困难" << std::endl;
    std::cout << "   • 编译期计算无法设断点" << std::endl;

    std::cout << "\n4. constexpr 不等于总是编译期求值" << std::endl;
    std::cout << "   • 如果参数不是 constexpr，会运行期求值" << std::endl;

    std::cout << "\n\n⭐ 性能优势：" << std::endl;
    std::cout << "  • 零运行时开销" << std::endl;
    std::cout << "  • 减少程序体积（常量折叠）" << std::endl;
    std::cout << "  • 编译期错误检测" << std::endl;
    std::cout << "  • 类型安全" << std::endl;

    std::cout << "\n⭐ 何时使用 constexpr：" << std::endl;
    std::cout << "  • 常量定义" << std::endl;
    std::cout << "  • 简单的数学计算" << std::endl;
    std::cout << "  • 查找表生成" << std::endl;
    std::cout << "  • 模板元编程替代" << std::endl;
    std::cout << "  • 编译期配置" << std::endl;
}

int main() {
    std::cout << "=== C++11: constexpr 详解 ===" << std::endl;

    demonstrateConstexprBasics();
    demonstrateConstexprFunctions();
    demonstrateComplexConstexpr();
    demonstrateConstVsConstexpr();
    demonstrateLimitations();
    demonstratePracticalUse();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. constexpr 声明编译期常量和函数" << std::endl;
    std::cout << "2. constexpr 函数可以在编译期或运行期执行" << std::endl;
    std::cout << "3. C++11 constexpr 函数只能有一个 return 语句" << std::endl;
    std::cout << "4. 使用递归和三元运算符实现复杂逻辑" << std::endl;
    std::cout << "5. constexpr 比 const 更强：保证编译期求值" << std::endl;
    std::cout << "6. 用于数组大小、模板参数、查找表生成" << std::endl;
    std::cout << "7. 零运行时开销，编译期优化" << std::endl;
    std::cout << "8. C++14 大幅放宽了 constexpr 的限制" << std::endl;
    std::cout << "\nconstexpr：编译期计算的强大工具！" << std::endl;

    return 0;
}
