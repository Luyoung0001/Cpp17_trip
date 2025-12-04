/**
 * 示例: cpp14_var_template_3.cpp
 * 主题: 数学常量模板与实际应用
 *
 * 知识点:
 * - 数学常量变量模板
 * - 精度与类型
 * - 单位转换模板
 * - 物理常量模板
 * - 配置常量模板
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_var_template_3
 */

#include <iostream>
#include <iomanip>
#include <cmath>
#include <type_traits>
#include <limits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// ============ 基本数学常量 ============

template<typename T>
constexpr T pi = T(3.14159265358979323846264338327950288L);

template<typename T>
constexpr T e = T(2.71828182845904523536028747135266250L);

template<typename T>
constexpr T phi = T(1.61803398874989484820458683436563811L);  // 黄金比例

template<typename T>
constexpr T sqrt2 = T(1.41421356237309504880168872420969808L);

template<typename T>
constexpr T sqrt3 = T(1.73205080756887729352744634150587237L);

template<typename T>
constexpr T ln2 = T(0.69314718055994530941723212145817657L);

template<typename T>
constexpr T ln10 = T(2.30258509299404568401799145468436421L);

void demonstrateBasicConstants() {
    printSeparator("基本数学常量");

    std::cout << std::setprecision(20);

    std::cout << "--- 圆周率 π ---" << std::endl << std::endl;
    std::cout << "pi<float>       = " << pi<float> << std::endl;
    std::cout << "pi<double>      = " << pi<double> << std::endl;
    std::cout << "pi<long double> = " << pi<long double> << std::endl;

    std::cout << "\n--- 自然对数底 e ---" << std::endl << std::endl;
    std::cout << "e<float>        = " << e<float> << std::endl;
    std::cout << "e<double>       = " << e<double> << std::endl;

    std::cout << "\n--- 黄金比例 φ ---" << std::endl << std::endl;
    std::cout << "phi<double>     = " << phi<double> << std::endl;

    std::cout << "\n--- 常用根号 ---" << std::endl << std::endl;
    std::cout << "sqrt2<double>   = " << sqrt2<double> << std::endl;
    std::cout << "sqrt3<double>   = " << sqrt3<double> << std::endl;

    std::cout << std::setprecision(6);
}

// ============ 派生数学常量 ============

template<typename T>
constexpr T two_pi = T(2) * pi<T>;

template<typename T>
constexpr T half_pi = pi<T> / T(2);

template<typename T>
constexpr T pi_squared = pi<T> * pi<T>;

template<typename T>
constexpr T inv_pi = T(1) / pi<T>;

template<typename T>
constexpr T deg_to_rad = pi<T> / T(180);

template<typename T>
constexpr T rad_to_deg = T(180) / pi<T>;

void demonstrateDerivedConstants() {
    printSeparator("派生数学常量");

    std::cout << std::setprecision(10);

    std::cout << "--- π 相关 ---" << std::endl << std::endl;
    std::cout << "two_pi<double>     = " << two_pi<double> << std::endl;
    std::cout << "half_pi<double>    = " << half_pi<double> << std::endl;
    std::cout << "pi_squared<double> = " << pi_squared<double> << std::endl;
    std::cout << "inv_pi<double>     = " << inv_pi<double> << std::endl;

    std::cout << "\n--- 角度转换 ---" << std::endl << std::endl;
    std::cout << "deg_to_rad<double> = " << deg_to_rad<double> << std::endl;
    std::cout << "rad_to_deg<double> = " << rad_to_deg<double> << std::endl;

    // 使用示例
    double angle_deg = 45.0;
    double angle_rad = angle_deg * deg_to_rad<double>;
    std::cout << "\n45° = " << angle_rad << " rad" << std::endl;

    std::cout << std::setprecision(6);
}

// ============ 物理常量模板 ============

// 光速 (m/s)
template<typename T>
constexpr T c = T(299792458);

// 普朗克常量 (J·s)
template<typename T>
constexpr T h = T(6.62607015e-34);

// 约化普朗克常量
template<typename T>
constexpr T hbar = h<T> / (T(2) * pi<T>);

// 玻尔兹曼常量 (J/K)
template<typename T>
constexpr T k_B = T(1.380649e-23);

// 阿伏伽德罗常数 (1/mol)
template<typename T>
constexpr T N_A = T(6.02214076e23);

// 电子电荷 (C)
template<typename T>
constexpr T e_charge = T(1.602176634e-19);

// 万有引力常数 (N·m²/kg²)
template<typename T>
constexpr T G = T(6.67430e-11);

void demonstratePhysicsConstants() {
    printSeparator("物理常量模板");

    std::cout << std::scientific << std::setprecision(6);

    std::cout << "--- 基本物理常量 ---" << std::endl << std::endl;
    std::cout << "光速 c = " << c<double> << " m/s" << std::endl;
    std::cout << "普朗克常量 h = " << h<double> << " J·s" << std::endl;
    std::cout << "约化普朗克常量 ℏ = " << hbar<double> << " J·s" << std::endl;

    std::cout << "\n--- 热力学常量 ---" << std::endl << std::endl;
    std::cout << "玻尔兹曼常量 k_B = " << k_B<double> << " J/K" << std::endl;
    std::cout << "阿伏伽德罗常数 N_A = " << N_A<double> << " 1/mol" << std::endl;

    std::cout << "\n--- 其他常量 ---" << std::endl << std::endl;
    std::cout << "电子电荷 e = " << e_charge<double> << " C" << std::endl;
    std::cout << "万有引力常数 G = " << G<double> << " N·m²/kg²" << std::endl;

    std::cout << std::fixed << std::setprecision(6);
}

// ============ 单位转换常量 ============

// 长度转换
template<typename T>
constexpr T m_to_ft = T(3.28084);  // 米到英尺

template<typename T>
constexpr T km_to_mi = T(0.621371);  // 千米到英里

template<typename T>
constexpr T in_to_cm = T(2.54);  // 英寸到厘米

// 温度转换辅助
template<typename T>
constexpr T celsius_to_kelvin_offset = T(273.15);

// 时间转换
template<typename T>
constexpr T hour_to_sec = T(3600);

template<typename T>
constexpr T day_to_sec = T(86400);

// 质量转换
template<typename T>
constexpr T kg_to_lb = T(2.20462);  // 千克到磅

template<typename T>
constexpr T g_to_oz = T(0.035274);  // 克到盎司

void demonstrateUnitConversion() {
    printSeparator("单位转换常量");

    std::cout << "--- 长度转换 ---" << std::endl << std::endl;

    double meters = 100.0;
    std::cout << meters << " m = " << meters * m_to_ft<double> << " ft" << std::endl;

    double km = 10.0;
    std::cout << km << " km = " << km * km_to_mi<double> << " mi" << std::endl;

    std::cout << "\n--- 温度转换 ---" << std::endl << std::endl;

    double celsius = 25.0;
    double kelvin = celsius + celsius_to_kelvin_offset<double>;
    std::cout << celsius << " °C = " << kelvin << " K" << std::endl;

    std::cout << "\n--- 质量转换 ---" << std::endl << std::endl;

    double kg = 70.0;
    std::cout << kg << " kg = " << kg * kg_to_lb<double> << " lb" << std::endl;

    std::cout << "\n变量模板使单位转换清晰" << std::endl;
}

// ============ 配置常量模板 ============

// 缓冲区大小
template<typename T>
constexpr std::size_t buffer_size = 1024;

template<>
constexpr std::size_t buffer_size<char> = 256;

template<>
constexpr std::size_t buffer_size<int> = 512;

template<>
constexpr std::size_t buffer_size<double> = 128;

// 精度配置
template<typename T>
constexpr T epsilon = std::numeric_limits<T>::epsilon();

template<typename T>
constexpr T tolerance = epsilon<T> * T(100);

// 边界值
template<typename T>
constexpr T max_value = std::numeric_limits<T>::max();

template<typename T>
constexpr T min_value = std::numeric_limits<T>::min();

template<typename T>
constexpr T lowest_value = std::numeric_limits<T>::lowest();

void demonstrateConfigConstants() {
    printSeparator("配置常量模板");

    std::cout << "--- 缓冲区大小特化 ---" << std::endl << std::endl;
    std::cout << "buffer_size<char>   = " << buffer_size<char> << std::endl;
    std::cout << "buffer_size<int>    = " << buffer_size<int> << std::endl;
    std::cout << "buffer_size<double> = " << buffer_size<double> << std::endl;
    std::cout << "buffer_size<long>   = " << buffer_size<long> << " (默认)" << std::endl;

    std::cout << "\n--- 精度配置 ---" << std::endl << std::endl;
    std::cout << std::scientific;
    std::cout << "epsilon<float>   = " << epsilon<float> << std::endl;
    std::cout << "epsilon<double>  = " << epsilon<double> << std::endl;
    std::cout << "tolerance<float> = " << tolerance<float> << std::endl;
    std::cout << std::fixed;

    std::cout << "\n--- 边界值 ---" << std::endl << std::endl;
    std::cout << "max_value<int>     = " << max_value<int> << std::endl;
    std::cout << "min_value<int>     = " << min_value<int> << std::endl;
    std::cout << "lowest_value<int>  = " << lowest_value<int> << std::endl;
}

// ============ 数学函数模板 ============

// 使用变量模板的数学函数
template<typename T>
T degrees_to_radians(T degrees) {
    return degrees * deg_to_rad<T>;
}

template<typename T>
T radians_to_degrees(T radians) {
    return radians * rad_to_deg<T>;
}

template<typename T>
T circle_area(T radius) {
    return pi<T> * radius * radius;
}

template<typename T>
T sphere_volume(T radius) {
    return T(4) / T(3) * pi<T> * radius * radius * radius;
}

// 浮点比较
template<typename T>
bool nearly_equal(T a, T b) {
    return std::abs(a - b) <= tolerance<T>;
}

void demonstrateMathFunctions() {
    printSeparator("数学函数应用");

    std::cout << "--- 角度转换 ---" << std::endl << std::endl;

    std::cout << "degrees_to_radians(180.0) = " << degrees_to_radians(180.0) << std::endl;
    std::cout << "radians_to_degrees(pi<double>) = " << radians_to_degrees(pi<double>) << std::endl;

    std::cout << "\n--- 几何计算 ---" << std::endl << std::endl;

    double radius = 5.0;
    std::cout << "circle_area(5.0) = " << circle_area(radius) << std::endl;
    std::cout << "sphere_volume(5.0) = " << sphere_volume(radius) << std::endl;

    std::cout << "\n--- 浮点比较 ---" << std::endl << std::endl;

    double a = 0.1 + 0.2;
    double b = 0.3;
    std::cout << "0.1 + 0.2 == 0.3: " << (a == b ? "true" : "false") << std::endl;
    std::cout << "nearly_equal(0.1 + 0.2, 0.3): " << (nearly_equal(a, b) ? "true" : "false") << std::endl;

    std::cout << "\n变量模板使数学计算类型安全" << std::endl;
}

// ============ 编译期计算 ============

template<typename T>
constexpr T compute_circle_area(T radius) {
    return pi<T> * radius * radius;
}

template<typename T>
constexpr T compute_hypotenuse(T a, T b) {
    return sqrt2<T> * ((a > b) ? a : b);  // 近似值示例
}

void demonstrateCompileTimeComputation() {
    printSeparator("编译期计算");

    constexpr double area = compute_circle_area(10.0);
    std::cout << "constexpr circle_area(10.0) = " << area << std::endl;

    constexpr float area_f = compute_circle_area(10.0f);
    std::cout << "constexpr circle_area(10.0f) = " << area_f << std::endl;

    // 编译期数组大小
    constexpr int array_size = static_cast<int>(pi<double> * 10);
    int arr[array_size];
    std::cout << "\narray_size = pi<double> * 10 = " << array_size << std::endl;

    std::cout << "\n变量模板支持编译期计算" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 使用最高精度定义常量" << std::endl;
    std::cout << "   constexpr T pi = T(3.14159...L);" << std::endl;

    std::cout << "\n2. 派生常量复用基本常量" << std::endl;
    std::cout << "   two_pi<T> = T(2) * pi<T>" << std::endl;

    std::cout << "\n3. 物理常量使用科学记数法" << std::endl;
    std::cout << "   h<T> = T(6.626e-34)" << std::endl;

    std::cout << "\n4. 特化提供类型特定值" << std::endl;
    std::cout << "   buffer_size<char> = 256" << std::endl;

    std::cout << "\n5. 配合 constexpr 函数使用" << std::endl;
    std::cout << "   实现编译期计算" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 浮点常量精度有限" << std::endl;
    std::cout << "   float < double < long double" << std::endl;

    std::cout << "\n2. 整数类型会截断" << std::endl;
    std::cout << "   pi<int> = 3" << std::endl;

    std::cout << "\n3. C++20 提供 std::numbers" << std::endl;
    std::cout << "   标准库数学常量" << std::endl;

    std::cout << "\n数学常量模板：类型安全的常量！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 数学常量模板与实际应用 ===" << std::endl;

    demonstrateBasicConstants();
    demonstrateDerivedConstants();
    demonstratePhysicsConstants();
    demonstrateUnitConversion();
    demonstrateConfigConstants();
    demonstrateMathFunctions();
    demonstrateCompileTimeComputation();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 数学常量参数化类型" << std::endl;
    std::cout << "2. 派生常量复用基本常量" << std::endl;
    std::cout << "3. 物理常量类型安全" << std::endl;
    std::cout << "4. 单位转换常量化" << std::endl;
    std::cout << "5. 配置常量可特化" << std::endl;
    std::cout << "6. 编译期计算支持" << std::endl;
    std::cout << "7. 精度随类型变化" << std::endl;
    std::cout << "\n变量模板：科学计算的好帮手！" << std::endl;

    return 0;
}
