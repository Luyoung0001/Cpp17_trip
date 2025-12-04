/**
 * 示例: cpp11_class_3.cpp
 * 主题: default 和 delete 关键字
 *
 * 知识点:
 * - = default 显式生成默认函数
 * - = delete 禁用函数
 * - 控制特殊成员函数
 * - 禁用拷贝/移动
 * - 禁用特定重载
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_class_3
 */

#include <iostream>
#include <string>
#include <memory>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateDefault() {
    printSeparator("= default 关键字");

    std::cout << "= default: 显式请求编译器生成默认实现" << std::endl;
    std::cout << "• 恢复被抑制的默认函数" << std::endl;
    std::cout << "• 明确表达设计意图" << std::endl;
    std::cout << "• 可能比手写更高效" << std::endl;

    std::cout << "\n--- 问题：自定义构造函数抑制默认构造 ---" << std::endl << std::endl;

    class Widget {
    public:
        Widget(int x) : x_(x) {
            std::cout << "  Widget(int) x=" << x << std::endl;
        }

        // 定义了其他构造函数后，默认构造函数被抑制
        // Widget w;  // 错误！没有默认构造函数

        Widget() = default;  // 恢复默认构造函数

        int x_ = 0;
    };

    std::cout << "class Widget {" << std::endl;
    std::cout << "    Widget(int x);        // 自定义构造函数" << std::endl;
    std::cout << "    Widget() = default;   // 恢复默认构造函数" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n创建对象：" << std::endl;
    Widget w1;      // 使用默认构造函数
    Widget w2(42);  // 使用自定义构造函数

    std::cout << "  w1.x_ = " << w1.x_ << std::endl;
    std::cout << "  w2.x_ = " << w2.x_ << std::endl;

    std::cout << "\n--- 六个特殊成员函数 ---" << std::endl << std::endl;

    class Complete {
    public:
        Complete() = default;                             // 默认构造
        ~Complete() = default;                            // 析构
        Complete(const Complete&) = default;              // 拷贝构造
        Complete& operator=(const Complete&) = default;   // 拷贝赋值
        Complete(Complete&&) = default;                   // 移动构造
        Complete& operator=(Complete&&) = default;        // 移动赋值
    };

    std::cout << "所有特殊成员函数都可以 = default:" << std::endl;
    std::cout << "• 默认构造函数" << std::endl;
    std::cout << "• 析构函数" << std::endl;
    std::cout << "• 拷贝构造函数" << std::endl;
    std::cout << "• 拷贝赋值运算符" << std::endl;
    std::cout << "• 移动构造函数" << std::endl;
    std::cout << "• 移动赋值运算符" << std::endl;

    std::cout << "\n⭐ = default 比手写更清晰，可能更高效" << std::endl;
}

void demonstrateDelete() {
    printSeparator("= delete 关键字");

    std::cout << "= delete: 禁用函数" << std::endl;
    std::cout << "• 禁止调用该函数" << std::endl;
    std::cout << "• 编译期错误" << std::endl;
    std::cout << "• 比 private 更清晰" << std::endl;

    std::cout << "\n--- 禁用拷贝（不可拷贝类）---" << std::endl << std::endl;

    class NonCopyable {
    public:
        NonCopyable() = default;
        ~NonCopyable() = default;

        // 禁用拷贝
        NonCopyable(const NonCopyable&) = delete;
        NonCopyable& operator=(const NonCopyable&) = delete;

        // 允许移动
        NonCopyable(NonCopyable&&) = default;
        NonCopyable& operator=(NonCopyable&&) = default;
    };

    std::cout << "class NonCopyable {" << std::endl;
    std::cout << "    NonCopyable(const NonCopyable&) = delete;" << std::endl;
    std::cout << "    NonCopyable& operator=(const NonCopyable&) = delete;" << std::endl;
    std::cout << "};" << std::endl;

    NonCopyable nc1;
    // NonCopyable nc2 = nc1;  // 错误！拷贝被删除
    NonCopyable nc2 = std::move(nc1);  // OK，移动允许

    std::cout << "\n// NonCopyable nc2 = nc1;  // ❌ 编译错误" << std::endl;
    std::cout << "NonCopyable nc2 = std::move(nc1);  // ✅ OK" << std::endl;

    std::cout << "\n--- 禁用移动（不可移动类）---" << std::endl << std::endl;

    class Immovable {
    public:
        Immovable() = default;

        // 禁用拷贝和移动
        Immovable(const Immovable&) = delete;
        Immovable& operator=(const Immovable&) = delete;
        Immovable(Immovable&&) = delete;
        Immovable& operator=(Immovable&&) = delete;
    };

    std::cout << "class Immovable {" << std::endl;
    std::cout << "    // 禁用所有拷贝和移动操作" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n⭐ = delete 让禁用意图更明确" << std::endl;
}

void demonstrateDeleteOverloads() {
    printSeparator("禁用特定重载");

    std::cout << "= delete 可以禁用普通函数的重载：" << std::endl << std::endl;

    class Converter {
    public:
        void process(int x) {
            std::cout << "  process(int): " << x << std::endl;
        }

        // 禁用 double 版本，防止隐式转换
        void process(double) = delete;

        // 禁用 bool 版本
        void process(bool) = delete;
    };

    std::cout << "class Converter {" << std::endl;
    std::cout << "    void process(int x);           // ✅ 允许" << std::endl;
    std::cout << "    void process(double) = delete; // ❌ 禁用" << std::endl;
    std::cout << "    void process(bool) = delete;   // ❌ 禁用" << std::endl;
    std::cout << "};" << std::endl;

    Converter c;
    c.process(42);       // OK
    // c.process(3.14);  // 错误！double 版本被删除
    // c.process(true);  // 错误！bool 版本被删除

    std::cout << "\nc.process(42);     // ✅ OK" << std::endl;
    std::cout << "// c.process(3.14); // ❌ 编译错误" << std::endl;
    std::cout << "// c.process(true); // ❌ 编译错误" << std::endl;

    std::cout << "\n--- 禁用 new 运算符 ---" << std::endl << std::endl;

    class StackOnly {
    public:
        StackOnly() { std::cout << "  StackOnly 创建" << std::endl; }

        // 禁止堆分配
        void* operator new(size_t) = delete;
        void* operator new[](size_t) = delete;
    };

    std::cout << "class StackOnly {" << std::endl;
    std::cout << "    void* operator new(size_t) = delete;" << std::endl;
    std::cout << "};" << std::endl;

    StackOnly s;  // OK，栈上创建
    // StackOnly* p = new StackOnly();  // 错误！

    std::cout << "\nStackOnly s;  // ✅ OK（栈）" << std::endl;
    std::cout << "// new StackOnly();  // ❌ 编译错误" << std::endl;

    std::cout << "\n⭐ = delete 可以精确控制函数重载" << std::endl;
}

void demonstrateSingleton() {
    printSeparator("实际应用：单例模式");

    std::cout << "使用 = delete 实现单例模式：" << std::endl << std::endl;

    class Singleton {
    public:
        static Singleton& getInstance() {
            static Singleton instance;
            return instance;
        }

        void doSomething() {
            std::cout << "  Singleton::doSomething()" << std::endl;
        }

        // 禁用拷贝和移动
        Singleton(const Singleton&) = delete;
        Singleton& operator=(const Singleton&) = delete;
        Singleton(Singleton&&) = delete;
        Singleton& operator=(Singleton&&) = delete;

    private:
        Singleton() {
            std::cout << "  Singleton 构造" << std::endl;
        }
    };

    std::cout << "class Singleton {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    static Singleton& getInstance();" << std::endl;
    std::cout << "    Singleton(const Singleton&) = delete;" << std::endl;
    std::cout << "    Singleton& operator=(const Singleton&) = delete;" << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    Singleton();" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n使用单例：" << std::endl;
    Singleton& s1 = Singleton::getInstance();
    Singleton& s2 = Singleton::getInstance();

    std::cout << "s1 和 s2 是同一个对象: " << (&s1 == &s2) << std::endl;

    s1.doSomething();

    // Singleton copy = s1;  // 错误！

    std::cout << "\n⭐ = delete 确保单例不能被拷贝" << std::endl;
}

void demonstrateRuleOfZeroFive() {
    printSeparator("零法则与五法则");

    std::cout << "--- 零法则（Rule of Zero）---" << std::endl << std::endl;

    std::cout << "如果类不需要管理资源，不要定义任何特殊成员函数：" << std::endl << std::endl;

    class Simple {
    public:
        // 使用智能指针和标准容器
        // 不需要定义任何特殊成员函数
    private:
        std::string name_;
        std::unique_ptr<int> data_;
    };

    std::cout << "class Simple {" << std::endl;
    std::cout << "    std::string name_;          // 自动管理" << std::endl;
    std::cout << "    std::unique_ptr<int> data_; // 自动管理" << std::endl;
    std::cout << "    // 不需要定义析构函数、拷贝、移动！" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 五法则（Rule of Five）---" << std::endl << std::endl;

    std::cout << "如果需要定义其中一个，通常需要定义全部五个：" << std::endl << std::endl;

    class Resource {
    public:
        Resource() : data_(new int(0)) {}

        ~Resource() { delete data_; }  // 1. 析构

        Resource(const Resource& other)  // 2. 拷贝构造
            : data_(new int(*other.data_)) {}

        Resource& operator=(const Resource& other) {  // 3. 拷贝赋值
            if (this != &other) {
                delete data_;
                data_ = new int(*other.data_);
            }
            return *this;
        }

        Resource(Resource&& other) noexcept  // 4. 移动构造
            : data_(other.data_) {
            other.data_ = nullptr;
        }

        Resource& operator=(Resource&& other) noexcept {  // 5. 移动赋值
            if (this != &other) {
                delete data_;
                data_ = other.data_;
                other.data_ = nullptr;
            }
            return *this;
        }

    private:
        int* data_;
    };

    std::cout << "class Resource {" << std::endl;
    std::cout << "    ~Resource();                              // 1" << std::endl;
    std::cout << "    Resource(const Resource&);                // 2" << std::endl;
    std::cout << "    Resource& operator=(const Resource&);     // 3" << std::endl;
    std::cout << "    Resource(Resource&&) noexcept;            // 4" << std::endl;
    std::cout << "    Resource& operator=(Resource&&) noexcept; // 5" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n⭐ 优先使用零法则，必要时遵循五法则" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ = default 使用场景：" << std::endl << std::endl;

    std::cout << "1. 恢复被抑制的默认函数" << std::endl;
    std::cout << "   Widget() = default;" << std::endl;

    std::cout << "\n2. 明确表达使用默认行为" << std::endl;
    std::cout << "   ~Widget() = default;" << std::endl;

    std::cout << "\n3. 声明为 public 确保可访问性" << std::endl;
    std::cout << "   public: Widget(Widget&&) = default;" << std::endl;

    std::cout << "\n\n✅ = delete 使用场景：" << std::endl << std::endl;

    std::cout << "1. 禁用拷贝（资源管理类）" << std::endl;
    std::cout << "   Widget(const Widget&) = delete;" << std::endl;

    std::cout << "\n2. 禁用隐式转换" << std::endl;
    std::cout << "   void func(double) = delete;" << std::endl;

    std::cout << "\n3. 单例模式" << std::endl;
    std::cout << "   禁用拷贝和移动" << std::endl;

    std::cout << "\n4. 仅栈分配" << std::endl;
    std::cout << "   void* operator new(size_t) = delete;" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. = delete 的函数参与重载决议" << std::endl;
    std::cout << "   选中后报错，而非选择其他重载" << std::endl;

    std::cout << "\n2. = default 可以在类内或类外定义" << std::endl;
    std::cout << "   类外定义：Widget::Widget() = default;" << std::endl;

    std::cout << "\n3. 移动操作 = delete 会阻止拷贝" << std::endl;
    std::cout << "   因为移动更匹配，但被删除" << std::endl;

    std::cout << "\n⭐ = default 和 = delete 让特殊成员函数管理更清晰！" << std::endl;
}

int main() {
    std::cout << "=== C++11: default 和 delete 关键字 ===" << std::endl;

    demonstrateDefault();
    demonstrateDelete();
    demonstrateDeleteOverloads();
    demonstrateSingleton();
    demonstrateRuleOfZeroFive();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. = default 显式请求编译器生成默认实现" << std::endl;
    std::cout << "2. = delete 禁用函数，调用时产生编译错误" << std::endl;
    std::cout << "3. 可以控制六个特殊成员函数" << std::endl;
    std::cout << "4. = delete 可用于禁用特定重载" << std::endl;
    std::cout << "5. 比 private 声明更清晰地表达禁用意图" << std::endl;
    std::cout << "6. 优先使用零法则（不定义特殊成员函数）" << std::endl;
    std::cout << "7. 必要时遵循五法则（定义全部五个）" << std::endl;
    std::cout << "8. = default 可能比手写实现更高效" << std::endl;
    std::cout << "\n= default 和 = delete：精确控制类的行为！" << std::endl;

    return 0;
}
