/**
 * 示例: cpp14_literals_2.cpp
 * 主题: 数字分隔符 - 单引号分隔
 *
 * 知识点:
 * - 单引号分隔符语法
 * - 提高大数字可读性
 * - 适用所有进制
 * - 任意位置分隔
 * - 编译期忽略
 * - 与二进制结合
 * - 国际化风格
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_literals_2
 */

#include <iostream>
#include <iomanip>
#include <cstdint>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("数字分隔符基础");

    std::cout << "C++14 数字分隔符:" << std::endl;
    std::cout << "• 使用单引号 ' 分隔数字" << std::endl;
    std::cout << "• 提高大数字可读性" << std::endl;
    std::cout << "• 编译器忽略分隔符" << std::endl;
    std::cout << "• 不影响数值大小" << std::endl;

    std::cout << "\n--- 为什么需要 ---" << std::endl << std::endl;

    std::cout << "难以阅读:" << std::endl;
    std::cout << "long big = 1000000000;  // 几个零?" << std::endl;

    std::cout << "\n易于阅读:" << std::endl;
    std::cout << "long big = 1'000'000'000;  // 10 亿" << std::endl;

    std::cout << "\n--- 语法规则 ---" << std::endl << std::endl;

    std::cout << "• 可以在数字之间任意位置" << std::endl;
    std::cout << "• 不能在开头或结尾" << std::endl;
    std::cout << "• 不能在进制前缀后" << std::endl;
    std::cout << "• 可以连续使用" << std::endl;
}

// ============ 基本用法 ============

void demonstrateBasicUsage() {
    printSeparator("基本用法");

    std::cout << "--- 十进制分隔 ---" << std::endl << std::endl;

    long million = 1'000'000;
    long billion = 1'000'000'000;
    long trillion = 1'000'000'000'000;

    std::cout << "1'000'000 = " << million << std::endl;
    std::cout << "1'000'000'000 = " << billion << std::endl;
    std::cout << "1'000'000'000'000 = " << trillion << std::endl;

    std::cout << "\n--- 小数分隔 ---" << std::endl << std::endl;

    double pi = 3.141'592'653'589'793;
    double avogadro = 6.022'140'76e23;

    std::cout << std::fixed << std::setprecision(12);
    std::cout << "π ≈ 3.141'592'653'589'793 = " << pi << std::endl;
    std::cout << std::scientific;
    std::cout << "阿伏伽德罗常数 ≈ 6.022'140'76e23 = " << avogadro << std::endl;
    std::cout << std::defaultfloat;

    std::cout << "\n--- 任意位置分隔 ---" << std::endl << std::endl;

    int grouped_4 = 1234'5678'9012;  // 每 4 位
    int grouped_3 = 123'456'789;      // 每 3 位 (千位)
    int grouped_2 = 12'34'56'78;      // 每 2 位

    std::cout << "1234'5678'9012 = " << grouped_4 << std::endl;
    std::cout << "123'456'789 = " << grouped_3 << std::endl;
    std::cout << "12'34'56'78 = " << grouped_2 << std::endl;

    std::cout << "\n分隔符位置灵活" << std::endl;
}

// ============ 二进制分隔 ============

void demonstrateBinarySeparator() {
    printSeparator("二进制数字分隔");

    std::cout << "--- 按字节分隔 ---" << std::endl << std::endl;

    uint32_t value1 = 0b1111'1111'0000'0000'1010'1010'0101'0101;
    uint16_t value2 = 0b1010'1010'0101'0101;
    uint8_t  value3 = 0b1111'0000;

    std::cout << "32 位: 0b1111'1111'0000'0000'1010'1010'0101'0101" << std::endl;
    std::cout << "     = " << value1 << std::endl;

    std::cout << "\n16 位: 0b1010'1010'0101'0101" << std::endl;
    std::cout << "     = " << value2 << std::endl;

    std::cout << "\n8 位:  0b1111'0000" << std::endl;
    std::cout << "     = " << (int)value3 << std::endl;

    std::cout << "\n--- 按半字节 (nibble) 分隔 ---" << std::endl << std::endl;

    uint16_t nibbles = 0b1010'1011'1100'1101;
    std::cout << "0b1010'1011'1100'1101 = " << nibbles << std::endl;
    std::cout << "每 4 位 (半字节) 分隔，对应十六进制位" << std::endl;

    std::cout << "\n--- 按位字段分隔 ---" << std::endl << std::endl;

    // 假设: [7:5] 优先级, [4:2] 类型, [1:0] 状态
    uint8_t packet = 0b101'011'10;

    std::cout << "数据包: 0b101'011'10" << std::endl;
    std::cout << "  优先级[7:5]: 101" << std::endl;
    std::cout << "  类型[4:2]:   011" << std::endl;
    std::cout << "  状态[1:0]:   10" << std::endl;

    std::cout << "\n按语义分隔，清晰表达结构" << std::endl;
}

// ============ 十六进制分隔 ============

void demonstrateHexSeparator() {
    printSeparator("十六进制分隔");

    std::cout << "--- 按字节分隔 ---" << std::endl << std::endl;

    uint32_t hex1 = 0xFF'00'AA'55;
    uint64_t hex2 = 0xDEAD'BEEF'CAFE'BABE;

    std::cout << std::hex << std::showbase;
    std::cout << "0xFF'00'AA'55 = " << hex1 << std::endl;
    std::cout << "0xDEAD'BEEF'CAFE'BABE = " << hex2 << std::endl;
    std::cout << std::dec << std::noshowbase;

    std::cout << "\n--- 内存地址 ---" << std::endl << std::endl;

    uint64_t address = 0x7FFF'FFFF'0000;
    std::cout << std::hex << std::showbase;
    std::cout << "地址: 0x7FFF'FFFF'0000" << std::endl;
    std::cout << "值:   " << address << std::endl;
    std::cout << std::dec << std::noshowbase;

    std::cout << "\n--- UUID 风格 ---" << std::endl << std::endl;

    uint64_t uuid_high = 0x550e'8400'e29b'41d4;
    uint64_t uuid_low  = 0xa716'4466'5544'0000;

    std::cout << std::hex << std::setfill('0');
    std::cout << "UUID 高位: " << std::setw(16) << uuid_high << std::endl;
    std::cout << "UUID 低位: " << std::setw(16) << uuid_low << std::endl;
    std::cout << std::dec << std::setfill(' ');

    std::cout << "\n十六进制分隔提高可读性" << std::endl;
}

// ============ 实际应用 ============

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- 金融数据 ---" << std::endl << std::endl;

    long salary = 120'000;        // 年薪
    long house_price = 2'500'000; // 房价
    long gdp = 14'000'000'000'000; // GDP (万亿)

    std::cout << "年薪: ¥" << salary << std::endl;
    std::cout << "房价: ¥" << house_price << std::endl;
    std::cout << "GDP:  $" << gdp << std::endl;

    std::cout << "\n--- 科学常数 ---" << std::endl << std::endl;

    constexpr double light_speed = 299'792'458;  // m/s
    constexpr double earth_mass = 5.972'2e24;     // kg
    constexpr double planck = 6.626'070'15e-34;   // J·s

    std::cout << "光速: " << light_speed << " m/s" << std::endl;
    std::cout << std::scientific;
    std::cout << "地球质量: " << earth_mass << " kg" << std::endl;
    std::cout << "普朗克常数: " << planck << " J·s" << std::endl;
    std::cout << std::defaultfloat;

    std::cout << "\n--- 人口统计 ---" << std::endl << std::endl;

    long china_pop = 1'400'000'000;
    long world_pop = 7'900'000'000;

    std::cout << "中国人口: " << china_pop << std::endl;
    std::cout << "世界人口: " << world_pop << std::endl;

    std::cout << "\n大数字更易理解" << std::endl;
}

// ============ 字节大小 ============

void demonstrateByteSize() {
    printSeparator("字节大小");

    std::cout << "--- 存储容量 ---" << std::endl << std::endl;

    constexpr size_t KB = 1'024;
    constexpr size_t MB = 1'024 * KB;
    constexpr size_t GB = 1'024 * MB;
    constexpr size_t TB = 1'024ull * GB;

    std::cout << "1 KB = " << KB << " 字节" << std::endl;
    std::cout << "1 MB = " << MB << " 字节" << std::endl;
    std::cout << "1 GB = " << GB << " 字节" << std::endl;
    std::cout << "1 TB = " << TB << " 字节" << std::endl;

    std::cout << "\n--- 缓冲区大小 ---" << std::endl << std::endl;

    constexpr size_t small_buffer = 4'096;     // 4 KB
    constexpr size_t medium_buffer = 65'536;   // 64 KB
    constexpr size_t large_buffer = 1'048'576; // 1 MB

    std::cout << "小缓冲: " << small_buffer << " 字节 (4 KB)" << std::endl;
    std::cout << "中缓冲: " << medium_buffer << " 字节 (64 KB)" << std::endl;
    std::cout << "大缓冲: " << large_buffer << " 字节 (1 MB)" << std::endl;

    std::cout << "\n--- 文件大小 ---" << std::endl << std::endl;

    size_t video_size = 2'147'483'648;  // 2 GB
    size_t disk_size = 512'000'000'000; // 512 GB

    std::cout << "视频大小: " << video_size << " 字节" << std::endl;
    std::cout << "磁盘大小: " << disk_size << " 字节" << std::endl;

    std::cout << "\n字节数一目了然" << std::endl;
}

// ============ 时间相关 ============

void demonstrateTime() {
    printSeparator("时间相关");

    std::cout << "--- 毫秒/微秒 ---" << std::endl << std::endl;

    constexpr long one_second_ms = 1'000;        // 毫秒
    constexpr long one_minute_ms = 60'000;       // 毫秒
    constexpr long one_hour_ms = 3'600'000;      // 毫秒
    constexpr long one_day_ms = 86'400'000;      // 毫秒

    std::cout << "1 秒 = " << one_second_ms << " 毫秒" << std::endl;
    std::cout << "1 分 = " << one_minute_ms << " 毫秒" << std::endl;
    std::cout << "1 时 = " << one_hour_ms << " 毫秒" << std::endl;
    std::cout << "1 天 = " << one_day_ms << " 毫秒" << std::endl;

    std::cout << "\n--- 纳秒 ---" << std::endl << std::endl;

    constexpr long one_second_ns = 1'000'000'000;  // 纳秒

    std::cout << "1 秒 = " << one_second_ns << " 纳秒" << std::endl;

    std::cout << "\n--- 时间戳 ---" << std::endl << std::endl;

    long timestamp = 1'609'459'200;  // Unix 时间戳 (秒)

    std::cout << "时间戳: " << timestamp << std::endl;
    std::cout << "(2021-01-01 00:00:00 UTC)" << std::endl;

    std::cout << "\n时间数值清晰" << std::endl;
}

// ============ 不同分隔风格 ============

void demonstrateSeparatorStyles() {
    printSeparator("分隔风格");

    long value = 1234567890;

    std::cout << "--- 国际标准 (千位分隔) ---" << std::endl << std::endl;
    std::cout << "1'234'567'890  (美国/中国)" << std::endl;

    std::cout << "\n--- 印度风格 ---" << std::endl << std::endl;
    std::cout << "1'23'45'67'890  (前 3 位，后每 2 位)" << std::endl;

    std::cout << "\n--- 四位分隔 (中文) ---" << std::endl << std::endl;
    std::cout << "12'3456'7890  (万/亿)" << std::endl;

    std::cout << "\n--- 技术用途 ---" << std::endl << std::endl;
    std::cout << "0xFFFF'FFFF    (每 4 位十六进制)" << std::endl;
    std::cout << "0b1111'0000    (每 4 位二进制)" << std::endl;

    std::cout << "\n选择合适的分隔方式" << std::endl;
}

// ============ 编译器行为 ============

void demonstrateCompilerBehavior() {
    printSeparator("编译器行为");

    std::cout << "--- 分隔符被忽略 ---" << std::endl << std::endl;

    int a = 1000000;
    int b = 1'000'000;
    int c = 10'00'00'0;

    std::cout << "1000000   = " << a << std::endl;
    std::cout << "1'000'000 = " << b << std::endl;
    std::cout << "10'00'00'0 = " << c << std::endl;

    std::cout << "\na == b == c? " << (a == b && b == c ? "是" : "否") << std::endl;

    std::cout << "\n--- 编译期常量 ---" << std::endl << std::endl;

    constexpr int const_value = 123'456'789;

    std::cout << "constexpr int const_value = 123'456'789;" << std::endl;
    std::cout << "编译期确定，无运行时开销" << std::endl;

    std::cout << "\n分隔符纯粹是为了可读性" << std::endl;
}

// ============ 错误示例 ============

void demonstrateInvalidUsage() {
    printSeparator("错误用法");

    std::cout << "❌ 以下用法无效:" << std::endl << std::endl;

    std::cout << "1. 开头分隔:" << std::endl;
    std::cout << "   '1000  // 错误" << std::endl;

    std::cout << "\n2. 结尾分隔:" << std::endl;
    std::cout << "   1000'  // 错误" << std::endl;

    std::cout << "\n3. 前缀后分隔:" << std::endl;
    std::cout << "   0x'FFFF  // 错误" << std::endl;
    std::cout << "   0b'1010  // 错误" << std::endl;

    std::cout << "\n4. 小数点前后:" << std::endl;
    std::cout << "   3.'14  // 错误" << std::endl;
    std::cout << "   3'.14  // 错误" << std::endl;

    std::cout << "\n5. 指数标记前后:" << std::endl;
    std::cout << "   1e'10  // 错误" << std::endl;
    std::cout << "   1'e10  // 错误" << std::endl;

    std::cout << "\n\n✅ 正确用法:" << std::endl << std::endl;

    std::cout << "1'000      // ✓" << std::endl;
    std::cout << "0xFF'FF    // ✓" << std::endl;
    std::cout << "0b1010'1010 // ✓" << std::endl;
    std::cout << "3.14'15'92  // ✓" << std::endl;
    std::cout << "1.23e1'0    // ✓ (指数部分)" << std::endl;

    std::cout << "\n遵循语法规则" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 统一分隔风格" << std::endl;
    std::cout << "   项目内保持一致" << std::endl;

    std::cout << "\n2. 千位分隔 (3 位)" << std::endl;
    std::cout << "   金融、统计数据" << std::endl;

    std::cout << "\n3. 四位分隔" << std::endl;
    std::cout << "   二进制、十六进制" << std::endl;

    std::cout << "\n4. 语义分隔" << std::endl;
    std::cout << "   位字段、协议数据" << std::endl;

    std::cout << "\n5. 结合 constexpr" << std::endl;
    std::cout << "   编译期常量更清晰" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 不影响数值" << std::endl;
    std::cout << "   纯粹格式化" << std::endl;

    std::cout << "\n2. 不要过度分隔" << std::endl;
    std::cout << "   12'3 过于琐碎" << std::endl;

    std::cout << "\n3. 文档说明" << std::endl;
    std::cout << "   特殊分隔方式需注释" << std::endl;

    std::cout << "\n4. 工具支持" << std::endl;
    std::cout << "   确保 IDE 正确高亮" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 大数值" << std::endl;
    std::cout << "  • 金融数据" << std::endl;
    std::cout << "  • 二进制/十六进制" << std::endl;
    std::cout << "  • 位字段" << std::endl;
    std::cout << "  • 时间戳" << std::endl;
    std::cout << "  • 字节大小" << std::endl;

    std::cout << "\n\n💡 小数值可不分隔:" << std::endl;
    std::cout << "  • 100, 200, 500" << std::endl;
    std::cout << "  • 简单计数" << std::endl;

    std::cout << "\n数字分隔符：大数字的福音！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 数字分隔符 - 单引号分隔 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicUsage();
    demonstrateBinarySeparator();
    demonstrateHexSeparator();
    demonstratePractical();
    demonstrateByteSize();
    demonstrateTime();
    demonstrateSeparatorStyles();
    demonstrateCompilerBehavior();
    demonstrateInvalidUsage();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 单引号 ' 分隔数字" << std::endl;
    std::cout << "2. 提高大数字可读性" << std::endl;
    std::cout << "3. 编译器忽略分隔符" << std::endl;
    std::cout << "4. 适用所有进制" << std::endl;
    std::cout << "5. 位置灵活" << std::endl;
    std::cout << "6. 无性能开销" << std::endl;
    std::cout << "7. 自文档化代码" << std::endl;
    std::cout << "8. 结合二进制字面量" << std::endl;
    std::cout << "\n数字分隔符：让数字更易读！" << std::endl;

    return 0;
}
