/**
 * 示例: basic_multi_2.cpp
 * 主题: 菱形继承问题（Diamond Problem）
 *
 * 知识点:
 * - 菱形继承导致的二义性问题
 * - 数据成员的重复
 * - 如何解决二义性
 * - 虚继承预告
 *
 * 编译运行:
 * make basic_multi_2
 */

#include <iostream>
#include <string>

// ========== 演示菱形继承问题 ==========

/*
 * 继承结构（菱形）:
 *
 *        Person
 *        /    \
 *   Student  Employee
 *        \    /
 *      TeachingAssistant
 *
 * 问题: TeachingAssistant 有两份 Person 的拷贝！
 */

// 顶层基类
class Person {
public:
    Person(const std::string& name, int age)
        : name_(name), age_(age) {
        std::cout << "Person 构造: " << name_ << std::endl;
    }

    void showPerson() const {
        std::cout << "姓名: " << name_ << ", 年龄: " << age_ << std::endl;
    }

    std::string getName() const { return name_; }
    int getAge() const { return age_; }

    virtual ~Person() {
        std::cout << "~Person(): " << name_ << std::endl;
    }

protected:
    std::string name_;
    int age_;
};

// 第一个派生类
class Student : public Person {
public:
    Student(const std::string& name, int age, int studentId)
        : Person(name, age), studentId_(studentId) {
        std::cout << "Student 构造: " << studentId_ << std::endl;
    }

    void study() const {
        std::cout << name_ << " (学号: " << studentId_ << ") 正在学习" << std::endl;
    }

    ~Student() {
        std::cout << "~Student()" << std::endl;
    }

protected:
    int studentId_;
};

// 第二个派生类
class Employee : public Person {
public:
    Employee(const std::string& name, int age, double salary)
        : Person(name, age), salary_(salary) {
        std::cout << "Employee 构造: " << salary_ << std::endl;
    }

    void work() const {
        std::cout << name_ << " (工资: $" << salary_ << ") 正在工作" << std::endl;
    }

    ~Employee() {
        std::cout << "~Employee()" << std::endl;
    }

protected:
    double salary_;
};

// 菱形继承的底部类
class TeachingAssistant : public Student, public Employee {
public:
    TeachingAssistant(const std::string& name, int age,
                     int studentId, double salary)
        : Student(name, age, studentId),  // 创建第一份 Person
          Employee(name, age, salary)    // 创建第二份 Person！
    {
        std::cout << "TeachingAssistant 构造" << std::endl;
    }

    // 尝试访问成员会有问题
    void showInfo() const {
        std::cout << "\n=== 教学助理信息 ===" << std::endl;

        // 二义性错误！编译器不知道使用哪个 name_
        // std::cout << "姓名: " << name_ << std::endl;  // 错误！

        // 必须明确指定是哪个基类的成员
        std::cout << "姓名(Student): " << Student::name_ << std::endl;
        std::cout << "姓名(Employee): " << Employee::name_ << std::endl;

        // 同样，调用方法也有二义性
        // showPerson();  // 错误！不知道调用哪个

        // 必须指定
        std::cout << "\nStudent 部分:" << std::endl;
        Student::showPerson();

        std::cout << "Employee 部分:" << std::endl;
        Employee::showPerson();

        // 派生类特有的成员没有问题
        std::cout << "\n学号: " << studentId_ << std::endl;
        std::cout << "工资: $" << salary_ << std::endl;
    }

    ~TeachingAssistant() {
        std::cout << "~TeachingAssistant()" << std::endl;
    }
};

// ========== 可视化内存布局 ==========

void visualizeMemoryLayout() {
    std::cout << "=== 菱形继承的内存布局 ===" << std::endl << std::endl;

    std::cout << "TeachingAssistant 对象包含:" << std::endl;
    std::cout << "┌──────────────────────┐" << std::endl;
    std::cout << "│ Student 部分         │" << std::endl;
    std::cout << "│  ├─ Person 数据1    │  <- 第一份 Person" << std::endl;
    std::cout << "│  │   ├─ name_       │" << std::endl;
    std::cout << "│  │   └─ age_        │" << std::endl;
    std::cout << "│  └─ studentId_      │" << std::endl;
    std::cout << "├──────────────────────┤" << std::endl;
    std::cout << "│ Employee 部分        │" << std::endl;
    std::cout << "│  ├─ Person 数据2    │  <- 第二份 Person（重复！）" << std::endl;
    std::cout << "│  │   ├─ name_       │" << std::endl;
    std::cout << "│  │   └─ age_        │" << std::endl;
    std::cout << "│  └─ salary_         │" << std::endl;
    std::cout << "└──────────────────────┘" << std::endl;

    std::cout << "\n问题:" << std::endl;
    std::cout << "1. Person 的数据被重复了两次（浪费内存）" << std::endl;
    std::cout << "2. 访问 Person 的成员有二义性" << std::endl;
    std::cout << "3. 逻辑上一个人应该只有一个姓名和年龄" << std::endl;
}

// 演示二义性问题
void demonstrateAmbiguity() {
    std::cout << "\n\n=== 二义性问题演示 ===" << std::endl << std::endl;

    TeachingAssistant ta("张三", 25, 20230001, 3000.0);

    ta.showInfo();

    // 类型转换的二义性
    std::cout << "\n--- 类型转换 ---" << std::endl;

    // 明确转换为 Student
    Student* student = &ta;
    std::cout << "作为 Student: ";
    student->showPerson();

    // 明确转换为 Employee
    Employee* employee = &ta;
    std::cout << "作为 Employee: ";
    employee->showPerson();

    // 转换为 Person 有二义性
    // Person* person = &ta;  // 错误！二义性
    // 必须明确指定通过哪个路径
    Person* person1 = static_cast<Student*>(&ta);
    Person* person2 = static_cast<Employee*>(&ta);

    std::cout << "\n通过 Student 路径到 Person: ";
    person1->showPerson();

    std::cout << "通过 Employee 路径到 Person: ";
    person2->showPerson();

    // 注意：person1 和 person2 指向不同的 Person 子对象！
    std::cout << "\nperson1 地址: " << person1 << std::endl;
    std::cout << "person2 地址: " << person2 << std::endl;
    std::cout << "它们指向不同的 Person 子对象！" << std::endl;
}

// 对象大小分析
void analyzeObjectSize() {
    std::cout << "\n\n=== 对象大小分析 ===" << std::endl << std::endl;

    std::cout << "sizeof(Person): " << sizeof(Person) << " bytes" << std::endl;
    std::cout << "sizeof(Student): " << sizeof(Student) << " bytes" << std::endl;
    std::cout << "sizeof(Employee): " << sizeof(Employee) << " bytes" << std::endl;
    std::cout << "sizeof(TeachingAssistant): " << sizeof(TeachingAssistant) << " bytes" << std::endl;

    std::cout << "\n分析:" << std::endl;
    std::cout << "TeachingAssistant 大小 ≈ Student 大小 + Employee 大小" << std::endl;
    std::cout << "因为包含了两份 Person 的数据" << std::endl;
}

// ========== 解决方案预览（不使用虚继承） ==========

// 解决方案1: 使用组合而不是继承
class PersonData {
public:
    PersonData(const std::string& name, int age)
        : name_(name), age_(age) {}

    std::string getName() const { return name_; }
    int getAge() const { return age_; }

private:
    std::string name_;
    int age_;
};

class BetterTeachingAssistant {
public:
    BetterTeachingAssistant(const std::string& name, int age,
                           int studentId, double salary)
        : person_(name, age),  // 只有一份 PersonData
          studentId_(studentId),
          salary_(salary) {}

    void showInfo() const {
        std::cout << "姓名: " << person_.getName() << std::endl;
        std::cout << "年龄: " << person_.getAge() << std::endl;
        std::cout << "学号: " << studentId_ << std::endl;
        std::cout << "工资: $" << salary_ << std::endl;
    }

private:
    PersonData person_;  // 组合：只有一份
    int studentId_;
    double salary_;
};

void demonstrateBetterDesign() {
    std::cout << "\n\n=== 使用组合的更好设计 ===" << std::endl << std::endl;

    BetterTeachingAssistant ta("李四", 26, 20230002, 3500.0);
    ta.showInfo();

    std::cout << "\nsizeof(BetterTeachingAssistant): "
              << sizeof(BetterTeachingAssistant) << " bytes" << std::endl;
    std::cout << "更小，因为只有一份 PersonData" << std::endl;
}

int main() {
    std::cout << "=== 菱形继承问题 ===" << std::endl << std::endl;

    visualizeMemoryLayout();
    demonstrateAmbiguity();
    analyzeObjectSize();
    demonstrateBetterDesign();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "菱形继承问题:" << std::endl;
    std::cout << "1. 顶层基类的数据被重复多份" << std::endl;
    std::cout << "2. 访问基类成员时有二义性" << std::endl;
    std::cout << "3. 类型转换到顶层基类也有二义性" << std::endl;

    std::cout << "\n解决方案:" << std::endl;
    std::cout << "1. 使用虚继承（下一个示例）" << std::endl;
    std::cout << "2. 使用组合代替继承（推荐）" << std::endl;
    std::cout << "3. 避免菱形继承结构（最推荐）" << std::endl;

    std::cout << "\n注意:" << std::endl;
    std::cout << "- 必须使用作用域解析符 (Base::member) 消除二义性" << std::endl;
    std::cout << "- 菱形继承通常表示设计有问题" << std::endl;
    std::cout << "- 优先考虑组合而不是多重继承" << std::endl;

    return 0;
}
