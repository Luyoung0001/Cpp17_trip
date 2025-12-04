/**
 * 示例: cpp11_enum_1.cpp
 * 主题: 强类型枚举 enum class
 *
 * 知识点:
 * - enum class 语法和用法
 * - 与传统 enum 的区别
 * - 类型安全性
 * - 指定底层类型
 * - 前向声明
 * - 作用域控制
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_enum_1
 */

#include <iostream>
#include <string>
#include <cstdint>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// 传统枚举
enum OldColor { RED, GREEN, BLUE };
enum OldFruit { APPLE, ORANGE };  // 注意：不能有 RED，会冲突

// 强类型枚举
enum class Color { Red, Green, Blue };
enum class Fruit { Apple, Orange, Red };  // 可以有 Red，不冲突

void demonstrateBasics() {
    printSeparator("enum class 基础");

    std::cout << "enum class: 强类型枚举（C++11）" << std::endl;
    std::cout << "• 有作用域限定" << std::endl;
    std::cout << "• 不会隐式转换为整数" << std::endl;
    std::cout << "• 不会污染命名空间" << std::endl;

    std::cout << "\n--- 传统 enum 的问题 ---" << std::endl << std::endl;

    std::cout << "enum OldColor { RED, GREEN, BLUE };" << std::endl;
    std::cout << "enum OldFruit { APPLE, ORANGE };  // 不能有 RED！" << std::endl << std::endl;

    OldColor oldColor = RED;  // 不需要作用域
    int num = oldColor;       // 隐式转换为 int

    std::cout << "OldColor oldColor = RED;  // 无需作用域" << std::endl;
    std::cout << "int num = oldColor;       // 隐式转换为 int = " << num << std::endl;

    // if (oldColor == APPLE) { }  // 可以编译！类型不安全

    std::cout << "\n问题：" << std::endl;
    std::cout << "• 枚举值泄漏到外层作用域" << std::endl;
    std::cout << "• 不同枚举的值可能冲突" << std::endl;
    std::cout << "• 可以和整数或其他枚举比较" << std::endl;

    std::cout << "\n--- enum class 解决方案 ---" << std::endl << std::endl;

    std::cout << "enum class Color { Red, Green, Blue };" << std::endl;
    std::cout << "enum class Fruit { Apple, Orange, Red };  // 可以有 Red！" << std::endl << std::endl;

    Color color = Color::Red;   // 必须使用作用域
    Fruit fruit = Fruit::Red;   // 与 Color::Red 不冲突
    // int n = color;           // 错误！不能隐式转换

    std::cout << "Color color = Color::Red;  // 必须使用作用域" << std::endl;
    std::cout << "Fruit fruit = Fruit::Red;  // 不冲突" << std::endl;
    std::cout << "// int n = color;          // ❌ 不能隐式转换" << std::endl;

    std::cout << "\n⭐ enum class 更类型安全" << std::endl;
}

void demonstrateTypeSafety() {
    printSeparator("类型安全性");

    std::cout << "enum class 禁止隐式类型转换：" << std::endl << std::endl;

    enum class Status { OK, Error, Pending };
    enum class Priority { Low, Medium, High };

    Status status = Status::OK;
    Priority priority = Priority::High;

    std::cout << "enum class Status { OK, Error, Pending };" << std::endl;
    std::cout << "enum class Priority { Low, Medium, High };" << std::endl << std::endl;

    // 以下代码都会编译错误：
    // if (status == priority) { }      // 不能比较不同枚举
    // if (status == 0) { }             // 不能与整数比较
    // int n = status;                  // 不能隐式转换
    // Status s = 1;                    // 不能从整数转换

    std::cout << "❌ 编译错误的代码：" << std::endl;
    std::cout << "// if (status == priority) { }  // 不同枚举不能比较" << std::endl;
    std::cout << "// if (status == 0) { }         // 不能与整数比较" << std::endl;
    std::cout << "// int n = status;              // 不能隐式转换" << std::endl;
    std::cout << "// Status s = 1;                // 不能从整数转换" << std::endl;

    std::cout << "\n✅ 需要显式转换：" << std::endl;

    int statusInt = static_cast<int>(status);
    std::cout << "int statusInt = static_cast<int>(status);  // = " << statusInt << std::endl;

    Status fromInt = static_cast<Status>(2);
    std::cout << "Status fromInt = static_cast<Status>(2);   // = Pending" << std::endl;

    // 同类型枚举可以比较
    if (status == Status::OK) {
        std::cout << "\n同类型枚举可以比较: status == Status::OK" << std::endl;
    }

    std::cout << "\n⭐ 显式转换让意图更清晰" << std::endl;
}

void demonstrateUnderlyingType() {
    printSeparator("指定底层类型");

    std::cout << "可以指定枚举的底层整数类型：" << std::endl << std::endl;

    // 默认是 int
    enum class DefaultEnum { A, B, C };

    // 指定底层类型
    enum class SmallEnum : uint8_t { X, Y, Z };
    enum class LargeEnum : uint64_t { Big = 1000000000000ULL };
    enum class SignedEnum : int8_t { Negative = -1, Zero = 0, Positive = 1 };

    std::cout << "enum class DefaultEnum { A, B, C };              // 默认 int" << std::endl;
    std::cout << "enum class SmallEnum : uint8_t { X, Y, Z };      // 1 字节" << std::endl;
    std::cout << "enum class LargeEnum : uint64_t { Big = ... };   // 8 字节" << std::endl;
    std::cout << "enum class SignedEnum : int8_t { ... };          // 有符号" << std::endl;

    std::cout << "\n大小比较：" << std::endl;
    std::cout << "sizeof(DefaultEnum) = " << sizeof(DefaultEnum) << " 字节" << std::endl;
    std::cout << "sizeof(SmallEnum)   = " << sizeof(SmallEnum) << " 字节" << std::endl;
    std::cout << "sizeof(LargeEnum)   = " << sizeof(LargeEnum) << " 字节" << std::endl;

    std::cout << "\n使用场景：" << std::endl;
    std::cout << "• 节省内存（使用小类型）" << std::endl;
    std::cout << "• 与外部系统匹配（如协议）" << std::endl;
    std::cout << "• 需要特定范围的值" << std::endl;

    // 传统枚举也可以指定底层类型（C++11）
    enum OldWithType : uint16_t { Val1 = 100, Val2 = 200 };

    std::cout << "\n传统枚举也可以指定底层类型：" << std::endl;
    std::cout << "enum OldWithType : uint16_t { Val1, Val2 };" << std::endl;

    std::cout << "\n⭐ 指定底层类型可以控制大小和范围" << std::endl;
}

// 前向声明（需要指定底层类型）
enum class ForwardDeclared : int;

void useForwardDeclared(ForwardDeclared value);

enum class ForwardDeclared : int { First, Second, Third };

void useForwardDeclared(ForwardDeclared value) {
    std::cout << "  ForwardDeclared value = " << static_cast<int>(value) << std::endl;
}

void demonstrateForwardDeclaration() {
    printSeparator("前向声明");

    std::cout << "enum class 可以前向声明：" << std::endl << std::endl;

    std::cout << "// 前向声明（必须指定底层类型）" << std::endl;
    std::cout << "enum class ForwardDeclared : int;" << std::endl;
    std::cout << std::endl;
    std::cout << "// 使用前向声明" << std::endl;
    std::cout << "void useForwardDeclared(ForwardDeclared value);" << std::endl;
    std::cout << std::endl;
    std::cout << "// 完整定义" << std::endl;
    std::cout << "enum class ForwardDeclared : int { First, Second, Third };" << std::endl;

    std::cout << "\n调用：" << std::endl;
    useForwardDeclared(ForwardDeclared::Second);

    std::cout << "\n优势：" << std::endl;
    std::cout << "• 减少编译依赖" << std::endl;
    std::cout << "• 隐藏实现细节" << std::endl;
    std::cout << "• 加快编译速度" << std::endl;

    std::cout << "\n⭐ 前向声明需要指定底层类型" << std::endl;
}

enum class HttpStatus : uint16_t {
    OK = 200,
    Created = 201,
    BadRequest = 400,
    Unauthorized = 401,
    NotFound = 404,
    InternalError = 500
};

std::string httpStatusToString(HttpStatus status) {
    switch (status) {
        case HttpStatus::OK: return "200 OK";
        case HttpStatus::Created: return "201 Created";
        case HttpStatus::BadRequest: return "400 Bad Request";
        case HttpStatus::Unauthorized: return "401 Unauthorized";
        case HttpStatus::NotFound: return "404 Not Found";
        case HttpStatus::InternalError: return "500 Internal Server Error";
        default: return "Unknown";
    }
}

void demonstratePracticalExample() {
    printSeparator("实际应用示例");

    std::cout << "场景：HTTP 状态码" << std::endl << std::endl;

    std::cout << "enum class HttpStatus : uint16_t {" << std::endl;
    std::cout << "    OK = 200," << std::endl;
    std::cout << "    Created = 201," << std::endl;
    std::cout << "    BadRequest = 400," << std::endl;
    std::cout << "    Unauthorized = 401," << std::endl;
    std::cout << "    NotFound = 404," << std::endl;
    std::cout << "    InternalError = 500" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n使用：" << std::endl;

    HttpStatus status = HttpStatus::OK;
    std::cout << "HttpStatus::OK: " << httpStatusToString(status) << std::endl;

    status = HttpStatus::NotFound;
    std::cout << "HttpStatus::NotFound: " << httpStatusToString(status) << std::endl;

    // 获取实际数值
    uint16_t code = static_cast<uint16_t>(HttpStatus::InternalError);
    std::cout << "\n状态码数值: " << code << std::endl;

    std::cout << "\n--- 状态机示例 ---" << std::endl << std::endl;

    enum class State { Idle, Running, Paused, Stopped };

    State currentState = State::Idle;

    auto stateToString = [](State s) -> std::string {
        switch (s) {
            case State::Idle: return "Idle";
            case State::Running: return "Running";
            case State::Paused: return "Paused";
            case State::Stopped: return "Stopped";
            default: return "Unknown";
        }
    };

    std::cout << "状态机转换：" << std::endl;
    std::cout << "当前状态: " << stateToString(currentState) << std::endl;

    currentState = State::Running;
    std::cout << "-> " << stateToString(currentState) << std::endl;

    currentState = State::Paused;
    std::cout << "-> " << stateToString(currentState) << std::endl;

    currentState = State::Stopped;
    std::cout << "-> " << stateToString(currentState) << std::endl;

    std::cout << "\n⭐ enum class 非常适合状态码和状态机" << std::endl;
}

void demonstrateComparison() {
    printSeparator("enum vs enum class 对比");

    std::cout << "┌─────────────────┬─────────────────┬─────────────────┐" << std::endl;
    std::cout << "│     特性        │    传统 enum    │   enum class    │" << std::endl;
    std::cout << "├─────────────────┼─────────────────┼─────────────────┤" << std::endl;
    std::cout << "│ 作用域          │    无限定       │   需要限定      │" << std::endl;
    std::cout << "│ 隐式转换为int   │    是           │   否            │" << std::endl;
    std::cout << "│ 与int比较       │    允许         │   不允许        │" << std::endl;
    std::cout << "│ 不同枚举比较    │    允许         │   不允许        │" << std::endl;
    std::cout << "│ 指定底层类型    │    C++11 起     │   支持          │" << std::endl;
    std::cout << "│ 前向声明        │    需指定类型   │   需指定类型    │" << std::endl;
    std::cout << "│ 命名冲突        │    可能         │   不会          │" << std::endl;
    std::cout << "└─────────────────┴─────────────────┴─────────────────┘" << std::endl;

    std::cout << "\n⭐ 新代码应该优先使用 enum class" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 新代码优先使用 enum class" << std::endl;
    std::cout << "   enum class Color { Red, Green, Blue };" << std::endl;

    std::cout << "\n2. 需要时指定底层类型" << std::endl;
    std::cout << "   enum class Flags : uint8_t { ... };  // 节省空间" << std::endl;

    std::cout << "\n3. 使用有意义的名字" << std::endl;
    std::cout << "   enum class Status { OK, Error };  // 而不是 S1, S2" << std::endl;

    std::cout << "\n4. 提供转换/输出辅助函数" << std::endl;
    std::cout << "   std::string toString(Status s);" << std::endl;

    std::cout << "\n5. 使用 switch 时处理所有情况" << std::endl;
    std::cout << "   编译器可以警告遗漏的情况" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. 需要整数值时必须显式转换" << std::endl;
    std::cout << "   static_cast<int>(status)" << std::endl;

    std::cout << "\n2. 不能直接用于位运算" << std::endl;
    std::cout << "   需要定义重载运算符" << std::endl;

    std::cout << "\n3. switch 必须处理所有情况或有 default" << std::endl;

    std::cout << "\n4. 前向声明必须指定底层类型" << std::endl;

    std::cout << "\n\n⭐ enum class 是类型安全枚举的首选！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 强类型枚举 enum class ===" << std::endl;

    demonstrateBasics();
    demonstrateTypeSafety();
    demonstrateUnderlyingType();
    demonstrateForwardDeclaration();
    demonstratePracticalExample();
    demonstrateComparison();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. enum class 是强类型枚举" << std::endl;
    std::cout << "2. 必须使用作用域限定（Color::Red）" << std::endl;
    std::cout << "3. 不会隐式转换为整数" << std::endl;
    std::cout << "4. 不同枚举类型不能比较" << std::endl;
    std::cout << "5. 可以指定底层类型（: uint8_t）" << std::endl;
    std::cout << "6. 支持前向声明" << std::endl;
    std::cout << "7. 不会污染命名空间" << std::endl;
    std::cout << "8. 新代码应该优先使用 enum class" << std::endl;
    std::cout << "\nenum class：类型安全的枚举选择！" << std::endl;

    return 0;
}
