/**
 * 示例: cpp14_literals_3.cpp
 * 主题: 实用案例 - 位掩码、配置、协议等
 *
 * 知识点:
 * - 位掩码设计
 * - 硬件寄存器配置
 * - 网络协议数据
 * - 文件格式解析
 * - 颜色和图形
 * - 嵌入式应用
 * - 配置常量
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_literals_3
 */

#include <iostream>
#include <iomanip>
#include <bitset>
#include <cstdint>
#include <vector>
#include <string>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// ============ 文件权限系统 ============

namespace FilePermissions {
    // UNIX 文件权限
    constexpr mode_t OWNER_READ    = 0b100'000'000;  // 0400
    constexpr mode_t OWNER_WRITE   = 0b010'000'000;  // 0200
    constexpr mode_t OWNER_EXEC    = 0b001'000'000;  // 0100

    constexpr mode_t GROUP_READ    = 0b000'100'000;  // 0040
    constexpr mode_t GROUP_WRITE   = 0b000'010'000;  // 0020
    constexpr mode_t GROUP_EXEC    = 0b000'001'000;  // 0010

    constexpr mode_t OTHERS_READ   = 0b000'000'100;  // 0004
    constexpr mode_t OTHERS_WRITE  = 0b000'000'010;  // 0002
    constexpr mode_t OTHERS_EXEC   = 0b000'000'001;  // 0001

    constexpr mode_t OWNER_RWX = OWNER_READ | OWNER_WRITE | OWNER_EXEC;
    constexpr mode_t GROUP_RX  = GROUP_READ | GROUP_EXEC;
    constexpr mode_t GROUP_R   = GROUP_READ;
    constexpr mode_t OTHERS_R  = OTHERS_READ;

    void printPermissions(mode_t mode) {
        std::cout << "权限位: " << std::bitset<9>(mode) << std::endl;
        std::cout << "Owner:  " << ((mode & OWNER_READ) ? "r" : "-")
                                << ((mode & OWNER_WRITE) ? "w" : "-")
                                << ((mode & OWNER_EXEC) ? "x" : "-") << std::endl;
        std::cout << "Group:  " << ((mode & GROUP_READ) ? "r" : "-")
                                << ((mode & GROUP_WRITE) ? "w" : "-")
                                << ((mode & GROUP_EXEC) ? "x" : "-") << std::endl;
        std::cout << "Others: " << ((mode & OTHERS_READ) ? "r" : "-")
                                << ((mode & OTHERS_WRITE) ? "w" : "-")
                                << ((mode & OTHERS_EXEC) ? "x" : "-") << std::endl;
    }
}

void demonstrateFilePermissions() {
    printSeparator("文件权限系统");

    using namespace FilePermissions;

    std::cout << "--- 常见权限模式 ---" << std::endl << std::endl;

    mode_t mode_755 = OWNER_RWX | GROUP_RX | OTHERS_R | OTHERS_EXEC;
    mode_t mode_644 = OWNER_READ | OWNER_WRITE | GROUP_R | OTHERS_R;
    mode_t mode_600 = OWNER_READ | OWNER_WRITE;

    std::cout << "chmod 755 (rwxr-xr-x):" << std::endl;
    printPermissions(mode_755);

    std::cout << "\nchmod 644 (rw-r--r--):" << std::endl;
    printPermissions(mode_644);

    std::cout << "\nchmod 600 (rw-------):" << std::endl;
    printPermissions(mode_600);

    std::cout << "\n二进制字面量清晰表达权限位" << std::endl;
}

// ============ IPv4 子网计算 ============

namespace Network {
    struct IPv4 {
        uint8_t octet[4];

        constexpr IPv4(uint8_t a, uint8_t b, uint8_t c, uint8_t d)
            : octet{a, b, c, d} {}

        void print() const {
            std::cout << (int)octet[0] << "."
                      << (int)octet[1] << "."
                      << (int)octet[2] << "."
                      << (int)octet[3];
        }

        void printBinary() const {
            for (int i = 0; i < 4; ++i) {
                std::cout << std::bitset<8>(octet[i]);
                if (i < 3) std::cout << ".";
            }
        }
    };

    // 常见子网掩码
    constexpr IPv4 MASK_8  {255, 0, 0, 0};      // /8  = 0b11111111'00000000'00000000'00000000
    constexpr IPv4 MASK_16 {255, 255, 0, 0};    // /16 = 0b11111111'11111111'00000000'00000000
    constexpr IPv4 MASK_24 {255, 255, 255, 0};  // /24 = 0b11111111'11111111'11111111'00000000

    IPv4 applyMask(const IPv4& ip, const IPv4& mask) {
        return IPv4(
            ip.octet[0] & mask.octet[0],
            ip.octet[1] & mask.octet[1],
            ip.octet[2] & mask.octet[2],
            ip.octet[3] & mask.octet[3]
        );
    }
}

void demonstrateNetworkAddress() {
    printSeparator("IPv4 子网计算");

    using namespace Network;

    std::cout << "--- IP 地址与子网掩码 ---" << std::endl << std::endl;

    IPv4 ip(192, 168, 100, 50);

    std::cout << "IP 地址: ";
    ip.print();
    std::cout << std::endl;

    std::cout << "二进制:  ";
    ip.printBinary();
    std::cout << std::endl;

    std::cout << "\n--- /24 子网 ---" << std::endl << std::endl;

    std::cout << "子网掩码: ";
    MASK_24.print();
    std::cout << std::endl;

    std::cout << "二进制:    ";
    MASK_24.printBinary();
    std::cout << std::endl;

    IPv4 network = applyMask(ip, MASK_24);
    std::cout << "\n网络地址: ";
    network.print();
    std::cout << std::endl;

    std::cout << "二进制:  ";
    network.printBinary();
    std::cout << std::endl;

    std::cout << "\n位操作清晰可见" << std::endl;
}

// ============ SPI 总线配置 ============

namespace SPI {
    // SPI 模式配置
    enum class Mode : uint8_t {
        MODE_0 = 0b0000'0000,  // CPOL=0, CPHA=0
        MODE_1 = 0b0000'0001,  // CPOL=0, CPHA=1
        MODE_2 = 0b0000'0010,  // CPOL=1, CPHA=0
        MODE_3 = 0b0000'0011   // CPOL=1, CPHA=1
    };

    // 时钟分频
    enum class ClockDiv : uint8_t {
        DIV_2   = 0b0000'0000,
        DIV_4   = 0b0001'0000,
        DIV_8   = 0b0010'0000,
        DIV_16  = 0b0011'0000,
        DIV_32  = 0b0100'0000,
        DIV_64  = 0b0101'0000,
        DIV_128 = 0b0110'0000
    };

    // 其他配置
    constexpr uint8_t MASTER_MODE = 0b0000'1000;
    constexpr uint8_t LSB_FIRST   = 0b0000'0100;
    constexpr uint8_t MSB_FIRST   = 0b0000'0000;

    struct Config {
        uint8_t control_reg;

        Config() : control_reg(0) {}

        void setMode(Mode m) {
            control_reg = (control_reg & 0b1111'1100) | static_cast<uint8_t>(m);
        }

        void setClockDiv(ClockDiv div) {
            control_reg = (control_reg & 0b1000'1111) | static_cast<uint8_t>(div);
        }

        void setMaster() {
            control_reg |= MASTER_MODE;
        }

        void setMSBFirst() {
            control_reg &= ~LSB_FIRST;
        }

        void print() const {
            std::cout << "控制寄存器: " << std::bitset<8>(control_reg) << std::endl;
            std::cout << "模式: " << (control_reg & 0b11) << std::endl;
            std::cout << "主从: " << ((control_reg & MASTER_MODE) ? "主" : "从") << std::endl;
            std::cout << "字节序: " << ((control_reg & LSB_FIRST) ? "LSB" : "MSB") << std::endl;
        }
    };
}

void demonstrateSPIConfig() {
    printSeparator("SPI 总线配置");

    using namespace SPI;

    std::cout << "--- SPI 配置示例 ---" << std::endl << std::endl;

    Config spi;
    spi.setMode(Mode::MODE_0);
    spi.setClockDiv(ClockDiv::DIV_16);
    spi.setMaster();
    spi.setMSBFirst();

    std::cout << "配置: MODE_0, DIV_16, 主模式, MSB优先" << std::endl;
    spi.print();

    std::cout << "\n--- 模式表 ---" << std::endl << std::endl;

    std::cout << "MODE_0: " << std::bitset<8>(static_cast<uint8_t>(Mode::MODE_0)) << " (CPOL=0, CPHA=0)" << std::endl;
    std::cout << "MODE_1: " << std::bitset<8>(static_cast<uint8_t>(Mode::MODE_1)) << " (CPOL=0, CPHA=1)" << std::endl;
    std::cout << "MODE_2: " << std::bitset<8>(static_cast<uint8_t>(Mode::MODE_2)) << " (CPOL=1, CPHA=0)" << std::endl;
    std::cout << "MODE_3: " << std::bitset<8>(static_cast<uint8_t>(Mode::MODE_3)) << " (CPOL=1, CPHA=1)" << std::endl;

    std::cout << "\n嵌入式寄存器配置清晰" << std::endl;
}

// ============ 图像格式 (BMP) ============

namespace BMP {
    // BMP 文件头魔数
    constexpr uint16_t MAGIC = 0x4D42;  // "BM"

    // 压缩类型
    constexpr uint32_t BI_RGB  = 0;
    constexpr uint32_t BI_RLE8 = 1;
    constexpr uint32_t BI_RLE4 = 2;

    // 像素格式 (每像素位数)
    constexpr uint16_t BPP_1   = 1;
    constexpr uint16_t BPP_4   = 4;
    constexpr uint16_t BPP_8   = 8;
    constexpr uint16_t BPP_16  = 16;
    constexpr uint16_t BPP_24  = 24;
    constexpr uint16_t BPP_32  = 32;

    struct FileHeader {
        uint16_t type;        // 文件类型
        uint32_t size;        // 文件大小
        uint16_t reserved1;
        uint16_t reserved2;
        uint32_t offset;      // 像素数据偏移

        FileHeader(uint32_t fileSize, uint32_t dataOffset)
            : type(MAGIC)
            , size(fileSize)
            , reserved1(0)
            , reserved2(0)
            , offset(dataOffset) {}
    };

    struct InfoHeader {
        uint32_t size;           // 头大小
        int32_t  width;          // 图像宽度
        int32_t  height;         // 图像高度
        uint16_t planes;         // 色彩平面数
        uint16_t bit_count;      // 每像素位数
        uint32_t compression;    // 压缩类型
        uint32_t size_image;     // 图像大小
        int32_t  x_pixels_per_m; // 水平分辨率
        int32_t  y_pixels_per_m; // 垂直分辨率
        uint32_t clr_used;       // 使用的颜色数
        uint32_t clr_important;  // 重要颜色数

        InfoHeader(int32_t w, int32_t h, uint16_t bpp)
            : size(40)
            , width(w)
            , height(h)
            , planes(1)
            , bit_count(bpp)
            , compression(BI_RGB)
            , size_image(0)
            , x_pixels_per_m(0)
            , y_pixels_per_m(0)
            , clr_used(0)
            , clr_important(0) {}
    };
}

void demonstrateBMPFormat() {
    printSeparator("BMP 图像格式");

    using namespace BMP;

    std::cout << "--- BMP 文件头 ---" << std::endl << std::endl;

    uint32_t imageSize = 1'920 * 1'080 * 3;  // 1920x1080 24bpp
    uint32_t fileSize = 54 + imageSize;       // 头 + 数据

    FileHeader fh(fileSize, 54);

    std::cout << "魔数: 0x" << std::hex << std::setw(4) << std::setfill('0')
              << fh.type << std::dec << " (\"BM\")" << std::endl;
    std::cout << "文件大小: " << fh.size << " 字节" << std::endl;
    std::cout << "数据偏移: " << fh.offset << " 字节" << std::endl;

    std::cout << "\n--- 信息头 ---" << std::endl << std::endl;

    InfoHeader ih(1'920, 1'080, BPP_24);

    std::cout << "宽度: " << ih.width << " 像素" << std::endl;
    std::cout << "高度: " << ih.height << " 像素" << std::endl;
    std::cout << "位深: " << ih.bit_count << " bpp" << std::endl;
    std::cout << "压缩: " << (ih.compression == BI_RGB ? "无压缩" : "压缩") << std::endl;

    std::cout << "\n--- 支持的位深 ---" << std::endl << std::endl;

    std::cout << "1 bpp:  单色" << std::endl;
    std::cout << "4 bpp:  16 色" << std::endl;
    std::cout << "8 bpp:  256 色" << std::endl;
    std::cout << "16 bpp: 高彩色 (65'536 色)" << std::endl;
    std::cout << "24 bpp: 真彩色 (16'777'216 色)" << std::endl;
    std::cout << "32 bpp: 真彩色 + Alpha" << std::endl;

    std::cout << "\n文件格式常量清晰定义" << std::endl;
}

// ============ UTF-8 字节序列 ============

void demonstrateUTF8() {
    printSeparator("UTF-8 编码");

    std::cout << "--- UTF-8 字节结构 ---" << std::endl << std::endl;

    // 1 字节: 0xxxxxxx
    constexpr uint8_t utf8_1byte_mask = 0b1000'0000;
    constexpr uint8_t utf8_1byte_patt = 0b0000'0000;

    // 2 字节: 110xxxxx 10xxxxxx
    constexpr uint8_t utf8_2byte_mask = 0b1110'0000;
    constexpr uint8_t utf8_2byte_patt = 0b1100'0000;

    // 3 字节: 1110xxxx 10xxxxxx 10xxxxxx
    constexpr uint8_t utf8_3byte_mask = 0b1111'0000;
    constexpr uint8_t utf8_3byte_patt = 0b1110'0000;

    // 4 字节: 11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
    constexpr uint8_t utf8_4byte_mask = 0b1111'1000;
    constexpr uint8_t utf8_4byte_patt = 0b1111'0000;

    // 后续字节: 10xxxxxx
    constexpr uint8_t utf8_cont_mask  = 0b1100'0000;
    constexpr uint8_t utf8_cont_patt  = 0b1000'0000;

    std::cout << "1 字节模式: " << std::bitset<8>(utf8_1byte_patt) << " (ASCII)" << std::endl;
    std::cout << "2 字节首字节: " << std::bitset<8>(utf8_2byte_patt) << std::endl;
    std::cout << "3 字节首字节: " << std::bitset<8>(utf8_3byte_patt) << std::endl;
    std::cout << "4 字节首字节: " << std::bitset<8>(utf8_4byte_patt) << std::endl;
    std::cout << "后续字节: " << std::bitset<8>(utf8_cont_patt) << std::endl;

    std::cout << "\n--- 示例：汉字 \"你\" (U+4F60) ---" << std::endl << std::endl;

    // "你" = U+4F60 = 0100 1111 0110 0000
    // UTF-8: 11100100 10111101 10100000 = E4 BD A0
    uint8_t ni_bytes[] = {0b1110'0100, 0b1011'1101, 0b1010'0000};

    std::cout << "Unicode: U+4F60" << std::endl;
    std::cout << "UTF-8 字节:" << std::endl;
    std::cout << "  " << std::bitset<8>(ni_bytes[0]) << " (E4)" << std::endl;
    std::cout << "  " << std::bitset<8>(ni_bytes[1]) << " (BD)" << std::endl;
    std::cout << "  " << std::bitset<8>(ni_bytes[2]) << " (A0)" << std::endl;

    std::cout << "\n二进制清楚展示编码结构" << std::endl;
}

// ============ 配置常量 ============

namespace Config {
    // 缓冲区大小
    constexpr size_t SMALL_BUFFER  = 4'096;         // 4 KB
    constexpr size_t MEDIUM_BUFFER = 64'536;        // 64 KB
    constexpr size_t LARGE_BUFFER  = 1'048'576;     // 1 MB

    // 超时时间 (毫秒)
    constexpr int CONNECT_TIMEOUT = 5'000;          // 5 秒
    constexpr int READ_TIMEOUT    = 30'000;         // 30 秒
    constexpr int WRITE_TIMEOUT   = 10'000;         // 10 秒

    // 限制
    constexpr size_t MAX_CONNECTIONS = 10'000;
    constexpr size_t MAX_FILE_SIZE   = 100'000'000;  // 100 MB
    constexpr int    MAX_RETRIES     = 3;

    // 位率 (bps)
    constexpr int BAUD_9600   = 9'600;
    constexpr int BAUD_115200 = 115'200;
    constexpr int BAUD_1M     = 1'000'000;
}

void demonstrateConfig() {
    printSeparator("配置常量");

    using namespace Config;

    std::cout << "--- 缓冲区大小 ---" << std::endl << std::endl;

    std::cout << "SMALL_BUFFER  = " << SMALL_BUFFER << " 字节 (4 KB)" << std::endl;
    std::cout << "MEDIUM_BUFFER = " << MEDIUM_BUFFER << " 字节 (64 KB)" << std::endl;
    std::cout << "LARGE_BUFFER  = " << LARGE_BUFFER << " 字节 (1 MB)" << std::endl;

    std::cout << "\n--- 超时时间 ---" << std::endl << std::endl;

    std::cout << "CONNECT_TIMEOUT = " << CONNECT_TIMEOUT << " ms (5 秒)" << std::endl;
    std::cout << "READ_TIMEOUT    = " << READ_TIMEOUT << " ms (30 秒)" << std::endl;
    std::cout << "WRITE_TIMEOUT   = " << WRITE_TIMEOUT << " ms (10 秒)" << std::endl;

    std::cout << "\n--- 系统限制 ---" << std::endl << std::endl;

    std::cout << "MAX_CONNECTIONS = " << MAX_CONNECTIONS << std::endl;
    std::cout << "MAX_FILE_SIZE   = " << MAX_FILE_SIZE << " 字节 (100 MB)" << std::endl;
    std::cout << "MAX_RETRIES     = " << MAX_RETRIES << std::endl;

    std::cout << "\n--- 波特率 ---" << std::endl << std::endl;

    std::cout << "BAUD_9600   = " << BAUD_9600 << " bps" << std::endl;
    std::cout << "BAUD_115200 = " << BAUD_115200 << " bps" << std::endl;
    std::cout << "BAUD_1M     = " << BAUD_1M << " bps" << std::endl;

    std::cout << "\n配置常量一目了然" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践总结");

    std::cout << "✅ 二进制字面量最佳用途:" << std::endl << std::endl;
    std::cout << "1. 位掩码和标志定义" << std::endl;
    std::cout << "2. 硬件寄存器配置" << std::endl;
    std::cout << "3. 网络协议字段" << std::endl;
    std::cout << "4. 文件格式常量" << std::endl;
    std::cout << "5. 字符编码结构" << std::endl;

    std::cout << "\n\n✅ 数字分隔符最佳用途:" << std::endl << std::endl;
    std::cout << "1. 大数值常量" << std::endl;
    std::cout << "2. 字节大小定义" << std::endl;
    std::cout << "3. 时间相关常量" << std::endl;
    std::cout << "4. 配置参数" << std::endl;
    std::cout << "5. 与二进制结合" << std::endl;

    std::cout << "\n\n💡 组合使用效果最佳:" << std::endl << std::endl;
    std::cout << "constexpr uint32_t MASK = 0b1111'1111'0000'0000'1010'1010'0101'0101;" << std::endl;
    std::cout << "constexpr size_t SIZE   = 1'048'576;  // 1 MB" << std::endl;
    std::cout << "constexpr int TIMEOUT   = 30'000;      // 30 秒" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;
    std::cout << "1. 配合注释说明含义" << std::endl;
    std::cout << "2. 统一命名规范" << std::endl;
    std::cout << "3. 使用 constexpr" << std::endl;
    std::cout << "4. 类型明确 (uint8_t, size_t 等)" << std::endl;

    std::cout << "\nC++14 字面量特性：让代码自文档化！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 实用案例综合 ===" << std::endl;

    demonstrateFilePermissions();
    demonstrateNetworkAddress();
    demonstrateSPIConfig();
    demonstrateBMPFormat();
    demonstrateUTF8();
    demonstrateConfig();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 二进制字面量适合位操作" << std::endl;
    std::cout << "2. 数字分隔符提高可读性" << std::endl;
    std::cout << "3. 组合使用效果更佳" << std::endl;
    std::cout << "4. 嵌入式和系统编程利器" << std::endl;
    std::cout << "5. 网络协议清晰表达" << std::endl;
    std::cout << "6. 文件格式定义明确" << std::endl;
    std::cout << "7. 配置常量自文档化" << std::endl;
    std::cout << "8. 代码可维护性提升" << std::endl;
    std::cout << "\nC++14 字面量：实用性与可读性兼得！" << std::endl;

    return 0;
}
