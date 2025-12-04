/**
 * 示例: cpp11_init_4.cpp
 * 主题: 防止窄化转换
 *
 * 知识点:
 * - 什么是窄化转换
 * - {} 禁止窄化转换
 * - 各种窄化转换示例
 * - 与 () 初始化的对比
 * - 实际意义与最佳实践
 *
 * 编译运行:
 * make cpp11_init_4
 */

#include <iostream>
#include <vector>
#include <string>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateWhatIsNarrowing() {
    printSeparator("什么是窄化转换");

    std::cout << "窄化转换：可能丢失信息的隐式类型转换" << std::endl << std::endl;

    std::cout << "常见的窄化转换：" << std::endl;
    std::cout << "  1. 浮点数 -> 整数（丢失小数部分）" << std::endl;
    std::cout << "  2. 大类型 -> 小类型（可能溢出）" << std::endl;
    std::cout << "  3. 有符号 <-> 无符号（可能改变值）" << std::endl;
    std::cout << "  4. 常量表达式超出目标类型范围" << std::endl;

    std::cout << "\n--- C++03 的问题：允许窄化转换 ---" << std::endl << std::endl;

    // C++03 允许这些危险的隐式转换
    double d = 3.14;
    int x = d;  // OK，但丢失了 0.14

    std::cout << "double d = 3.14;" << std::endl;
    std::cout << "int x = d;  // C++03 OK，但丢失精度" << std::endl;
    std::cout << "x = " << x << " (3.14 被截断为 3)" << std::endl;

    long long big = 1000000;
    char small = big;  // OK，但可能溢出

    std::cout << "\nlong long big = 1000000;" << std::endl;
    std::cout << "char small = big;  // C++03 OK，但会溢出" << std::endl;
    std::cout << "small = " << static_cast<int>(small) << " (溢出！)" << std::endl;

    std::cout << "\n⚠️  这些转换是隐式的，容易引入 bug！" << std::endl;
}

void demonstrateBracesPrevention() {
    printSeparator("花括号初始化禁止窄化转换");

    std::cout << "C++11 的 {} 初始化不允许窄化转换" << std::endl;
    std::cout << "编译器会报错，强制程序员明确意图" << std::endl << std::endl;

    std::cout << "--- 示例 1: 浮点数 -> 整数 ---" << std::endl << std::endl;

    double d = 3.14;

    // int x1{d};  // 错误！不允许窄化
    std::cout << "double d = 3.14;" << std::endl;
    std::cout << "// int x1{d};  // 编译错误！" << std::endl;
    std::cout << "// error: narrowing conversion of 'd' from 'double' to 'int'" << std::endl;

    // 正确做法：显式转换
    int x2{static_cast<int>(d)};
    std::cout << "\nint x2{static_cast<int>(d)};  // OK，明确意图" << std::endl;
    std::cout << "x2 = " << x2 << std::endl;

    std::cout << "\n--- 示例 2: 大类型 -> 小类型 ---" << std::endl << std::endl;

    int i = 1000;
    // char c1{i};  // 错误！int -> char 可能窄化

    std::cout << "int i = 1000;" << std::endl;
    std::cout << "// char c1{i};  // 编译错误！" << std::endl;
    std::cout << "// error: narrowing conversion of 'i' from 'int' to 'char'" << std::endl;

    char c2{static_cast<char>(i)};
    std::cout << "\nchar c2{static_cast<char>(i)};  // OK，显式转换" << std::endl;
    std::cout << "c2 = " << static_cast<int>(c2) << " (溢出)" << std::endl;

    std::cout << "\n--- 示例 3: 有符号 <-> 无符号 ---" << std::endl << std::endl;

    int negative = -1;
    // unsigned int u1{negative};  // 错误！可能改变值

    std::cout << "int negative = -1;" << std::endl;
    std::cout << "// unsigned int u1{negative};  // 编译错误！" << std::endl;
    std::cout << "// error: narrowing conversion from 'int' to 'unsigned int'" << std::endl;

    unsigned int u2{static_cast<unsigned int>(negative)};
    std::cout << "\nunsigned int u2{static_cast<unsigned int>(negative)};" << std::endl;
    std::cout << "u2 = " << u2 << " (变成大数)" << std::endl;
}

void demonstrateConstantExpressions() {
    printSeparator("常量表达式的窄化");

    std::cout << "编译期常量的特殊规则：" << std::endl;
    std::cout << "如果值在目标类型范围内，则允许转换" << std::endl << std::endl;

    std::cout << "--- 常量在范围内 ---" << std::endl << std::endl;

    // 常量在范围内 - OK
    char c1{100};  // OK，100 在 char 范围内
    unsigned char uc1{200};  // OK，200 在 unsigned char 范围内

    std::cout << "char c1{100};  // OK，100 在 char 范围内" << std::endl;
    std::cout << "c1 = " << static_cast<int>(c1) << std::endl;

    std::cout << "\nunsigned char uc1{200};  // OK，200 在 unsigned char 范围内" << std::endl;
    std::cout << "uc1 = " << static_cast<int>(uc1) << std::endl;

    std::cout << "\n--- 常量超出范围 ---" << std::endl << std::endl;

    // 常量超出范围 - 错误
    // char c2{1000};  // 错误！1000 超出 char 范围

    std::cout << "// char c2{1000};  // 编译错误！" << std::endl;
    std::cout << "// error: narrowing conversion of '1000' to 'char'" << std::endl;

    // 浮点数字面量
    // int i1{3.14};  // 错误！总是窄化

    std::cout << "\n// int i1{3.14};  // 编译错误！" << std::endl;
    std::cout << "// error: narrowing conversion of '3.14' to 'int'" << std::endl;

    int i2{3};  // OK，3 是整数
    std::cout << "\nint i2{3};  // OK，3 是整数" << std::endl;
    std::cout << "i2 = " << i2 << std::endl;

    std::cout << "\n⭐ 规则：常量必须能精确表示，否则报错" << std::endl;
}

void demonstrateParenthesesComparison() {
    printSeparator("() 与 {} 的对比");

    std::cout << "() 初始化允许窄化转换，{} 不允许" << std::endl << std::endl;

    double d = 3.14;
    int i = 1000;

    std::cout << "double d = 3.14;" << std::endl;
    std::cout << "int i = 1000;" << std::endl;
    std::cout << std::endl;

    // 使用 () - 允许窄化
    int x1(d);  // OK，但有警告
    char c1(i); // OK，但有警告

    std::cout << "--- 使用 () 初始化 ---" << std::endl;
    std::cout << "int x1(d);   // OK，允许窄化（可能有警告）" << std::endl;
    std::cout << "x1 = " << x1 << std::endl;
    std::cout << "char c1(i);  // OK，允许窄化（可能有警告）" << std::endl;
    std::cout << "c1 = " << static_cast<int>(c1) << std::endl;

    std::cout << "\n--- 使用 {} 初始化 ---" << std::endl;
    std::cout << "// int x2{d};   // 编译错误！" << std::endl;
    std::cout << "// char c2{i};  // 编译错误！" << std::endl;

    // 正确做法
    int x2{static_cast<int>(d)};
    char c2{static_cast<char>(i)};

    std::cout << "\nint x2{static_cast<int>(d)};  // 明确转换" << std::endl;
    std::cout << "char c2{static_cast<char>(i)}; // 明确转换" << std::endl;

    std::cout << "\n⭐ {} 更安全，强制程序员明确意图" << std::endl;
}

void demonstrateVectorInitialization() {
    printSeparator("容器初始化中的窄化");

    std::cout << "使用 {} 初始化容器时，元素转换也受窄化规则约束" << std::endl << std::endl;

    std::cout << "--- 示例 1: vector<int> ---" << std::endl << std::endl;

    // 整数字面量 - OK
    std::vector<int> v1{1, 2, 3, 4, 5};
    std::cout << "std::vector<int> v1{1, 2, 3, 4, 5};  // OK" << std::endl;

    // 浮点数字面量 - 错误
    // std::vector<int> v2{1, 2, 3.14};  // 错误！
    std::cout << "\n// std::vector<int> v2{1, 2, 3.14};  // 编译错误！" << std::endl;
    std::cout << "// error: narrowing conversion of '3.14' to 'int'" << std::endl;

    // 变量 - 错误
    double d = 3.14;
    // std::vector<int> v3{1, 2, d};  // 错误！
    std::cout << "\ndouble d = 3.14;" << std::endl;
    std::cout << "// std::vector<int> v3{1, 2, d};  // 编译错误！" << std::endl;

    std::cout << "\n--- 示例 2: vector<double> ---" << std::endl << std::endl;

    // int -> double 不是窄化，OK
    std::vector<double> v4{1, 2, 3};  // OK，int -> double 是拓宽
    std::cout << "std::vector<double> v4{1, 2, 3};  // OK，int -> double 拓宽" << std::endl;
    std::cout << "v4: ";
    for (double v : v4) std::cout << v << " ";
    std::cout << std::endl;

    std::cout << "\n--- 示例 3: array ---" << std::endl << std::endl;

    // 同样的规则适用于 std::array
    std::array<int, 3> arr{1, 2, 3};
    std::cout << "std::array<int, 3> arr{1, 2, 3};  // OK" << std::endl;

    // std::array<int, 3> arr2{1.1, 2.2, 3.3};  // 错误！
    std::cout << "// std::array<int, 3> arr2{1.1, 2.2, 3.3};  // 编译错误！" << std::endl;
}

void demonstratePracticalBenefits() {
    printSeparator("实际意义与收益");

    std::cout << "防止窄化转换的实际好处：" << std::endl << std::endl;

    std::cout << "1. 避免精度丢失 bug" << std::endl;
    std::cout << "   错误：int seconds{duration};  // duration 是 double" << std::endl;
    std::cout << "   正确：int seconds{static_cast<int>(duration)};" << std::endl;

    std::cout << "\n2. 避免溢出 bug" << std::endl;
    std::cout << "   错误：uint8_t value{size};  // size 是 int，可能 > 255" << std::endl;
    std::cout << "   正确：检查范围后再转换" << std::endl;

    std::cout << "\n3. 避免符号错误" << std::endl;
    std::cout << "   错误：unsigned count{-1};  // 变成大正数" << std::endl;
    std::cout << "   正确：编译器阻止这种错误" << std::endl;

    std::cout << "\n4. 代码自文档化" << std::endl;
    std::cout << "   static_cast 明确告诉读者：这里有类型转换，是有意的" << std::endl;

    // 实际示例
    std::cout << "\n--- 实际例子：数组索引 ---" << std::endl << std::endl;

    std::vector<int> vec{1, 2, 3, 4, 5};
    size_t size = vec.size();

    // size_t -> int 可能是窄化（32 位系统上）
    // int count{size};  // 可能出错

    std::cout << "std::vector<int> vec{1, 2, 3, 4, 5};" << std::endl;
    std::cout << "size_t size = vec.size();  // size_t 是无符号类型" << std::endl;
    std::cout << std::endl;
    std::cout << "// int count{size};  // 可能窄化，编译器会警告或报错" << std::endl;
    std::cout << std::endl;
    std::cout << "正确做法：" << std::endl;
    std::cout << "  1. 使用 size_t：size_t count{size};" << std::endl;
    std::cout << "  2. 确认范围：if (size <= INT_MAX) int count{static_cast<int>(size)};" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 默认使用 {} 初始化" << std::endl;
    std::cout << "   int x{10};  // 捕获意外的窄化转换" << std::endl;

    std::cout << "\n2. 需要类型转换时，使用显式 cast" << std::endl;
    std::cout << "   int x{static_cast<int>(doubleValue)};" << std::endl;
    std::cout << "   // 明确表达意图，代码自文档化" << std::endl;

    std::cout << "\n3. 用 auto 避免不必要的转换" << std::endl;
    std::cout << "   auto x = calculateValue();  // 保持原始类型" << std::endl;

    std::cout << "\n4. 警惕常量字面量" << std::endl;
    std::cout << "   char c{100};   // OK，100 在 char 范围内" << std::endl;
    std::cout << "   // char c{300};  // 错误！超出范围" << std::endl;

    std::cout << "\n\n⚠️  何时可以用 ()：" << std::endl << std::endl;

    std::cout << "1. 明确需要隐式转换" << std::endl;
    std::cout << "   double d(10);  // int -> double，安全" << std::endl;

    std::cout << "\n2. 兼容旧代码" << std::endl;
    std::cout << "   int x(someFunction());  // 已有代码风格" << std::endl;

    std::cout << "\n3. 避免 vector 歧义" << std::endl;
    std::cout << "   std::vector<int> v(10);  // 10 个元素，不是 {10}" << std::endl;

    std::cout << "\n\n⭐ 总结：" << std::endl;
    std::cout << "  • {} 更安全，捕获窄化转换错误" << std::endl;
    std::cout << "  • 需要转换时显式使用 static_cast" << std::endl;
    std::cout << "  • 让编译器帮你发现潜在 bug" << std::endl;
}

void demonstrateTypicalMistakes() {
    printSeparator("常见错误示例");

    std::cout << "--- 错误 1: 不小心的浮点数 ---" << std::endl << std::endl;

    // int pixels{width * scale};  // width 是 int，scale 是 double
    std::cout << "int width = 100;" << std::endl;
    std::cout << "double scale = 1.5;" << std::endl;
    std::cout << "// int pixels{width * scale};  // 错误！结果是 double" << std::endl;
    std::cout << std::endl;
    std::cout << "正确：int pixels{static_cast<int>(width * scale)};" << std::endl;

    std::cout << "\n--- 错误 2: 枚举转整数 ---" << std::endl << std::endl;

    enum Color { Red, Green, Blue };

    Color c = Red;
    // int x{c};  // 错误！枚举 -> int 是窄化（可能）

    std::cout << "enum Color { Red, Green, Blue };" << std::endl;
    std::cout << "Color c = Red;" << std::endl;
    std::cout << "// int x{c};  // 可能报错，取决于编译器" << std::endl;
    std::cout << std::endl;
    std::cout << "正确：int x{static_cast<int>(c)};" << std::endl;

    std::cout << "\n--- 错误 3: 容器大小转换 ---" << std::endl << std::endl;

    std::vector<int> vec{1, 2, 3};
    // int size{vec.size()};  // 错误！size_t -> int 是窄化

    std::cout << "std::vector<int> vec{1, 2, 3};" << std::endl;
    std::cout << "// int size{vec.size()};  // 错误！size_t -> int" << std::endl;
    std::cout << std::endl;
    std::cout << "正确：" << std::endl;
    std::cout << "  size_t size{vec.size()};  // 保持类型" << std::endl;
    std::cout << "  或确认范围后转换" << std::endl;

    std::cout << "\n--- 错误 4: 除法结果 ---" << std::endl << std::endl;

    // int half{100 / 3};  // OK，结果是 int
    // int halfDouble{100.0 / 3.0};  // 错误！结果是 double

    std::cout << "int half{100 / 3};  // OK，整数除法" << std::endl;
    std::cout << "// int halfDouble{100.0 / 3.0};  // 错误！浮点除法" << std::endl;
}

int main() {
    std::cout << "=== C++11: 防止窄化转换 ===" << std::endl;

    demonstrateWhatIsNarrowing();
    demonstrateBracesPrevention();
    demonstrateConstantExpressions();
    demonstrateParenthesesComparison();
    demonstrateVectorInitialization();
    demonstratePracticalBenefits();
    demonstrateBestPractices();
    demonstrateTypicalMistakes();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 窄化转换：可能丢失信息的隐式类型转换" << std::endl;
    std::cout << "2. {} 初始化禁止窄化转换，() 允许" << std::endl;
    std::cout << "3. 编译期常量在范围内可以转换" << std::endl;
    std::cout << "4. 需要转换时使用 static_cast 明确意图" << std::endl;
    std::cout << "5. {} 帮助捕获潜在 bug，提高代码安全性" << std::endl;
    std::cout << "6. 默认使用 {}，特殊情况才用 ()" << std::endl;

    return 0;
}
