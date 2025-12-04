/**
 * 示例: basic_multi_1.cpp
 * 主题: 基本多重继承
 *
 * 知识点:
 * - 多重继承的语法
 * - 从多个基类继承
 * - 多个基类的构造和析构顺序
 * - 成员名称的访问
 *
 * 编译运行:
 * make basic_multi_1
 */

#include <iostream>
#include <string>

// 基类 1：学生
class Student {
public:
    Student(const std::string& name, int studentId)
        : name_(name), studentId_(studentId) {
        std::cout << "Student 构造: " << name_ << std::endl;
    }

    void study() const {
        std::cout << name_ << " 正在学习" << std::endl;
    }

    void showStudentInfo() const {
        std::cout << "学生姓名: " << name_ << ", 学号: " << studentId_ << std::endl;
    }

    virtual ~Student() {
        std::cout << "~Student(): " << name_ << std::endl;
    }

protected:
    std::string name_;
    int studentId_;
};

// 基类 2：雇员
class Employee {
public:
    Employee(const std::string& company, double salary)
        : company_(company), salary_(salary) {
        std::cout << "Employee 构造: " << company_ << std::endl;
    }

    void work() const {
        std::cout << "在 " << company_ << " 工作" << std::endl;
    }

    void showEmployeeInfo() const {
        std::cout << "公司: " << company_ << ", 工资: $" << salary_ << std::endl;
    }

    virtual ~Employee() {
        std::cout << "~Employee(): " << company_ << std::endl;
    }

protected:
    std::string company_;
    double salary_;
};

// 多重继承：教学助理（既是学生又是雇员）
class TeachingAssistant : public Student, public Employee {
public:
    TeachingAssistant(const std::string& name, int studentId,
                     const std::string& company, double salary,
                     const std::string& course)
        : Student(name, studentId),
          Employee(company, salary),
          course_(course) {
        std::cout << "TeachingAssistant 构造: " << course_ << std::endl;
    }

    void teach() const {
        std::cout << name_ << " 正在教授 " << course_ << std::endl;
    }

    void showFullInfo() const {
        std::cout << "\n=== 教学助理信息 ===" << std::endl;
        showStudentInfo();
        showEmployeeInfo();
        std::cout << "课程: " << course_ << std::endl;
    }

    ~TeachingAssistant() {
        std::cout << "~TeachingAssistant(): " << course_ << std::endl;
    }

private:
    std::string course_;
};

// ========== 另一个例子：多功能设备 ==========

// 打印机接口
class Printer {
public:
    virtual void print(const std::string& document) {
        std::cout << "打印: " << document << std::endl;
    }

    virtual ~Printer() {
        std::cout << "~Printer()" << std::endl;
    }
};

// 扫描仪接口
class Scanner {
public:
    virtual void scan(const std::string& document) {
        std::cout << "扫描: " << document << std::endl;
    }

    virtual ~Scanner() {
        std::cout << "~Scanner()" << std::endl;
    }
};

// 传真机接口
class Fax {
public:
    virtual void sendFax(const std::string& number, const std::string& document) {
        std::cout << "发送传真到 " << number << ": " << document << std::endl;
    }

    virtual ~Fax() {
        std::cout << "~Fax()" << std::endl;
    }
};

// 多功能一体机（多重继承）
class MultiFunction : public Printer, public Scanner, public Fax {
public:
    MultiFunction(const std::string& model) : model_(model) {
        std::cout << "MultiFunction 构造: " << model_ << std::endl;
    }

    // 可以重写任何继承的虚函数
    virtual void print(const std::string& document) override {
        std::cout << "[" << model_ << "] 打印: " << document << std::endl;
    }

    // 新增功能
    void copyDocument(const std::string& document) {
        std::cout << "[" << model_ << "] 复印流程:" << std::endl;
        scan(document);
        print(document);
    }

    ~MultiFunction() {
        std::cout << "~MultiFunction(): " << model_ << std::endl;
    }

private:
    std::string model_;
};

// 演示基本多重继承
void demonstrateBasicMultipleInheritance() {
    std::cout << "=== 基本多重继承 ===" << std::endl << std::endl;

    std::cout << "--- 创建对象 ---" << std::endl;
    TeachingAssistant ta("张三", 20230001, "某大学", 3000.0, "C++ 编程");

    std::cout << "\n--- 调用方法 ---" << std::endl;
    ta.study();           // 来自 Student
    ta.work();            // 来自 Employee
    ta.teach();           // TeachingAssistant 自己的方法

    std::cout << "\n--- 显示信息 ---" << std::endl;
    ta.showFullInfo();

    std::cout << "\n--- 离开作用域（析构） ---" << std::endl;
}

// 演示构造和析构顺序
void demonstrateConstructionOrder() {
    std::cout << "\n\n=== 构造和析构顺序 ===" << std::endl << std::endl;

    std::cout << "创建对象..." << std::endl;
    {
        TeachingAssistant ta("李四", 20230002, "某大学", 3500.0, "数据结构");
        std::cout << "\n对象创建完成，即将析构..." << std::endl;
    }
    std::cout << "对象已析构" << std::endl;

    std::cout << "\n说明：" << std::endl;
    std::cout << "构造顺序: Student -> Employee -> TeachingAssistant" << std::endl;
    std::cout << "析构顺序: TeachingAssistant -> Employee -> Student" << std::endl;
    std::cout << "（按继承列表的顺序构造，反序析构）" << std::endl;
}

// 演示类型转换
void demonstrateTypeConversion() {
    std::cout << "\n\n=== 类型转换 ===" << std::endl << std::endl;

    TeachingAssistant ta("王五", 20230003, "某大学", 3200.0, "算法设计");

    // 可以转换为任一基类
    std::cout << "--- 转换为 Student* ---" << std::endl;
    Student* student = &ta;
    student->study();
    student->showStudentInfo();

    std::cout << "\n--- 转换为 Employee* ---" << std::endl;
    Employee* employee = &ta;
    employee->work();
    employee->showEmployeeInfo();

    // 基类指针不能调用派生类特有的方法
    // student->teach();  // 错误！
    // employee->teach(); // 错误！

    std::cout << "\n说明: 派生类对象可以隐式转换为任一基类指针/引用" << std::endl;
}

// 演示多功能设备
void demonstrateMultiFunctionDevice() {
    std::cout << "\n\n=== 多功能设备 ===" << std::endl << std::endl;

    std::cout << "--- 创建多功能一体机 ---" << std::endl;
    MultiFunction mfp("HP LaserJet Pro MFP");

    std::cout << "\n--- 使用各种功能 ---" << std::endl;
    mfp.print("重要文件.pdf");
    mfp.scan("合同.jpg");
    mfp.sendFax("123-456-7890", "报告.doc");
    mfp.copyDocument("会议记录.pdf");

    std::cout << "\n--- 通过接口指针调用 ---" << std::endl;
    Printer* printer = &mfp;
    printer->print("通过 Printer 接口打印");

    Scanner* scanner = &mfp;
    scanner->scan("通过 Scanner 接口扫描");

    Fax* fax = &mfp;
    fax->sendFax("987-654-3210", "通过 Fax 接口发送");

    std::cout << "\n--- 离开作用域 ---" << std::endl;
}

// 对象大小分析
void analyzeObjectSize() {
    std::cout << "\n\n=== 对象大小分析 ===" << std::endl << std::endl;

    std::cout << "sizeof(Student): " << sizeof(Student) << " bytes" << std::endl;
    std::cout << "sizeof(Employee): " << sizeof(Employee) << " bytes" << std::endl;
    std::cout << "sizeof(TeachingAssistant): " << sizeof(TeachingAssistant) << " bytes" << std::endl;

    std::cout << "\nsizeof(Printer): " << sizeof(Printer) << " bytes" << std::endl;
    std::cout << "sizeof(Scanner): " << sizeof(Scanner) << " bytes" << std::endl;
    std::cout << "sizeof(Fax): " << sizeof(Fax) << " bytes" << std::endl;
    std::cout << "sizeof(MultiFunction): " << sizeof(MultiFunction) << " bytes" << std::endl;

    std::cout << "\n说明: 多重继承的类包含所有基类的成员" << std::endl;
    std::cout << "      如果基类有虚函数，每个基类会有一个 vptr" << std::endl;
}

int main() {
    std::cout << "=== 基本多重继承 ===" << std::endl << std::endl;

    demonstrateBasicMultipleInheritance();
    demonstrateConstructionOrder();
    demonstrateTypeConversion();
    demonstrateMultiFunctionDevice();
    analyzeObjectSize();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 多重继承语法: class Derived : public Base1, public Base2 { };" << std::endl;
    std::cout << "2. 派生类包含所有基类的成员" << std::endl;
    std::cout << "3. 构造顺序：按继承列表顺序，析构顺序相反" << std::endl;
    std::cout << "4. 派生类对象可以转换为任一基类的指针/引用" << std::endl;
    std::cout << "5. 每个虚基类会增加一个虚指针（vptr）" << std::endl;
    std::cout << "6. 多重继承适合实现多个接口（Java/C# 的接口继承）" << std::endl;

    return 0;
}
