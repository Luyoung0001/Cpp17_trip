/**
 * 示例: basic_virtual_3.cpp
 * 主题: 虚析构函数的重要性
 *
 * 知识点:
 * - 为什么基类需要虚析构函数
 * - 没有虚析构函数会导致的问题
 * - 资源泄漏的演示
 * - 正确的资源管理方式
 *
 * 编译运行:
 * make basic_virtual_3
 */

#include <iostream>
#include <string>

// ========== 错误示例：没有虚析构函数 ==========

class BaseWithoutVirtualDtor {
public:
    BaseWithoutVirtualDtor() {
        std::cout << "BaseWithoutVirtualDtor 构造" << std::endl;
        baseData_ = new int[10];
        std::cout << "  分配了基类资源 (int[10])" << std::endl;
    }

    ~BaseWithoutVirtualDtor() {  // 注意：不是虚析构函数！
        std::cout << "BaseWithoutVirtualDtor 析构" << std::endl;
        delete[] baseData_;
        std::cout << "  释放了基类资源" << std::endl;
    }

    void baseFunc() { std::cout << "BaseWithoutVirtualDtor::baseFunc()" << std::endl; }

private:
    int* baseData_;
};

class DerivedWithoutVirtualDtor : public BaseWithoutVirtualDtor {
public:
    DerivedWithoutVirtualDtor() {
        std::cout << "DerivedWithoutVirtualDtor 构造" << std::endl;
        derivedData_ = new std::string("派生类的资源");
        std::cout << "  分配了派生类资源 (string)" << std::endl;
    }

    ~DerivedWithoutVirtualDtor() {  // 这个析构函数可能不会被调用！
        std::cout << "DerivedWithoutVirtualDtor 析构" << std::endl;
        delete derivedData_;
        std::cout << "  释放了派生类资源" << std::endl;
    }

private:
    std::string* derivedData_;
};

// ========== 正确示例：有虚析构函数 ==========

class BaseWithVirtualDtor {
public:
    BaseWithVirtualDtor() {
        std::cout << "BaseWithVirtualDtor 构造" << std::endl;
        baseData_ = new int[10];
        std::cout << "  分配了基类资源 (int[10])" << std::endl;
    }

    virtual ~BaseWithVirtualDtor() {  // 虚析构函数
        std::cout << "BaseWithVirtualDtor 析构" << std::endl;
        delete[] baseData_;
        std::cout << "  释放了基类资源" << std::endl;
    }

    virtual void baseFunc() { std::cout << "BaseWithVirtualDtor::baseFunc()" << std::endl; }

private:
    int* baseData_;
};

class DerivedWithVirtualDtor : public BaseWithVirtualDtor {
public:
    DerivedWithVirtualDtor() {
        std::cout << "DerivedWithVirtualDtor 构造" << std::endl;
        derivedData_ = new std::string("派生类的资源");
        std::cout << "  分配了派生类资源 (string)" << std::endl;
    }

    ~DerivedWithVirtualDtor() override {
        std::cout << "DerivedWithVirtualDtor 析构" << std::endl;
        delete derivedData_;
        std::cout << "  释放了派生类资源" << std::endl;
    }

private:
    std::string* derivedData_;
};

// ========== 不需要继承的类：可以不用虚析构函数 ==========

class FinalClass {  // 不打算被继承
public:
    FinalClass() {
        data_ = new int[100];
        std::cout << "FinalClass 构造，分配资源" << std::endl;
    }

    ~FinalClass() {  // 不需要是虚析构函数
        delete[] data_;
        std::cout << "FinalClass 析构，释放资源" << std::endl;
    }

private:
    int* data_;
};

// 演示错误：没有虚析构函数导致的问题
void demonstrateProblem() {
    std::cout << "=== 错误示例：没有虚析构函数 ===" << std::endl << std::endl;

    std::cout << "--- 创建派生类对象 ---" << std::endl;
    BaseWithoutVirtualDtor* ptr = new DerivedWithoutVirtualDtor();

    std::cout << "\n--- 删除对象（通过基类指针） ---" << std::endl;
    delete ptr;  // 危险！只会调用基类析构函数

    std::cout << "\n问题: 派生类的析构函数没有被调用！" << std::endl;
    std::cout << "     派生类的资源泄漏了！" << std::endl;
    std::cout << "     (实际运行时可能看不到派生类析构输出)" << std::endl;
}

// 演示正确：有虚析构函数
void demonstrateSolution() {
    std::cout << "\n\n=== 正确示例：有虚析构函数 ===" << std::endl << std::endl;

    std::cout << "--- 创建派生类对象 ---" << std::endl;
    BaseWithVirtualDtor* ptr = new DerivedWithVirtualDtor();

    std::cout << "\n--- 删除对象（通过基类指针） ---" << std::endl;
    delete ptr;  // 正确！会调用派生类的析构函数，然后调用基类的

    std::cout << "\n正确: 先调用派生类析构，再调用基类析构" << std::endl;
    std::cout << "     所有资源都被正确释放！" << std::endl;
}

// 演示不同情况下的析构行为
void demonstrateDestructorBehavior() {
    std::cout << "\n\n=== 不同情况下的析构行为 ===" << std::endl;

    // 1. 通过派生类指针删除（总是正确的）
    std::cout << "\n--- 情况1: 通过派生类指针删除 ---" << std::endl;
    {
        DerivedWithoutVirtualDtor* derivedPtr = new DerivedWithoutVirtualDtor();
        delete derivedPtr;  // 正确，即使没有虚析构函数
    }

    // 2. 通过基类指针删除，无虚析构函数（错误）
    std::cout << "\n--- 情况2: 通过基类指针删除，无虚析构函数 (错误) ---" << std::endl;
    {
        BaseWithoutVirtualDtor* basePtr = new DerivedWithoutVirtualDtor();
        delete basePtr;  // 未定义行为！派生类资源泄漏
    }

    // 3. 通过基类指针删除，有虚析构函数（正确）
    std::cout << "\n--- 情况3: 通过基类指针删除，有虚析构函数 (正确) ---" << std::endl;
    {
        BaseWithVirtualDtor* basePtr = new DerivedWithVirtualDtor();
        delete basePtr;  // 正确！
    }

    // 4. 栈对象（总是正确的）
    std::cout << "\n--- 情况4: 栈对象（总是正确的） ---" << std::endl;
    {
        DerivedWithoutVirtualDtor obj;  // 栈对象
        std::cout << "离开作用域，自动析构..." << std::endl;
    }
}

// 规则总结
void showRules() {
    std::cout << "\n\n=== 虚析构函数规则 ===" << std::endl << std::endl;

    std::cout << "何时需要虚析构函数：" << std::endl;
    std::cout << "1. 如果类有虚函数 -> 几乎总是需要虚析构函数" << std::endl;
    std::cout << "2. 如果类打算作为基类使用 -> 需要虚析构函数" << std::endl;
    std::cout << "3. 如果会通过基类指针删除派生类对象 -> 必须有虚析构函数" << std::endl;

    std::cout << "\n何时不需要虚析构函数：" << std::endl;
    std::cout << "1. 类不打算被继承（可以用 final 关键字标记）" << std::endl;
    std::cout << "2. 类没有虚函数且不是基类" << std::endl;
    std::cout << "3. 只在栈上创建对象，从不通过指针删除" << std::endl;

    std::cout << "\n最佳实践：" << std::endl;
    std::cout << "1. 多态基类 -> 虚析构函数" << std::endl;
    std::cout << "2. 抽象基类 -> 虚析构函数" << std::endl;
    std::cout << "3. 非多态基类 -> 可能不需要（但通常没有坏处）" << std::endl;
    std::cout << "4. 叶子类/final类 -> 不需要虚析构函数" << std::endl;
    std::cout << "5. 实用工具类 -> 不需要虚析构函数" << std::endl;

    std::cout << "\n性能说明：" << std::endl;
    std::cout << "- 虚析构函数会增加虚函数表" << std::endl;
    std::cout << "- 如果类已经有其他虚函数，虚析构函数没有额外开销" << std::endl;
    std::cout << "- 如果类原本没有虚函数，虚析构函数会增加 vptr（8 bytes）" << std::endl;
}

int main() {
    std::cout << "=== 虚析构函数的重要性 ===" << std::endl << std::endl;

    demonstrateProblem();
    demonstrateSolution();
    demonstrateDestructorBehavior();
    showRules();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 如果通过基类指针删除派生类对象，基类必须有虚析构函数" << std::endl;
    std::cout << "2. 没有虚析构函数会导致派生类部分不被析构，造成资源泄漏" << std::endl;
    std::cout << "3. 这是 C++ 最常见的陷阱之一！" << std::endl;
    std::cout << "4. 经验法则: 有虚函数 = 需要虚析构函数" << std::endl;
    std::cout << "5. 使用 override 关键字可以明确标注重写的析构函数" << std::endl;
    std::cout << "6. 现代 C++ 更推荐使用智能指针，避免手动 delete" << std::endl;

    return 0;
}
