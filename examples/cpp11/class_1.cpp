/**
 * 示例: cpp11_class_1.cpp
 * 主题: 委托构造和继承构造函数
 *
 * 知识点:
 * - 委托构造函数的语法和用法
 * - 减少代码重复
 * - 继承构造函数
 * - 构造函数的初始化顺序
 * - 实际应用场景
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_class_1
 */

#include <iostream>
#include <string>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateDelegatingConstructors() {
    printSeparator("委托构造函数");

    std::cout << "委托构造函数：一个构造函数调用另一个构造函数" << std::endl;
    std::cout << "• 减少代码重复" << std::endl;
    std::cout << "• 集中初始化逻辑" << std::endl;
    std::cout << "• C++11 新特性" << std::endl;

    std::cout << "\n--- 问题：C++03 中的代码重复 ---" << std::endl << std::endl;

    class OldStyle {
    public:
        OldStyle() {
            init();  // 必须使用 init 函数
        }

        OldStyle(int x) {
            init();
            x_ = x;
        }

        OldStyle(int x, int y) {
            init();
            x_ = x;
            y_ = y;
        }

    private:
        void init() {
            x_ = 0;
            y_ = 0;
            std::cout << "  [OldStyle] 初始化" << std::endl;
        }

        int x_, y_;
    };

    std::cout << "C++03 方式：" << std::endl;
    std::cout << "class OldStyle {" << std::endl;
    std::cout << "    OldStyle()            { init(); }" << std::endl;
    std::cout << "    OldStyle(int x)       { init(); x_ = x; }" << std::endl;
    std::cout << "    OldStyle(int x, int y){ init(); x_ = x; y_ = y; }" << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    void init() { ... }  // 额外的 init 函数" << std::endl;
    std::cout << "};" << std::endl;

    OldStyle old1;

    std::cout << "\n--- 解决：C++11 委托构造函数 ---" << std::endl << std::endl;

    class NewStyle {
    public:
        // 主构造函数
        NewStyle(int x, int y) : x_(x), y_(y) {
            std::cout << "  [NewStyle] 主构造函数 x=" << x << ", y=" << y << std::endl;
        }

        // 委托给主构造函数
        NewStyle() : NewStyle(0, 0) {
            std::cout << "  [NewStyle] 默认构造函数（委托）" << std::endl;
        }

        // 委托给主构造函数
        NewStyle(int x) : NewStyle(x, 0) {
            std::cout << "  [NewStyle] 单参数构造函数（委托）" << std::endl;
        }

        void print() const {
            std::cout << "  x = " << x_ << ", y = " << y_ << std::endl;
        }

    private:
        int x_, y_;
    };

    std::cout << "C++11 方式：" << std::endl;
    std::cout << "class NewStyle {" << std::endl;
    std::cout << "    NewStyle(int x, int y) : x_(x), y_(y) { }" << std::endl;
    std::cout << "    NewStyle() : NewStyle(0, 0) { }        // 委托" << std::endl;
    std::cout << "    NewStyle(int x) : NewStyle(x, 0) { }   // 委托" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n创建对象：" << std::endl;
    std::cout << "NewStyle():" << std::endl;
    NewStyle n1;
    n1.print();

    std::cout << "\nNewStyle(5):" << std::endl;
    NewStyle n2(5);
    n2.print();

    std::cout << "\nNewStyle(3, 7):" << std::endl;
    NewStyle n3(3, 7);
    n3.print();

    std::cout << "\n⭐ 委托构造函数减少代码重复，集中初始化逻辑" << std::endl;
}

void demonstrateDelegatingChain() {
    printSeparator("委托链和执行顺序");

    std::cout << "委托构造的执行顺序：" << std::endl;
    std::cout << "1. 先执行被委托的构造函数" << std::endl;
    std::cout << "2. 再执行委托构造函数的函数体" << std::endl;

    std::cout << "\n--- 执行顺序示例 ---" << std::endl << std::endl;

    class Widget {
    public:
        Widget(int a, int b, int c) : a_(a), b_(b), c_(c) {
            std::cout << "  1. 主构造函数执行" << std::endl;
        }

        Widget(int a, int b) : Widget(a, b, 0) {
            std::cout << "  2. 两参数构造函数体执行" << std::endl;
        }

        Widget(int a) : Widget(a, 0) {
            std::cout << "  3. 单参数构造函数体执行" << std::endl;
        }

        Widget() : Widget(0) {
            std::cout << "  4. 默认构造函数体执行" << std::endl;
        }

    private:
        int a_, b_, c_;
    };

    std::cout << "创建 Widget():" << std::endl;
    Widget w;

    std::cout << "\n委托链: Widget() -> Widget(0) -> Widget(0,0) -> Widget(0,0,0)" << std::endl;

    std::cout << "\n--- 注意事项 ---" << std::endl << std::endl;

    std::cout << "❌ 不能同时使用委托构造和成员初始化：" << std::endl;
    std::cout << "Widget(int a) : Widget(a, 0), c_(0) { }  // 错误！" << std::endl;

    std::cout << "\n✅ 委托构造必须是唯一的初始化器：" << std::endl;
    std::cout << "Widget(int a) : Widget(a, 0) { }  // 正确" << std::endl;
}

void demonstrateInheritingConstructors() {
    printSeparator("继承构造函数");

    std::cout << "继承构造函数：using Base::Base 继承基类构造函数" << std::endl;
    std::cout << "• 避免在派生类中重写所有构造函数" << std::endl;
    std::cout << "• 简化代码" << std::endl;
    std::cout << "• C++11 新特性" << std::endl;

    std::cout << "\n--- 问题：C++03 中的冗余 ---" << std::endl << std::endl;

    class Base {
    public:
        Base() : x_(0) {
            std::cout << "  [Base] 默认构造" << std::endl;
        }

        Base(int x) : x_(x) {
            std::cout << "  [Base] 构造 x=" << x << std::endl;
        }

        Base(int x, int y) : x_(x + y) {
            std::cout << "  [Base] 构造 x=" << x << " y=" << y << std::endl;
        }

    protected:
        int x_;
    };

    class DerivedOld : public Base {
    public:
        // C++03：必须手动转发所有构造函数
        DerivedOld() : Base() {}
        DerivedOld(int x) : Base(x) {}
        DerivedOld(int x, int y) : Base(x, y) {}
    };

    std::cout << "C++03 方式：" << std::endl;
    std::cout << "class DerivedOld : public Base {" << std::endl;
    std::cout << "    DerivedOld() : Base() {}" << std::endl;
    std::cout << "    DerivedOld(int x) : Base(x) {}" << std::endl;
    std::cout << "    DerivedOld(int x, int y) : Base(x, y) {}" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 解决：C++11 继承构造函数 ---" << std::endl << std::endl;

    class DerivedNew : public Base {
    public:
        using Base::Base;  // 继承所有基类构造函数
    };

    std::cout << "C++11 方式：" << std::endl;
    std::cout << "class DerivedNew : public Base {" << std::endl;
    std::cout << "    using Base::Base;  // 一行搞定！" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n创建对象：" << std::endl;
    std::cout << "DerivedNew():" << std::endl;
    DerivedNew d1;

    std::cout << "\nDerivedNew(42):" << std::endl;
    DerivedNew d2(42);

    std::cout << "\nDerivedNew(10, 20):" << std::endl;
    DerivedNew d3(10, 20);

    std::cout << "\n⭐ using Base::Base 自动继承所有基类构造函数" << std::endl;
}

void demonstrateInheritingWithMembers() {
    printSeparator("继承构造与派生类成员");

    std::cout << "当派生类有自己的成员时：" << std::endl;
    std::cout << "• 继承的构造函数不会初始化派生类成员" << std::endl;
    std::cout << "• 必须使用成员初始化器或默认值" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    class Base {
    public:
        Base(int x) : x_(x) {
            std::cout << "  [Base] x=" << x << std::endl;
        }

    protected:
        int x_;
    };

    class Derived : public Base {
    public:
        using Base::Base;  // 继承构造函数

        // 派生类新增成员需要默认值
        void print() const {
            std::cout << "  x=" << x_ << ", y=" << y_ << std::endl;
        }

    private:
        int y_ = 0;  // 非静态成员初始化器
    };

    std::cout << "class Derived : public Base {" << std::endl;
    std::cout << "    using Base::Base;" << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    int y_ = 0;  // 默认值" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n创建对象：" << std::endl;
    Derived d(42);
    d.print();

    std::cout << "\n⭐ 派生类成员使用默认值初始化" << std::endl;
}

void demonstratePracticalExample() {
    printSeparator("实际应用示例");

    std::cout << "场景：用户类的多种构造方式" << std::endl << std::endl;

    class User {
    public:
        // 主构造函数
        User(const std::string& name, int age, const std::string& email)
            : name_(name), age_(age), email_(email) {
            std::cout << "  [User] 创建完整用户" << std::endl;
            validate();
        }

        // 委托：无邮箱
        User(const std::string& name, int age)
            : User(name, age, "noemail@example.com") {
            std::cout << "  [User] 创建用户（默认邮箱）" << std::endl;
        }

        // 委托：仅名字
        User(const std::string& name)
            : User(name, 0) {
            std::cout << "  [User] 创建用户（默认年龄）" << std::endl;
        }

        // 委托：默认
        User()
            : User("Anonymous") {
            std::cout << "  [User] 创建匿名用户" << std::endl;
        }

        void print() const {
            std::cout << "  " << name_ << ", " << age_ << " 岁, " << email_ << std::endl;
        }

    private:
        void validate() {
            if (age_ < 0) age_ = 0;
            // 验证逻辑集中在主构造函数
        }

        std::string name_;
        int age_;
        std::string email_;
    };

    std::cout << "--- 创建用户 ---" << std::endl << std::endl;

    std::cout << "User():" << std::endl;
    User u1;
    u1.print();

    std::cout << "\nUser(\"Alice\"):" << std::endl;
    User u2("Alice");
    u2.print();

    std::cout << "\nUser(\"Bob\", 25):" << std::endl;
    User u3("Bob", 25);
    u3.print();

    std::cout << "\nUser(\"Charlie\", 30, \"charlie@example.com\"):" << std::endl;
    User u4("Charlie", 30, "charlie@example.com");
    u4.print();

    std::cout << "\n⭐ 委托构造函数让验证逻辑集中在一处" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 委托构造函数：" << std::endl << std::endl;

    std::cout << "1. 选择一个主构造函数" << std::endl;
    std::cout << "   • 包含所有参数" << std::endl;
    std::cout << "   • 集中初始化和验证逻辑" << std::endl;

    std::cout << "\n2. 其他构造函数委托给主构造函数" << std::endl;
    std::cout << "   • 提供默认参数" << std::endl;
    std::cout << "   • 减少重复" << std::endl;

    std::cout << "\n3. 避免循环委托" << std::endl;
    std::cout << "   ❌ A() : A(0) { }" << std::endl;
    std::cout << "   ❌ A(int) : A() { }  // 循环！" << std::endl;

    std::cout << "\n\n✅ 继承构造函数：" << std::endl << std::endl;

    std::cout << "1. 使用 using Base::Base;" << std::endl;
    std::cout << "   • 继承所有基类构造函数" << std::endl;

    std::cout << "\n2. 为派生类成员提供默认值" << std::endl;
    std::cout << "   int member_ = 0;  // 成员初始化器" << std::endl;

    std::cout << "\n3. 可以选择性覆盖" << std::endl;
    std::cout << "   • 定义同签名构造函数覆盖继承版本" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. 委托构造和成员初始化不能同时使用" << std::endl;
    std::cout << "2. 异常处理：被委托构造函数抛异常，委托构造函数体不执行" << std::endl;
    std::cout << "3. 继承构造不会继承 explicit/constexpr 属性" << std::endl;

    std::cout << "\n⭐ 这两个特性大大减少了构造函数的样板代码！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 委托构造和继承构造函数 ===" << std::endl;

    demonstrateDelegatingConstructors();
    demonstrateDelegatingChain();
    demonstrateInheritingConstructors();
    demonstrateInheritingWithMembers();
    demonstratePracticalExample();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 委托构造函数允许一个构造函数调用另一个" << std::endl;
    std::cout << "2. 减少代码重复，集中初始化逻辑" << std::endl;
    std::cout << "3. 被委托构造函数先执行，然后执行委托构造函数体" << std::endl;
    std::cout << "4. using Base::Base 继承基类所有构造函数" << std::endl;
    std::cout << "5. 继承构造不初始化派生类成员，需要默认值" << std::endl;
    std::cout << "6. 委托构造和成员初始化不能同时使用" << std::endl;
    std::cout << "7. 选择一个主构造函数，其他构造函数委托给它" << std::endl;
    std::cout << "8. 这两个特性简化了类的构造函数编写" << std::endl;
    std::cout << "\n委托和继承构造：减少样板代码的利器！" << std::endl;

    return 0;
}
