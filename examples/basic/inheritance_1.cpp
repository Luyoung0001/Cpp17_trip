/**
 * 示例: basic_inheritance_1.cpp
 * 主题: 公有继承基础
 *
 * 知识点:
 * - public 继承的基本语法
 * - 基类成员的访问权限
 * - 派生类对象的内存布局
 * - is-a 关系的体现
 *
 * 编译运行:
 * make basic_inheritance_1
 */

#include <iostream>
#include <string>

// 基类：动物
class Animal {
public:
    Animal(const std::string& name) : name_(name) {
        std::cout << "Animal 构造: " << name_ << std::endl;
    }

    void eat() const {
        std::cout << name_ << " 正在吃东西" << std::endl;
    }

    void sleep() const {
        std::cout << name_ << " 正在睡觉" << std::endl;
    }

    std::string getName() const { return name_; }

protected:
    std::string name_;  // protected: 派生类可以访问

private:
    int id_ = 0;        // private: 派生类不能直接访问
};

// 派生类：狗（公有继承）
class Dog : public Animal {
public:
    Dog(const std::string& name, const std::string& breed)
        : Animal(name), breed_(breed) {
        std::cout << "Dog 构造: " << name << ", 品种: " << breed_ << std::endl;
    }

    // 新增方法
    void bark() const {
        std::cout << name_ << " 汪汪叫！" << std::endl;  // 可以访问 protected 成员
    }

    void showInfo() const {
        std::cout << "狗的名字: " << getName() << ", 品种: " << breed_ << std::endl;
        // std::cout << id_;  // 错误！不能访问基类的 private 成员
    }

private:
    std::string breed_;
};

// 派生类：猫（公有继承）
class Cat : public Animal {
public:
    Cat(const std::string& name, int age)
        : Animal(name), age_(age) {
        std::cout << "Cat 构造: " << name << ", 年龄: " << age_ << std::endl;
    }

    void meow() const {
        std::cout << name_ << " 喵喵叫！" << std::endl;
    }

    void showAge() const {
        std::cout << getName() << " 的年龄是: " << age_ << " 岁" << std::endl;
    }

private:
    int age_;
};

int main() {
    std::cout << "=== 公有继承示例 ===" << std::endl << std::endl;

    // 1. 创建派生类对象
    std::cout << "--- 创建对象 ---" << std::endl;
    Dog dog("旺财", "金毛");
    std::cout << std::endl;

    Cat cat("咪咪", 3);
    std::cout << std::endl;

    // 2. 调用继承的方法
    std::cout << "--- 调用继承的方法 ---" << std::endl;
    dog.eat();      // 继承自 Animal
    dog.sleep();    // 继承自 Animal
    dog.bark();     // Dog 自己的方法
    std::cout << std::endl;

    cat.eat();      // 继承自 Animal
    cat.meow();     // Cat 自己的方法
    cat.showAge();
    std::cout << std::endl;

    // 3. is-a 关系：派生类对象可以当作基类对象使用
    std::cout << "--- is-a 关系 ---" << std::endl;
    Animal* animalPtr = &dog;  // 狗是一种动物
    animalPtr->eat();
    // animalPtr->bark();  // 错误！基类指针不能调用派生类的方法

    Animal& animalRef = cat;   // 猫也是一种动物
    animalRef.sleep();
    std::cout << std::endl;

    // 4. 对象大小
    std::cout << "--- 对象大小 ---" << std::endl;
    std::cout << "sizeof(Animal): " << sizeof(Animal) << " bytes" << std::endl;
    std::cout << "sizeof(Dog): " << sizeof(Dog) << " bytes" << std::endl;
    std::cout << "sizeof(Cat): " << sizeof(Cat) << " bytes" << std::endl;

    std::cout << "\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. public 继承表示 is-a 关系（狗是一种动物）" << std::endl;
    std::cout << "2. 派生类继承基类的 public 和 protected 成员" << std::endl;
    std::cout << "3. 派生类不能直接访问基类的 private 成员" << std::endl;
    std::cout << "4. 派生类对象可以赋值给基类指针或引用" << std::endl;
    std::cout << "5. 派生类对象包含基类子对象（所以体积更大）" << std::endl;

    return 0;
}
