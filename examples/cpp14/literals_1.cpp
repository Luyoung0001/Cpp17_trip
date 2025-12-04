/**
 * 示例: cpp14_literals_1.cpp
 * 主题: 二进制字面量 - 0b 前缀
 *
 * 知识点:
 * - 二进制字面量语法
 * - 0b/0B 前缀
 * - 位操作应用
 * - 与其他进制对比
 * - 编译期常量
 * - 可读性改善
 * - 实用场景
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_literals_1
 */

#include <iostream>
#include <iomanip>
#include <bitset>
#include <cstdint>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("二进制字面量基础");

    std::cout << "C++14 二进制字面量:" << std::endl;
    std::cout << "• 使用 0b 或 0B 前缀" << std::endl;
    std::cout << "• 直接表示二进制数" << std::endl;
    std::cout << "• 提高位操作可读性" << std::endl;
    std::cout << "• 编译期常量" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "0b1010        // 二进制 1010" << std::endl;
    std::cout << "0B1111        // 大写 B 也可以" << std::endl;
    std::cout << "0b0000'1111   // 可以用分隔符" << std::endl;
}

// ============ 基本语法 ============

void demonstrateBasicSyntax() {
    printSeparator("基本语法");

    std::cout << "--- 二进制表示 ---" << std::endl << std::endl;

    int binary1 = 0b1010;
    int binary2 = 0B1111;
    int binary3 = 0b0001'0001;

    std::cout << "0b1010 = " << binary1 << "  (十进制)" << std::endl;
    std::cout << "0B1111 = " << binary2 << "  (十进制)" << std::endl;
    std::cout << "0b0001'0001 = " << binary3 << "  (十进制)" << std::endl;

    std::cout << "\n--- 不同位宽 ---" << std::endl << std::endl;

    uint8_t  byte  = 0b1111'1111;        // 8 位
    uint16_t word  = 0b1111'1111'0000'0000;  // 16 位
    uint32_t dword = 0b1111'1111'1111'1111'0000'0000'0000'0000;  // 32 位

    std::cout << "uint8_t:  0b11111111 = " << (int)byte << std::endl;
    std::cout << "uint16_t: 0b1111111100000000 = " << word << std::endl;
    std::cout << "uint32_t: 0b11111111111111110000000000000000 = " << dword << std::endl;

    std::cout << "\n二进制字面量直观表示位模式" << std::endl;
}

// ============ 与其他进制对比 ============

void demonstrateRadixComparison() {
    printSeparator("进制对比");

    int value = 42;

    std::cout << "--- 同一个数的不同表示 ---" << std::endl << std::endl;

    std::cout << "十进制:   " << 42 << std::endl;
    std::cout << "八进制:   " << 052 << "  (0 前缀)" << std::endl;
    std::cout << "十六进制: " << 0x2A << "  (0x 前缀)" << std::endl;
    std::cout << "二进制:   " << 0b101010 << "  (0b 前缀)" << std::endl;

    std::cout << "\n--- 输出为不同进制 ---" << std::endl << std::endl;

    std::cout << "value = " << value << std::endl;
    std::cout << std::oct << "八进制: " << value << std::endl;
    std::cout << std::hex << "十六进制: " << value << std::endl;
    std::cout << "二进制: " << std::bitset<8>(value) << std::endl;
    std::cout << std::dec;  // 恢复十进制

    std::cout << "\nC++14 补全了进制字面量体系" << std::endl;
}

// ============ 位操作应用 ============

void demonstrateBitOperations() {
    printSeparator("位操作应用");

    std::cout << "--- 位掩码 ---" << std::endl << std::endl;

    constexpr uint8_t READ_MASK  = 0b0000'0001;
    constexpr uint8_t WRITE_MASK = 0b0000'0010;
    constexpr uint8_t EXEC_MASK  = 0b0000'0100;
    constexpr uint8_t ALL_MASK   = 0b0000'0111;

    std::cout << "READ_MASK  = 0b00000001" << std::endl;
    std::cout << "WRITE_MASK = 0b00000010" << std::endl;
    std::cout << "EXEC_MASK  = 0b00000100" << std::endl;
    std::cout << "ALL_MASK   = 0b00000111" << std::endl;

    uint8_t permissions = 0b0000'0000;

    std::cout << "\n初始权限: " << std::bitset<8>(permissions) << std::endl;

    permissions |= READ_MASK;
    std::cout << "添加读权限: " << std::bitset<8>(permissions) << std::endl;

    permissions |= WRITE_MASK;
    std::cout << "添加写权限: " << std::bitset<8>(permissions) << std::endl;

    permissions |= EXEC_MASK;
    std::cout << "添加执行权限: " << std::bitset<8>(permissions) << std::endl;

    permissions &= ~WRITE_MASK;
    std::cout << "移除写权限: " << std::bitset<8>(permissions) << std::endl;

    std::cout << "\n--- 位检查 ---" << std::endl << std::endl;

    std::cout << "有读权限? " << ((permissions & READ_MASK) ? "是" : "否") << std::endl;
    std::cout << "有写权限? " << ((permissions & WRITE_MASK) ? "是" : "否") << std::endl;
    std::cout << "有执行权限? " << ((permissions & EXEC_MASK) ? "是" : "否") << std::endl;

    std::cout << "\n二进制字面量让位掩码一目了然" << std::endl;
}

// ============ 标志位应用 ============

void demonstrateFlags() {
    printSeparator("标志位应用");

    std::cout << "--- 状态标志 ---" << std::endl << std::endl;

    enum class Status : uint8_t {
        IDLE    = 0b0000'0001,
        RUNNING = 0b0000'0010,
        PAUSED  = 0b0000'0100,
        ERROR   = 0b0000'1000,
        DONE    = 0b0001'0000
    };

    std::cout << "enum class Status:" << std::endl;
    std::cout << "  IDLE    = 0b00000001" << std::endl;
    std::cout << "  RUNNING = 0b00000010" << std::endl;
    std::cout << "  PAUSED  = 0b00000100" << std::endl;
    std::cout << "  ERROR   = 0b00001000" << std::endl;
    std::cout << "  DONE    = 0b00010000" << std::endl;

    uint8_t current_status = static_cast<uint8_t>(Status::RUNNING);

    std::cout << "\n当前状态: " << std::bitset<8>(current_status) << std::endl;

    std::cout << "\n--- 组合标志 ---" << std::endl << std::endl;

    uint8_t combined = 0b0000'0101;  // IDLE | PAUSED
    std::cout << "combined = 0b00000101 (IDLE | PAUSED)" << std::endl;
    std::cout << "二进制: " << std::bitset<8>(combined) << std::endl;

    std::cout << "\n清晰表达位模式" << std::endl;
}

// ============ RGB 颜色示例 ============

void demonstrateColorCoding() {
    printSeparator("RGB 颜色编码");

    std::cout << "--- 24 位颜色 ---" << std::endl << std::endl;

    // RGB: Red Green Blue (各 8 位)
    constexpr uint32_t RED   = 0b1111'1111'0000'0000'0000'0000;
    constexpr uint32_t GREEN = 0b0000'0000'1111'1111'0000'0000;
    constexpr uint32_t BLUE  = 0b0000'0000'0000'0000'1111'1111;
    constexpr uint32_t WHITE = 0b1111'1111'1111'1111'1111'1111;
    constexpr uint32_t BLACK = 0b0000'0000'0000'0000'0000'0000;

    std::cout << "RED   = 0b11111111'00000000'00000000" << std::endl;
    std::cout << "GREEN = 0b00000000'11111111'00000000" << std::endl;
    std::cout << "BLUE  = 0b00000000'00000000'11111111" << std::endl;
    std::cout << "WHITE = 0b11111111'11111111'11111111" << std::endl;

    std::cout << "\n--- 混合颜色 ---" << std::endl << std::endl;

    uint32_t yellow = 0b1111'1111'1111'1111'0000'0000;  // Red + Green
    uint32_t purple = 0b1111'1111'0000'0000'1111'1111;  // Red + Blue

    std::cout << "yellow = RED | GREEN = " << std::hex << std::showbase << yellow << std::endl;
    std::cout << "purple = RED | BLUE  = " << purple << std::endl;
    std::cout << std::dec << std::noshowbase;

    std::cout << "\n--- 提取分量 ---" << std::endl << std::endl;

    uint32_t color = 0b1010'1010'0110'0110'1100'1100;

    uint8_t r = (color >> 16) & 0xFF;
    uint8_t g = (color >> 8) & 0xFF;
    uint8_t b = color & 0xFF;

    std::cout << "颜色: " << std::bitset<24>(color) << std::endl;
    std::cout << "R: " << std::bitset<8>(r) << " (" << (int)r << ")" << std::endl;
    std::cout << "G: " << std::bitset<8>(g) << " (" << (int)g << ")" << std::endl;
    std::cout << "B: " << std::bitset<8>(b) << " (" << (int)b << ")" << std::endl;

    std::cout << "\n二进制表示让位字段清晰" << std::endl;
}

// ============ 网络字节序 ============

void demonstrateNetworkBytes() {
    printSeparator("网络协议");

    std::cout << "--- IP 地址 ---" << std::endl << std::endl;

    // 192.168.1.100
    uint32_t ip = (192 << 24) | (168 << 16) | (1 << 8) | 100;

    std::cout << "IP: 192.168.1.100" << std::endl;
    std::cout << "二进制: ";
    std::cout << std::bitset<8>(192) << ".";
    std::cout << std::bitset<8>(168) << ".";
    std::cout << std::bitset<8>(1) << ".";
    std::cout << std::bitset<8>(100) << std::endl;

    std::cout << "\n--- 子网掩码 ---" << std::endl << std::endl;

    uint32_t mask_24 = 0b1111'1111'1111'1111'1111'1111'0000'0000;  // /24
    uint32_t mask_16 = 0b1111'1111'1111'1111'0000'0000'0000'0000;  // /16

    std::cout << "/24 掩码: " << std::bitset<32>(mask_24) << std::endl;
    std::cout << "/16 掩码: " << std::bitset<32>(mask_16) << std::endl;

    std::cout << "\n二进制直观表示网络地址" << std::endl;
}

// ============ 可读性改善 ============

void demonstrateReadability() {
    printSeparator("可读性改善");

    std::cout << "--- 传统十六进制 vs 二进制 ---" << std::endl << std::endl;

    std::cout << "传统方式 (十六进制):" << std::endl;
    std::cout << "const uint8_t mask = 0x3C;  // 哪些位是 1?" << std::endl;

    std::cout << "\n新方式 (二进制):" << std::endl;
    std::cout << "const uint8_t mask = 0b0011'1100;  // 一目了然" << std::endl;

    std::cout << "\n--- 位字段定义 ---" << std::endl << std::endl;

    std::cout << "不清晰:" << std::endl;
    std::cout << "const uint16_t flags = 0x1E4;  // 什么含义?" << std::endl;

    std::cout << "\n清晰:" << std::endl;
    std::cout << "const uint16_t flags = 0b0000'0001'1110'0100;" << std::endl;
    std::cout << "                          ^^^^ ^^^^ ^^^^ ^^^^" << std::endl;
    std::cout << "                          可以标注每个字段" << std::endl;

    std::cout << "\n二进制字面量提高代码自文档化" << std::endl;
}

// ============ 实际应用 ============

// 串口控制寄存器常量
namespace SerialConfig {
    constexpr uint8_t DATA_8BIT = 0b0000'0011;
    constexpr uint8_t PARITY_EVEN = 0b0001'0000;
    constexpr uint8_t STOP_1BIT = 0b0000'0000;
    constexpr uint8_t STOP_2BIT = 0b0000'0100;
}

void demonstratePractical() {
    printSeparator("实际应用示例");

    std::cout << "--- 串口配置 ---" << std::endl << std::endl;

    uint8_t config = SerialConfig::DATA_8BIT |
                     SerialConfig::PARITY_EVEN |
                     SerialConfig::STOP_1BIT;

    std::cout << "串口配置: " << std::bitset<8>(config) << std::endl;
    std::cout << "8 数据位 + 偶校验 + 1 停止位" << std::endl;

    std::cout << "\n--- SPI 模式 ---" << std::endl << std::endl;

    constexpr uint8_t SPI_MODE_0 = 0b0000'0000;  // CPOL=0, CPHA=0
    constexpr uint8_t SPI_MODE_1 = 0b0000'0001;  // CPOL=0, CPHA=1
    constexpr uint8_t SPI_MODE_2 = 0b0000'0010;  // CPOL=1, CPHA=0
    constexpr uint8_t SPI_MODE_3 = 0b0000'0011;  // CPOL=1, CPHA=1

    std::cout << "SPI_MODE_0: " << std::bitset<8>(SPI_MODE_0) << std::endl;
    std::cout << "SPI_MODE_1: " << std::bitset<8>(SPI_MODE_1) << std::endl;
    std::cout << "SPI_MODE_2: " << std::bitset<8>(SPI_MODE_2) << std::endl;
    std::cout << "SPI_MODE_3: " << std::bitset<8>(SPI_MODE_3) << std::endl;

    std::cout << "\n嵌入式编程的好帮手" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 位掩码和标志定义" << std::endl;
    std::cout << "   清晰表达位模式" << std::endl;

    std::cout << "\n2. 硬件寄存器操作" << std::endl;
    std::cout << "   嵌入式开发" << std::endl;

    std::cout << "\n3. 网络协议实现" << std::endl;
    std::cout << "   位字段清晰" << std::endl;

    std::cout << "\n4. 使用数字分隔符" << std::endl;
    std::cout << "   0b0000'1111 更易读" << std::endl;

    std::cout << "\n5. 结合 constexpr" << std::endl;
    std::cout << "   编译期常量" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 避免过长的字面量" << std::endl;
    std::cout << "   超过 32 位考虑用常量" << std::endl;

    std::cout << "\n2. 注释说明含义" << std::endl;
    std::cout << "   虽然直观，但仍需文档" << std::endl;

    std::cout << "\n3. 与十六进制对比" << std::endl;
    std::cout << "   根据场景选择" << std::endl;

    std::cout << "\n4. 类型明确" << std::endl;
    std::cout << "   用 uint8_t/uint32_t 等" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 位操作和掩码" << std::endl;
    std::cout << "  • 嵌入式开发" << std::endl;
    std::cout << "  • 网络协议" << std::endl;
    std::cout << "  • 图形编程" << std::endl;
    std::cout << "  • 硬件控制" << std::endl;

    std::cout << "\n\n💡 避免使用:" << std::endl;
    std::cout << "  • 普通数值计算" << std::endl;
    std::cout << "  • 大数值表示" << std::endl;
    std::cout << "  • 非位操作场景" << std::endl;

    std::cout << "\n二进制字面量：位操作的利器！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 二进制字面量 - 0b 前缀 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicSyntax();
    demonstrateRadixComparison();
    demonstrateBitOperations();
    demonstrateFlags();
    demonstrateColorCoding();
    demonstrateNetworkBytes();
    demonstrateReadability();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 0b 或 0B 前缀表示二进制" << std::endl;
    std::cout << "2. 补全进制字面量体系" << std::endl;
    std::cout << "3. 提高位操作可读性" << std::endl;
    std::cout << "4. 适合位掩码和标志" << std::endl;
    std::cout << "5. 嵌入式开发友好" << std::endl;
    std::cout << "6. 结合数字分隔符" << std::endl;
    std::cout << "7. 编译期常量" << std::endl;
    std::cout << "8. 自文档化代码" << std::endl;
    std::cout << "\n二进制字面量：让位操作一目了然！" << std::endl;

    return 0;
}
