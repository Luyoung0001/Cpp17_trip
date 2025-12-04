/**
 * 示例: cpp11_class_6.cpp
 * 主题: 非静态成员初始化 (NSDMI)
 *
 * 知识点:
 * - 类内成员初始化器
 * - 与构造函数初始化列表的关系
 * - 初始化顺序
 * - 使用 {} 和 = 初始化
 * - 简化构造函数
 * - 避免重复代码
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_class_6
 */

#include <iostream>
#include <string>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("非静态成员初始化基础");

    std::cout << "Non-Static Data Member Initializers (NSDMI):" << std::endl;
    std::cout << "• C++11 允许在类定义中初始化成员" << std::endl;
    std::cout << "• 提供默认值" << std::endl;
    std::cout << "• 简化构造函数" << std::endl;
    std::cout << "• 避免重复代码" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "class Widget {" << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    int value = 42;           // C++11 类内初始化" << std::endl;
    std::cout << "    std::string name{\"默认\"}; // 使用 {}" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n在 C++11 之前，必须在构造函数中初始化" << std::endl;
}

// ============ 基本用法 ============

// C++03 风格（旧）
class OldWidget {
public:
    OldWidget() : value_(0), name_("default") {}

    OldWidget(int v) : value_(v), name_("default") {}

    OldWidget(int v, const std::string& n) : value_(v), name_(n) {}

private:
    int value_;
    std::string name_;
};

// C++11 风格（新）
class NewWidget {
public:
    NewWidget() = default;  // 使用默认值

    NewWidget(int v) : value_(v) {}  // 只初始化 value_，name_ 使用默认值

    NewWidget(int v, const std::string& n) : value_(v), name_(n) {}

private:
    int value_ = 0;              // 默认值
    std::string name_ = "default";  // 默认值
};

void demonstrateBasicUsage() {
    printSeparator("基本用法");

    std::cout << "--- C++03 风格 ---" << std::endl << std::endl;

    std::cout << "class OldWidget {" << std::endl;
    std::cout << "    OldWidget() : value_(0), name_(\"default\") {}" << std::endl;
    std::cout << "    OldWidget(int v) : value_(v), name_(\"default\") {}" << std::endl;
    std::cout << "    // 重复的 name_(\"default\")" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n问题: name_ 的默认值在每个构造函数中重复" << std::endl;

    std::cout << "\n--- C++11 风格 ---" << std::endl << std::endl;

    std::cout << "class NewWidget {" << std::endl;
    std::cout << "    NewWidget() = default;  // 使用默认值" << std::endl;
    std::cout << "    NewWidget(int v) : value_(v) {}  // name_ 自动用默认值" << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    int value_ = 0;" << std::endl;
    std::cout << "    std::string name_ = \"default\";" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n优势: 默认值定义一次，所有构造函数共享" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    NewWidget w1;
    NewWidget w2(100);
    NewWidget w3(200, "custom");

    std::cout << "NewWidget w1;              // value=0, name=\"default\"" << std::endl;
    std::cout << "NewWidget w2(100);         // value=100, name=\"default\"" << std::endl;
    std::cout << "NewWidget w3(200, \"custom\"); // value=200, name=\"custom\"" << std::endl;
}

// ============ 初始化语法 ============

class SyntaxExample {
public:
    SyntaxExample() {
        std::cout << "  a_ = " << a_ << std::endl;
        std::cout << "  b_ = " << b_ << std::endl;
        std::cout << "  c_ = " << c_ << std::endl;
    }

private:
    int a_ = 42;          // ✅ 使用 =
    int b_{100};          // ✅ 使用 {}
    int c_ = {200};       // ✅ 使用 = {}
    // int d_(300);       // ❌ 不允许使用 ()！会被误认为函数声明
};

void demonstrateSyntax() {
    printSeparator("初始化语法");

    std::cout << "--- 允许的语法 ---" << std::endl << std::endl;

    std::cout << "class Example {" << std::endl;
    std::cout << "    int a = 42;      // ✅ 使用 =" << std::endl;
    std::cout << "    int b{100};      // ✅ 使用 {}" << std::endl;
    std::cout << "    int c = {200};   // ✅ 使用 = {}" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 不允许的语法 ---" << std::endl << std::endl;

    std::cout << "class Example {" << std::endl;
    std::cout << "    // int d(300);  // ❌ 不允许！" << std::endl;
    std::cout << "    // 会被解析为函数声明" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n创建对象:" << std::endl;
    SyntaxExample obj;

    std::cout << "\n推荐: 使用 {} 初始化，更安全" << std::endl;
}

// ============ 与构造函数初始化列表的关系 ============

class InitializationOrder {
public:
    InitializationOrder() {
        std::cout << "  [构造函数体]" << std::endl;
        std::cout << "  a_ = " << a_ << ", b_ = " << b_ << std::endl;
    }

    InitializationOrder(int a) : a_(a) {  // 覆盖默认值
        std::cout << "  [构造函数体]" << std::endl;
        std::cout << "  a_ = " << a_ << " (覆盖), b_ = " << b_ << " (默认)" << std::endl;
    }

private:
    int a_ = 10;  // 默认值
    int b_ = 20;  // 默认值
};

void demonstrateOverride() {
    printSeparator("覆盖默认值");

    std::cout << "构造函数初始化列表优先级更高" << std::endl << std::endl;

    std::cout << "class Example {" << std::endl;
    std::cout << "    Example() { }  // 使用默认值" << std::endl;
    std::cout << "    Example(int a) : a_(a) { }  // 覆盖 a_ 的默认值" << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    int a_ = 10;" << std::endl;
    std::cout << "    int b_ = 20;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- InitializationOrder() ---" << std::endl;
    InitializationOrder obj1;

    std::cout << "\n--- InitializationOrder(999) ---" << std::endl;
    InitializationOrder obj2(999);

    std::cout << "\n初始化列表中指定的值覆盖类内默认值" << std::endl;
}

// ============ 初始化顺序 ============

class OrderExample {
public:
    OrderExample()
        : second_(first_)  // second_ 使用 first_ 的值
    {
        std::cout << "  [构造函数体]" << std::endl;
        std::cout << "  first_ = " << first_ << std::endl;
        std::cout << "  second_ = " << second_ << std::endl;
    }

private:
    int first_ = 42;   // 先初始化（类内声明顺序）
    int second_ = 0;   // 后初始化
};

void demonstrateInitializationOrder() {
    printSeparator("初始化顺序");

    std::cout << "成员初始化顺序由声明顺序决定，而非:" << std::endl;
    std::cout << "• 类内初始化器的顺序" << std::endl;
    std::cout << "• 构造函数初始化列表的顺序" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    std::cout << "class OrderExample {" << std::endl;
    std::cout << "    OrderExample() : second_(first_) { }" << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    int first_ = 42;   // 先初始化" << std::endl;
    std::cout << "    int second_ = 0;   // 后初始化" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n创建对象:" << std::endl;
    OrderExample obj;

    std::cout << "\n总是按声明顺序初始化！" << std::endl;
}

// ============ 实际应用：配置类 ============

class Config {
public:
    Config() = default;

    Config(const std::string& name) : app_name_(name) {}

    Config(const std::string& name, int timeout)
        : app_name_(name), timeout_ms_(timeout) {}

    void display() const {
        std::cout << "  应用名称: " << app_name_ << std::endl;
        std::cout << "  超时(ms): " << timeout_ms_ << std::endl;
        std::cout << "  最大连接: " << max_connections_ << std::endl;
        std::cout << "  启用日志: " << std::boolalpha << enable_logging_ << std::endl;
    }

private:
    std::string app_name_ = "MyApp";  // 默认应用名
    int timeout_ms_ = 3000;           // 默认超时 3 秒
    int max_connections_ = 100;       // 默认最大 100 连接
    bool enable_logging_ = true;      // 默认启用日志
};

void demonstrateConfigClass() {
    printSeparator("实际应用：配置类");

    std::cout << "大量默认配置值的类非常适合使用 NSDMI" << std::endl << std::endl;

    std::cout << "--- 默认配置 ---" << std::endl;
    Config cfg1;
    cfg1.display();

    std::cout << "\n--- 自定义应用名 ---" << std::endl;
    Config cfg2("WebServer");
    cfg2.display();

    std::cout << "\n--- 自定义名称和超时 ---" << std::endl;
    Config cfg3("DatabaseService", 5000);
    cfg3.display();

    std::cout << "\n只需初始化需要自定义的值，其余使用默认值" << std::endl;
}

// ============ 容器成员 ============

class Container {
public:
    Container() = default;

    Container(const std::vector<int>& vec) : numbers_(vec) {}

    void display() const {
        std::cout << "  numbers: ";
        for (int n : numbers_) {
            std::cout << n << " ";
        }
        std::cout << std::endl;

        std::cout << "  names: ";
        for (const auto& name : names_) {
            std::cout << name << " ";
        }
        std::cout << std::endl;
    }

private:
    std::vector<int> numbers_{1, 2, 3, 4, 5};  // 默认初始化列表
    std::vector<std::string> names_{"Alice", "Bob", "Charlie"};  // 默认值
};

void demonstrateContainerMembers() {
    printSeparator("容器成员初始化");

    std::cout << "容器成员也可以类内初始化" << std::endl << std::endl;

    std::cout << "class Container {" << std::endl;
    std::cout << "    std::vector<int> numbers_{1, 2, 3, 4, 5};" << std::endl;
    std::cout << "    std::vector<std::string> names_{\"Alice\", \"Bob\"};" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 默认值 ---" << std::endl;
    Container c1;
    c1.display();

    std::cout << "\n--- 覆盖 numbers ---" << std::endl;
    Container c2({10, 20, 30});
    c2.display();

    std::cout << "\n容器默认值让代码更简洁" << std::endl;
}

// ============ 指针和引用成员 ============

class PointerMembers {
public:
    PointerMembers() = default;

    PointerMembers(int* p) : ptr_(p) {}

    ~PointerMembers() {
        std::cout << "  [PointerMembers] 析构" << std::endl;
        // 注意: 不要 delete ptr_，因为所有权不清晰
    }

private:
    int* ptr_ = nullptr;  // ✅ 指针默认为 nullptr
    // int& ref_;          // ❌ 引用不能有默认值！
};

void demonstratePointerAndReference() {
    printSeparator("指针和引用成员");

    std::cout << "--- 指针成员 ---" << std::endl << std::endl;

    std::cout << "class Example {" << std::endl;
    std::cout << "    int* ptr_ = nullptr;  // ✅ 推荐" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n✅ 指针成员可以初始化为 nullptr" << std::endl;

    std::cout << "\n--- 引用成员 ---" << std::endl << std::endl;

    std::cout << "class Example {" << std::endl;
    std::cout << "    // int& ref_;  // ❌ 不允许！" << std::endl;
    std::cout << "    // 引用必须在构造函数初始化列表中初始化" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n❌ 引用成员不能有类内初始化器" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 为成员提供合理的默认值" << std::endl;
    std::cout << "   int count_ = 0;" << std::endl;
    std::cout << "   std::string name_ = \"default\";" << std::endl;

    std::cout << "\n2. 指针成员初始化为 nullptr" << std::endl;
    std::cout << "   int* ptr_ = nullptr;" << std::endl;

    std::cout << "\n3. 使用 {} 初始化避免窄化转换" << std::endl;
    std::cout << "   int value_{42};" << std::endl;

    std::cout << "\n4. 配置类使用大量默认值" << std::endl;
    std::cout << "   简化构造函数" << std::endl;

    std::cout << "\n5. 默认值和文档一起维护" << std::endl;
    std::cout << "   代码即文档" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 不能使用 () 初始化" << std::endl;
    std::cout << "   // int x_(42);  // ❌ 错误！" << std::endl;
    std::cout << "   int x_{42};     // ✅ 正确" << std::endl;

    std::cout << "\n2. 引用成员不能类内初始化" << std::endl;
    std::cout << "   必须在构造函数初始化列表中" << std::endl;

    std::cout << "\n3. 初始化顺序由声明顺序决定" << std::endl;
    std::cout << "   不要依赖初始化列表的顺序" << std::endl;

    std::cout << "\n4. 构造函数初始化列表优先级更高" << std::endl;
    std::cout << "   可以覆盖类内默认值" << std::endl;

    std::cout << "\n5. static 成员仍然需要类外初始化" << std::endl;
    std::cout << "   (C++11 constexpr static 除外)" << std::endl;

    std::cout << "\n\n💡 适用场景:" << std::endl;
    std::cout << "  • 配置类（大量默认值）" << std::endl;
    std::cout << "  • RAII 包装器（指针初始化为 nullptr）" << std::endl;
    std::cout << "  • 容器成员（默认为空或预定义值）" << std::endl;
    std::cout << "  • 标志位和计数器（默认为 0 或 false）" << std::endl;
    std::cout << "  • 所有有合理默认值的成员" << std::endl;

    std::cout << "\n非静态成员初始化：减少样板代码！" << std::endl;
}

void demonstrateComparison() {
    printSeparator("对比总结");

    std::cout << "┌──────────────────────┬─────────────┬─────────────┐" << std::endl;
    std::cout << "│        特性          │   C++03     │   C++11     │" << std::endl;
    std::cout << "├──────────────────────┼─────────────┼─────────────┤" << std::endl;
    std::cout << "│ 类内初始化           │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 减少重复代码         │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 默认值集中定义       │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 简化构造函数         │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 使用 = default       │     ❌      │     ✅      │" << std::endl;
    std::cout << "└──────────────────────┴─────────────┴─────────────┘" << std::endl;

    std::cout << "\n推荐: 优先使用类内成员初始化提供默认值" << std::endl;
}

int main() {
    std::cout << "=== C++11: 非静态成员初始化 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicUsage();
    demonstrateSyntax();
    demonstrateOverride();
    demonstrateInitializationOrder();
    demonstrateConfigClass();
    demonstrateContainerMembers();
    demonstratePointerAndReference();
    demonstrateComparison();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. C++11 允许在类内初始化非静态成员" << std::endl;
    std::cout << "2. 使用 = 或 {} 语法，不能用 ()" << std::endl;
    std::cout << "3. 提供成员的默认值" << std::endl;
    std::cout << "4. 构造函数初始化列表可以覆盖默认值" << std::endl;
    std::cout << "5. 初始化顺序由成员声明顺序决定" << std::endl;
    std::cout << "6. 指针成员推荐初始化为 nullptr" << std::endl;
    std::cout << "7. 引用成员不能类内初始化" << std::endl;
    std::cout << "8. 减少构造函数中的重复代码" << std::endl;
    std::cout << "\n非静态成员初始化：简化类定义的利器！" << std::endl;

    return 0;
}
