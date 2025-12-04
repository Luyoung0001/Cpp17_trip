/**
 * 示例: basic_multi_3.cpp
 * 主题: 虚继承解决菱形继承问题
 *
 * 知识点:
 * - virtual 继承的语法
 * - 虚继承如何解决菱形继承问题
 * - 虚基类的初始化规则
 * - 虚继承的性能开销
 *
 * 编译运行:
 * make basic_multi_3
 */

#include <iostream>
#include <string>

// ========== 使用虚继承解决菱形继承 ==========

/*
 * 继承结构（使用虚继承）:
 *
 *           Person
 *         /virtual \virtual
 *    Student      Employee
 *         \        /
 *      TeachingAssistant
 *
 * 结果: TeachingAssistant 只有一份 Person！
 */

// 顶层基类
class Person {
public:
    Person(const std::string& name, int age)
        : name_(name), age_(age) {
        std::cout << "Person 构造: " << name_ << ", " << age_ << " 岁" << std::endl;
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

// 虚继承 Person
class Student : virtual public Person {  // 注意: virtual public
public:
    Student(const std::string& name, int age, int studentId)
        : Person(name, age), studentId_(studentId) {
        std::cout << "Student 构造: 学号 " << studentId_ << std::endl;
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

// 虚继承 Person
class Employee : virtual public Person {  // 注意: virtual public
public:
    Employee(const std::string& name, int age, double salary)
        : Person(name, age), salary_(salary) {
        std::cout << "Employee 构造: 工资 $" << salary_ << std::endl;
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

// 使用虚继承后，TeachingAssistant 只有一份 Person
class TeachingAssistant : public Student, public Employee {
public:
    // 重要: 必须直接初始化虚基类 Person！
    TeachingAssistant(const std::string& name, int age,
                     int studentId, double salary)
        : Person(name, age),           // 直接初始化虚基类
          Student(name, age, studentId), // 这里的 Person(name, age) 会被忽略
          Employee(name, age, salary)    // 这里的 Person(name, age) 也会被忽略
    {
        std::cout << "TeachingAssistant 构造" << std::endl;
    }

    // 现在可以直接访问 Person 的成员，没有二义性！
    void showInfo() const {
        std::cout << "\n=== 教学助理信息 ===" << std::endl;
        std::cout << "姓名: " << name_ << std::endl;  // OK! 没有二义性
        std::cout << "年龄: " << age_ << std::endl;
        std::cout << "学号: " << studentId_ << std::endl;
        std::cout << "工资: $" << salary_ << std::endl;
    }

    void doEverything() const {
        showPerson();  // OK! 没有二义性
        study();
        work();
    }

    ~TeachingAssistant() {
        std::cout << "~TeachingAssistant()" << std::endl;
    }
};

// ========== 可视化虚继承的内存布局 ==========

void visualizeVirtualInheritance() {
    std::cout << "=== 虚继承的内存布局 ===" << std::endl << std::endl;

    std::cout << "普通菱形继承:" << std::endl;
    std::cout << "TeachingAssistant 包含两份 Person（浪费）" << std::endl;

    std::cout << "\n虚继承:" << std::endl;
    std::cout << "TeachingAssistant 对象包含:" << std::endl;
    std::cout << "┌──────────────────────┐" << std::endl;
    std::cout << "│ Student 部分         │" << std::endl;
    std::cout << "│  ├─ vbptr (虚基指针)│ -> 指向共享的 Person" << std::endl;
    std::cout << "│  └─ studentId_      │" << std::endl;
    std::cout << "├──────────────────────┤" << std::endl;
    std::cout << "│ Employee 部分        │" << std::endl;
    std::cout << "│  ├─ vbptr (虚基指针)│ -> 指向共享的 Person" << std::endl;
    std::cout << "│  └─ salary_         │" << std::endl;
    std::cout << "├──────────────────────┤" << std::endl;
    std::cout << "│ 共享的 Person        │  <- 只有一份！" << std::endl;
    std::cout << "│  ├─ name_           │" << std::endl;
    std::cout << "│  └─ age_            │" << std::endl;
    std::cout << "└──────────────────────┘" << std::endl;

    std::cout << "\n虚基指针 (vbptr): 指向虚基类表，用于定位虚基类" << std::endl;
}

// 演示虚继承的优点
void demonstrateVirtualInheritance() {
    std::cout << "\n\n=== 虚继承解决二义性 ===" << std::endl << std::endl;

    TeachingAssistant ta("张三", 25, 20230001, 3000.0);

    std::cout << "\n--- 直接访问（无二义性） ---" << std::endl;
    ta.showInfo();

    std::cout << "\n--- 调用方法（无二义性） ---" << std::endl;
    ta.doEverything();

    std::cout << "\n--- 类型转换 ---" << std::endl;
    Person* person = &ta;  // OK! 没有二义性
    std::cout << "通过 Person* 调用: ";
    person->showPerson();

    Student* student = &ta;
    Employee* employee = &ta;

    // 所有指针都指向同一个 Person 子对象
    std::cout << "\nPerson* 地址: " << person << std::endl;
    std::cout << "通过 Student 到 Person: " << static_cast<Person*>(student) << std::endl;
    std::cout << "通过 Employee 到 Person: " << static_cast<Person*>(employee) << std::endl;
    std::cout << "它们都指向同一个 Person 子对象！" << std::endl;
}

// 构造顺序分析
void demonstrateConstructionOrder() {
    std::cout << "\n\n=== 虚继承的构造顺序 ===" << std::endl << std::endl;

    std::cout << "创建对象..." << std::endl;
    {
        TeachingAssistant ta("李四", 26, 20230002, 3500.0);
        std::cout << "\n对象创建完成" << std::endl;
    }
    std::cout << "\n对象已析构" << std::endl;

    std::cout << "\n说明:" << std::endl;
    std::cout << "构造顺序:" << std::endl;
    std::cout << "1. 虚基类 Person（最先构造）" << std::endl;
    std::cout << "2. Student（忽略其 Person 初始化）" << std::endl;
    std::cout << "3. Employee（忽略其 Person 初始化）" << std::endl;
    std::cout << "4. TeachingAssistant" << std::endl;
    std::cout << "\n析构顺序与构造相反" << std::endl;
}

// 虚基类初始化规则
void demonstrateVirtualBaseInit() {
    std::cout << "\n\n=== 虚基类初始化规则 ===" << std::endl << std::endl;

    std::cout << "重要规则:" << std::endl;
    std::cout << "1. 虚基类由最派生类直接初始化" << std::endl;
    std::cout << "2. 中间类的虚基类初始化会被忽略" << std::endl;
    std::cout << "3. 最派生类必须在初始化列表中显式调用虚基类构造函数" << std::endl;
    std::cout << "4. 如果不调用，使用虚基类的默认构造函数" << std::endl;

    std::cout << "\n示例:" << std::endl;
    std::cout << "TeachingAssistant(...) " << std::endl;
    std::cout << "    : Person(name, age),     // <- 这个有效" << std::endl;
    std::cout << "      Student(...),          // <- 其中的 Person(...) 被忽略" << std::endl;
    std::cout << "      Employee(...) { }      // <- 其中的 Person(...) 也被忽略" << std::endl;
}

// 对象大小分析
void analyzeObjectSize() {
    std::cout << "\n\n=== 对象大小分析 ===" << std::endl << std::endl;

    std::cout << "sizeof(Person): " << sizeof(Person) << " bytes" << std::endl;
    std::cout << "sizeof(Student): " << sizeof(Student) << " bytes" << std::endl;
    std::cout << "sizeof(Employee): " << sizeof(Employee) << " bytes" << std::endl;
    std::cout << "sizeof(TeachingAssistant): " << sizeof(TeachingAssistant) << " bytes" << std::endl;

    std::cout << "\n说明:" << std::endl;
    std::cout << "- 虚继承增加了虚基指针 (vbptr) 的开销" << std::endl;
    std::cout << "- 但避免了重复的 Person 数据" << std::endl;
    std::cout << "- 总体上可能比普通菱形继承小（取决于数据大小）" << std::endl;
}

// 性能考虑
void performanceConsiderations() {
    std::cout << "\n\n=== 性能考虑 ===" << std::endl << std::endl;

    std::cout << "虚继承的开销:" << std::endl;
    std::cout << "1. 每个虚基类需要一个虚基指针 (vbptr)" << std::endl;
    std::cout << "2. 访问虚基类成员需要额外的间接层（通过 vbptr）" << std::endl;
    std::cout << "3. 对象布局更复杂" << std::endl;
    std::cout << "4. 构造函数调用规则更复杂" << std::endl;

    std::cout << "\n何时使用虚继承:" << std::endl;
    std::cout << "1. 确实需要菱形继承结构" << std::endl;
    std::cout << "2. 逻辑上应该共享基类" << std::endl;
    std::cout << "3. 性能损失可以接受" << std::endl;

    std::cout << "\n替代方案（通常更好）:" << std::endl;
    std::cout << "1. 重新设计类层次，避免菱形继承" << std::endl;
    std::cout << "2. 使用组合代替继承" << std::endl;
    std::cout << "3. 使用接口（纯虚类）+ 实现分离" << std::endl;
}

int main() {
    std::cout << "=== 虚继承解决方案 ===" << std::endl << std::endl;

    visualizeVirtualInheritance();
    demonstrateVirtualInheritance();
    demonstrateConstructionOrder();
    demonstrateVirtualBaseInit();
    analyzeObjectSize();
    performanceConsiderations();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 虚继承语法: class Derived : virtual public Base { };" << std::endl;
    std::cout << "2. 虚继承确保菱形继承中基类只有一份" << std::endl;
    std::cout << "3. 虚基类由最派生类直接初始化" << std::endl;
    std::cout << "4. 虚继承消除了二义性" << std::endl;
    std::cout << "5. 虚继承有性能开销（虚基指针 + 间接访问）" << std::endl;
    std::cout << "6. 除非必要，优先考虑其他设计方案" << std::endl;
    std::cout << "7. C++ 标准库中 iostream 使用了虚继承" << std::endl;

    return 0;
}
