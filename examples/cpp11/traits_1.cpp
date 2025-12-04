/**
 * 示例: cpp11_traits_1.cpp
 * 主题: 类型特征 - 基础类型检测
 *
 * 知识点:
 * - <type_traits> 头文件
 * - is_integral, is_floating_point
 * - is_arithmetic, is_fundamental
 * - is_array, is_pointer
 * - is_class, is_enum
 * - is_const, is_volatile
 * - is_reference, is_function
 * - 实际应用
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_traits_1
 */

#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("类型特征基础");

    std::cout << "类型特征 (Type Traits):" << std::endl;
    std::cout << "• <type_traits> 头文件提供" << std::endl;
    std::cout << "• 编译期类型查询" << std::endl;
    std::cout << "• 模板元编程基础" << std::endl;
    std::cout << "• SFINAE 和条件编译" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "// 类型检测" << std::endl;
    std::cout << "std::is_integral<int>::value  // true" << std::endl;
    std::cout << "std::is_integral<double>::value  // false" << std::endl;

    std::cout << "\n// C++17 简化 (本例用 C++11)" << std::endl;
    std::cout << "// std::is_integral_v<int>  // C++17" << std::endl;

    std::cout << "\n类型特征用于编译期决策" << std::endl;
}

// ============ 整数类型 ============

template<typename T>
void checkIntegral() {
    std::cout << "  is_integral: " << std::boolalpha
              << std::is_integral<T>::value << std::endl;
}

void demonstrateIsIntegral() {
    printSeparator("整数类型检测 is_integral");

    std::cout << "检测类型是否为整数类型" << std::endl << std::endl;

    std::cout << "包括: bool, char, int, long, etc." << std::endl << std::endl;

    std::cout << "--- int ---" << std::endl;
    checkIntegral<int>();

    std::cout << "\n--- bool ---" << std::endl;
    checkIntegral<bool>();

    std::cout << "\n--- char ---" << std::endl;
    checkIntegral<char>();

    std::cout << "\n--- long long ---" << std::endl;
    checkIntegral<long long>();

    std::cout << "\n--- double (非整数) ---" << std::endl;
    checkIntegral<double>();

    std::cout << "\n--- std::string (非整数) ---" << std::endl;
    checkIntegral<std::string>();

    std::cout << "\nis_integral 检测整数类型" << std::endl;
}

// ============ 浮点类型 ============

template<typename T>
void checkFloatingPoint() {
    std::cout << "  is_floating_point: " << std::boolalpha
              << std::is_floating_point<T>::value << std::endl;
}

void demonstrateIsFloatingPoint() {
    printSeparator("浮点类型检测 is_floating_point");

    std::cout << "检测类型是否为浮点类型" << std::endl << std::endl;

    std::cout << "包括: float, double, long double" << std::endl << std::endl;

    std::cout << "--- float ---" << std::endl;
    checkFloatingPoint<float>();

    std::cout << "\n--- double ---" << std::endl;
    checkFloatingPoint<double>();

    std::cout << "\n--- long double ---" << std::endl;
    checkFloatingPoint<long double>();

    std::cout << "\n--- int (非浮点) ---" << std::endl;
    checkFloatingPoint<int>();

    std::cout << "\nis_floating_point 检测浮点类型" << std::endl;
}

// ============ 算术类型 ============

template<typename T>
void checkArithmetic() {
    std::cout << "  is_arithmetic: " << std::boolalpha
              << std::is_arithmetic<T>::value << std::endl;
}

void demonstrateIsArithmetic() {
    printSeparator("算术类型检测 is_arithmetic");

    std::cout << "算术类型 = 整数类型 + 浮点类型" << std::endl << std::endl;

    std::cout << "--- int ---" << std::endl;
    checkArithmetic<int>();

    std::cout << "\n--- double ---" << std::endl;
    checkArithmetic<double>();

    std::cout << "\n--- bool ---" << std::endl;
    checkArithmetic<bool>();

    std::cout << "\n--- std::string (非算术) ---" << std::endl;
    checkArithmetic<std::string>();

    std::cout << "\n--- int* (指针，非算术) ---" << std::endl;
    checkArithmetic<int*>();

    std::cout << "\nis_arithmetic = is_integral || is_floating_point" << std::endl;
}

// ============ 数组类型 ============

template<typename T>
void checkArray() {
    std::cout << "  is_array: " << std::boolalpha
              << std::is_array<T>::value << std::endl;
}

void demonstrateIsArray() {
    printSeparator("数组类型检测 is_array");

    std::cout << "检测是否为 C 风格数组" << std::endl << std::endl;

    std::cout << "--- int[5] ---" << std::endl;
    checkArray<int[5]>();

    std::cout << "\n--- char[10] ---" << std::endl;
    checkArray<char[10]>();

    std::cout << "\n--- int[] (未知大小) ---" << std::endl;
    checkArray<int[]>();

    std::cout << "\n--- int* (指针，非数组) ---" << std::endl;
    checkArray<int*>();

    std::cout << "\n--- std::vector<int> (非 C 数组) ---" << std::endl;
    checkArray<std::vector<int>>();

    std::cout << "\nis_array 只检测 C 风格数组，不包括 std::array" << std::endl;
}

// ============ 指针类型 ============

template<typename T>
void checkPointer() {
    std::cout << "  is_pointer: " << std::boolalpha
              << std::is_pointer<T>::value << std::endl;
}

void demonstrateIsPointer() {
    printSeparator("指针类型检测 is_pointer");

    std::cout << "检测是否为指针类型" << std::endl << std::endl;

    std::cout << "--- int* ---" << std::endl;
    checkPointer<int*>();

    std::cout << "\n--- const char* ---" << std::endl;
    checkPointer<const char*>();

    std::cout << "\n--- int** (指向指针的指针) ---" << std::endl;
    checkPointer<int**>();

    std::cout << "\n--- void* ---" << std::endl;
    checkPointer<void*>();

    std::cout << "\n--- int& (引用，非指针) ---" << std::endl;
    checkPointer<int&>();

    std::cout << "\n--- int (非指针) ---" << std::endl;
    checkPointer<int>();

    std::cout << "\nis_pointer 不包括成员指针和空指针" << std::endl;
}

// ============ 类类型 ============

class MyClass {};
struct MyStruct {};
union MyUnion {};

template<typename T>
void checkClass() {
    std::cout << "  is_class: " << std::boolalpha
              << std::is_class<T>::value << std::endl;
}

void demonstrateIsClass() {
    printSeparator("类类型检测 is_class");

    std::cout << "检测是否为类类型（class 或 struct）" << std::endl << std::endl;

    std::cout << "--- class MyClass ---" << std::endl;
    checkClass<MyClass>();

    std::cout << "\n--- struct MyStruct ---" << std::endl;
    checkClass<MyStruct>();

    std::cout << "\n--- std::string ---" << std::endl;
    checkClass<std::string>();

    std::cout << "\n--- std::vector<int> ---" << std::endl;
    checkClass<std::vector<int>>();

    std::cout << "\n--- union MyUnion (非 class) ---" << std::endl;
    checkClass<MyUnion>();

    std::cout << "\n--- int (非 class) ---" << std::endl;
    checkClass<int>();

    std::cout << "\nis_class 包括 class 和 struct，不包括 union" << std::endl;
}

// ============ 枚举类型 ============

enum OldEnum { Value1, Value2 };
enum class NewEnum { A, B, C };

template<typename T>
void checkEnum() {
    std::cout << "  is_enum: " << std::boolalpha
              << std::is_enum<T>::value << std::endl;
}

void demonstrateIsEnum() {
    printSeparator("枚举类型检测 is_enum");

    std::cout << "检测是否为枚举类型" << std::endl << std::endl;

    std::cout << "--- enum OldEnum ---" << std::endl;
    checkEnum<OldEnum>();

    std::cout << "\n--- enum class NewEnum ---" << std::endl;
    checkEnum<NewEnum>();

    std::cout << "\n--- int (非枚举) ---" << std::endl;
    checkEnum<int>();

    std::cout << "\nis_enum 检测所有枚举类型（C++03 和 C++11）" << std::endl;
}

// ============ const/volatile ============

template<typename T>
void checkConstVolatile() {
    std::cout << "  is_const: " << std::boolalpha
              << std::is_const<T>::value << std::endl;
    std::cout << "  is_volatile: "
              << std::is_volatile<T>::value << std::endl;
}

void demonstrateIsConstVolatile() {
    printSeparator("const/volatile 检测");

    std::cout << "检测类型是否有 const/volatile 修饰" << std::endl << std::endl;

    std::cout << "--- const int ---" << std::endl;
    checkConstVolatile<const int>();

    std::cout << "\n--- volatile int ---" << std::endl;
    checkConstVolatile<volatile int>();

    std::cout << "\n--- const volatile int ---" << std::endl;
    checkConstVolatile<const volatile int>();

    std::cout << "\n--- int ---" << std::endl;
    checkConstVolatile<int>();

    std::cout << "\n--- const int* (指针本身不是 const) ---" << std::endl;
    checkConstVolatile<const int*>();

    std::cout << "\n--- int* const (指针是 const) ---" << std::endl;
    checkConstVolatile<int* const>();

    std::cout << "\n注意指针和指向的区别！" << std::endl;
}

// ============ 引用类型 ============

template<typename T>
void checkReference() {
    std::cout << "  is_reference: " << std::boolalpha
              << std::is_reference<T>::value << std::endl;
    std::cout << "  is_lvalue_reference: "
              << std::is_lvalue_reference<T>::value << std::endl;
    std::cout << "  is_rvalue_reference: "
              << std::is_rvalue_reference<T>::value << std::endl;
}

void demonstrateIsReference() {
    printSeparator("引用类型检测");

    std::cout << "检测引用类型" << std::endl << std::endl;

    std::cout << "--- int& (左值引用) ---" << std::endl;
    checkReference<int&>();

    std::cout << "\n--- int&& (右值引用) ---" << std::endl;
    checkReference<int&&>();

    std::cout << "\n--- const int& ---" << std::endl;
    checkReference<const int&>();

    std::cout << "\n--- int (非引用) ---" << std::endl;
    checkReference<int>();

    std::cout << "\nis_reference = is_lvalue_reference || is_rvalue_reference" << std::endl;
}

// ============ 函数类型 ============

int func(int);

template<typename T>
void checkFunction() {
    std::cout << "  is_function: " << std::boolalpha
              << std::is_function<T>::value << std::endl;
}

void demonstrateIsFunction() {
    printSeparator("函数类型检测");

    std::cout << "检测是否为函数类型" << std::endl << std::endl;

    std::cout << "--- int(int) ---" << std::endl;
    checkFunction<int(int)>();

    std::cout << "\n--- void() ---" << std::endl;
    checkFunction<void()>();

    std::cout << "\n--- int(*)(int) (函数指针，非函数类型) ---" << std::endl;
    checkFunction<int(*)(int)>();

    std::cout << "\n--- decltype(func) ---" << std::endl;
    checkFunction<decltype(func)>();

    std::cout << "\nis_function 检测函数类型，不是函数指针" << std::endl;
}

// ============ 实际应用 ============

// 使用 enable_if 实现重载
template<typename T>
typename std::enable_if<std::is_integral<T>::value, void>::type
printType(T value) {
    std::cout << "  整数类型: " << value << std::endl;
}

template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, void>::type
printType(T value) {
    std::cout << "  浮点类型: " << value << std::endl;
}

template<typename T>
typename std::enable_if<std::is_class<T>::value, void>::type
printType(const T& value) {
    std::cout << "  类类型对象" << std::endl;
}

void demonstratePracticalApplication() {
    printSeparator("实际应用：SFINAE 重载");

    std::cout << "使用类型特征实现条件重载" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "typename std::enable_if<std::is_integral<T>::value>::type" << std::endl;
    std::cout << "printType(T value) { ... }" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::cout << "printType(42):" << std::endl;
    printType(42);

    std::cout << "\nprintType(3.14):" << std::endl;
    printType(3.14);

    std::cout << "\nprintType(std::string{}):" << std::endl;
    printType(std::string{});

    std::cout << "\n编译器根据类型选择正确的重载" << std::endl;
}

// ============ 静态断言 ============

template<typename T>
T safeAdd(T a, T b) {
    static_assert(std::is_arithmetic<T>::value,
                  "safeAdd 只能用于算术类型");
    return a + b;
}

void demonstrateStaticAssert() {
    printSeparator("静态断言");

    std::cout << "使用类型特征进行编译期检查" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "T safeAdd(T a, T b) {" << std::endl;
    std::cout << "    static_assert(std::is_arithmetic<T>::value," << std::endl;
    std::cout << "                  \"只能用于算术类型\");" << std::endl;
    std::cout << "    return a + b;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    int sum = safeAdd(10, 20);
    double fsum = safeAdd(1.5, 2.5);

    std::cout << "safeAdd(10, 20) = " << sum << std::endl;
    std::cout << "safeAdd(1.5, 2.5) = " << fsum << std::endl;

    std::cout << "\n// safeAdd(std::string{}, std::string{});  // 编译错误！" << std::endl;

    std::cout << "\nstatic_assert 在编译期检查类型约束" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 用 static_assert 约束模板参数" << std::endl;
    std::cout << "   static_assert(std::is_integral<T>::value, \"...\");" << std::endl;

    std::cout << "\n2. 用 enable_if 实现条件重载" << std::endl;
    std::cout << "   enable_if<is_integral<T>::value>" << std::endl;

    std::cout << "\n3. 组合多个特征" << std::endl;
    std::cout << "   is_integral && !is_same<T, bool>" << std::endl;

    std::cout << "\n4. 提供有意义的错误信息" << std::endl;
    std::cout << "   static_assert 的第二参数" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. ::value 返回 bool" << std::endl;
    std::cout << "   std::is_integral<int>::value  // true" << std::endl;

    std::cout << "\n2. C++17 提供 _v 简写" << std::endl;
    std::cout << "   std::is_integral_v<int>  // C++17" << std::endl;

    std::cout << "\n3. const/volatile 影响判断" << std::endl;
    std::cout << "   is_integral<const int>::value  // true" << std::endl;

    std::cout << "\n4. 引用类型特殊处理" << std::endl;
    std::cout << "   is_integral<int&>::value  // false!" << std::endl;

    std::cout << "\n5. remove_cv/remove_reference" << std::endl;
    std::cout << "   先移除修饰符再判断" << std::endl;

    std::cout << "\n\n💡 常用组合:" << std::endl;
    std::cout << "  • is_arithmetic: 整数+浮点" << std::endl;
    std::cout << "  • is_fundamental: 算术+void+nullptr_t" << std::endl;
    std::cout << "  • is_compound: 非基础类型" << std::endl;
    std::cout << "  • is_scalar: 算术+枚举+指针+成员指针+nullptr_t" << std::endl;

    std::cout << "\n类型特征：模板元编程的基石！" << std::endl;
}

void demonstrateSummary() {
    printSeparator("类型特征总结");

    std::cout << "┌────────────────────┬─────────────────────────────┐" << std::endl;
    std::cout << "│    类型特征        │   检测内容                  │" << std::endl;
    std::cout << "├────────────────────┼─────────────────────────────┤" << std::endl;
    std::cout << "│ is_integral        │ 整数类型 (int, bool, char)  │" << std::endl;
    std::cout << "│ is_floating_point  │ 浮点类型 (float, double)    │" << std::endl;
    std::cout << "│ is_arithmetic      │ 算术类型 (整数+浮点)        │" << std::endl;
    std::cout << "│ is_array           │ C 数组                      │" << std::endl;
    std::cout << "│ is_pointer         │ 指针类型                    │" << std::endl;
    std::cout << "│ is_class           │ class/struct                │" << std::endl;
    std::cout << "│ is_enum            │ 枚举类型                    │" << std::endl;
    std::cout << "│ is_const           │ const 修饰                  │" << std::endl;
    std::cout << "│ is_reference       │ 引用类型                    │" << std::endl;
    std::cout << "│ is_function        │ 函数类型                    │" << std::endl;
    std::cout << "└────────────────────┴─────────────────────────────┘" << std::endl;

    std::cout << "\n推荐: 使用类型特征约束模板参数" << std::endl;
}

int main() {
    std::cout << "=== C++11: 类型特征 - 基础类型检测 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateIsIntegral();
    demonstrateIsFloatingPoint();
    demonstrateIsArithmetic();
    demonstrateIsArray();
    demonstrateIsPointer();
    demonstrateIsClass();
    demonstrateIsEnum();
    demonstrateIsConstVolatile();
    demonstrateIsReference();
    demonstrateIsFunction();
    demonstratePracticalApplication();
    demonstrateStaticAssert();
    demonstrateSummary();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. <type_traits> 提供编译期类型查询" << std::endl;
    std::cout << "2. is_integral 检测整数类型" << std::endl;
    std::cout << "3. is_floating_point 检测浮点类型" << std::endl;
    std::cout << "4. is_arithmetic 检测算术类型" << std::endl;
    std::cout << "5. is_class 检测类类型" << std::endl;
    std::cout << "6. is_const/is_volatile 检测修饰符" << std::endl;
    std::cout << "7. 配合 static_assert 约束类型" << std::endl;
    std::cout << "8. 配合 enable_if 实现条件重载" << std::endl;
    std::cout << "\n类型特征：编译期类型检查的利器！" << std::endl;

    return 0;
}
