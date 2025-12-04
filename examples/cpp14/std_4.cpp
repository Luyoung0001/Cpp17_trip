/**
 * 示例: cpp14_std_4.cpp
 * 主题: 用户自定义字面量与标准库字面量
 *
 * 知识点:
 * - C++14 标准库字面量
 * - chrono 字面量 (h, min, s, ms, us, ns)
 * - string 字面量 (s)
 * - complex 字面量 (i, if, il)
 * - 自定义字面量语法
 * - 运算符重载
 * - 实用应用
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_std_4
 */

#include <iostream>
#include <chrono>
#include <string>
#include <complex>
#include <thread>
#include <iomanip>

// 使用字面量命名空间
using namespace std::chrono_literals;
using namespace std::string_literals;
using namespace std::complex_literals;

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("用户自定义字面量基础");

    std::cout << "C++14 标准库字面量:" << std::endl;
    std::cout << "• chrono 时间字面量" << std::endl;
    std::cout << "• string 字符串字面量" << std::endl;
    std::cout << "• complex 复数字面量" << std::endl;
    std::cout << "• 使代码更直观" << std::endl;

    std::cout << "\n--- 为什么需要 ---" << std::endl << std::endl;

    std::cout << "传统方式 (C++11):" << std::endl;
    std::cout << "auto dur = std::chrono::milliseconds(500);" << std::endl;
    std::cout << "std::string str(\"hello\");" << std::endl;

    std::cout << "\n字面量方式 (C++14):" << std::endl;
    std::cout << "auto dur = 500ms;" << std::endl;
    std::cout << "auto str = \"hello\"s;" << std::endl;

    std::cout << "\n--- 命名空间 ---" << std::endl << std::endl;

    std::cout << "using namespace std::chrono_literals;   // 时间" << std::endl;
    std::cout << "using namespace std::string_literals;   // 字符串" << std::endl;
    std::cout << "using namespace std::complex_literals;  // 复数" << std::endl;
    std::cout << "using namespace std::literals;          // 全部" << std::endl;
}

// ============ chrono 字面量 ============

void demonstrateChronoLiterals() {
    printSeparator("chrono 时间字面量");

    std::cout << "--- 时间单位 ---" << std::endl << std::endl;

    auto hours = 2h;
    auto minutes = 30min;
    auto seconds = 45s;
    auto milliseconds = 500ms;
    auto microseconds = 1000us;
    auto nanoseconds = 5000ns;

    std::cout << "2h   = " << hours.count() << " 小时" << std::endl;
    std::cout << "30min = " << minutes.count() << " 分钟" << std::endl;
    std::cout << "45s  = " << seconds.count() << " 秒" << std::endl;
    std::cout << "500ms = " << milliseconds.count() << " 毫秒" << std::endl;
    std::cout << "1000us = " << microseconds.count() << " 微秒" << std::endl;
    std::cout << "5000ns = " << nanoseconds.count() << " 纳秒" << std::endl;

    std::cout << "\n--- 时间运算 ---" << std::endl << std::endl;

    auto total = 1h + 30min + 45s;
    auto total_seconds = std::chrono::duration_cast<std::chrono::seconds>(total);

    std::cout << "1h + 30min + 45s = " << total_seconds.count() << " 秒" << std::endl;

    auto time1 = 2h + 15min;
    auto time2 = 1h + 45min;
    auto diff = time1 - time2;
    auto diff_min = std::chrono::duration_cast<std::chrono::minutes>(diff);

    std::cout << "(2h + 15min) - (1h + 45min) = " << diff_min.count() << " 分钟" << std::endl;

    std::cout << "\n--- sleep_for 示例 ---" << std::endl << std::endl;

    std::cout << "std::this_thread::sleep_for(100ms);" << std::endl;
    auto start = std::chrono::high_resolution_clock::now();
    std::this_thread::sleep_for(100ms);
    auto end = std::chrono::high_resolution_clock::now();

    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    std::cout << "实际睡眠: " << elapsed.count() << " 毫秒" << std::endl;

    std::cout << "\n时间字面量让代码更直观" << std::endl;
}

// ============ string 字面量 ============

void demonstrateStringLiterals() {
    printSeparator("string 字面量");

    std::cout << "--- 基本用法 ---" << std::endl << std::endl;

    auto str1 = "hello"s;          // std::string
    auto str2 = "world"s;          // std::string
    const char* cstr = "c string"; // const char*

    std::cout << "auto str1 = \"hello\"s;  // std::string" << std::endl;
    std::cout << "auto str2 = \"world\"s;  // std::string" << std::endl;
    std::cout << "const char* cstr = \"c string\";  // const char*" << std::endl;

    std::cout << "\n--- 类型对比 ---" << std::endl << std::endl;

    std::cout << "\"text\" 类型: const char[5]" << std::endl;
    std::cout << "\"text\"s 类型: std::string" << std::endl;

    std::cout << "\n--- 字符串拼接 ---" << std::endl << std::endl;

    auto greeting = "Hello, "s + "World!";  // std::string + const char*
    std::cout << "\"Hello, \"s + \"World!\" = " << greeting << std::endl;

    // 注意：不能 "Hello, " + "World!" (两个 const char* 不能相加)

    std::cout << "\n--- 包含空字符 ---" << std::endl << std::endl;

    auto with_null = "hello\0world"s;
    std::cout << "\"hello\\0world\"s.size() = " << with_null.size() << std::endl;
    std::cout << "可以包含空字符" << std::endl;

    std::cout << "\n--- 原始字符串 ---" << std::endl << std::endl;

    auto raw = R"(line1\nline2)"s;
    std::cout << "R\"(line1\\nline2)\"s = " << raw << std::endl;
    std::cout << "\\n 不会被转义" << std::endl;

    std::cout << "\nstring 字面量简化字符串操作" << std::endl;
}

// ============ complex 字面量 ============

void demonstrateComplexLiterals() {
    printSeparator("complex 复数字面量");

    std::cout << "--- 虚数单位 ---" << std::endl << std::endl;

    auto c1 = 3.0 + 4.0i;   // std::complex<double>
    auto c2 = 1.0f + 2.0if; // std::complex<float>
    auto c3 = std::complex<long double>(5.0, 0.0);  // std::complex<long double>

    std::cout << "3.0 + 4.0i  = " << c1 << " (complex<double>)" << std::endl;
    std::cout << "1.0f + 2.0if = " << c2 << " (complex<float>)" << std::endl;
    std::cout << "complex<long double>(5.0) = " << c3 << " (complex<long double>)" << std::endl;

    std::cout << "\n--- 复数运算 ---" << std::endl << std::endl;

    auto z1 = 3.0 + 4.0i;
    auto z2 = 1.0 - 2.0i;

    std::cout << "z1 = " << z1 << std::endl;
    std::cout << "z2 = " << z2 << std::endl;
    std::cout << "z1 + z2 = " << (z1 + z2) << std::endl;
    std::cout << "z1 * z2 = " << (z1 * z2) << std::endl;
    std::cout << "|z1| = " << std::abs(z1) << std::endl;

    std::cout << "\n--- 纯虚数 ---" << std::endl << std::endl;

    auto pure_imag = 5.0i;
    std::cout << "5.0i = " << pure_imag << std::endl;
    std::cout << "实部: " << pure_imag.real() << std::endl;
    std::cout << "虚部: " << pure_imag.imag() << std::endl;

    std::cout << "\n复数字面量简化科学计算" << std::endl;
}

// ============ 自定义字面量 ============

// 自定义距离字面量
struct Distance {
    double meters;

    constexpr explicit Distance(double m) : meters(m) {}

    Distance operator+(const Distance& other) const {
        return Distance(meters + other.meters);
    }

    Distance operator-(const Distance& other) const {
        return Distance(meters - other.meters);
    }
};

std::ostream& operator<<(std::ostream& os, const Distance& d) {
    return os << d.meters << " m";
}

// 字面量运算符
constexpr Distance operator""_m(long double m) {
    return Distance(static_cast<double>(m));
}

constexpr Distance operator""_m(unsigned long long m) {
    return Distance(static_cast<double>(m));
}

constexpr Distance operator""_km(long double km) {
    return Distance(static_cast<double>(km) * 1000.0);
}

constexpr Distance operator""_km(unsigned long long km) {
    return Distance(static_cast<double>(km) * 1000.0);
}

constexpr Distance operator""_cm(long double cm) {
    return Distance(static_cast<double>(cm) / 100.0);
}

constexpr Distance operator""_cm(unsigned long long cm) {
    return Distance(static_cast<double>(cm) / 100.0);
}

constexpr Distance operator""_mm(long double mm) {
    return Distance(static_cast<double>(mm) / 1000.0);
}

constexpr Distance operator""_mm(unsigned long long mm) {
    return Distance(static_cast<double>(mm) / 1000.0);
}

void demonstrateCustomLiterals() {
    printSeparator("自定义字面量");

    std::cout << "--- 距离字面量 ---" << std::endl << std::endl;

    auto d1 = 100_m;
    auto d2 = 5_km;
    auto d3 = 50_cm;
    auto d4 = 500_mm;

    std::cout << "100_m  = " << d1 << std::endl;
    std::cout << "5_km   = " << d2 << std::endl;
    std::cout << "50_cm  = " << d3 << std::endl;
    std::cout << "500_mm = " << d4 << std::endl;

    std::cout << "\n--- 运算 ---" << std::endl << std::endl;

    auto total = 1_km + 500_m + 50_cm;
    std::cout << "1_km + 500_m + 50_cm = " << total << std::endl;

    std::cout << "\n--- 定义语法 ---" << std::endl << std::endl;

    std::cout << "constexpr Distance operator\"\"_m(long double m) {" << std::endl;
    std::cout << "    return Distance(static_cast<double>(m));" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "constexpr Distance operator\"\"_km(long double km) {" << std::endl;
    std::cout << "    return Distance(static_cast<double>(km) * 1000.0);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n自定义字面量增强类型安全" << std::endl;
}

// ============ 温度字面量 ============

struct Temperature {
    double kelvin;

    constexpr explicit Temperature(double k) : kelvin(k) {}

    double celsius() const { return kelvin - 273.15; }
    double fahrenheit() const { return (kelvin - 273.15) * 9.0/5.0 + 32.0; }
};

std::ostream& operator<<(std::ostream& os, const Temperature& t) {
    return os << std::fixed << std::setprecision(2)
              << t.celsius() << "°C ("
              << t.fahrenheit() << "°F)";
}

constexpr Temperature operator""_K(long double k) {
    return Temperature(static_cast<double>(k));
}

constexpr Temperature operator""_C(long double c) {
    return Temperature(static_cast<double>(c) + 273.15);
}

constexpr Temperature operator""_F(long double f) {
    return Temperature((static_cast<double>(f) - 32.0) * 5.0/9.0 + 273.15);
}

void demonstrateTemperatureLiterals() {
    printSeparator("温度字面量示例");

    std::cout << "--- 不同温标 ---" << std::endl << std::endl;

    auto t1 = 273.15_K;   // 开尔文
    auto t2 = 0.0_C;      // 摄氏度
    auto t3 = 32.0_F;     // 华氏度
    auto t4 = 100.0_C;    // 水的沸点

    std::cout << "273.15_K = " << t1 << std::endl;
    std::cout << "0.0_C    = " << t2 << std::endl;
    std::cout << "32.0_F   = " << t3 << std::endl;
    std::cout << "100.0_C  = " << t4 << std::endl;

    std::cout << "\n--- 实际温度 ---" << std::endl << std::endl;

    auto room_temp = 25.0_C;
    auto body_temp = 98.6_F;

    std::cout << "室温 (25.0_C) = " << room_temp << std::endl;
    std::cout << "体温 (98.6_F) = " << body_temp << std::endl;

    std::cout << "\n领域特定语言 (DSL) 的基础" << std::endl;
}

// ============ 实际应用 ============

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- 超时设置 ---" << std::endl << std::endl;

    auto connect_timeout = 5s;
    auto read_timeout = 30s;
    auto write_timeout = 10s;

    std::cout << "connect_timeout = 5s" << std::endl;
    std::cout << "read_timeout = 30s" << std::endl;
    std::cout << "write_timeout = 10s" << std::endl;

    std::cout << "\n--- 性能测量 ---" << std::endl << std::endl;

    auto start = std::chrono::high_resolution_clock::now();

    // 模拟工作
    for (volatile int i = 0; i < 1'000'000; ++i);

    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    std::cout << "工作耗时: " << duration.count() << " 微秒" << std::endl;

    std::cout << "\n--- 阈值比较 ---" << std::endl << std::endl;

    auto response_time = 150ms;
    auto threshold = 100ms;

    if (response_time > threshold) {
        std::cout << "响应时间 " << response_time.count() << "ms > 阈值 "
                  << threshold.count() << "ms" << std::endl;
    }

    std::cout << "\n--- 字符串处理 ---" << std::endl << std::endl;

    auto name = "Alice"s;
    auto message = "Hello, "s + name + "!";

    std::cout << message << std::endl;

    std::cout << "\n字面量让代码更清晰" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 时间相关使用 chrono 字面量" << std::endl;
    std::cout << "   100ms, 5s, 1h" << std::endl;

    std::cout << "\n2. 字符串拼接使用 s 后缀" << std::endl;
    std::cout << "   \"hello\"s + \"world\"" << std::endl;

    std::cout << "\n3. 科学计算使用复数字面量" << std::endl;
    std::cout << "   3.0 + 4.0i" << std::endl;

    std::cout << "\n4. 领域特定自定义字面量" << std::endl;
    std::cout << "   提高类型安全" << std::endl;

    std::cout << "\n5. 命名空间限制范围" << std::endl;
    std::cout << "   避免命名冲突" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 需要引入命名空间" << std::endl;
    std::cout << "   using namespace std::literals;" << std::endl;

    std::cout << "\n2. 自定义字面量以 _ 开头" << std::endl;
    std::cout << "   保留给用户" << std::endl;

    std::cout << "\n3. 避免过度使用" << std::endl;
    std::cout << "   保持可读性" << std::endl;

    std::cout << "\n4. constexpr 支持" << std::endl;
    std::cout << "   编译期求值" << std::endl;

    std::cout << "\n\n💡 C++14 标准库字面量:" << std::endl;
    std::cout << "  • h, min, s, ms, us, ns (时间)" << std::endl;
    std::cout << "  • s (字符串)" << std::endl;
    std::cout << "  • i, if, il (复数)" << std::endl;

    std::cout << "\n\n💡 自定义字面量场景:" << std::endl;
    std::cout << "  • 物理单位" << std::endl;
    std::cout << "  • 货币" << std::endl;
    std::cout << "  • 领域特定语言" << std::endl;
    std::cout << "  • 配置值" << std::endl;

    std::cout << "\n字面量：让代码更表达性！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 用户自定义字面量 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateChronoLiterals();
    demonstrateStringLiterals();
    demonstrateComplexLiterals();
    demonstrateCustomLiterals();
    demonstrateTemperatureLiterals();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. C++14 增加标准库字面量" << std::endl;
    std::cout << "2. chrono 时间字面量" << std::endl;
    std::cout << "3. string 字符串字面量" << std::endl;
    std::cout << "4. complex 复数字面量" << std::endl;
    std::cout << "5. 自定义字面量语法" << std::endl;
    std::cout << "6. 领域特定语言基础" << std::endl;
    std::cout << "7. 提高代码可读性" << std::endl;
    std::cout << "8. 类型安全" << std::endl;
    std::cout << "\n用户自定义字面量：C++ 的表达力！" << std::endl;

    return 0;
}
