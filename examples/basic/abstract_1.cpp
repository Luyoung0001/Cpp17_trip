/**
 * 示例: basic_abstract_1.cpp
 * 主题: 纯虚函数和抽象类
 *
 * 知识点:
 * - 纯虚函数的声明（= 0）
 * - 抽象类不能实例化
 * - 派生类必须实现所有纯虚函数
 * - 抽象类可以有数据成员和普通成员函数
 *
 * 编译运行:
 * make basic_abstract_1
 */

#include <iostream>
#include <string>
#include <vector>
#include <cmath>

// 抽象基类：图形
class Shape {
public:
    Shape(const std::string& name) : name_(name) {}

    // 纯虚函数：计算面积
    virtual double area() const = 0;  // = 0 表示纯虚函数

    // 纯虚函数：计算周长
    virtual double perimeter() const = 0;

    // 纯虚函数：绘制
    virtual void draw() const = 0;

    // 普通虚函数（有默认实现）
    virtual void printInfo() const {
        std::cout << "图形: " << name_ << std::endl;
        std::cout << "面积: " << area() << std::endl;
        std::cout << "周长: " << perimeter() << std::endl;
    }

    // 普通成员函数
    std::string getName() const { return name_; }

    // 虚析构函数
    virtual ~Shape() {
        std::cout << "~Shape(): " << name_ << std::endl;
    }

protected:
    std::string name_;  // 抽象类可以有数据成员
};

// 具体类：圆形
class Circle : public Shape {
public:
    Circle(double radius) : Shape("圆形"), radius_(radius) {}

    // 实现所有纯虚函数
    virtual double area() const override {
        return 3.14159 * radius_ * radius_;
    }

    virtual double perimeter() const override {
        return 2 * 3.14159 * radius_;
    }

    virtual void draw() const override {
        std::cout << "绘制半径为 " << radius_ << " 的圆" << std::endl;
    }

    ~Circle() {
        std::cout << "~Circle()" << std::endl;
    }

private:
    double radius_;
};

// 具体类：矩形
class Rectangle : public Shape {
public:
    Rectangle(double width, double height)
        : Shape("矩形"), width_(width), height_(height) {}

    virtual double area() const override {
        return width_ * height_;
    }

    virtual double perimeter() const override {
        return 2 * (width_ + height_);
    }

    virtual void draw() const override {
        std::cout << "绘制 " << width_ << "x" << height_ << " 的矩形" << std::endl;
    }

    ~Rectangle() {
        std::cout << "~Rectangle()" << std::endl;
    }

private:
    double width_;
    double height_;
};

// 仍然是抽象类：只实现了部分纯虚函数
class PartialShape : public Shape {
public:
    PartialShape() : Shape("部分实现的图形") {}

    // 只实现了一个纯虚函数
    virtual double area() const override {
        return 0.0;
    }

    // perimeter() 和 draw() 没有实现，所以这个类仍然是抽象的
    // PartialShape obj;  // 错误！不能实例化
};

// 完全实现
class CompleteShape : public PartialShape {
public:
    CompleteShape() {}

    // 实现剩余的纯虚函数
    virtual double perimeter() const override {
        return 0.0;
    }

    virtual void draw() const override {
        std::cout << "绘制完整图形" << std::endl;
    }

    ~CompleteShape() {
        std::cout << "~CompleteShape()" << std::endl;
    }
};

// 演示抽象类的基本使用
void demonstrateAbstractClass() {
    std::cout << "=== 抽象类基本使用 ===" << std::endl << std::endl;

    // 1. 不能实例化抽象类
    std::cout << "--- 实例化限制 ---" << std::endl;
    // Shape shape("test");  // 错误！不能实例化抽象类
    std::cout << "抽象类 Shape 不能被实例化" << std::endl;
    std::cout << std::endl;

    // 2. 可以创建具体类的对象
    std::cout << "--- 创建具体类对象 ---" << std::endl;
    Circle circle(5.0);
    Rectangle rect(4.0, 6.0);
    std::cout << "成功创建 Circle 和 Rectangle 对象" << std::endl;
    std::cout << std::endl;

    // 3. 可以使用抽象类的指针和引用
    std::cout << "--- 使用抽象类指针 ---" << std::endl;
    Shape* shapePtr;

    shapePtr = &circle;
    shapePtr->printInfo();
    std::cout << std::endl;

    shapePtr = &rect;
    shapePtr->printInfo();
}

// 演示多态集合
void demonstratePolymorphicCollection() {
    std::cout << "\n\n=== 多态集合 ===" << std::endl << std::endl;

    // 创建不同图形的集合
    std::vector<Shape*> shapes;
    shapes.push_back(new Circle(3.0));
    shapes.push_back(new Rectangle(5.0, 7.0));
    shapes.push_back(new Circle(4.0));
    shapes.push_back(new CompleteShape());

    std::cout << "处理所有图形：" << std::endl;
    double totalArea = 0.0;

    for (size_t i = 0; i < shapes.size(); ++i) {
        std::cout << "\n图形 " << (i + 1) << ":" << std::endl;
        shapes[i]->draw();
        std::cout << "名称: " << shapes[i]->getName() << std::endl;
        std::cout << "面积: " << shapes[i]->area() << std::endl;
        std::cout << "周长: " << shapes[i]->perimeter() << std::endl;

        totalArea += shapes[i]->area();
    }

    std::cout << "\n总面积: " << totalArea << std::endl;

    // 清理
    std::cout << "\n清理内存：" << std::endl;
    for (Shape* shape : shapes) {
        delete shape;
    }
}

// 演示层次继承
void demonstrateHierarchy() {
    std::cout << "\n\n=== 继承层次 ===" << std::endl << std::endl;

    std::cout << "继承层次结构：" << std::endl;
    std::cout << "Shape (抽象)" << std::endl;
    std::cout << "  ├── Circle (具体)" << std::endl;
    std::cout << "  ├── Rectangle (具体)" << std::endl;
    std::cout << "  └── PartialShape (抽象)" << std::endl;
    std::cout << "        └── CompleteShape (具体)" << std::endl;
    std::cout << std::endl;

    // PartialShape ps;  // 错误！仍然是抽象类
    CompleteShape cs;    // OK！所有纯虚函数都实现了
    cs.printInfo();
}

// 实际应用示例：接口定义
class Drawable {  // 纯接口（只有纯虚函数）
public:
    virtual void draw() const = 0;
    virtual ~Drawable() = default;
};

class Serializable {  // 纯接口
public:
    virtual std::string serialize() const = 0;
    virtual void deserialize(const std::string& data) = 0;
    virtual ~Serializable() = default;
};

// 实现多个接口
class SerializableCircle : public Shape, public Serializable {
public:
    SerializableCircle(double radius) : Shape("可序列化的圆"), radius_(radius) {}

    virtual double area() const override {
        return 3.14159 * radius_ * radius_;
    }

    virtual double perimeter() const override {
        return 2 * 3.14159 * radius_;
    }

    virtual void draw() const override {
        std::cout << "绘制半径为 " << radius_ << " 的可序列化圆" << std::endl;
    }

    // 实现 Serializable 接口
    virtual std::string serialize() const override {
        return "Circle:" + std::to_string(radius_);
    }

    virtual void deserialize(const std::string& data) override {
        // 简化的反序列化
        std::cout << "从 '" << data << "' 反序列化" << std::endl;
    }

    ~SerializableCircle() {
        std::cout << "~SerializableCircle()" << std::endl;
    }

private:
    double radius_;
};

void demonstrateInterfaces() {
    std::cout << "\n\n=== 接口模式 ===" << std::endl << std::endl;

    SerializableCircle sc(10.0);

    // 作为 Shape 使用
    Shape* shapePtr = &sc;
    shapePtr->printInfo();

    // 作为 Serializable 使用
    std::cout << "\n序列化：" << std::endl;
    Serializable* serPtr = &sc;
    std::string data = serPtr->serialize();
    std::cout << "序列化结果: " << data << std::endl;
}

int main() {
    std::cout << "=== 纯虚函数和抽象类 ===" << std::endl << std::endl;

    demonstrateAbstractClass();
    demonstratePolymorphicCollection();
    demonstrateHierarchy();
    demonstrateInterfaces();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 纯虚函数语法：virtual Type func() = 0;" << std::endl;
    std::cout << "2. 包含至少一个纯虚函数的类是抽象类" << std::endl;
    std::cout << "3. 抽象类不能实例化，但可以有指针和引用" << std::endl;
    std::cout << "4. 派生类必须实现所有纯虚函数，否则仍是抽象类" << std::endl;
    std::cout << "5. 抽象类可以有数据成员和普通成员函数" << std::endl;
    std::cout << "6. 抽象类用于定义接口和实现多态" << std::endl;
    std::cout << "7. 纯接口类：只包含纯虚函数，类似 Java/C# 的 interface" << std::endl;

    return 0;
}
