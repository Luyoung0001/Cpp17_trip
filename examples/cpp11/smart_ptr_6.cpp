/**
 * 示例: cpp11_smart_ptr_6.cpp
 * 主题: 智能指针与多态
 *
 * 知识点:
 * - 智能指针管理多态对象
 * - 虚析构函数的重要性
 * - unique_ptr 与继承
 * - shared_ptr 与继承
 * - 类型转换 (dynamic_pointer_cast 等)
 * - 工厂模式
 * - 接口类设计
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_smart_ptr_6
 */

#include <iostream>
#include <string>
#include <memory>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("智能指针与多态基础");

    std::cout << "智能指针完美支持多态:" << std::endl;
    std::cout << "• 可以存储基类指针指向派生类对象" << std::endl;
    std::cout << "• 必须有虚析构函数" << std::endl;
    std::cout << "• 支持向上转型（派生类→基类）" << std::endl;
    std::cout << "• 支持向下转型（需要 dynamic_pointer_cast）" << std::endl;

    std::cout << "\n--- 关键要点 ---" << std::endl << std::endl;

    std::cout << "1. 基类必须有虚析构函数:" << std::endl;
    std::cout << "   class Base {" << std::endl;
    std::cout << "   public:" << std::endl;
    std::cout << "       virtual ~Base() = default;  // 必须！" << std::endl;
    std::cout << "   };" << std::endl;

    std::cout << "\n2. 智能指针自动处理多态删除:" << std::endl;
    std::cout << "   std::unique_ptr<Base> ptr = std::make_unique<Derived>();" << std::endl;
    std::cout << "   // 销毁时自动调用 Derived 析构函数" << std::endl;
}

// ============ 基本多态示例 ============

class Shape {
public:
    virtual ~Shape() {
        std::cout << "  [Shape] 析构" << std::endl;
    }

    virtual void draw() const {
        std::cout << "  [Shape] 绘制形状" << std::endl;
    }

    virtual double area() const = 0;  // 纯虚函数
};

class Circle : public Shape {
public:
    Circle(double radius) : radius_(radius) {
        std::cout << "  [Circle] 构造 r=" << radius << std::endl;
    }

    ~Circle() {
        std::cout << "  [Circle] 析构 r=" << radius_ << std::endl;
    }

    void draw() const override {
        std::cout << "  [Circle] 绘制圆 r=" << radius_ << std::endl;
    }

    double area() const override {
        return 3.14159 * radius_ * radius_;
    }

private:
    double radius_;
};

class Rectangle : public Shape {
public:
    Rectangle(double w, double h) : width_(w), height_(h) {
        std::cout << "  [Rectangle] 构造 " << w << "x" << h << std::endl;
    }

    ~Rectangle() {
        std::cout << "  [Rectangle] 析构 " << width_ << "x" << height_ << std::endl;
    }

    void draw() const override {
        std::cout << "  [Rectangle] 绘制矩形 " << width_ << "x" << height_ << std::endl;
    }

    double area() const override {
        return width_ * height_;
    }

private:
    double width_, height_;
};

void demonstrateBasicPolymorphism() {
    printSeparator("基本多态");

    std::cout << "--- unique_ptr 管理多态对象 ---" << std::endl << std::endl;

    {
        std::unique_ptr<Shape> shape1 = std::make_unique<Circle>(5.0);
        std::unique_ptr<Shape> shape2 = std::make_unique<Rectangle>(3.0, 4.0);

        std::cout << "\n多态调用:" << std::endl;
        shape1->draw();
        std::cout << "面积: " << shape1->area() << std::endl;

        shape2->draw();
        std::cout << "面积: " << shape2->area() << std::endl;

        std::cout << "\n离开作用域，自动正确析构..." << std::endl;
    }

    std::cout << "\n虚析构函数确保派生类正确析构" << std::endl;
}

void demonstrateSharedPolymorphism() {
    printSeparator("shared_ptr 多态");

    std::cout << "shared_ptr 也完美支持多态" << std::endl << std::endl;

    std::vector<std::shared_ptr<Shape>> shapes;

    std::cout << "创建图形集合:" << std::endl;
    shapes.push_back(std::make_shared<Circle>(2.0));
    shapes.push_back(std::make_shared<Rectangle>(5.0, 3.0));
    shapes.push_back(std::make_shared<Circle>(4.0));

    std::cout << "\n遍历所有图形:" << std::endl;
    for (const auto& shape : shapes) {
        shape->draw();
        std::cout << "  面积: " << shape->area() << std::endl;
    }

    std::cout << "\n第一个图形引用计数: " << shapes[0].use_count() << std::endl;

    auto copy = shapes[0];
    std::cout << "拷贝后引用计数: " << shapes[0].use_count() << std::endl;

    std::cout << "\nshared_ptr 允许共享多态对象" << std::endl;
}

// ============ 虚析构函数的重要性 ============

class NoVirtualDtor {
public:
    ~NoVirtualDtor() {
        std::cout << "  [NoVirtualDtor] 析构" << std::endl;
    }
};

class DerivedNoVirtual : public NoVirtualDtor {
public:
    DerivedNoVirtual() {
        data_ = new int[10];
        std::cout << "  [DerivedNoVirtual] 构造（分配内存）" << std::endl;
    }

    ~DerivedNoVirtual() {
        delete[] data_;
        std::cout << "  [DerivedNoVirtual] 析构（释放内存）" << std::endl;
    }

private:
    int* data_;
};

void demonstrateVirtualDestructor() {
    printSeparator("虚析构函数的重要性");

    std::cout << "--- ❌ 没有虚析构函数的危险 ---" << std::endl << std::endl;

    std::cout << "class Base {" << std::endl;
    std::cout << "    ~Base() { }  // 非虚析构！" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "class Derived : public Base {" << std::endl;
    std::cout << "    ~Derived() { delete[] data_; }  // 释放资源" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n// ❌ 危险！可能泄漏 Derived 的资源" << std::endl;
    std::cout << "// Base* ptr = new Derived();" << std::endl;
    std::cout << "// delete ptr;  // 只调用 Base 析构函数！" << std::endl;

    std::cout << "\n但智能指针会正确处理:" << std::endl;

    {
        // 智能指针记住了完整类型
        std::unique_ptr<NoVirtualDtor> ptr =
            std::make_unique<DerivedNoVirtual>();
        std::cout << "离开作用域..." << std::endl;
    }

    std::cout << "\n智能指针保存了删除器，正确调用派生类析构函数" << std::endl;

    std::cout << "\n--- ✅ 使用虚析构函数 ---" << std::endl << std::endl;

    std::cout << "class Base {" << std::endl;
    std::cout << "    virtual ~Base() = default;  // 虚析构！" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n总是在多态基类中使用虚析构函数！" << std::endl;
}

// ============ 类型转换 ============

class Animal {
public:
    virtual ~Animal() = default;

    virtual void makeSound() const {
        std::cout << "  [Animal] 发出声音" << std::endl;
    }
};

class Dog : public Animal {
public:
    void makeSound() const override {
        std::cout << "  [Dog] 汪汪！" << std::endl;
    }

    void fetch() const {
        std::cout << "  [Dog] 去捡球！" << std::endl;
    }
};

class Cat : public Animal {
public:
    void makeSound() const override {
        std::cout << "  [Cat] 喵喵！" << std::endl;
    }

    void climb() const {
        std::cout << "  [Cat] 爬树！" << std::endl;
    }
};

void demonstratePointerCasts() {
    printSeparator("智能指针类型转换");

    std::cout << "--- static_pointer_cast ---" << std::endl << std::endl;

    std::shared_ptr<Animal> animal = std::make_shared<Dog>();
    std::shared_ptr<Dog> dog = std::static_pointer_cast<Dog>(animal);

    std::cout << "std::static_pointer_cast<Dog>(animal);" << std::endl;
    std::cout << "// 编译期转换，类似 static_cast" << std::endl;
    std::cout << "// 不检查类型，程序员负责确保正确性" << std::endl;

    dog->fetch();

    std::cout << "\n--- dynamic_pointer_cast ---" << std::endl << std::endl;

    std::shared_ptr<Animal> animal2 = std::make_shared<Cat>();

    std::cout << "尝试将 Cat 转换为 Dog:" << std::endl;
    std::shared_ptr<Dog> dog2 = std::dynamic_pointer_cast<Dog>(animal2);

    if (dog2) {
        std::cout << "转换成功" << std::endl;
        dog2->fetch();
    } else {
        std::cout << "转换失败（返回 nullptr）" << std::endl;
    }

    std::cout << "\nstd::dynamic_pointer_cast<Dog>(animal);" << std::endl;
    std::cout << "// 运行期检查，类似 dynamic_cast" << std::endl;
    std::cout << "// 失败返回空指针" << std::endl;

    std::cout << "\n--- const_pointer_cast ---" << std::endl << std::endl;

    std::shared_ptr<const Animal> constAnimal = std::make_shared<Dog>();
    std::shared_ptr<Animal> nonConstAnimal = std::const_pointer_cast<Animal>(constAnimal);

    std::cout << "std::const_pointer_cast<Animal>(constAnimal);" << std::endl;
    std::cout << "// 去除 const，类似 const_cast" << std::endl;

    std::cout << "\n注意: 只适用于 shared_ptr" << std::endl;
}

// ============ 工厂模式 ============

enum class ShapeType { Circle, Rectangle };

class ShapeFactory {
public:
    static std::unique_ptr<Shape> createShape(ShapeType type, double param1, double param2 = 0) {
        switch (type) {
            case ShapeType::Circle:
                return std::make_unique<Circle>(param1);
            case ShapeType::Rectangle:
                return std::make_unique<Rectangle>(param1, param2);
            default:
                return nullptr;
        }
    }
};

void demonstrateFactory() {
    printSeparator("工厂模式");

    std::cout << "使用智能指针实现工厂模式" << std::endl << std::endl;

    std::cout << "class ShapeFactory {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    static std::unique_ptr<Shape>" << std::endl;
    std::cout << "    createShape(ShapeType type, ...);" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n创建图形:" << std::endl;

    auto circle = ShapeFactory::createShape(ShapeType::Circle, 3.0);
    auto rect = ShapeFactory::createShape(ShapeType::Rectangle, 4.0, 5.0);

    circle->draw();
    std::cout << "面积: " << circle->area() << std::endl;

    rect->draw();
    std::cout << "面积: " << rect->area() << std::endl;

    std::cout << "\n工厂返回 unique_ptr，所有权自动转移" << std::endl;
}

// ============ 接口类设计 ============

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const std::string& message) = 0;
};

class ConsoleLogger : public ILogger {
public:
    void log(const std::string& message) override {
        std::cout << "  [Console] " << message << std::endl;
    }
};

class FileLogger : public ILogger {
public:
    FileLogger(const std::string& filename) : filename_(filename) {}

    void log(const std::string& message) override {
        std::cout << "  [File:" << filename_ << "] " << message << std::endl;
    }

private:
    std::string filename_;
};

class Application {
public:
    Application(std::unique_ptr<ILogger> logger)
        : logger_(std::move(logger)) {}

    void run() {
        logger_->log("应用程序启动");
        logger_->log("执行业务逻辑");
        logger_->log("应用程序结束");
    }

private:
    std::unique_ptr<ILogger> logger_;
};

void demonstrateInterface() {
    printSeparator("接口类设计");

    std::cout << "使用智能指针实现依赖注入" << std::endl << std::endl;

    std::cout << "class ILogger {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    virtual ~ILogger() = default;" << std::endl;
    std::cout << "    virtual void log(const std::string&) = 0;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ConsoleLogger ---" << std::endl << std::endl;

    {
        Application app(std::make_unique<ConsoleLogger>());
        app.run();
    }

    std::cout << "\n--- 使用 FileLogger ---" << std::endl << std::endl;

    {
        Application app(std::make_unique<FileLogger>("app.log"));
        app.run();
    }

    std::cout << "\nunique_ptr 确保唯一所有权，避免意外共享" << std::endl;
}

// ============ 抽象工厂 ============

class Button {
public:
    virtual ~Button() = default;
    virtual void click() = 0;
};

class WindowsButton : public Button {
public:
    void click() override {
        std::cout << "  [Windows] 按钮点击" << std::endl;
    }
};

class MacButton : public Button {
public:
    void click() override {
        std::cout << "  [Mac] 按钮点击" << std::endl;
    }
};

class UIFactory {
public:
    virtual ~UIFactory() = default;
    virtual std::unique_ptr<Button> createButton() = 0;
};

class WindowsFactory : public UIFactory {
public:
    std::unique_ptr<Button> createButton() override {
        return std::make_unique<WindowsButton>();
    }
};

class MacFactory : public UIFactory {
public:
    std::unique_ptr<Button> createButton() override {
        return std::make_unique<MacButton>();
    }
};

void demonstrateAbstractFactory() {
    printSeparator("抽象工厂模式");

    std::cout << "多层继承的工厂模式" << std::endl << std::endl;

    std::unique_ptr<UIFactory> factory;

#ifdef _WIN32
    factory = std::make_unique<WindowsFactory>();
#else
    factory = std::make_unique<MacFactory>();
#endif

    std::cout << "创建按钮:" << std::endl;
    auto button = factory->createButton();
    button->click();

    std::cout << "\n智能指针管理整个继承层次" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 多态基类必须有虚析构函数" << std::endl;
    std::cout << "   class Base {" << std::endl;
    std::cout << "       virtual ~Base() = default;" << std::endl;
    std::cout << "   };" << std::endl;

    std::cout << "\n2. 工厂函数返回 unique_ptr" << std::endl;
    std::cout << "   std::unique_ptr<Base> createObject();" << std::endl;
    std::cout << "   // 明确所有权转移" << std::endl;

    std::cout << "\n3. 接口类使用 unique_ptr" << std::endl;
    std::cout << "   class Service {" << std::endl;
    std::cout << "       std::unique_ptr<ILogger> logger_;" << std::endl;
    std::cout << "   };" << std::endl;

    std::cout << "\n4. 容器存储多态对象" << std::endl;
    std::cout << "   std::vector<std::shared_ptr<Base>> objects;" << std::endl;

    std::cout << "\n5. 使用 dynamic_pointer_cast 安全向下转型" << std::endl;
    std::cout << "   auto derived = std::dynamic_pointer_cast<Derived>(base);" << std::endl;
    std::cout << "   if (derived) { /* 使用 */ }" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 不要用 shared_ptr 管理多态数组" << std::endl;
    std::cout << "   // ❌ shared_ptr<Base[]> arr;" << std::endl;
    std::cout << "   // ✅ vector<shared_ptr<Base>> vec;" << std::endl;

    std::cout << "\n2. 向上转型自动进行" << std::endl;
    std::cout << "   unique_ptr<Derived> d = ...;" << std::endl;
    std::cout << "   unique_ptr<Base> b = std::move(d);  // OK" << std::endl;

    std::cout << "\n3. unique_ptr 不支持向下转型" << std::endl;
    std::cout << "   // unique_ptr 没有 dynamic_pointer_cast" << std::endl;
    std::cout << "   // 需要先转为 shared_ptr 或使用 release()" << std::endl;

    std::cout << "\n4. 切片问题" << std::endl;
    std::cout << "   vector<Base> vec;  // ❌ 值存储，切片！" << std::endl;
    std::cout << "   vector<unique_ptr<Base>> vec;  // ✅ 指针存储" << std::endl;

    std::cout << "\n\n💡 设计模式支持:" << std::endl;
    std::cout << "  • 工厂模式: unique_ptr 返回" << std::endl;
    std::cout << "  • 抽象工厂: 多层继承" << std::endl;
    std::cout << "  • 策略模式: 接口注入" << std::endl;
    std::cout << "  • 观察者模式: weak_ptr 避免循环" << std::endl;
    std::cout << "  • 单例模式: shared_ptr 共享" << std::endl;

    std::cout << "\n智能指针是现代C++多态的标准方式！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 智能指针与多态 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicPolymorphism();
    demonstrateSharedPolymorphism();
    demonstrateVirtualDestructor();
    demonstratePointerCasts();
    demonstrateFactory();
    demonstrateInterface();
    demonstrateAbstractFactory();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 智能指针完美支持多态" << std::endl;
    std::cout << "2. 基类必须有虚析构函数" << std::endl;
    std::cout << "3. unique_ptr 管理独占多态对象" << std::endl;
    std::cout << "4. shared_ptr 管理共享多态对象" << std::endl;
    std::cout << "5. dynamic_pointer_cast 安全向下转型" << std::endl;
    std::cout << "6. 工厂模式返回 unique_ptr" << std::endl;
    std::cout << "7. 接口类使用 unique_ptr 注入" << std::endl;
    std::cout << "8. 容器存储智能指针避免切片" << std::endl;
    std::cout << "\n智能指针：现代C++多态的基石！" << std::endl;

    return 0;
}
