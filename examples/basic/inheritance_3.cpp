/**
 * 示例: basic_inheritance_3.cpp
 * 主题: 构造函数和析构函数的调用顺序
 *
 * 知识点:
 * - 构造函数的调用顺序：从基类到派生类
 * - 析构函数的调用顺序：从派生类到基类
 * - 初始化列表调用基类构造函数
 * - 成员对象的构造顺序
 *
 * 编译运行:
 * make basic_inheritance_3
 */

#include <iostream>
#include <string>

// 辅助类：观察成员对象的构造
class Component {
public:
    Component(const std::string& name) : name_(name) {
        std::cout << "    Component 构造: " << name_ << std::endl;
    }

    ~Component() {
        std::cout << "    Component 析构: " << name_ << std::endl;
    }

private:
    std::string name_;
};

// 基类
class Base {
public:
    Base() {
        std::cout << "  Base 默认构造函数" << std::endl;
    }

    Base(int value) : value_(value) {
        std::cout << "  Base 构造函数: value = " << value_ << std::endl;
    }

    ~Base() {
        std::cout << "  Base 析构函数" << std::endl;
    }

protected:
    int value_ = 0;
};

// 中间派生类
class Middle : public Base {
public:
    Middle() : Base(), comp1_("Middle-comp1") {
        std::cout << "  Middle 默认构造函数" << std::endl;
    }

    Middle(int value) : Base(value), comp1_("Middle-comp1") {
        std::cout << "  Middle 构造函数: value = " << value << std::endl;
    }

    ~Middle() {
        std::cout << "  Middle 析构函数" << std::endl;
    }

private:
    Component comp1_;
};

// 最终派生类
class Derived : public Middle {
public:
    Derived() : Middle(), comp2_("Derived-comp2"), comp3_("Derived-comp3") {
        std::cout << "  Derived 默认构造函数" << std::endl;
    }

    Derived(int value)
        : Middle(value), comp2_("Derived-comp2"), comp3_("Derived-comp3") {
        std::cout << "  Derived 构造函数: value = " << value << std::endl;
    }

    ~Derived() {
        std::cout << "  Derived 析构函数" << std::endl;
    }

private:
    Component comp2_;
    Component comp3_;
};

// 演示构造顺序的另一个例子
class A {
public:
    A() { std::cout << "A 构造" << std::endl; }
    ~A() { std::cout << "A 析构" << std::endl; }
};

class B {
public:
    B() { std::cout << "B 构造" << std::endl; }
    ~B() { std::cout << "B 析构" << std::endl; }
};

class C : public A {
public:
    C() : member_b_() {
        std::cout << "C 构造" << std::endl;
    }
    ~C() {
        std::cout << "C 析构" << std::endl;
    }

private:
    B member_b_;  // 成员对象
};

// 演示初始化列表的重要性
class BaseWithoutDefault {
public:
    // 注意：没有默认构造函数
    BaseWithoutDefault(int x) : x_(x) {
        std::cout << "BaseWithoutDefault 构造: x = " << x_ << std::endl;
    }

    ~BaseWithoutDefault() {
        std::cout << "BaseWithoutDefault 析构" << std::endl;
    }

private:
    int x_;
};

class DerivedMustCallBase : public BaseWithoutDefault {
public:
    // 必须在初始化列表中调用基类构造函数
    DerivedMustCallBase(int x, int y)
        : BaseWithoutDefault(x), y_(y) {  // 必须显式调用
        std::cout << "DerivedMustCallBase 构造: y = " << y_ << std::endl;
    }

    ~DerivedMustCallBase() {
        std::cout << "DerivedMustCallBase 析构" << std::endl;
    }

private:
    int y_;
};

int main() {
    std::cout << "=== 构造和析构顺序示例 ===" << std::endl << std::endl;

    // 1. 基本构造/析构顺序
    std::cout << "--- 示例 1: 创建和销毁 Derived 对象 ---" << std::endl;
    {
        std::cout << "开始构造：" << std::endl;
        Derived d(42);
        std::cout << "\n对象已创建，即将离开作用域..." << std::endl;
    }  // d 在这里被销毁
    std::cout << "对象已销毁" << std::endl << std::endl;

    // 2. 观察构造顺序
    std::cout << "--- 示例 2: 构造顺序详解 ---" << std::endl;
    std::cout << "构造顺序：" << std::endl;
    std::cout << "1. 基类 (Base)" << std::endl;
    std::cout << "2. 基类的成员对象" << std::endl;
    std::cout << "3. 中间派生类 (Middle)" << std::endl;
    std::cout << "4. 中间派生类的成员对象 (comp1_)" << std::endl;
    std::cout << "5. 最终派生类 (Derived)" << std::endl;
    std::cout << "6. 最终派生类的成员对象 (comp2_, comp3_)" << std::endl;
    std::cout << "\n析构顺序正好相反！" << std::endl << std::endl;

    // 3. 另一个例子
    std::cout << "--- 示例 3: 基类和成员对象 ---" << std::endl;
    {
        C c;
    }
    std::cout << std::endl;

    // 4. 必须显式调用基类构造函数
    std::cout << "--- 示例 4: 基类没有默认构造函数 ---" << std::endl;
    {
        DerivedMustCallBase obj(10, 20);
    }
    std::cout << std::endl;

    // 5. 多个对象的构造和析构
    std::cout << "--- 示例 5: 多个对象 ---" << std::endl;
    {
        Derived d1(1);
        std::cout << "\n---" << std::endl;
        Derived d2(2);
        std::cout << "\n两个对象都已构造完成" << std::endl;
    }
    std::cout << "\n两个对象都已析构（d2 先析构，d1 后析构）" << std::endl << std::endl;

    std::cout << "=== 知识点总结 ===" << std::endl;
    std::cout << "\n构造顺序（从上到下）：" << std::endl;
    std::cout << "1. 基类的构造函数" << std::endl;
    std::cout << "2. 成员对象的构造函数（按声明顺序，不是初始化列表顺序）" << std::endl;
    std::cout << "3. 派生类自己的构造函数体" << std::endl;

    std::cout << "\n析构顺序（正好相反）：" << std::endl;
    std::cout << "1. 派生类的析构函数体" << std::endl;
    std::cout << "2. 成员对象的析构函数（与构造顺序相反）" << std::endl;
    std::cout << "3. 基类的析构函数" << std::endl;

    std::cout << "\n重要规则：" << std::endl;
    std::cout << "1. 基类先构造，派生类后构造" << std::endl;
    std::cout << "2. 析构顺序与构造顺序相反" << std::endl;
    std::cout << "3. 成员对象按声明顺序构造（注意不是初始化列表顺序！）" << std::endl;
    std::cout << "4. 如果基类没有默认构造函数，必须在初始化列表中显式调用" << std::endl;
    std::cout << "5. 栈上对象按后进先出（LIFO）顺序析构" << std::endl;

    return 0;
}
