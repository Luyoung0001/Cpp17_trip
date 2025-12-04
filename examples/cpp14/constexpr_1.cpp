/**
 * 示例: cpp14_constexpr_1.cpp
 * 主题: constexpr 函数放松 - 局部变量和循环
 *
 * 知识点:
 * - C++14 constexpr 放松限制
 * - 局部变量
 * - 循环语句
 * - 条件语句
 * - 多条语句
 * - 与 C++11 对比
 * - 编译期计算
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_constexpr_1
 */

#include <iostream>
#include <array>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("constexpr 放松基础");

    std::cout << "C++14 constexpr 放松:" << std::endl;
    std::cout << "• 允许局部变量" << std::endl;
    std::cout << "• 允许循环 (for, while)" << std::endl;
    std::cout << "• 允许多条语句" << std::endl;
    std::cout << "• 允许修改局部变量" << std::endl;

    std::cout << "\n--- C++11 vs C++14 ---" << std::endl << std::endl;

    std::cout << "C++11 限制:" << std::endl;
    std::cout << "• 只能单条 return 语句" << std::endl;
    std::cout << "• 不能有局部变量" << std::endl;
    std::cout << "• 必须用递归和三元运算符" << std::endl;

    std::cout << "\nC++14 放松:" << std::endl;
    std::cout << "• 可以写正常的函数代码" << std::endl;
    std::cout << "• 循环、变量、多语句都可以" << std::endl;
}

// ============ 局部变量 ============

// C++11: 不允许
// constexpr int cpp11_sum(int n) {
//     return n * (n + 1) / 2;  // 必须一行
// }

// C++14: 允许局部变量
constexpr int cpp14_sum(int n) {
    int result = 0;
    for (int i = 1; i <= n; ++i) {
        result += i;
    }
    return result;
}

constexpr int factorial(int n) {
    int result = 1;
    for (int i = 2; i <= n; ++i) {
        result *= i;
    }
    return result;
}

void demonstrateLocalVariables() {
    printSeparator("局部变量");

    std::cout << "--- C++14 允许局部变量 ---" << std::endl << std::endl;

    std::cout << "constexpr int cpp14_sum(int n) {" << std::endl;
    std::cout << "    int result = 0;  // ✓ 局部变量" << std::endl;
    std::cout << "    for (int i = 1; i <= n; ++i)" << std::endl;
    std::cout << "        result += i;" << std::endl;
    std::cout << "    return result;" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    constexpr int sum10 = cpp14_sum(10);
    std::cout << "cpp14_sum(10) = " << sum10 << " (编译期)" << std::endl;

    std::cout << "\n--- 阶乘 ---" << std::endl << std::endl;

    constexpr int fact5 = factorial(5);
    constexpr int fact10 = factorial(10);

    std::cout << "factorial(5) = " << fact5 << std::endl;
    std::cout << "factorial(10) = " << fact10 << std::endl;

    std::cout << "\n局部变量使代码更清晰" << std::endl;
}

// ============ 循环语句 ============

constexpr int power(int base, int exp) {
    int result = 1;
    for (int i = 0; i < exp; ++i) {
        result *= base;
    }
    return result;
}

constexpr int fibonacci(int n) {
    if (n <= 1) return n;

    int a = 0, b = 1;
    for (int i = 2; i <= n; ++i) {
        int temp = a + b;
        a = b;
        b = temp;
    }
    return b;
}

constexpr int count_digits(int n) {
    int count = 0;
    while (n > 0) {
        ++count;
        n /= 10;
    }
    return count;
}

void demonstrateLoops() {
    printSeparator("循环语句");

    std::cout << "--- for 循环 ---" << std::endl << std::endl;

    std::cout << "constexpr int power(int base, int exp) {" << std::endl;
    std::cout << "    int result = 1;" << std::endl;
    std::cout << "    for (int i = 0; i < exp; ++i)" << std::endl;
    std::cout << "        result *= base;" << std::endl;
    std::cout << "    return result;" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    constexpr int pow2_10 = power(2, 10);
    std::cout << "power(2, 10) = " << pow2_10 << std::endl;

    std::cout << "\n--- 迭代斐波那契 ---" << std::endl << std::endl;

    constexpr int fib10 = fibonacci(10);
    constexpr int fib20 = fibonacci(20);

    std::cout << "fibonacci(10) = " << fib10 << std::endl;
    std::cout << "fibonacci(20) = " << fib20 << std::endl;

    std::cout << "\n--- while 循环 ---" << std::endl << std::endl;

    constexpr int digits = count_digits(12345);
    std::cout << "count_digits(12345) = " << digits << std::endl;

    std::cout << "\nfor/while 都可用于 constexpr" << std::endl;
}

// ============ 条件语句 ============

constexpr int abs_value(int x) {
    if (x < 0)
        return -x;
    else
        return x;
}

constexpr int max3(int a, int b, int c) {
    int max_val = a;
    if (b > max_val)
        max_val = b;
    if (c > max_val)
        max_val = c;
    return max_val;
}

constexpr int sign(int x) {
    if (x > 0) return 1;
    if (x < 0) return -1;
    return 0;
}

void demonstrateConditionals() {
    printSeparator("条件语句");

    std::cout << "--- if/else ---" << std::endl << std::endl;

    constexpr int abs_neg = abs_value(-42);
    constexpr int abs_pos = abs_value(42);

    std::cout << "abs_value(-42) = " << abs_neg << std::endl;
    std::cout << "abs_value(42) = " << abs_pos << std::endl;

    std::cout << "\n--- 多重条件 ---" << std::endl << std::endl;

    constexpr int max_val = max3(5, 9, 3);
    std::cout << "max3(5, 9, 3) = " << max_val << std::endl;

    std::cout << "\n--- switch 语句 ---" << std::endl << std::endl;

    std::cout << "sign(5) = " << sign(5) << std::endl;
    std::cout << "sign(-3) = " << sign(-3) << std::endl;
    std::cout << "sign(0) = " << sign(0) << std::endl;

    std::cout << "\nif/else 可以正常使用" << std::endl;
}

// ============ 修改局部变量 ============

constexpr int accumulate(const int* arr, int size) {
    int sum = 0;
    for (int i = 0; i < size; ++i) {
        sum += arr[i];  // 修改局部变量
    }
    return sum;
}

constexpr int reverse_digits(int n) {
    int result = 0;
    while (n > 0) {
        result = result * 10 + n % 10;
        n /= 10;
    }
    return result;
}

void demonstrateMutability() {
    printSeparator("修改局部变量");

    std::cout << "--- 累加数组 ---" << std::endl << std::endl;

    constexpr int arr[] = {1, 2, 3, 4, 5};
    constexpr int total = accumulate(arr, 5);

    std::cout << "accumulate({1,2,3,4,5}) = " << total << std::endl;

    std::cout << "\n--- 反转数字 ---" << std::endl << std::endl;

    constexpr int reversed = reverse_digits(12345);
    std::cout << "reverse_digits(12345) = " << reversed << std::endl;

    std::cout << "\n可以修改局部变量" << std::endl;
}

// ============ 实用函数 ============

constexpr int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

constexpr bool is_prime(int n) {
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    for (int i = 3; i * i <= n; i += 2) {
        if (n % i == 0)
            return false;
    }
    return true;
}

constexpr int nth_prime(int n) {
    int count = 0;
    int num = 2;
    while (count < n) {
        if (is_prime(num)) {
            ++count;
        }
        if (count < n) {
            ++num;
        }
    }
    return num;
}

void demonstratePractical() {
    printSeparator("实用函数");

    std::cout << "--- 最大公约数 ---" << std::endl << std::endl;

    constexpr int g1 = gcd(48, 18);
    constexpr int g2 = gcd(100, 35);

    std::cout << "gcd(48, 18) = " << g1 << std::endl;
    std::cout << "gcd(100, 35) = " << g2 << std::endl;

    std::cout << "\n--- 素数判断 ---" << std::endl << std::endl;

    constexpr bool p7 = is_prime(7);
    constexpr bool p10 = is_prime(10);
    constexpr bool p17 = is_prime(17);

    std::cout << "is_prime(7) = " << (p7 ? "true" : "false") << std::endl;
    std::cout << "is_prime(10) = " << (p10 ? "true" : "false") << std::endl;
    std::cout << "is_prime(17) = " << (p17 ? "true" : "false") << std::endl;

    std::cout << "\n--- 第 n 个素数 ---" << std::endl << std::endl;

    constexpr int prime5 = nth_prime(5);
    constexpr int prime10 = nth_prime(10);

    std::cout << "第 5 个素数: " << prime5 << std::endl;
    std::cout << "第 10 个素数: " << prime10 << std::endl;

    std::cout << "\n编译期计算复杂算法" << std::endl;
}

// ============ 编译期数组 ============

template<int N>
constexpr std::array<int, N> generate_squares() {
    std::array<int, N> result{};
    for (int i = 0; i < N; ++i) {
        result[i] = i * i;
    }
    return result;
}

template<int N>
constexpr std::array<int, N> fibonacci_array() {
    std::array<int, N> result{};
    if (N > 0) result[0] = 0;
    if (N > 1) result[1] = 1;

    for (int i = 2; i < N; ++i) {
        result[i] = result[i-1] + result[i-2];
    }
    return result;
}

void demonstrateArrayGeneration() {
    printSeparator("编译期数组生成");

    std::cout << "--- 平方数数组 ---" << std::endl << std::endl;

    constexpr auto squares = generate_squares<10>();

    std::cout << "前 10 个平方数: ";
    for (int x : squares) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- 斐波那契数组 ---" << std::endl << std::endl;

    constexpr auto fibs = fibonacci_array<15>();

    std::cout << "前 15 个斐波那契数: ";
    for (int x : fibs) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    std::cout << "\n编译期生成整个数组" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 用循环代替递归" << std::endl;
    std::cout << "   更清晰、更高效" << std::endl;

    std::cout << "\n2. 使用局部变量" << std::endl;
    std::cout << "   提高可读性" << std::endl;

    std::cout << "\n3. 正常的代码风格" << std::endl;
    std::cout << "   不需要技巧" << std::endl;

    std::cout << "\n4. 编译期计算复杂算法" << std::endl;
    std::cout << "   提升运行时性能" << std::endl;

    std::cout << "\n5. 生成编译期数据" << std::endl;
    std::cout << "   查找表等" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 仍不能有副作用" << std::endl;
    std::cout << "   不能 IO、分配内存等" << std::endl;

    std::cout << "\n2. 编译时间增加" << std::endl;
    std::cout << "   复杂计算耗时" << std::endl;

    std::cout << "\n3. 不是所有函数都需要 constexpr" << std::endl;
    std::cout << "   只对编译期有意义的" << std::endl;

    std::cout << "\n4. 调试困难" << std::endl;
    std::cout << "   编译期执行" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 数学常量计算" << std::endl;
    std::cout << "  • 查找表生成" << std::endl;
    std::cout << "  • 编译期配置" << std::endl;
    std::cout << "  • 性能优化" << std::endl;

    std::cout << "\nconstexpr 放松：编译期编程更强大！" << std::endl;
}

int main() {
    std::cout << "=== C++14: constexpr 放松 - 局部变量和循环 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateLocalVariables();
    demonstrateLoops();
    demonstrateConditionals();
    demonstrateMutability();
    demonstratePractical();
    demonstrateArrayGeneration();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. C++14 放松 constexpr 限制" << std::endl;
    std::cout << "2. 允许局部变量" << std::endl;
    std::cout << "3. 允许 for/while 循环" << std::endl;
    std::cout << "4. 允许修改局部变量" << std::endl;
    std::cout << "5. 可以写正常函数代码" << std::endl;
    std::cout << "6. 编译期计算更强大" << std::endl;
    std::cout << "7. 生成编译期数据" << std::endl;
    std::cout << "8. 提升运行时性能" << std::endl;
    std::cout << "\nconstexpr：从受限到自由！" << std::endl;

    return 0;
}
