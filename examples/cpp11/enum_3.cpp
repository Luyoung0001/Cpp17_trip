/**
 * 示例: cpp11_enum_3.cpp
 * 主题: 强类型枚举 - 前向声明
 *
 * 知识点:
 * - 枚举前向声明
 * - 指定底层类型的必要性
 * - 打破循环依赖
 * - 头文件组织
 * - 编译依赖优化
 * - 与 C++03 对比
 * - 实际应用
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_enum_3
 */

#include <iostream>
#include <string>
#include <cstdint>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("前向声明基础");

    std::cout << "枚举前向声明 (Forward Declaration):" << std::endl;
    std::cout << "• C++11 允许前向声明 enum class" << std::endl;
    std::cout << "• 必须指定底层类型" << std::endl;
    std::cout << "• 可以声明后再定义" << std::endl;
    std::cout << "• 减少编译依赖" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "// 前向声明（需指定底层类型）" << std::endl;
    std::cout << "enum class Status : int;" << std::endl;

    std::cout << "\n// 稍后定义" << std::endl;
    std::cout << "enum class Status : int {" << std::endl;
    std::cout << "    Ok, Error, Pending" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nC++03 枚举不能前向声明" << std::endl;
}

// ============ 前向声明示例 ============

// 前向声明
enum class ErrorCode : int;
enum class LogLevel : unsigned char;

// 可以在前向声明后使用指针和引用
void handleError(ErrorCode code);
void setLogLevel(LogLevel level);

// 稍后定义
enum class ErrorCode : int {
    Success = 0,
    NotFound = 1,
    PermissionDenied = 2,
    NetworkError = 3,
    UnknownError = -1
};

enum class LogLevel : unsigned char {
    Debug = 0,
    Info = 1,
    Warning = 2,
    Error = 3,
    Fatal = 4
};

// 函数实现
void handleError(ErrorCode code) {
    switch (code) {
        case ErrorCode::Success:
            std::cout << "  操作成功" << std::endl;
            break;
        case ErrorCode::NotFound:
            std::cout << "  错误: 未找到" << std::endl;
            break;
        case ErrorCode::PermissionDenied:
            std::cout << "  错误: 权限拒绝" << std::endl;
            break;
        default:
            std::cout << "  错误: 未知错误" << std::endl;
            break;
    }
}

void setLogLevel(LogLevel level) {
    std::cout << "  设置日志级别: " << static_cast<int>(level) << std::endl;
}

void demonstrateForwardDeclaration() {
    printSeparator("前向声明示例");

    std::cout << "--- 声明 ---" << std::endl << std::endl;

    std::cout << "// 前向声明（必须指定底层类型）" << std::endl;
    std::cout << "enum class ErrorCode : int;" << std::endl;
    std::cout << "enum class LogLevel : unsigned char;" << std::endl;

    std::cout << "\n// 可以声明使用该类型的函数" << std::endl;
    std::cout << "void handleError(ErrorCode code);" << std::endl;
    std::cout << "void setLogLevel(LogLevel level);" << std::endl;

    std::cout << "\n--- 稍后定义 ---" << std::endl << std::endl;

    std::cout << "enum class ErrorCode : int {" << std::endl;
    std::cout << "    Success = 0," << std::endl;
    std::cout << "    NotFound = 1," << std::endl;
    std::cout << "    PermissionDenied = 2" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    handleError(ErrorCode::Success);
    handleError(ErrorCode::NotFound);
    setLogLevel(LogLevel::Warning);

    std::cout << "\n前向声明允许先声明类型，后定义枚举值" << std::endl;
}

// ============ 为什么需要指定底层类型 ============

void demonstrateWhyUnderlyingType() {
    printSeparator("为什么需要指定底层类型");

    std::cout << "前向声明必须指定底层类型的原因:" << std::endl << std::endl;

    std::cout << "1. 编译器需要知道大小" << std::endl;
    std::cout << "   • 分配内存" << std::endl;
    std::cout << "   • 计算结构体偏移" << std::endl;
    std::cout << "   • 参数传递方式" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    std::cout << "// 如果不知道底层类型" << std::endl;
    std::cout << "enum class Status;  // 多大？不知道！" << std::endl;

    std::cout << "\nstruct Data {" << std::endl;
    std::cout << "    Status status;  // 编译器不知道分配多少字节" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n// 指定底层类型后" << std::endl;
    std::cout << "enum class Status : int;  // 4 字节" << std::endl;

    std::cout << "\nstruct Data {" << std::endl;
    std::cout << "    Status status;  // 编译器知道是 4 字节" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n编译器必须知道类型大小才能编译" << std::endl;
}

// ============ 打破循环依赖 ============

/*
 * 模拟两个模块之间的循环依赖问题
 *
 * 假设有两个头文件:
 * - logger.h: 日志系统，使用 ComponentType 枚举
 * - component.h: 组件系统，使用 LogLevel 枚举
 *
 * 使用前向声明可以打破依赖
 */

// 前向声明
enum class ComponentType : std::uint8_t;

// Logger 模块可以使用前向声明的 ComponentType
class Logger {
public:
    void log(ComponentType type, const std::string& msg);
};

// 稍后定义
enum class ComponentType : std::uint8_t {
    Network = 0,
    Database = 1,
    UI = 2
};

void Logger::log(ComponentType type, const std::string& msg) {
    std::cout << "  [" << static_cast<int>(type) << "] " << msg << std::endl;
}

void demonstrateBreakingCircularDependency() {
    printSeparator("打破循环依赖");

    std::cout << "循环依赖问题:" << std::endl << std::endl;

    std::cout << "// logger.h" << std::endl;
    std::cout << "#include \"component.h\"  // 需要 ComponentType" << std::endl;
    std::cout << "class Logger { ... };" << std::endl;

    std::cout << "\n// component.h" << std::endl;
    std::cout << "#include \"logger.h\"  // 需要 Logger" << std::endl;
    std::cout << "enum class ComponentType { ... };" << std::endl;

    std::cout << "\n问题: 循环包含！" << std::endl;

    std::cout << "\n--- 使用前向声明解决 ---" << std::endl << std::endl;

    std::cout << "// logger.h" << std::endl;
    std::cout << "enum class ComponentType : std::uint8_t;  // 前向声明" << std::endl;
    std::cout << "class Logger { ... };" << std::endl;

    std::cout << "\n// component.h" << std::endl;
    std::cout << "// 不需要包含 logger.h" << std::endl;
    std::cout << "enum class ComponentType : std::uint8_t { ... };" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    Logger logger;
    logger.log(ComponentType::Network, "连接建立");
    logger.log(ComponentType::Database, "查询完成");

    std::cout << "\n前向声明打破循环依赖" << std::endl;
}

// ============ 头文件组织 ============

void demonstrateHeaderOrganization() {
    printSeparator("头文件组织");

    std::cout << "推荐的头文件结构:" << std::endl << std::endl;

    std::cout << "--- types_fwd.h (前向声明) ---" << std::endl << std::endl;

    std::cout << "#ifndef TYPES_FWD_H" << std::endl;
    std::cout << "#define TYPES_FWD_H" << std::endl;
    std::cout << std::endl;
    std::cout << "// 所有枚举的前向声明" << std::endl;
    std::cout << "enum class ErrorCode : int;" << std::endl;
    std::cout << "enum class Status : unsigned char;" << std::endl;
    std::cout << "enum class Priority : int;" << std::endl;
    std::cout << std::endl;
    std::cout << "#endif" << std::endl;

    std::cout << "\n--- types.h (完整定义) ---" << std::endl << std::endl;

    std::cout << "#ifndef TYPES_H" << std::endl;
    std::cout << "#define TYPES_H" << std::endl;
    std::cout << std::endl;
    std::cout << "enum class ErrorCode : int {" << std::endl;
    std::cout << "    Success, NotFound, Error" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;
    std::cout << "enum class Status : unsigned char {" << std::endl;
    std::cout << "    Idle, Running, Stopped" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;
    std::cout << "#endif" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "// 只需要声明函数时" << std::endl;
    std::cout << "#include \"types_fwd.h\"" << std::endl;
    std::cout << "void process(ErrorCode code);" << std::endl;

    std::cout << "\n// 需要枚举值时" << std::endl;
    std::cout << "#include \"types.h\"" << std::endl;
    std::cout << "void process(ErrorCode code) {" << std::endl;
    std::cout << "    if (code == ErrorCode::Success) { ... }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n分离前向声明可减少编译依赖" << std::endl;
}

// ============ 编译时间优化 ============

void demonstrateCompilationOptimization() {
    printSeparator("编译时间优化");

    std::cout << "前向声明如何减少编译时间:" << std::endl << std::endl;

    std::cout << "--- 不使用前向声明 ---" << std::endl << std::endl;

    std::cout << "// handler.h" << std::endl;
    std::cout << "#include \"error_codes.h\"  // 完整的枚举定义" << std::endl;
    std::cout << "class Handler {" << std::endl;
    std::cout << "    void handle(ErrorCode code);" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n修改 error_codes.h 后:" << std::endl;
    std::cout << "• 所有包含 error_codes.h 的文件重新编译" << std::endl;
    std::cout << "• 可能级联影响大量文件" << std::endl;

    std::cout << "\n--- 使用前向声明 ---" << std::endl << std::endl;

    std::cout << "// handler.h" << std::endl;
    std::cout << "enum class ErrorCode : int;  // 前向声明" << std::endl;
    std::cout << "class Handler {" << std::endl;
    std::cout << "    void handle(ErrorCode code);" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n// handler.cpp" << std::endl;
    std::cout << "#include \"error_codes.h\"  // 只在源文件包含" << std::endl;

    std::cout << "\n修改 error_codes.h 后:" << std::endl;
    std::cout << "• 只有 handler.cpp 需要重新编译" << std::endl;
    std::cout << "• handler.h 的使用者不受影响" << std::endl;

    std::cout << "\n大型项目可显著减少编译时间" << std::endl;
}

// ============ C++03 对比 ============

// C++03: 不能前向声明
// enum OldEnum; // 错误！

// C++11: 带底层类型的传统枚举也可以前向声明
enum OldStyleWithType : int;  // C++11 允许

enum OldStyleWithType : int {
    OldValue1,
    OldValue2
};

void demonstrateCpp03Comparison() {
    printSeparator("与 C++03 对比");

    std::cout << "--- C++03 ---" << std::endl << std::endl;

    std::cout << "enum MyEnum {" << std::endl;
    std::cout << "    Value1, Value2" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n// enum MyEnum;  // ❌ 不能前向声明！" << std::endl;
    std::cout << "// 因为不知道底层类型" << std::endl;

    std::cout << "\n--- C++11 ---" << std::endl << std::endl;

    std::cout << "// enum class 必须指定底层类型才能前向声明" << std::endl;
    std::cout << "enum class MyEnum : int;  // ✅" << std::endl;

    std::cout << "\n// 传统 enum 也可以，如果指定底层类型" << std::endl;
    std::cout << "enum OldEnum : int;       // ✅ (C++11)" << std::endl;

    std::cout << "\n--- 使用传统 enum 前向声明 ---" << std::endl << std::endl;

    OldStyleWithType val = OldValue1;
    std::cout << "OldStyleWithType val = OldValue1;" << std::endl;
    std::cout << "值: " << val << std::endl;

    std::cout << "\nC++11 让传统 enum 也能前向声明" << std::endl;
}

// ============ 实际应用：模块化设计 ============

// 前向声明
enum class MessageType : std::uint16_t;
enum class Priority : std::uint8_t;

// 消息处理器接口
class MessageHandler {
public:
    virtual ~MessageHandler() = default;
    virtual void handle(MessageType type, Priority priority) = 0;
};

// 完整定义
enum class MessageType : std::uint16_t {
    Request = 1,
    Response = 2,
    Notification = 3,
    Error = 4
};

enum class Priority : std::uint8_t {
    Low = 0,
    Normal = 1,
    High = 2,
    Critical = 3
};

// 具体实现
class NetworkHandler : public MessageHandler {
public:
    void handle(MessageType type, Priority priority) override {
        std::cout << "  处理消息: type="
                  << static_cast<int>(type)
                  << ", priority="
                  << static_cast<int>(priority)
                  << std::endl;
    }
};

void demonstrateModularDesign() {
    printSeparator("实际应用：模块化设计");

    std::cout << "使用前向声明实现模块化" << std::endl << std::endl;

    std::cout << "// interface.h - 接口定义" << std::endl;
    std::cout << "enum class MessageType : std::uint16_t;" << std::endl;
    std::cout << "enum class Priority : std::uint8_t;" << std::endl;
    std::cout << std::endl;
    std::cout << "class MessageHandler {" << std::endl;
    std::cout << "    virtual void handle(MessageType, Priority) = 0;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n// types.h - 类型定义" << std::endl;
    std::cout << "enum class MessageType : std::uint16_t { ... };" << std::endl;
    std::cout << "enum class Priority : std::uint8_t { ... };" << std::endl;

    std::cout << "\n// handler.cpp - 实现" << std::endl;
    std::cout << "#include \"interface.h\"" << std::endl;
    std::cout << "#include \"types.h\"" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    NetworkHandler handler;
    handler.handle(MessageType::Request, Priority::High);
    handler.handle(MessageType::Error, Priority::Critical);

    std::cout << "\n模块间通过接口通信，减少耦合" << std::endl;
}

// ============ 前向声明的限制 ============

void demonstrateLimitations() {
    printSeparator("前向声明的限制");

    std::cout << "前向声明后可以:" << std::endl;
    std::cout << "✅ 声明指针和引用" << std::endl;
    std::cout << "✅ 声明函数参数和返回值" << std::endl;
    std::cout << "✅ 定义使用该类型的类成员" << std::endl;
    std::cout << "✅ 定义使用该类型的变量" << std::endl;

    std::cout << "\n前向声明后不能:" << std::endl;
    std::cout << "❌ 使用枚举值（如 Status::Ok）" << std::endl;
    std::cout << "❌ 进行 switch 匹配" << std::endl;
    std::cout << "❌ 使用枚举的具体值" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    std::cout << "enum class Status : int;  // 前向声明" << std::endl;

    std::cout << "\n// ✅ 可以" << std::endl;
    std::cout << "void process(Status s);       // 函数声明" << std::endl;
    std::cout << "Status getStatus();           // 返回值" << std::endl;
    std::cout << "Status* ptr;                  // 指针" << std::endl;
    std::cout << "Status& ref = someStatus;     // 引用" << std::endl;

    std::cout << "\n// ❌ 不能（需要完整定义）" << std::endl;
    std::cout << "// Status s = Status::Ok;     // 错误！" << std::endl;
    std::cout << "// switch (s) { case Status::Ok: ... }  // 错误！" << std::endl;

    std::cout << "\n需要使用枚举值时，必须包含完整定义" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 创建 *_fwd.h 文件" << std::endl;
    std::cout << "   types_fwd.h 包含所有前向声明" << std::endl;

    std::cout << "\n2. 头文件中优先使用前向声明" << std::endl;
    std::cout << "   减少编译依赖" << std::endl;

    std::cout << "\n3. 源文件中包含完整定义" << std::endl;
    std::cout << "   在 .cpp 文件中使用枚举值" << std::endl;

    std::cout << "\n4. 指定底层类型" << std::endl;
    std::cout << "   enum class Status : int;  // 而非默认类型" << std::endl;

    std::cout << "\n5. 打破循环依赖" << std::endl;
    std::cout << "   使用前向声明代替 #include" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 底层类型必须一致" << std::endl;
    std::cout << "   // enum class E : int;   // 声明" << std::endl;
    std::cout << "   // enum class E : char;  // 错误！类型不匹配" << std::endl;

    std::cout << "\n2. 前向声明不能使用枚举值" << std::endl;
    std::cout << "   需要值时必须包含完整定义" << std::endl;

    std::cout << "\n3. 默认值需要完整定义" << std::endl;
    std::cout << "   // void f(Status s = Status::Ok);  // 需要完整定义" << std::endl;

    std::cout << "\n4. 模板特化需要完整定义" << std::endl;
    std::cout << "   某些模板操作需要知道枚举值" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 大型项目减少编译时间" << std::endl;
    std::cout << "  • 打破模块间循环依赖" << std::endl;
    std::cout << "  • 接口与实现分离" << std::endl;
    std::cout << "  • 库的公共头文件" << std::endl;
    std::cout << "  • 减少头文件包含" << std::endl;

    std::cout << "\n枚举前向声明：减少编译依赖的利器！" << std::endl;
}

void demonstrateSummary() {
    printSeparator("总结对比");

    std::cout << "┌────────────────────┬─────────────┬─────────────┐" << std::endl;
    std::cout << "│      特性          │   C++03     │   C++11     │" << std::endl;
    std::cout << "├────────────────────┼─────────────┼─────────────┤" << std::endl;
    std::cout << "│ 前向声明           │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 指定底层类型       │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 打破循环依赖       │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 减少编译依赖       │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 传统枚举前向声明   │     ❌      │  ✅(需类型) │" << std::endl;
    std::cout << "└────────────────────┴─────────────┴─────────────┘" << std::endl;

    std::cout << "\n推荐: 大型项目中使用前向声明优化编译" << std::endl;
}

int main() {
    std::cout << "=== C++11: 强类型枚举 - 前向声明 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateForwardDeclaration();
    demonstrateWhyUnderlyingType();
    demonstrateBreakingCircularDependency();
    demonstrateHeaderOrganization();
    demonstrateCompilationOptimization();
    demonstrateCpp03Comparison();
    demonstrateModularDesign();
    demonstrateLimitations();
    demonstrateSummary();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. C++11 允许枚举前向声明" << std::endl;
    std::cout << "2. 前向声明必须指定底层类型" << std::endl;
    std::cout << "3. 可以打破循环依赖" << std::endl;
    std::cout << "4. 减少编译时间和依赖" << std::endl;
    std::cout << "5. 传统枚举也可以前向声明（需指定类型）" << std::endl;
    std::cout << "6. 使用枚举值需要完整定义" << std::endl;
    std::cout << "7. 推荐创建 *_fwd.h 文件" << std::endl;
    std::cout << "8. 底层类型声明和定义必须一致" << std::endl;
    std::cout << "\n枚举前向声明：模块化设计的好帮手！" << std::endl;

    return 0;
}
