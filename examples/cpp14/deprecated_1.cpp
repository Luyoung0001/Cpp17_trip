/**
 * 示例: cpp14_deprecated_1.cpp
 * 主题: [[deprecated]] 属性基础
 *
 * 知识点:
 * - [[deprecated]] 语法
 * - 标记函数废弃
 * - 标记类废弃
 * - 标记变量废弃
 * - 标记枚举废弃
 * - 编译器警告
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_deprecated_1
 */

#include <iostream>
#include <string>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("[[deprecated]] 基础概念");

    std::cout << "[[deprecated]] 属性:" << std::endl;
    std::cout << "• C++14 引入的标准属性" << std::endl;
    std::cout << "• 标记不推荐使用的代码" << std::endl;
    std::cout << "• 编译器产生警告" << std::endl;
    std::cout << "• 不影响代码编译和运行" << std::endl;

    std::cout << "\n语法形式:" << std::endl;
    std::cout << "[[deprecated]]" << std::endl;
    std::cout << "[[deprecated(\"原因说明\")]]" << std::endl;
}

// ============ 废弃函数 ============

// 基本废弃标记
[[deprecated]]
void old_function() {
    std::cout << "old_function 被调用" << std::endl;
}

// 带说明的废弃标记
[[deprecated("请使用 new_calculate() 代替")]]
int old_calculate(int x) {
    return x * 2;
}

// 新版本函数
int new_calculate(int x) {
    return x * 2 + 1;  // 改进的算法
}

// 废弃重载版本
[[deprecated("请使用 process(const std::string&) 代替")]]
void process(const char* str) {
    std::cout << "处理 C 字符串: " << str << std::endl;
}

void process(const std::string& str) {
    std::cout << "处理 std::string: " << str << std::endl;
}

void demonstrateDeprecatedFunctions() {
    printSeparator("废弃函数");

    std::cout << "--- 基本废弃函数 ---" << std::endl << std::endl;

    std::cout << "[[deprecated]]" << std::endl;
    std::cout << "void old_function() { ... }" << std::endl << std::endl;

    // 调用废弃函数会产生编译警告
    // old_function();  // 警告: 'old_function' is deprecated

    std::cout << "--- 带说明的废弃 ---" << std::endl << std::endl;

    std::cout << "[[deprecated(\"请使用 new_calculate() 代替\")]]" << std::endl;
    std::cout << "int old_calculate(int x) { ... }" << std::endl << std::endl;

    // 调用会显示自定义警告信息
    // int result = old_calculate(5);  // 警告: '...' is deprecated: 请使用 new_calculate() 代替

    // 使用新版本
    int result = new_calculate(5);
    std::cout << "new_calculate(5) = " << result << std::endl;

    std::cout << "\n--- 废弃重载 ---" << std::endl << std::endl;

    std::cout << "废弃 const char* 版本:" << std::endl;
    std::cout << "[[deprecated(\"...\")]]" << std::endl;
    std::cout << "void process(const char* str);" << std::endl << std::endl;

    // process("hello");  // 警告
    process(std::string("hello"));  // 无警告

    std::cout << "\n废弃属性帮助迁移 API" << std::endl;
}

// ============ 废弃类 ============

// 废弃整个类
class [[deprecated("请使用 NewWidget 代替")]] OldWidget {
public:
    void doSomething() {
        std::cout << "OldWidget::doSomething()" << std::endl;
    }
};

class NewWidget {
public:
    void doSomething() {
        std::cout << "NewWidget::doSomething()" << std::endl;
    }

    void doMore() {
        std::cout << "NewWidget::doMore()" << std::endl;
    }
};

// 废弃类成员
class MyClass {
public:
    void currentMethod() {
        std::cout << "currentMethod()" << std::endl;
    }

    [[deprecated("请使用 currentMethod()")]]
    void oldMethod() {
        std::cout << "oldMethod()" << std::endl;
    }

    [[deprecated]]
    int oldData = 0;

    int newData = 0;
};

void demonstrateDeprecatedClasses() {
    printSeparator("废弃类");

    std::cout << "--- 废弃整个类 ---" << std::endl << std::endl;

    std::cout << "class [[deprecated(\"...\")]] OldWidget { ... };" << std::endl << std::endl;

    // OldWidget w;  // 警告: 'OldWidget' is deprecated
    NewWidget w;
    w.doSomething();
    w.doMore();

    std::cout << "\n--- 废弃类成员 ---" << std::endl << std::endl;

    MyClass obj;
    obj.currentMethod();
    // obj.oldMethod();  // 警告
    // obj.oldData = 1;  // 警告

    std::cout << "\n可以只废弃特定成员" << std::endl;
}

// ============ 废弃变量和类型别名 ============

// 废弃全局变量
[[deprecated("使用 new_config 代替")]]
const int old_config = 100;

const int new_config = 200;

// 废弃类型别名 (C++14 语法)
using OldString [[deprecated("使用 StringType 代替")]] = std::string;
using StringType = std::string;

// using 别名
using OldInt [[deprecated("使用 Integer 代替")]] = int;
using Integer = int;

void demonstrateDeprecatedVariables() {
    printSeparator("废弃变量和类型别名");

    std::cout << "--- 废弃全局变量 ---" << std::endl << std::endl;

    std::cout << "[[deprecated(\"...\")]]" << std::endl;
    std::cout << "const int old_config = 100;" << std::endl << std::endl;

    // int x = old_config;  // 警告
    int x = new_config;
    std::cout << "new_config = " << x << std::endl;

    std::cout << "\n--- 废弃类型别名 ---" << std::endl << std::endl;

    std::cout << "using [[deprecated(\"...\")]] OldString = std::string;" << std::endl << std::endl;

    // OldString s = "hello";  // 警告
    StringType s = "hello";
    std::cout << "StringType s = \"" << s << "\"" << std::endl;

    std::cout << "\n类型别名也可以废弃" << std::endl;
}

// ============ 废弃枚举 ============

// 废弃整个枚举
enum class [[deprecated("使用 NewStatus 代替")]] OldStatus {
    OK,
    Error,
    Unknown
};

enum class NewStatus {
    Success,
    Failure,
    Pending,
    Unknown
};

// 枚举类型
enum class Color {
    Red,
    Green,
    Blue,
    Crimson = Red,  // 注意：C++14 不支持枚举成员的 deprecated
    Azure = Blue    // 枚举值废弃需要 C++17
};

void demonstrateDeprecatedEnums() {
    printSeparator("废弃枚举");

    std::cout << "--- 废弃整个枚举 ---" << std::endl << std::endl;

    std::cout << "enum class [[deprecated(\"...\")]] OldStatus { ... };" << std::endl << std::endl;

    // OldStatus s = OldStatus::OK;  // 警告
    NewStatus s = NewStatus::Success;
    std::cout << "NewStatus::Success 已设置" << std::endl;

    std::cout << "\n--- 废弃枚举值 ---" << std::endl << std::endl;

    std::cout << "enum class Color {" << std::endl;
    std::cout << "    Red," << std::endl;
    std::cout << "    [[deprecated]] Crimson = Red" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    Color c = Color::Red;  // 无警告
    // Color c2 = Color::Crimson;  // 警告
    (void)c;

    std::cout << "可以只废弃特定枚举值" << std::endl;
}

// ============ 模板废弃 ============

// 废弃模板函数
template<typename T>
[[deprecated("使用 new_max() 代替")]]
T old_max(T a, T b) {
    return (a > b) ? a : b;
}

template<typename T>
T new_max(T a, T b) {
    return (a > b) ? a : b;
}

// 废弃模板类
template<typename T>
class [[deprecated("使用 NewContainer 代替")]] OldContainer {
    T value;
public:
    OldContainer(T v) : value(v) {}
    T get() const { return value; }
};

template<typename T>
class NewContainer {
    T value;
public:
    NewContainer(T v) : value(v) {}
    T get() const { return value; }
    void set(T v) { value = v; }
};

// 废弃模板特化
template<typename T>
class Processor {
public:
    void process(T value) {
        std::cout << "处理: " << value << std::endl;
    }
};

template<>
class [[deprecated("int 特化已废弃")]] Processor<int> {
public:
    void process(int value) {
        std::cout << "处理 int: " << value << std::endl;
    }
};

void demonstrateDeprecatedTemplates() {
    printSeparator("模板废弃");

    std::cout << "--- 废弃模板函数 ---" << std::endl << std::endl;

    // int m = old_max(3, 5);  // 警告
    int m = new_max(3, 5);
    std::cout << "new_max(3, 5) = " << m << std::endl;

    std::cout << "\n--- 废弃模板类 ---" << std::endl << std::endl;

    // OldContainer<int> oc(42);  // 警告
    NewContainer<int> nc(42);
    std::cout << "NewContainer<int>.get() = " << nc.get() << std::endl;

    std::cout << "\n--- 废弃模板特化 ---" << std::endl << std::endl;

    Processor<double> pd;  // 无警告
    pd.process(3.14);

    // Processor<int> pi;  // 警告
    std::cout << "int 特化已废弃" << std::endl;

    std::cout << "\n模板也可以使用 [[deprecated]]" << std::endl;
}

// ============ 编译器行为 ============

void demonstrateCompilerBehavior() {
    printSeparator("编译器行为");

    std::cout << "编译器对 [[deprecated]] 的处理:" << std::endl << std::endl;

    std::cout << "1. 产生编译警告" << std::endl;
    std::cout << "   warning: '...' is deprecated" << std::endl;

    std::cout << "\n2. 显示自定义消息" << std::endl;
    std::cout << "   warning: '...' is deprecated: 请使用..." << std::endl;

    std::cout << "\n3. 代码仍然编译成功" << std::endl;
    std::cout << "   只是警告，不是错误" << std::endl;

    std::cout << "\n4. 可以抑制警告" << std::endl;
    std::cout << "   编译器特定选项" << std::endl;

    std::cout << "\n--- 各编译器警告格式 ---" << std::endl << std::endl;

    std::cout << "GCC/Clang:" << std::endl;
    std::cout << "warning: '...' is deprecated [-Wdeprecated-declarations]" << std::endl;

    std::cout << "\nMSVC:" << std::endl;
    std::cout << "warning C4996: '...': was declared deprecated" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 提供清晰的废弃说明" << std::endl;
    std::cout << "   [[deprecated(\"请使用 newFunc() 代替\")]]" << std::endl;

    std::cout << "\n2. 指明替代方案" << std::endl;
    std::cout << "   告诉用户应该用什么" << std::endl;

    std::cout << "\n3. 版本计划" << std::endl;
    std::cout << "   [[deprecated(\"将在 v3.0 移除\")]]" << std::endl;

    std::cout << "\n4. 渐进式废弃" << std::endl;
    std::cout << "   先废弃，后移除" << std::endl;

    std::cout << "\n5. 文档同步更新" << std::endl;
    std::cout << "   标记废弃时更新文档" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 废弃不等于移除" << std::endl;
    std::cout << "   代码仍然可用" << std::endl;

    std::cout << "\n2. 及时处理废弃警告" << std::endl;
    std::cout << "   迁移到新 API" << std::endl;

    std::cout << "\n3. 大型项目可能很多警告" << std::endl;
    std::cout << "   需要逐步迁移" << std::endl;

    std::cout << "\n[[deprecated]]：优雅的 API 演进！" << std::endl;
}

int main() {
    std::cout << "=== C++14: [[deprecated]] 属性基础 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateDeprecatedFunctions();
    demonstrateDeprecatedClasses();
    demonstrateDeprecatedVariables();
    demonstrateDeprecatedEnums();
    demonstrateDeprecatedTemplates();
    demonstrateCompilerBehavior();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. [[deprecated]] 标记废弃代码" << std::endl;
    std::cout << "2. 可带可选的说明字符串" << std::endl;
    std::cout << "3. 适用于函数、类、变量、枚举" << std::endl;
    std::cout << "4. 模板也可以废弃" << std::endl;
    std::cout << "5. 编译器产生警告" << std::endl;
    std::cout << "6. 代码仍可编译运行" << std::endl;
    std::cout << "7. 帮助 API 平滑演进" << std::endl;
    std::cout << "\n[[deprecated]]：告别旧代码的优雅方式！" << std::endl;

    return 0;
}
