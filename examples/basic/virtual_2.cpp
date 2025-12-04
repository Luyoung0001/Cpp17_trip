/**
 * 示例: basic_virtual_2.cpp
 * 主题: 虚函数表和动态绑定机制
 *
 * 知识点:
 * - 虚函数表（vtable）的概念
 * - 虚指针（vptr）的作用
 * - 动态绑定的实现原理
 * - 虚函数的性能开销
 *
 * 编译运行:
 * make basic_virtual_2
 */

#include <iostream>
#include <iomanip>

// 不含虚函数的类
class NonVirtual {
public:
    void func() { std::cout << "NonVirtual::func()" << std::endl; }
    int data = 42;
};

// 含有虚函数的类
class WithVirtual {
public:
    virtual void func() { std::cout << "WithVirtual::func()" << std::endl; }
    int data = 42;
};

// 基类
class Base {
public:
    virtual void func1() { std::cout << "Base::func1()" << std::endl; }
    virtual void func2() { std::cout << "Base::func2()" << std::endl; }
    void nonVirtualFunc() { std::cout << "Base::nonVirtualFunc()" << std::endl; }

    int baseData = 100;
};

// 派生类
class Derived : public Base {
public:
    virtual void func1() override { std::cout << "Derived::func1()" << std::endl; }
    // func2 没有重写，将使用基类版本
    virtual void func3() { std::cout << "Derived::func3()" << std::endl; }

    int derivedData = 200;
};

// 演示虚函数表的存在
void demonstrateVTable() {
    std::cout << "=== 虚函数表的证明 ===" << std::endl << std::endl;

    // 1. 对象大小对比
    std::cout << "--- 对象大小对比 ---" << std::endl;
    std::cout << "sizeof(NonVirtual): " << sizeof(NonVirtual) << " bytes" << std::endl;
    std::cout << "sizeof(WithVirtual): " << sizeof(WithVirtual) << " bytes" << std::endl;
    std::cout << "sizeof(int): " << sizeof(int) << " bytes" << std::endl;
    std::cout << "sizeof(void*): " << sizeof(void*) << " bytes (虚指针大小)" << std::endl;
    std::cout << "\n说明: WithVirtual 多了 " << sizeof(void*)
              << " bytes，这就是虚指针（vptr）！" << std::endl;

    // 2. 继承层次的对象大小
    std::cout << "\n--- 继承层次的对象大小 ---" << std::endl;
    std::cout << "sizeof(Base): " << sizeof(Base) << " bytes" << std::endl;
    std::cout << "sizeof(Derived): " << sizeof(Derived) << " bytes" << std::endl;
    std::cout << "Derived 包含: vptr (8) + baseData (4) + derivedData (4) + padding" << std::endl;
}

// 演示动态绑定的工作原理
void demonstrateDynamicBinding() {
    std::cout << "\n\n=== 动态绑定工作原理 ===" << std::endl << std::endl;

    Base* ptr;
    Base baseObj;
    Derived derivedObj;

    std::cout << "--- 指向 Base 对象 ---" << std::endl;
    ptr = &baseObj;
    std::cout << "调用 func1(): ";
    ptr->func1();  // 运行时查找：ptr -> vptr -> vtable -> Base::func1
    std::cout << "调用 func2(): ";
    ptr->func2();

    std::cout << "\n--- 指向 Derived 对象 ---" << std::endl;
    ptr = &derivedObj;
    std::cout << "调用 func1(): ";
    ptr->func1();  // 运行时查找：ptr -> vptr -> vtable -> Derived::func1
    std::cout << "调用 func2(): ";
    ptr->func2();  // Derived 没重写，调用 Base::func2

    std::cout << "\n--- 非虚函数（静态绑定） ---" << std::endl;
    std::cout << "调用 nonVirtualFunc(): ";
    ptr->nonVirtualFunc();  // 编译期决定，调用 Base::nonVirtualFunc
}

// 演示多层继承的虚函数
class GrandChild : public Derived {
public:
    virtual void func1() override { std::cout << "GrandChild::func1()" << std::endl; }
    virtual void func2() override { std::cout << "GrandChild::func2()" << std::endl; }
    virtual void func3() override { std::cout << "GrandChild::func3()" << std::endl; }
    virtual void func4() { std::cout << "GrandChild::func4()" << std::endl; }
};

void demonstrateMultiLevel() {
    std::cout << "\n\n=== 多层继承的虚函数 ===" << std::endl << std::endl;

    GrandChild gc;
    Base* basePtr = &gc;
    Derived* derivedPtr = &gc;

    std::cout << "--- 通过 Base* 调用 ---" << std::endl;
    basePtr->func1();  // GrandChild::func1
    basePtr->func2();  // GrandChild::func2

    std::cout << "\n--- 通过 Derived* 调用 ---" << std::endl;
    derivedPtr->func1();  // GrandChild::func1
    derivedPtr->func3();  // GrandChild::func3

    std::cout << "\n--- 直接调用 ---" << std::endl;
    gc.func1();
    gc.func4();
}

// 可视化虚函数表结构
void visualizeVTable() {
    std::cout << "\n\n=== 虚函数表结构可视化 ===" << std::endl << std::endl;

    std::cout << "Base 类的内存布局:" << std::endl;
    std::cout << "┌─────────────────┐" << std::endl;
    std::cout << "│ vptr (8 bytes)  │ --> 指向 Base 的 vtable" << std::endl;
    std::cout << "├─────────────────┤" << std::endl;
    std::cout << "│ baseData (4 B)  │" << std::endl;
    std::cout << "└─────────────────┘" << std::endl;

    std::cout << "\nBase 的 vtable:" << std::endl;
    std::cout << "┌─────────────────┐" << std::endl;
    std::cout << "│ &Base::func1    │" << std::endl;
    std::cout << "├─────────────────┤" << std::endl;
    std::cout << "│ &Base::func2    │" << std::endl;
    std::cout << "└─────────────────┘" << std::endl;

    std::cout << "\nDerived 类的内存布局:" << std::endl;
    std::cout << "┌─────────────────┐" << std::endl;
    std::cout << "│ vptr (8 bytes)  │ --> 指向 Derived 的 vtable" << std::endl;
    std::cout << "├─────────────────┤" << std::endl;
    std::cout << "│ baseData (4 B)  │" << std::endl;
    std::cout << "├─────────────────┤" << std::endl;
    std::cout << "│ derivedData (4) │" << std::endl;
    std::cout << "└─────────────────┘" << std::endl;

    std::cout << "\nDerived 的 vtable:" << std::endl;
    std::cout << "┌──────────────────┐" << std::endl;
    std::cout << "│ &Derived::func1  │  (重写了)" << std::endl;
    std::cout << "├──────────────────┤" << std::endl;
    std::cout << "│ &Base::func2     │  (继承的)" << std::endl;
    std::cout << "├──────────────────┤" << std::endl;
    std::cout << "│ &Derived::func3  │  (新增的)" << std::endl;
    std::cout << "└──────────────────┘" << std::endl;
}

// 性能考虑
void performanceConsiderations() {
    std::cout << "\n\n=== 性能考虑 ===" << std::endl << std::endl;

    std::cout << "虚函数调用的开销：" << std::endl;
    std::cout << "1. 额外的内存开销：每个对象多一个 vptr (8 bytes)" << std::endl;
    std::cout << "2. 间接调用开销：需要两次指针解引用" << std::endl;
    std::cout << "   - obj.vptr -> vtable" << std::endl;
    std::cout << "   - vtable[index] -> 实际函数地址" << std::endl;
    std::cout << "3. 可能影响编译器优化（如内联）" << std::endl;
    std::cout << "\n但是：" << std::endl;
    std::cout << "- 开销通常很小，现代 CPU 对此优化很好" << std::endl;
    std::cout << "- 多态性带来的设计优势远大于性能损失" << std::endl;
    std::cout << "- 只在真正的性能热点才需要考虑避免虚函数" << std::endl;
}

int main() {
    std::cout << "=== 虚函数表和动态绑定机制 ===" << std::endl << std::endl;

    demonstrateVTable();
    demonstrateDynamicBinding();
    demonstrateMultiLevel();
    visualizeVTable();
    performanceConsiderations();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 每个含虚函数的类都有一个虚函数表（vtable）" << std::endl;
    std::cout << "2. 每个对象都有一个虚指针（vptr），指向类的 vtable" << std::endl;
    std::cout << "3. 虚函数调用通过 vptr 查找 vtable 实现动态绑定" << std::endl;
    std::cout << "4. 虚指针占用额外空间（通常 8 bytes）" << std::endl;
    std::cout << "5. 虚函数调用比普通函数调用略慢（两次指针解引用）" << std::endl;
    std::cout << "6. 虚函数表在编译期生成，运行期查表" << std::endl;

    return 0;
}
