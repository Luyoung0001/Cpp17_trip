/**
 * 示例: basic_virtual_1.cpp
 * 主题: 虚函数基础
 *
 * 知识点:
 * - 虚函数的声明和使用
 * - 静态绑定 vs 动态绑定
 * - 虚函数实现运行时多态
 * - 基类指针调用虚函数的行为
 *
 * 编译运行:
 * make basic_virtual_1
 */

#include <iostream>
#include <string>
#include <vector>

// 基类：图形
class Shape {
public:
    Shape(const std::string& name) : name_(name) {}

    // 虚函数：计算面积
    virtual double area() const {
        std::cout << "[Shape::area] 基类默认实现" << std::endl;
        return 0.0;
    }

    // 虚函数：绘制
    virtual void draw() const {
        std::cout << "[Shape::draw] 绘制基础图形: " << name_ << std::endl;
    }

    // 普通函数（非虚函数）
    void printInfo() const {
        std::cout << "图形名称: " << name_ << std::endl;
    }

    // 虚析构函数（重要！）
    virtual ~Shape() {
        std::cout << "~Shape(): " << name_ << std::endl;
    }

protected:
    std::string name_;
};

// 派生类：圆形
class Circle : public Shape {
public:
    Circle(double radius) : Shape("圆形"), radius_(radius) {}

    // 重写虚函数
    virtual double area() const override {  // override 是 C++11 的关键字
        std::cout << "[Circle::area] 计算圆形面积" << std::endl;
        return 3.14159 * radius_ * radius_;
    }

    virtual void draw() const override {
        std::cout << "[Circle::draw] 绘制半径为 " << radius_ << " 的圆形" << std::endl;
    }

    ~Circle() {
        std::cout << "~Circle()" << std::endl;
    }

private:
    double radius_;
};

// 派生类：矩形
class Rectangle : public Shape {
public:
    Rectangle(double width, double height)
        : Shape("矩形"), width_(width), height_(height) {}

    virtual double area() const override {
        std::cout << "[Rectangle::area] 计算矩形面积" << std::endl;
        return width_ * height_;
    }

    virtual void draw() const override {
        std::cout << "[Rectangle::draw] 绘制 " << width_ << "x" << height_ << " 的矩形" << std::endl;
    }

    ~Rectangle() {
        std::cout << "~Rectangle()" << std::endl;
    }

private:
    double width_;
    double height_;
};

// 派生类：三角形
class Triangle : public Shape {
public:
    Triangle(double base, double height)
        : Shape("三角形"), base_(base), height_(height) {}

    virtual double area() const override {
        std::cout << "[Triangle::area] 计算三角形面积" << std::endl;
        return 0.5 * base_ * height_;
    }

    virtual void draw() const override {
        std::cout << "[Triangle::draw] 绘制底边 " << base_
                  << " 高 " << height_ << " 的三角形" << std::endl;
    }

    ~Triangle() {
        std::cout << "~Triangle()" << std::endl;
    }

private:
    double base_;
    double height_;
};

// 演示静态绑定 vs 动态绑定
void demonstrateBinding() {
    std::cout << "=== 静态绑定 vs 动态绑定 ===" << std::endl;

    Circle circle(5.0);

    // 1. 通过对象直接调用（静态绑定，编译期决定）
    std::cout << "\n--- 直接调用对象方法（静态绑定） ---" << std::endl;
    circle.draw();
    std::cout << "面积: " << circle.area() << std::endl;

    // 2. 通过基类指针调用（动态绑定，运行期决定）
    std::cout << "\n--- 通过基类指针调用（动态绑定） ---" << std::endl;
    Shape* shapePtr = &circle;
    shapePtr->draw();   // 调用 Circle::draw()，而不是 Shape::draw()
    std::cout << "面积: " << shapePtr->area() << std::endl;  // 调用 Circle::area()

    // 3. 通过基类引用调用（动态绑定）
    std::cout << "\n--- 通过基类引用调用（动态绑定） ---" << std::endl;
    Shape& shapeRef = circle;
    shapeRef.draw();
    std::cout << "面积: " << shapeRef.area() << std::endl;
}

// 演示多态的实际应用
void processShape(Shape* shape) {
    std::cout << "\n处理图形..." << std::endl;
    shape->printInfo();
    shape->draw();
    std::cout << "面积: " << shape->area() << std::endl;
}

int main() {
    std::cout << "=== 虚函数基础示例 ===" << std::endl << std::endl;

    // 1. 演示静态绑定和动态绑定
    demonstrateBinding();

    // 2. 多态性的应用
    std::cout << "\n\n=== 多态性应用 ===" << std::endl;

    Circle circle(5.0);
    Rectangle rect(4.0, 6.0);
    Triangle tri(3.0, 4.0);

    processShape(&circle);
    processShape(&rect);
    processShape(&tri);

    // 3. 使用容器存储多态对象（指针）
    std::cout << "\n\n=== 容器存储多态对象 ===" << std::endl;
    std::vector<Shape*> shapes;
    shapes.push_back(new Circle(3.0));
    shapes.push_back(new Rectangle(5.0, 7.0));
    shapes.push_back(new Triangle(6.0, 8.0));

    std::cout << "\n遍历所有图形：" << std::endl;
    for (size_t i = 0; i < shapes.size(); ++i) {
        std::cout << "\n图形 " << (i + 1) << ":" << std::endl;
        shapes[i]->draw();
        std::cout << "面积: " << shapes[i]->area() << std::endl;
    }

    // 清理内存
    std::cout << "\n\n清理内存（注意虚析构函数的作用）：" << std::endl;
    for (Shape* shape : shapes) {
        delete shape;  // 会正确调用派生类的析构函数
    }

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 虚函数用 virtual 关键字声明" << std::endl;
    std::cout << "2. 虚函数实现运行时多态（动态绑定）" << std::endl;
    std::cout << "3. 通过基类指针/引用调用虚函数时，会调用实际对象的版本" << std::endl;
    std::cout << "4. 普通成员函数是静态绑定（编译期决定）" << std::endl;
    std::cout << "5. override 关键字（C++11）可以防止拼写错误" << std::endl;
    std::cout << "6. 基类需要虚析构函数，否则 delete 基类指针会有内存泄漏" << std::endl;

    return 0;
}
