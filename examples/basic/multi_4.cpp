/**
 * 示例: basic_multi_4.cpp
 * 主题: 混入（Mixin）模式
 *
 * 知识点:
 * - 使用多重继承实现混入模式
 * - 功能性基类的组合
 * - 避免菱形继承的混入设计
 * - 模板混入（CRTP）
 *
 * 编译运行:
 * make basic_multi_4
 */

#include <iostream>
#include <string>
#include <sstream>

// ========== 基本混入模式 ==========

// Mixin 1: 可序列化
class Serializable {
public:
    virtual std::string serialize() const {
        return "Serializable::serialize()";
    }

    virtual ~Serializable() = default;
};

// Mixin 2: 可打印
class Printable {
public:
    virtual void print() const {
        std::cout << "Printable::print()" << std::endl;
    }

    virtual ~Printable() = default;
};

// Mixin 3: 可克隆
class Clonable {
public:
    virtual Clonable* clone() const = 0;
    virtual ~Clonable() = default;
};

// 基础实体类
class Entity {
public:
    Entity(int id, const std::string& name)
        : id_(id), name_(name) {}

    int getId() const { return id_; }
    std::string getName() const { return name_; }

    virtual ~Entity() = default;

protected:
    int id_;
    std::string name_;
};

// 混入多个功能：可序列化 + 可打印 + 可克隆
class User : public Entity, public Serializable, public Printable, public Clonable {
public:
    User(int id, const std::string& name, const std::string& email)
        : Entity(id, name), email_(email) {}

    // 实现序列化
    virtual std::string serialize() const override {
        std::ostringstream oss;
        oss << "User{id=" << id_ << ", name=" << name_ << ", email=" << email_ << "}";
        return oss.str();
    }

    // 实现打印
    virtual void print() const override {
        std::cout << "User: " << name_ << " (ID: " << id_ << ", Email: " << email_ << ")" << std::endl;
    }

    // 实现克隆
    virtual User* clone() const override {
        return new User(*this);
    }

private:
    std::string email_;
};

// 只混入部分功能
class Product : public Entity, public Serializable {
public:
    Product(int id, const std::string& name, double price)
        : Entity(id, name), price_(price) {}

    virtual std::string serialize() const override {
        std::ostringstream oss;
        oss << "Product{id=" << id_ << ", name=" << name_ << ", price=$" << price_ << "}";
        return oss.str();
    }

private:
    double price_;
};

// ========== 模板混入（CRTP - Curiously Recurring Template Pattern）==========

// 日志混入
template<typename Derived>
class Loggable {
public:
    void log(const std::string& message) const {
        std::cout << "[" << static_cast<const Derived*>(this)->getName()
                  << "] " << message << std::endl;
    }
};

// 可比较混入
template<typename Derived>
class Comparable {
public:
    bool operator<(const Derived& other) const {
        return static_cast<const Derived*>(this)->getId() < other.getId();
    }

    bool operator>(const Derived& other) const {
        return other < *static_cast<const Derived*>(this);
    }

    bool operator==(const Derived& other) const {
        return static_cast<const Derived*>(this)->getId() == other.getId();
    }

    bool operator!=(const Derived& other) const {
        return !(*this == other);
    }
};

// 使用模板混入
class Student : public Entity,
                public Loggable<Student>,
                public Comparable<Student>,
                public Printable {
public:
    Student(int id, const std::string& name, double gpa)
        : Entity(id, name), gpa_(gpa) {}

    double getGPA() const { return gpa_; }

    virtual void print() const override {
        std::cout << "Student: " << name_ << " (ID: " << id_ << ", GPA: " << gpa_ << ")" << std::endl;
    }

private:
    double gpa_;
};

// ========== 功能混入示例 ==========

// 时间戳混入
class Timestamped {
public:
    Timestamped() : timestamp_(getCurrentTime()) {}

    std::string getTimestamp() const { return timestamp_; }

protected:
    static std::string getCurrentTime() {
        // 简化版，实际应使用 chrono
        return "2025-11-21 10:00:00";
    }

private:
    std::string timestamp_;
};

// 可观察混入（简化的观察者模式）
class Observable {
public:
    void addObserver(const std::string& observer) {
        std::cout << "添加观察者: " << observer << std::endl;
    }

    void notify(const std::string& event) {
        std::cout << "通知所有观察者: " << event << std::endl;
    }
};

// 完整示例：带时间戳和可观察的文档
class Document : public Timestamped, public Observable {
public:
    Document(const std::string& title) : title_(title) {
        std::cout << "创建文档: " << title_ << " 于 " << getTimestamp() << std::endl;
    }

    void edit(const std::string& content) {
        content_ = content;
        notify("文档已编辑: " + title_);
    }

    void show() const {
        std::cout << "\n=== 文档 ===" << std::endl;
        std::cout << "标题: " << title_ << std::endl;
        std::cout << "内容: " << content_ << std::endl;
        std::cout << "创建时间: " << getTimestamp() << std::endl;
    }

private:
    std::string title_;
    std::string content_;
};

// 演示基本混入
void demonstrateBasicMixin() {
    std::cout << "=== 基本混入模式 ===" << std::endl << std::endl;

    User user(1, "Alice", "alice@example.com");

    std::cout << "--- 使用 Printable 功能 ---" << std::endl;
    user.print();

    std::cout << "\n--- 使用 Serializable 功能 ---" << std::endl;
    std::cout << user.serialize() << std::endl;

    std::cout << "\n--- 使用 Clonable 功能 ---" << std::endl;
    User* clone = user.clone();
    clone->print();
    delete clone;

    std::cout << "\n--- Product 只有部分功能 ---" << std::endl;
    Product product(101, "Laptop", 999.99);
    std::cout << product.serialize() << std::endl;
    // product.print();  // 错误！Product 没有继承 Printable
    // product.clone();  // 错误！Product 没有继承 Clonable
}

// 演示模板混入
void demonstrateTemplateMixin() {
    std::cout << "\n\n=== 模板混入（CRTP）===" << std::endl << std::endl;

    Student s1(1001, "Bob", 3.8);
    Student s2(1002, "Charlie", 3.9);

    std::cout << "--- Printable 功能 ---" << std::endl;
    s1.print();
    s2.print();

    std::cout << "\n--- Loggable 功能 ---" << std::endl;
    s1.log("开始学习");
    s2.log("完成作业");

    std::cout << "\n--- Comparable 功能 ---" << std::endl;
    std::cout << "s1 < s2: " << (s1 < s2 ? "true" : "false") << std::endl;
    std::cout << "s1 == s2: " << (s1 == s2 ? "true" : "false") << std::endl;
    std::cout << "s1 != s2: " << (s1 != s2 ? "true" : "false") << std::endl;
}

// 演示功能混入
void demonstrateFunctionalMixin() {
    std::cout << "\n\n=== 功能混入 ===" << std::endl << std::endl;

    Document doc("技术报告.docx");

    std::cout << "\n--- 添加观察者 ---" << std::endl;
    doc.addObserver("用户1");
    doc.addObserver("用户2");

    std::cout << "\n--- 编辑文档 ---" << std::endl;
    doc.edit("这是文档的新内容。");

    std::cout << "\n--- 显示文档 ---" << std::endl;
    doc.show();
}

// 混入模式的优缺点
void showProsAndCons() {
    std::cout << "\n\n=== 混入模式的优缺点 ===" << std::endl << std::endl;

    std::cout << "优点:" << std::endl;
    std::cout << "1. 代码复用：多个类可以共享相同的功能" << std::endl;
    std::cout << "2. 灵活组合：可以任意组合需要的功能" << std::endl;
    std::cout << "3. 单一职责：每个混入类只负责一个功能" << std::endl;
    std::cout << "4. 避免重复：不需要在每个类中重写相同代码" << std::endl;

    std::cout << "\n缺点:" << std::endl;
    std::cout << "1. 多重继承的复杂性" << std::endl;
    std::cout << "2. 可能的菱形继承（需要小心设计）" << std::endl;
    std::cout << "3. 增加类的体积" << std::endl;
    std::cout << "4. 编译时间可能增加（模板混入）" << std::endl;

    std::cout << "\n最佳实践:" << std::endl;
    std::cout << "1. 混入类应该是功能性的（提供行为）" << std::endl;
    std::cout << "2. 混入类应该是无状态的或状态很少" << std::endl;
    std::cout << "3. 避免混入类之间的依赖" << std::endl;
    std::cout << "4. 混入类通常是纯虚类或提供默认实现" << std::endl;
    std::cout << "5. 使用接口隔离原则：小而专注的混入" << std::endl;

    std::cout << "\n何时使用混入:" << std::endl;
    std::cout << "1. 多个不相关的类需要相同的功能" << std::endl;
    std::cout << "2. 功能是正交的（彼此独立）" << std::endl;
    std::cout << "3. 避免深层次的继承层次" << std::endl;
    std::cout << "4. 需要灵活的功能组合" << std::endl;

    std::cout << "\n替代方案:" << std::endl;
    std::cout << "1. 组合（通常更好）" << std::endl;
    std::cout << "2. 装饰器模式" << std::endl;
    std::cout << "3. 策略模式" << std::endl;
    std::cout << "4. C++20 的概念（Concepts）" << std::endl;
}

int main() {
    std::cout << "=== 混入（Mixin）模式 ===" << std::endl << std::endl;

    demonstrateBasicMixin();
    demonstrateTemplateMixin();
    demonstrateFunctionalMixin();
    showProsAndCons();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 混入是一种通过多重继承实现代码复用的技术" << std::endl;
    std::cout << "2. 混入类提供特定功能，不是完整的对象" << std::endl;
    std::cout << "3. 模板混入（CRTP）提供编译期多态" << std::endl;
    std::cout << "4. 混入类应该正交（相互独立）" << std::endl;
    std::cout << "5. 避免混入类形成菱形继承" << std::endl;
    std::cout << "6. 混入适合横切关注点（如日志、序列化等）" << std::endl;
    std::cout << "7. 现代 C++ 倾向于用组合代替多重继承" << std::endl;

    return 0;
}
