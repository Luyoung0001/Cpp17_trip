/**
 * 示例: basic_virtual_4.cpp
 * 主题: 协变返回类型
 *
 * 知识点:
 * - 协变返回类型的定义
 * - 重写虚函数时返回派生类指针/引用
 * - 实际应用场景（克隆模式等）
 * - 协变返回类型的限制
 *
 * 编译运行:
 * make basic_virtual_4
 */

#include <iostream>
#include <string>
#include <memory>

// ========== 基本协变返回类型示例 ==========

// 基类
class Animal {
public:
    virtual ~Animal() = default;

    // 虚函数返回 Animal*
    virtual Animal* clone() const {
        std::cout << "Animal::clone()" << std::endl;
        return new Animal(*this);
    }

    virtual void speak() const {
        std::cout << "Animal makes a sound" << std::endl;
    }
};

// 派生类：狗
class Dog : public Animal {
public:
    // 协变返回类型：返回 Dog* 而不是 Animal*
    virtual Dog* clone() const override {
        std::cout << "Dog::clone()" << std::endl;
        return new Dog(*this);
    }

    virtual void speak() const override {
        std::cout << "Dog barks: Woof!" << std::endl;
    }

    void wagTail() const {
        std::cout << "Dog wags tail" << std::endl;
    }
};

// 派生类：猫
class Cat : public Animal {
public:
    // 协变返回类型：返回 Cat*
    virtual Cat* clone() const override {
        std::cout << "Cat::clone()" << std::endl;
        return new Cat(*this);
    }

    virtual void speak() const override {
        std::cout << "Cat meows: Meow!" << std::endl;
    }

    void purr() const {
        std::cout << "Cat purrs" << std::endl;
    }
};

// ========== 工厂模式中的协变返回类型 ==========

class Product {
public:
    virtual ~Product() = default;
    virtual void use() const { std::cout << "Using Product" << std::endl; }
    virtual Product* create() const = 0;  // 工厂方法
};

class ConcreteProductA : public Product {
public:
    virtual void use() const override {
        std::cout << "Using ConcreteProductA" << std::endl;
    }

    // 协变返回类型
    virtual ConcreteProductA* create() const override {
        return new ConcreteProductA();
    }

    void specificMethodA() {
        std::cout << "ConcreteProductA specific method" << std::endl;
    }
};

class ConcreteProductB : public Product {
public:
    virtual void use() const override {
        std::cout << "Using ConcreteProductB" << std::endl;
    }

    // 协变返回类型
    virtual ConcreteProductB* create() const override {
        return new ConcreteProductB();
    }

    void specificMethodB() {
        std::cout << "ConcreteProductB specific method" << std::endl;
    }
};

// ========== 引用的协变返回类型 ==========

class Node {
public:
    virtual ~Node() = default;

    virtual Node& getRoot() {
        std::cout << "Node::getRoot()" << std::endl;
        return *this;
    }

    virtual void print() const {
        std::cout << "Node" << std::endl;
    }
};

class TreeNode : public Node {
public:
    // 协变返回类型：返回 TreeNode& 而不是 Node&
    virtual TreeNode& getRoot() override {
        std::cout << "TreeNode::getRoot()" << std::endl;
        return *this;
    }

    virtual void print() const override {
        std::cout << "TreeNode" << std::endl;
    }

    void treeSpecificMethod() {
        std::cout << "TreeNode specific method" << std::endl;
    }
};

// ========== 协变返回类型的限制 ==========

class Base {
public:
    virtual ~Base() = default;

    // 返回值类型
    virtual Base* method1() { return this; }

    // 不能协变返回值类型（不相关的类型）
    // virtual int method1() { return 0; }  // 错误！返回类型不协变
};

class Derived : public Base {
public:
    // OK: 协变返回类型
    virtual Derived* method1() override { return this; }

    // 以下都是错误的：
    // virtual Base method1() { return Base(); }  // 错误！不能返回值而不是指针
    // virtual Derived method1() { return *this; }  // 错误！不能返回值
};

// 演示基本协变返回类型
void demonstrateBasicCovariance() {
    std::cout << "=== 基本协变返回类型 ===" << std::endl << std::endl;

    Dog dog;
    Cat cat;

    // 1. 通过派生类指针调用
    std::cout << "--- 通过派生类指针调用 clone() ---" << std::endl;
    Dog* clonedDog = dog.clone();  // 返回 Dog*，不需要转换
    clonedDog->speak();
    clonedDog->wagTail();  // 可以调用 Dog 特有的方法
    delete clonedDog;

    std::cout << std::endl;

    Cat* clonedCat = cat.clone();  // 返回 Cat*
    clonedCat->speak();
    clonedCat->purr();  // 可以调用 Cat 特有的方法
    delete clonedCat;

    // 2. 通过基类指针调用
    std::cout << "\n--- 通过基类指针调用 clone() ---" << std::endl;
    Animal* animalPtr = &dog;
    Animal* clonedAnimal = animalPtr->clone();  // 返回 Animal*，实际是 Dog*
    clonedAnimal->speak();  // 多态调用
    // clonedAnimal->wagTail();  // 错误！Animal* 不能调用 Dog 的方法

    // 需要转换才能调用派生类方法
    if (Dog* dogPtr = dynamic_cast<Dog*>(clonedAnimal)) {
        dogPtr->wagTail();
    }

    delete clonedAnimal;
}

// 演示工厂模式
void demonstrateFactory() {
    std::cout << "\n\n=== 工厂模式中的协变返回类型 ===" << std::endl << std::endl;

    ConcreteProductA productA;
    ConcreteProductB productB;

    // 通过基类指针
    Product* products[] = {&productA, &productB};

    for (int i = 0; i < 2; ++i) {
        std::cout << "--- 产品 " << (i + 1) << " ---" << std::endl;
        Product* newProduct = products[i]->create();  // 工厂方法
        newProduct->use();
        delete newProduct;
    }

    // 通过派生类指针（享受协变返回类型的好处）
    std::cout << "\n--- 通过派生类指针 ---" << std::endl;
    ConcreteProductA* newA = productA.create();  // 直接返回 ConcreteProductA*
    newA->use();
    newA->specificMethodA();  // 不需要转换！
    delete newA;
}

// 演示引用的协变返回
void demonstrateReferenceCovariance() {
    std::cout << "\n\n=== 引用的协变返回类型 ===" << std::endl << std::endl;

    TreeNode treeNode;

    // 通过派生类引用
    std::cout << "--- 通过派生类引用 ---" << std::endl;
    TreeNode& root1 = treeNode.getRoot();  // 返回 TreeNode&
    root1.print();
    root1.treeSpecificMethod();

    // 通过基类引用
    std::cout << "\n--- 通过基类引用 ---" << std::endl;
    Node& nodeRef = treeNode;
    Node& root2 = nodeRef.getRoot();  // 返回 Node&，实际是 TreeNode&
    root2.print();  // 多态调用
    // root2.treeSpecificMethod();  // 错误！需要转换
}

// 协变返回类型的规则
void showRules() {
    std::cout << "\n\n=== 协变返回类型规则 ===" << std::endl << std::endl;

    std::cout << "协变返回类型的要求：" << std::endl;
    std::cout << "1. 基类虚函数返回 Base* 或 Base&" << std::endl;
    std::cout << "2. 派生类重写时可以返回 Derived* 或 Derived&" << std::endl;
    std::cout << "3. 返回类型必须是指针或引用（不能是值）" << std::endl;
    std::cout << "4. 派生类的返回类型必须是基类返回类型的子类" << std::endl;

    std::cout << "\n限制：" << std::endl;
    std::cout << "1. 不能返回值类型（只能是指针或引用）" << std::endl;
    std::cout << "2. 返回类型的继承关系必须匹配函数所在的类" << std::endl;
    std::cout << "3. cv 限定符（const/volatile）必须相同" << std::endl;

    std::cout << "\n优势：" << std::endl;
    std::cout << "1. 避免类型转换" << std::endl;
    std::cout << "2. 类型安全" << std::endl;
    std::cout << "3. 更清晰的接口" << std::endl;
    std::cout << "4. 符合直觉（clone 一个 Dog 应该返回 Dog*）" << std::endl;
}

int main() {
    std::cout << "=== 协变返回类型 ===" << std::endl << std::endl;

    demonstrateBasicCovariance();
    demonstrateFactory();
    demonstrateReferenceCovariance();
    showRules();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 协变返回类型允许重写虚函数时返回更具体的类型" << std::endl;
    std::cout << "2. 只适用于指针和引用，不适用于值类型" << std::endl;
    std::cout << "3. 常用于克隆模式、工厂模式等" << std::endl;
    std::cout << "4. 提高类型安全性，避免不必要的类型转换" << std::endl;
    std::cout << "5. 派生类的返回类型必须是基类返回类型的派生类" << std::endl;
    std::cout << "6. C++11 后可以用 override 关键字确保正确重写" << std::endl;

    return 0;
}
