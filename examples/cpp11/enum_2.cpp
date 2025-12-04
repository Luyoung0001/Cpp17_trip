/**
 * 示例: cpp11_enum_2.cpp
 * 主题: 强类型枚举 - 指定底层类型
 *
 * 知识点:
 * - 默认底层类型
 * - 显式指定底层类型
 * - 不同整数类型 (char, short, int, long)
 * - 内存大小优化
 * - 跨平台考虑
 * - 与 C++03 对比
 * - 实际应用
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_enum_2
 */

#include <iostream>
#include <string>
#include <cstdint>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("底层类型基础");

    std::cout << "枚举的底层类型 (Underlying Type):" << std::endl;
    std::cout << "• 枚举值存储为整数类型" << std::endl;
    std::cout << "• C++11 允许显式指定类型" << std::endl;
    std::cout << "• 影响内存大小和范围" << std::endl;
    std::cout << "• 提高可移植性" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "// 默认底层类型（实现定义）" << std::endl;
    std::cout << "enum class Color {" << std::endl;
    std::cout << "    Red, Green, Blue" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n// 显式指定底层类型" << std::endl;
    std::cout << "enum class Color : unsigned char {" << std::endl;
    std::cout << "    Red, Green, Blue" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nC++03 枚举不能指定底层类型" << std::endl;
}

// ============ 默认底层类型 ============

enum class DefaultEnum {
    Value1,
    Value2,
    Value3
};

void demonstrateDefaultType() {
    printSeparator("默认底层类型");

    std::cout << "enum class 默认底层类型通常是 int" << std::endl << std::endl;

    std::cout << "enum class DefaultEnum {" << std::endl;
    std::cout << "    Value1, Value2, Value3" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 大小 ---" << std::endl << std::endl;

    std::cout << "sizeof(DefaultEnum) = " << sizeof(DefaultEnum) << " 字节" << std::endl;
    std::cout << "sizeof(int) = " << sizeof(int) << " 字节" << std::endl;

    std::cout << "\n默认情况下，enum class 底层类型实现定义" << std::endl;
    std::cout << "通常是 int，但不保证" << std::endl;

    std::cout << "\n--- 类型特征 ---" << std::endl << std::endl;

    using UnderlyingType = std::underlying_type<DefaultEnum>::type;
    std::cout << "std::underlying_type<DefaultEnum>::type 是 ";

    if (std::is_same<UnderlyingType, int>::value) {
        std::cout << "int" << std::endl;
    } else if (std::is_same<UnderlyingType, unsigned int>::value) {
        std::cout << "unsigned int" << std::endl;
    } else {
        std::cout << "其他类型" << std::endl;
    }
}

// ============ 显式指定类型 ============

enum class ByteEnum : unsigned char {
    Min = 0,
    Max = 255
};

enum class ShortEnum : short {
    NegativeValue = -100,
    Zero = 0,
    PositiveValue = 100
};

enum class LongEnum : long long {
    VeryLarge = 1000000000LL
};

void demonstrateExplicitTypes() {
    printSeparator("显式指定底层类型");

    std::cout << "--- 使用不同的底层类型 ---" << std::endl << std::endl;

    std::cout << "enum class ByteEnum : unsigned char {" << std::endl;
    std::cout << "    Min = 0, Max = 255" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "sizeof(ByteEnum) = " << sizeof(ByteEnum) << " 字节" << std::endl;

    std::cout << "\nenum class ShortEnum : short {" << std::endl;
    std::cout << "    NegativeValue = -100, Zero = 0, PositiveValue = 100" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "sizeof(ShortEnum) = " << sizeof(ShortEnum) << " 字节" << std::endl;

    std::cout << "\nenum class LongEnum : long long {" << std::endl;
    std::cout << "    VeryLarge = 1000000000LL" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "sizeof(LongEnum) = " << sizeof(LongEnum) << " 字节" << std::endl;

    std::cout << "\n可以根据需要选择合适的类型" << std::endl;
}

// ============ 内存优化 ============

// 默认 int (通常 4 字节)
enum class Status_Default {
    Idle,
    Running,
    Stopped
};

// 优化为 char (1 字节)
enum class Status_Optimized : unsigned char {
    Idle,
    Running,
    Stopped
};

struct ProcessInfo_Default {
    int id;
    Status_Default status;
    int priority;
};

struct ProcessInfo_Optimized {
    int id;
    Status_Optimized status;
    int priority;
};

void demonstrateMemoryOptimization() {
    printSeparator("内存优化");

    std::cout << "使用小类型节省内存" << std::endl << std::endl;

    std::cout << "--- 未优化 ---" << std::endl << std::endl;

    std::cout << "enum class Status {" << std::endl;
    std::cout << "    Idle, Running, Stopped" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "\nstruct ProcessInfo {" << std::endl;
    std::cout << "    int id;" << std::endl;
    std::cout << "    Status status;  // 可能 4 字节" << std::endl;
    std::cout << "    int priority;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nsizeof(ProcessInfo_Default) = "
              << sizeof(ProcessInfo_Default) << " 字节" << std::endl;

    std::cout << "\n--- 优化后 ---" << std::endl << std::endl;

    std::cout << "enum class Status : unsigned char {" << std::endl;
    std::cout << "    Idle, Running, Stopped" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "\nstruct ProcessInfo {" << std::endl;
    std::cout << "    int id;" << std::endl;
    std::cout << "    Status status;  // 1 字节" << std::endl;
    std::cout << "    int priority;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nsizeof(ProcessInfo_Optimized) = "
              << sizeof(ProcessInfo_Optimized) << " 字节" << std::endl;

    std::cout << "\n注意: 结构体填充可能影响实际大小" << std::endl;

    std::cout << "\n--- 数组优化 ---" << std::endl << std::endl;

    std::cout << "Status_Default arr1[1000];" << std::endl;
    std::cout << "大小: " << sizeof(Status_Default) * 1000 << " 字节" << std::endl;

    std::cout << "\nStatus_Optimized arr2[1000];" << std::endl;
    std::cout << "大小: " << sizeof(Status_Optimized) * 1000 << " 字节" << std::endl;

    std::cout << "\n大量枚举时，内存差异明显" << std::endl;
}

// ============ 固定大小类型 ============

enum class ErrorCode : std::uint8_t {
    Success = 0,
    NotFound = 1,
    PermissionDenied = 2,
    NetworkError = 3
};

enum class FileSize : std::uint64_t {
    KB = 1024,
    MB = 1024 * 1024,
    GB = 1024 * 1024 * 1024
};

void demonstrateFixedSizeTypes() {
    printSeparator("固定大小类型");

    std::cout << "使用 <cstdint> 的固定大小类型" << std::endl << std::endl;

    std::cout << "--- std::uint8_t ---" << std::endl << std::endl;

    std::cout << "enum class ErrorCode : std::uint8_t {" << std::endl;
    std::cout << "    Success = 0," << std::endl;
    std::cout << "    NotFound = 1," << std::endl;
    std::cout << "    PermissionDenied = 2" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nsizeof(ErrorCode) = " << sizeof(ErrorCode) << " 字节" << std::endl;

    std::cout << "\n--- std::uint64_t ---" << std::endl << std::endl;

    std::cout << "enum class FileSize : std::uint64_t {" << std::endl;
    std::cout << "    KB = 1024," << std::endl;
    std::cout << "    MB = 1024 * 1024," << std::endl;
    std::cout << "    GB = 1024 * 1024 * 1024" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nsizeof(FileSize) = " << sizeof(FileSize) << " 字节" << std::endl;

    std::cout << "\n--- 跨平台保证 ---" << std::endl << std::endl;

    std::cout << "std::uint8_t  - 保证 1 字节" << std::endl;
    std::cout << "std::uint16_t - 保证 2 字节" << std::endl;
    std::cout << "std::uint32_t - 保证 4 字节" << std::endl;
    std::cout << "std::uint64_t - 保证 8 字节" << std::endl;

    std::cout << "\n固定大小类型提高可移植性" << std::endl;
}

// ============ 有符号 vs 无符号 ============

enum class SignedEnum : int {
    Negative = -100,
    Zero = 0,
    Positive = 100
};

enum class UnsignedEnum : unsigned int {
    Min = 0,
    Max = 4294967295U
};

void demonstrateSignedness() {
    printSeparator("有符号 vs 无符号");

    std::cout << "--- 有符号类型 ---" << std::endl << std::endl;

    std::cout << "enum class SignedEnum : int {" << std::endl;
    std::cout << "    Negative = -100," << std::endl;
    std::cout << "    Zero = 0," << std::endl;
    std::cout << "    Positive = 100" << std::endl;
    std::cout << "};" << std::endl;

    SignedEnum s = SignedEnum::Negative;
    std::cout << "\nSignedEnum::Negative = "
              << static_cast<int>(s) << std::endl;

    std::cout << "\n--- 无符号类型 ---" << std::endl << std::endl;

    std::cout << "enum class UnsignedEnum : unsigned int {" << std::endl;
    std::cout << "    Min = 0," << std::endl;
    std::cout << "    Max = 4294967295U" << std::endl;
    std::cout << "};" << std::endl;

    UnsignedEnum u = UnsignedEnum::Max;
    std::cout << "\nUnsignedEnum::Max = "
              << static_cast<unsigned int>(u) << std::endl;

    std::cout << "\n--- 选择指南 ---" << std::endl << std::endl;

    std::cout << "有符号类型:" << std::endl;
    std::cout << "• 需要负值" << std::endl;
    std::cout << "• 算术运算" << std::endl;

    std::cout << "\n无符号类型:" << std::endl;
    std::cout << "• 只有非负值" << std::endl;
    std::cout << "• 位标志" << std::endl;
    std::cout << "• 更大的正数范围" << std::endl;
}

// ============ 位标志 ============

enum class FilePermission : unsigned int {
    None = 0,
    Read = 1 << 0,    // 1
    Write = 1 << 1,   // 2
    Execute = 1 << 2  // 4
};

// 位操作辅助函数
constexpr FilePermission operator|(FilePermission a, FilePermission b) {
    using T = std::underlying_type<FilePermission>::type;
    return static_cast<FilePermission>(static_cast<T>(a) | static_cast<T>(b));
}

constexpr FilePermission operator&(FilePermission a, FilePermission b) {
    using T = std::underlying_type<FilePermission>::type;
    return static_cast<FilePermission>(static_cast<T>(a) & static_cast<T>(b));
}

void demonstrateBitFlags() {
    printSeparator("位标志应用");

    std::cout << "使用无符号类型实现位标志" << std::endl << std::endl;

    std::cout << "enum class FilePermission : unsigned int {" << std::endl;
    std::cout << "    None = 0," << std::endl;
    std::cout << "    Read = 1 << 0,    // 1" << std::endl;
    std::cout << "    Write = 1 << 1,   // 2" << std::endl;
    std::cout << "    Execute = 1 << 2  // 4" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 组合权限 ---" << std::endl << std::endl;

    auto perm = FilePermission::Read | FilePermission::Write;

    std::cout << "auto perm = FilePermission::Read | FilePermission::Write;" << std::endl;
    std::cout << "值: " << static_cast<unsigned int>(perm) << std::endl;

    std::cout << "\n--- 检查权限 ---" << std::endl << std::endl;

    auto hasRead = (perm & FilePermission::Read) != FilePermission::None;
    auto hasExecute = (perm & FilePermission::Execute) != FilePermission::None;

    std::cout << "有读权限? " << std::boolalpha << hasRead << std::endl;
    std::cout << "有执行权限? " << hasExecute << std::endl;

    std::cout << "\n无符号类型适合位操作" << std::endl;
}

// ============ C++03 对比 ============

// C++03 风格（不能指定底层类型）
enum OldEnum {
    OldValue1,
    OldValue2
};

// C++11 enum class
enum class NewEnum : char {
    Value1,
    Value2
};

void demonstrateComparison() {
    printSeparator("与 C++03 对比");

    std::cout << "--- C++03 枚举 ---" << std::endl << std::endl;

    std::cout << "enum OldEnum {" << std::endl;
    std::cout << "    Value1, Value2" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "// 不能指定底层类型！" << std::endl;

    std::cout << "\nsizeof(OldEnum) = " << sizeof(OldEnum) << " 字节" << std::endl;
    std::cout << "底层类型: 实现定义，通常是 int" << std::endl;

    std::cout << "\n--- C++11 enum class ---" << std::endl << std::endl;

    std::cout << "enum class NewEnum : char {" << std::endl;
    std::cout << "    Value1, Value2" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "// ✅ 可以显式指定！" << std::endl;

    std::cout << "\nsizeof(NewEnum) = " << sizeof(NewEnum) << " 字节" << std::endl;
    std::cout << "底层类型: char (保证)" << std::endl;

    std::cout << "\nC++11 的改进:" << std::endl;
    std::cout << "• 显式控制大小" << std::endl;
    std::cout << "• 跨平台一致性" << std::endl;
    std::cout << "• 内存优化" << std::endl;
}

// ============ 实际应用：网络协议 ============

enum class ProtocolVersion : std::uint8_t {
    HTTP_1_0 = 10,
    HTTP_1_1 = 11,
    HTTP_2_0 = 20
};

enum class StatusCode : std::uint16_t {
    OK = 200,
    NotFound = 404,
    InternalError = 500
};

struct HttpHeader {
    ProtocolVersion version;
    StatusCode status;
    std::uint16_t content_length;
};

void demonstrateNetworkProtocol() {
    printSeparator("实际应用：网络协议");

    std::cout << "网络协议需要固定大小的字段" << std::endl << std::endl;

    std::cout << "enum class ProtocolVersion : std::uint8_t {" << std::endl;
    std::cout << "    HTTP_1_0 = 10," << std::endl;
    std::cout << "    HTTP_1_1 = 11," << std::endl;
    std::cout << "    HTTP_2_0 = 20" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nenum class StatusCode : std::uint16_t {" << std::endl;
    std::cout << "    OK = 200," << std::endl;
    std::cout << "    NotFound = 404," << std::endl;
    std::cout << "    InternalError = 500" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nstruct HttpHeader {" << std::endl;
    std::cout << "    ProtocolVersion version;  // 1 字节" << std::endl;
    std::cout << "    StatusCode status;        // 2 字节" << std::endl;
    std::cout << "    std::uint16_t length;     // 2 字节" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nsizeof(HttpHeader) = " << sizeof(HttpHeader) << " 字节" << std::endl;

    HttpHeader header{
        ProtocolVersion::HTTP_1_1,
        StatusCode::OK,
        1024
    };

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;
    std::cout << "版本: " << static_cast<int>(header.version) << std::endl;
    std::cout << "状态: " << static_cast<int>(header.status) << std::endl;
    std::cout << "长度: " << header.content_length << std::endl;

    std::cout << "\n固定大小确保协议兼容性" << std::endl;
}

// ============ 序列化 ============

enum class MessageType : std::uint8_t {
    Request = 1,
    Response = 2,
    Notification = 3
};

void demonstrateSerialization() {
    printSeparator("序列化应用");

    std::cout << "序列化需要明确的类型大小" << std::endl << std::endl;

    std::cout << "enum class MessageType : std::uint8_t {" << std::endl;
    std::cout << "    Request = 1," << std::endl;
    std::cout << "    Response = 2," << std::endl;
    std::cout << "    Notification = 3" << std::endl;
    std::cout << "};" << std::endl;

    MessageType type = MessageType::Request;

    std::cout << "\n--- 序列化 ---" << std::endl << std::endl;

    std::uint8_t buffer[1];
    buffer[0] = static_cast<std::uint8_t>(type);

    std::cout << "buffer[0] = static_cast<uint8_t>(type);" << std::endl;
    std::cout << "写入: " << static_cast<int>(buffer[0]) << std::endl;

    std::cout << "\n--- 反序列化 ---" << std::endl << std::endl;

    MessageType deserializedType = static_cast<MessageType>(buffer[0]);

    std::cout << "MessageType type = static_cast<MessageType>(buffer[0]);" << std::endl;
    std::cout << "读取: " << static_cast<int>(deserializedType) << std::endl;

    std::cout << "\n确定大小让序列化更可靠" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 显式指定底层类型" << std::endl;
    std::cout << "   enum class Status : unsigned char;" << std::endl;
    std::cout << "   提高可移植性" << std::endl;

    std::cout << "\n2. 使用 <cstdint> 固定大小类型" << std::endl;
    std::cout << "   enum class ErrorCode : std::uint8_t;" << std::endl;
    std::cout << "   跨平台保证" << std::endl;

    std::cout << "\n3. 小枚举用小类型" << std::endl;
    std::cout << "   值范围 0-255 → uint8_t" << std::endl;
    std::cout << "   值范围 0-65535 → uint16_t" << std::endl;

    std::cout << "\n4. 位标志用无符号类型" << std::endl;
    std::cout << "   enum class Flags : unsigned int;" << std::endl;

    std::cout << "\n5. 网络协议/序列化必须指定" << std::endl;
    std::cout << "   确保格式固定" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 确保值范围在类型内" << std::endl;
    std::cout << "   // enum class E : char { Big = 1000 };  // 溢出！" << std::endl;

    std::cout << "\n2. 有符号 vs 无符号" << std::endl;
    std::cout << "   • 需要负值 → 有符号" << std::endl;
    std::cout << "   • 只有非负值 → 无符号" << std::endl;

    std::cout << "\n3. 内存对齐" << std::endl;
    std::cout << "   结构体填充可能抵消优化" << std::endl;

    std::cout << "\n4. 转换规则" << std::endl;
    std::cout << "   需要显式转换为底层类型" << std::endl;
    std::cout << "   static_cast<uint8_t>(value)" << std::endl;

    std::cout << "\n5. std::underlying_type" << std::endl;
    std::cout << "   获取枚举的底层类型" << std::endl;

    std::cout << "\n\n💡 选择指南:" << std::endl;
    std::cout << "  • 小状态机 → uint8_t" << std::endl;
    std::cout << "  • 错误码 → uint16_t 或 int" << std::endl;
    std::cout << "  • 位标志 → unsigned int" << std::endl;
    std::cout << "  • 大范围 → int 或 long long" << std::endl;
    std::cout << "  • 网络/序列化 → 固定大小类型" << std::endl;

    std::cout << "\n显式指定底层类型：提高可移植性和内存效率！" << std::endl;
}

void demonstrateSummary() {
    printSeparator("总结对比");

    std::cout << "┌──────────────────┬─────────────┬─────────────┐" << std::endl;
    std::cout << "│    底层类型      │   大小      │   适用场景  │" << std::endl;
    std::cout << "├──────────────────┼─────────────┼─────────────┤" << std::endl;
    std::cout << "│ char/uint8_t     │   1 字节    │ 小枚举      │" << std::endl;
    std::cout << "│ short/uint16_t   │   2 字节    │ 中等枚举    │" << std::endl;
    std::cout << "│ int/uint32_t     │   4 字节    │ 默认选择    │" << std::endl;
    std::cout << "│ long long        │   8 字节    │ 大范围      │" << std::endl;
    std::cout << "│ unsigned         │   可变      │ 位标志      │" << std::endl;
    std::cout << "└──────────────────┴─────────────┴─────────────┘" << std::endl;

    std::cout << "\n推荐: 根据值范围选择最小合适的类型" << std::endl;
}

int main() {
    std::cout << "=== C++11: 强类型枚举 - 指定底层类型 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateDefaultType();
    demonstrateExplicitTypes();
    demonstrateMemoryOptimization();
    demonstrateFixedSizeTypes();
    demonstrateSignedness();
    demonstrateBitFlags();
    demonstrateComparison();
    demonstrateNetworkProtocol();
    demonstrateSerialization();
    demonstrateSummary();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. enum class 可以显式指定底层类型" << std::endl;
    std::cout << "2. 默认底层类型通常是 int" << std::endl;
    std::cout << "3. 使用小类型优化内存" << std::endl;
    std::cout << "4. 固定大小类型提高可移植性" << std::endl;
    std::cout << "5. 无符号类型适合位标志" << std::endl;
    std::cout << "6. 有符号类型支持负值" << std::endl;
    std::cout << "7. 网络协议必须指定类型" << std::endl;
    std::cout << "8. std::underlying_type 获取底层类型" << std::endl;
    std::cout << "\n指定底层类型：精确控制内存和范围！" << std::endl;

    return 0;
}
