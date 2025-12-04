/**
 * 示例: cpp11_class_2.cpp
 * 主题: override 和 final 关键字
 *
 * 知识点:
 * - override 防止虚函数重写错误
 * - final 禁止继承和重写
 * - 编译期错误检测
 * - 提高代码安全性
 * - 实际应用场景
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_class_2
 */

#include <iostream>
#include <string>
#include <memory>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateOverride() {
    printSeparator("override 关键字");

    std::cout << "override: 明确标记重写的虚函数" << std::endl;
    std::cout << "• 编译期检查是否正确重写" << std::endl;
    std::cout << "• 防止拼写错误" << std::endl;
    std::cout << "• 防止签名不匹配" << std::endl;
    std::cout << "• C++11 新特性" << std::endl;

    std::cout << "\n--- 问题：C++03 中的隐蔽错误 ---" << std::endl << std::endl;

    class BaseOld {
    public:
        virtual void foo(int x) {
            std::cout << "  BaseOld::foo(" << x << ")" << std::endl;
        }

        virtual void bar() const {
            std::cout << "  BaseOld::bar() const" << std::endl;
        }

        virtual ~BaseOld() {}
    };

    class DerivedOld : public BaseOld {
    public:
        // 错误1：参数类型不同，不是重写而是重载！
        virtual void foo(double x) {
            std::cout << "  DerivedOld::foo(" << x << ")" << std::endl;
        }

        // 错误2：缺少 const，不是重写而是新函数！
        virtual void bar() {
            std::cout << "  DerivedOld::bar()" << std::endl;
        }
    };

    std::cout << "C++03 问题代码：" << std::endl;
    std::cout << "class BaseOld {" << std::endl;
    std::cout << "    virtual void foo(int x);" << std::endl;
    std::cout << "    virtual void bar() const;" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "class DerivedOld : public BaseOld {" << std::endl;
    std::cout << "    virtual void foo(double x);  // ❌ 不是重写！" << std::endl;
    std::cout << "    virtual void bar();           // ❌ 不是重写！" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n运行时问题：" << std::endl;
    BaseOld* ptr = new DerivedOld();
    ptr->foo(42);  // 调用 BaseOld::foo，而不是期望的 DerivedOld::foo
    ptr->bar();    // 调用 BaseOld::bar，而不是期望的 DerivedOld::bar
    delete ptr;

    std::cout << "\n--- 解决：C++11 override 关键字 ---" << std::endl << std::endl;

    class BaseNew {
    public:
        virtual void foo(int x) {
            std::cout << "  BaseNew::foo(" << x << ")" << std::endl;
        }

        virtual void bar() const {
            std::cout << "  BaseNew::bar() const" << std::endl;
        }

        virtual ~BaseNew() {}
    };

    class DerivedNew : public BaseNew {
    public:
        // ❌ 这些代码会导致编译错误：
        // void foo(double x) override;  // 错误：没有匹配的虚函数可重写
        // void bar() override;           // 错误：没有匹配的虚函数可重写

        // ✅ 正确的重写：
        void foo(int x) override {
            std::cout << "  DerivedNew::foo(" << x << ")" << std::endl;
        }

        void bar() const override {
            std::cout << "  DerivedNew::bar() const" << std::endl;
        }
    };

    std::cout << "C++11 正确代码：" << std::endl;
    std::cout << "class DerivedNew : public BaseNew {" << std::endl;
    std::cout << "    void foo(int x) override;      // ✅ 编译期检查" << std::endl;
    std::cout << "    void bar() const override;     // ✅ 编译期检查" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n运行正确：" << std::endl;
    BaseNew* ptr2 = new DerivedNew();
    ptr2->foo(42);
    ptr2->bar();
    delete ptr2;

    std::cout << "\n⭐ override 在编译期捕获重写错误" << std::endl;
}

void demonstrateFinal() {
    printSeparator("final 关键字");

    std::cout << "final: 禁止继承或重写" << std::endl;
    std::cout << "• final 类：不能被继承" << std::endl;
    std::cout << "• final 方法：不能被重写" << std::endl;
    std::cout << "• 编译期强制" << std::endl;
    std::cout << "• C++11 新特性" << std::endl;

    std::cout << "\n--- final 方法 ---" << std::endl << std::endl;

    class Base {
    public:
        virtual void foo() {
            std::cout << "  Base::foo()" << std::endl;
        }

        virtual void bar() final {  // 禁止重写
            std::cout << "  Base::bar() final" << std::endl;
        }

        virtual ~Base() {}
    };

    class Derived : public Base {
    public:
        void foo() override {  // OK，可以重写
            std::cout << "  Derived::foo()" << std::endl;
        }

        // void bar() override { }  // ❌ 编译错误：bar 是 final 的
    };

    std::cout << "class Base {" << std::endl;
    std::cout << "    virtual void foo();" << std::endl;
    std::cout << "    virtual void bar() final;  // 禁止重写" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "class Derived : public Base {" << std::endl;
    std::cout << "    void foo() override;  // ✅ OK" << std::endl;
    std::cout << "    // void bar() override;  // ❌ 错误！" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n调用：" << std::endl;
    Derived d;
    d.foo();
    d.bar();  // 调用 Base::bar()

    std::cout << "\n--- final 类 ---" << std::endl << std::endl;

    class FinalClass final {  // 禁止继承
    public:
        void method() {
            std::cout << "  FinalClass::method()" << std::endl;
        }
    };

    // class CannotDerive : public FinalClass {  // ❌ 编译错误
    // };

    std::cout << "class FinalClass final {  // 禁止继承" << std::endl;
    std::cout << "    void method();" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "// class CannotDerive : public FinalClass { };  // ❌ 错误！" << std::endl;

    FinalClass fc;
    fc.method();

    std::cout << "\n⭐ final 防止意外的继承或重写" << std::endl;
}

void demonstrateCombination() {
    printSeparator("override 和 final 组合");

    std::cout << "override 和 final 可以同时使用：" << std::endl;
    std::cout << "• override: 明确重写基类虚函数" << std::endl;
    std::cout << "• final: 禁止进一步重写" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    class Base {
    public:
        virtual void method() {
            std::cout << "  Base::method()" << std::endl;
        }

        virtual ~Base() {}
    };

    class Middle : public Base {
    public:
        void method() override final {  // 重写 Base，但禁止进一步重写
            std::cout << "  Middle::method() override final" << std::endl;
        }
    };

    class Derived : public Middle {
    public:
        // void method() override { }  // ❌ 编译错误：method 是 final 的
    };

    std::cout << "class Base {" << std::endl;
    std::cout << "    virtual void method();" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "class Middle : public Base {" << std::endl;
    std::cout << "    void method() override final;  // 重写但禁止再重写" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "class Derived : public Middle {" << std::endl;
    std::cout << "    // void method() override;  // ❌ 错误！" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n调用：" << std::endl;
    Derived d;
    d.method();  // 调用 Middle::method()

    std::cout << "\n⭐ override final 确保正确重写并防止进一步修改" << std::endl;
}

void demonstrateVirtualDestructor() {
    printSeparator("虚析构函数的 override");

    std::cout << "析构函数也可以使用 override 和 final：" << std::endl << std::endl;

    class Base {
    public:
        Base() { std::cout << "  [Base] 构造" << std::endl; }
        virtual ~Base() { std::cout << "  [Base] 析构" << std::endl; }
    };

    class Derived : public Base {
    public:
        Derived() { std::cout << "  [Derived] 构造" << std::endl; }
        ~Derived() override { std::cout << "  [Derived] 析构" << std::endl; }
    };

    class FinalDerived : public Derived {
    public:
        FinalDerived() { std::cout << "  [FinalDerived] 构造" << std::endl; }
        ~FinalDerived() override final {
            std::cout << "  [FinalDerived] 析构 override final" << std::endl;
        }
    };

    std::cout << "class Base {" << std::endl;
    std::cout << "    virtual ~Base();" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "class Derived : public Base {" << std::endl;
    std::cout << "    ~Derived() override;" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "class FinalDerived : public Derived {" << std::endl;
    std::cout << "    ~FinalDerived() override final;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n通过基类指针删除：" << std::endl;
    {
        std::unique_ptr<Base> ptr = std::make_unique<FinalDerived>();
    }  // 正确调用析构函数链

    std::cout << "\n⭐ override 确保析构函数正确重写" << std::endl;
}

void demonstratePracticalExample() {
    printSeparator("实际应用示例");

    std::cout << "场景：图形系统的类层次" << std::endl << std::endl;

    class Shape {
    public:
        virtual void draw() const = 0;
        virtual double area() const = 0;
        virtual ~Shape() {}
    };

    class Polygon : public Shape {
    public:
        void draw() const override {
            std::cout << "  [Polygon] 绘制多边形" << std::endl;
        }

        double area() const override = 0;  // 仍然是纯虚函数
    };

    class Rectangle : public Polygon {
    public:
        Rectangle(double w, double h) : width_(w), height_(h) {}

        void draw() const override final {  // 禁止进一步重写 draw
            std::cout << "  [Rectangle] 绘制矩形 " << width_ << "x" << height_ << std::endl;
        }

        double area() const override final {
            return width_ * height_;
        }

    private:
        double width_, height_;
    };

    class Circle final : public Shape {  // final 类，不能被继承
    public:
        Circle(double r) : radius_(r) {}

        void draw() const override {
            std::cout << "  [Circle] 绘制圆 r=" << radius_ << std::endl;
        }

        double area() const override {
            return 3.14159 * radius_ * radius_;
        }

    private:
        double radius_;
    };

    std::cout << "class Shape {" << std::endl;
    std::cout << "    virtual void draw() const = 0;" << std::endl;
    std::cout << "    virtual double area() const = 0;" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "class Rectangle : public Polygon {" << std::endl;
    std::cout << "    void draw() const override final;" << std::endl;
    std::cout << "    double area() const override final;" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "class Circle final : public Shape {" << std::endl;
    std::cout << "    void draw() const override;" << std::endl;
    std::cout << "    double area() const override;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n使用：" << std::endl;
    std::vector<std::unique_ptr<Shape>> shapes;
    shapes.push_back(std::make_unique<Rectangle>(5, 3));
    shapes.push_back(std::make_unique<Circle>(2));

    for (const auto& shape : shapes) {
        shape->draw();
        std::cout << "  面积: " << shape->area() << std::endl;
    }

    std::cout << "\n⭐ override 和 final 让设计意图更明确" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ override 关键字：" << std::endl << std::endl;

    std::cout << "1. 总是在重写虚函数时使用 override" << std::endl;
    std::cout << "   void method() override;  // 推荐" << std::endl;

    std::cout << "\n2. 防止常见错误" << std::endl;
    std::cout << "   • 拼写错误" << std::endl;
    std::cout << "   • const 不匹配" << std::endl;
    std::cout << "   • 参数类型不匹配" << std::endl;
    std::cout << "   • 返回类型不兼容" << std::endl;

    std::cout << "\n3. 提高代码可读性" << std::endl;
    std::cout << "   • 明确标记重写的函数" << std::endl;
    std::cout << "   • 易于理解继承关系" << std::endl;

    std::cout << "\n\n✅ final 关键字：" << std::endl << std::endl;

    std::cout << "1. 使用 final 防止意外继承" << std::endl;
    std::cout << "   class Utility final { };  // 工具类" << std::endl;

    std::cout << "\n2. 使用 final 方法优化性能" << std::endl;
    std::cout << "   • 编译器可以去虚化（devirtualization）" << std::endl;
    std::cout << "   • final 方法可以内联" << std::endl;

    std::cout << "\n3. 表达设计意图" << std::endl;
    std::cout << "   • 禁止不希望被修改的方法" << std::endl;
    std::cout << "   • 禁止不希望被继承的类" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. override 不改变函数访问权限" << std::endl;
    std::cout << "   • 重写函数可以改变访问级别" << std::endl;

    std::cout << "\n2. final 类仍然可以有虚函数" << std::endl;
    std::cout << "   • final 类的虚函数不能被重写（因为不能继承）" << std::endl;

    std::cout << "\n3. 不要过度使用 final" << std::endl;
    std::cout << "   • 限制了未来扩展性" << std::endl;
    std::cout << "   • 除非确实不需要扩展" << std::endl;

    std::cout << "\n4. override 不需要 virtual 关键字" << std::endl;
    std::cout << "   void method() override;  // 隐式 virtual" << std::endl;

    std::cout << "\n\n⭐ 性能优势：" << std::endl;
    std::cout << "  • final 方法可能被编译器内联" << std::endl;
    std::cout << "  • 去虚化优化" << std::endl;
    std::cout << "  • 消除虚函数调用开销" << std::endl;

    std::cout << "\n⭐ 代码安全性：" << std::endl;
    std::cout << "  • override 在编译期捕获错误" << std::endl;
    std::cout << "  • final 防止意外修改" << std::endl;
    std::cout << "  • 明确设计意图" << std::endl;
}

int main() {
    std::cout << "=== C++11: override 和 final 关键字 ===" << std::endl;

    demonstrateOverride();
    demonstrateFinal();
    demonstrateCombination();
    demonstrateVirtualDestructor();
    demonstratePracticalExample();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. override 明确标记重写的虚函数" << std::endl;
    std::cout << "2. override 在编译期检查重写是否正确" << std::endl;
    std::cout << "3. final 方法禁止进一步重写" << std::endl;
    std::cout << "4. final 类禁止被继承" << std::endl;
    std::cout << "5. override 和 final 可以同时使用" << std::endl;
    std::cout << "6. 总是使用 override 标记重写的函数" << std::endl;
    std::cout << "7. final 可以带来性能优化（去虚化）" << std::endl;
    std::cout << "8. 这些关键字提高了代码安全性和可读性" << std::endl;
    std::cout << "\noverride 和 final：让虚函数更安全、更清晰！" << std::endl;

    return 0;
}
