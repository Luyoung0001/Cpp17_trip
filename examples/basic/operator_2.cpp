/**
 * 示例: basic_operator_2.cpp
 * 主题: 流运算符重载
 *
 * 知识点:
 * - 重载 << 和 >> 运算符
 * - 必须使用非成员函数
 * - 返回流引用支持链式调用
 * - 友元函数访问私有成员
 *
 * 编译运行:
 * make basic_operator_2
 */

#include <iostream>
#include <string>

// Point 类
class Point {
public:
    Point(double x = 0, double y = 0) : x_(x), y_(y) {}

    // 声明友元函数
    friend std::ostream& operator<<(std::ostream& os, const Point& p);
    friend std::istream& operator>>(std::istream& is, Point& p);

    double getX() const { return x_; }
    double getY() const { return y_; }

private:
    double x_, y_;
};

// 输出流运算符（必须是非成员函数）
std::ostream& operator<<(std::ostream& os, const Point& p) {
    os << "(" << p.x_ << ", " << p.y_ << ")";
    return os;  // 返回流引用支持链式调用
}

// 输入流运算符
std::istream& operator>>(std::istream& is, Point& p) {
    char ch;
    is >> ch;  // 读取 '('
    is >> p.x_;
    is >> ch;  // 读取 ','
    is >> p.y_;
    is >> ch;  // 读取 ')'
    return is;
}

// Person 类
class Person {
public:
    Person(const std::string& name = "", int age = 0)
        : name_(name), age_(age) {}

    // 不使用友元，提供公共接口
    std::string getName() const { return name_; }
    int getAge() const { return age_; }
    void setName(const std::string& name) { name_ = name; }
    void setAge(int age) { age_ = age; }

private:
    std::string name_;
    int age_;
};

// 输出流运算符（不使用友元）
std::ostream& operator<<(std::ostream& os, const Person& p) {
    os << "Person{name=\"" << p.getName() << "\", age=" << p.getAge() << "}";
    return os;
}

// 输入流运算符
std::istream& operator>>(std::istream& is, Person& p) {
    std::string name;
    int age;
    std::cout << "输入姓名: ";
    is >> name;
    std::cout << "输入年龄: ";
    is >> age;
    p.setName(name);
    p.setAge(age);
    return is;
}

// 演示输出流
void demonstrateOutput() {
    std::cout << "=== 输出流运算符 ===" << std::endl << std::endl;

    Point p1(3.5, 4.2);
    Point p2(1.0, 2.0);

    std::cout << "p1 = " << p1 << std::endl;
    std::cout << "p2 = " << p2 << std::endl;

    // 链式调用
    std::cout << "链式调用: " << p1 << " 和 " << p2 << std::endl << std::endl;

    Person person("张三", 25);
    std::cout << "Person: " << person << std::endl;
}

int main() {
    std::cout << "=== 流运算符重载 ===" << std::endl << std::endl;

    demonstrateOutput();

    std::cout << "\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 流运算符必须是非成员函数" << std::endl;
    std::cout << "2. 格式: ostream& operator<<(ostream& os, const T& obj)" << std::endl;
    std::cout << "3. 必须返回流引用以支持链式调用" << std::endl;
    std::cout << "4. 通常声明为友元函数访问私有成员" << std::endl;
    std::cout << "5. 也可以不用友元，通过公共接口访问" << std::endl;

    return 0;
}
