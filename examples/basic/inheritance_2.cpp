/**
 * 示例: basic_inheritance_2.cpp
 * 主题: 保护继承和私有继承
 *
 * 知识点:
 * - protected 继承的访问控制
 * - private 继承的访问控制
 * - 三种继承方式的对比
 * - 继承方式对成员访问权限的影响
 *
 * 编译运行:
 * make basic_inheritance_2
 */

#include <iostream>
#include <string>

// 基类
class Base {
public:
    void publicFunc() const {
        std::cout << "Base::publicFunc()" << std::endl;
    }

protected:
    void protectedFunc() const {
        std::cout << "Base::protectedFunc()" << std::endl;
    }

private:
    void privateFunc() const {
        std::cout << "Base::privateFunc()" << std::endl;
    }

public:
    int publicData = 1;
protected:
    int protectedData = 2;
private:
    int privateData = 3;
};

// 1. 公有继承（public inheritance）
class PublicDerived : public Base {
public:
    void test() {
        publicFunc();      // OK: public 成员保持 public
        protectedFunc();   // OK: protected 成员保持 protected
        // privateFunc();  // 错误：不能访问基类 private 成员

        std::cout << "publicData = " << publicData << std::endl;
        std::cout << "protectedData = " << protectedData << std::endl;
        // std::cout << privateData;  // 错误：不能访问
    }
};

// 2. 保护继承（protected inheritance）
class ProtectedDerived : protected Base {
public:
    void test() {
        publicFunc();      // OK: 变成 protected
        protectedFunc();   // OK: 保持 protected
        // privateFunc();  // 错误：不能访问基类 private 成员

        std::cout << "publicData = " << publicData << std::endl;
        std::cout << "protectedData = " << protectedData << std::endl;
    }
};

// 3. 私有继承（private inheritance）
class PrivateDerived : private Base {
public:
    void test() {
        publicFunc();      // OK: 变成 private
        protectedFunc();   // OK: 变成 private
        // privateFunc();  // 错误：不能访问基类 private 成员

        std::cout << "publicData = " << publicData << std::endl;
        std::cout << "protectedData = " << protectedData << std::endl;
    }
};

// 再次派生，观察访问权限的传递
class PublicDerived2 : public PublicDerived {
public:
    void test2() {
        publicFunc();      // OK: PublicDerived 的 public 成员
        protectedFunc();   // OK: PublicDerived 的 protected 成员
    }
};

class ProtectedDerived2 : public ProtectedDerived {
public:
    void test2() {
        publicFunc();      // OK: ProtectedDerived 的 protected 成员
        protectedFunc();   // OK: ProtectedDerived 的 protected 成员
    }
};

class PrivateDerived2 : public PrivateDerived {
public:
    void test2() {
        // publicFunc();   // 错误：PrivateDerived 的 private 成员
        // protectedFunc(); // 错误：PrivateDerived 的 private 成员
        std::cout << "PrivateDerived2 不能访问爷爷类的成员" << std::endl;
    }
};

// 私有继承的实际用例：实现 "has-a" 关系（包含）
class Engine {
public:
    void start() { std::cout << "引擎启动" << std::endl; }
    void stop() { std::cout << "引擎停止" << std::endl; }
};

// Car 私有继承 Engine，表示 Car "has-a" Engine（而不是 is-a）
class Car : private Engine {
public:
    void drive() {
        std::cout << "汽车开始行驶..." << std::endl;
        start();  // 内部使用 Engine 的功能
    }

    void park() {
        stop();   // 内部使用 Engine 的功能
        std::cout << "汽车停车" << std::endl;
    }
};

int main() {
    std::cout << "=== 三种继承方式对比 ===" << std::endl << std::endl;

    // 1. 公有继承
    std::cout << "--- 公有继承 ---" << std::endl;
    PublicDerived pd;
    pd.publicFunc();    // OK: public 成员在外部可访问
    pd.test();
    // pd.protectedFunc(); // 错误：protected 成员在外部不可访问
    std::cout << std::endl;

    // 2. 保护继承
    std::cout << "--- 保护继承 ---" << std::endl;
    ProtectedDerived protd;
    // protd.publicFunc();  // 错误：public 成员变成了 protected
    protd.test();
    std::cout << std::endl;

    // 3. 私有继承
    std::cout << "--- 私有继承 ---" << std::endl;
    PrivateDerived privd;
    // privd.publicFunc();  // 错误：public 成员变成了 private
    privd.test();
    std::cout << std::endl;

    // 4. is-a 关系的区别
    std::cout << "--- is-a 关系检查 ---" << std::endl;
    Base* basePtr;

    basePtr = &pd;       // OK: public 继承保持 is-a 关系
    std::cout << "PublicDerived 可以转换为 Base*" << std::endl;

    // basePtr = &protd; // 错误：protected 继承破坏了 is-a 关系
    // basePtr = &privd; // 错误：private 继承破坏了 is-a 关系
    std::cout << "ProtectedDerived 和 PrivateDerived 不能转换为 Base*" << std::endl;
    std::cout << std::endl;

    // 5. 私有继承的实际应用
    std::cout << "--- 私有继承实现 has-a 关系 ---" << std::endl;
    Car car;
    car.drive();
    car.park();
    // car.start();  // 错误：Engine 的接口被隐藏
    std::cout << std::endl;

    // 6. 再次派生
    std::cout << "--- 再次派生 ---" << std::endl;
    PublicDerived2 pd2;
    pd2.test2();
    std::cout << std::endl;

    ProtectedDerived2 protd2;
    protd2.test2();
    std::cout << std::endl;

    PrivateDerived2 privd2;
    privd2.test2();
    std::cout << std::endl;

    std::cout << "=== 知识点总结 ===" << std::endl;
    std::cout << "继承方式对比表：" << std::endl;
    std::cout << "┌──────────────┬────────────┬────────────┬────────────┐" << std::endl;
    std::cout << "│ 基类成员     │ public继承 │ protected  │ private    │" << std::endl;
    std::cout << "├──────────────┼────────────┼────────────┼────────────┤" << std::endl;
    std::cout << "│ public       │ public     │ protected  │ private    │" << std::endl;
    std::cout << "│ protected    │ protected  │ protected  │ private    │" << std::endl;
    std::cout << "│ private      │ 不可访问   │ 不可访问   │ 不可访问   │" << std::endl;
    std::cout << "└──────────────┴────────────┴────────────┴────────────┘" << std::endl;
    std::cout << "\n使用建议：" << std::endl;
    std::cout << "1. public 继承：表示 is-a 关系（最常用）" << std::endl;
    std::cout << "2. private 继承：表示 has-a 关系（用组合更好）" << std::endl;
    std::cout << "3. protected 继承：很少使用，不推荐" << std::endl;

    return 0;
}
