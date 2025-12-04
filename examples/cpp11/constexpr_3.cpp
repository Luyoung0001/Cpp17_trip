/**
 * 示例: cpp11_constexpr_3.cpp
 * 主题: constexpr 构造函数
 *
 * 知识点:
 * - constexpr 构造函数的定义
 * - constexpr 对象
 * - 字面值类型 (Literal Type)
 * - constexpr 成员函数
 * - 聚合初始化
 * - 编译期对象创建
 * - 实际应用
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_constexpr_3
 */

#include <iostream>
#include <string>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("constexpr 构造函数基础");

    std::cout << "constexpr 构造函数:" << std::endl;
    std::cout << "• 允许在编译期创建对象" << std::endl;
    std::cout << "• 类必须是字面值类型" << std::endl;
    std::cout << "• 成员函数也可以是 constexpr" << std::endl;
    std::cout << "• 支持编译期计算" << std::endl;

    std::cout << "\n--- 字面值类型要求 ---" << std::endl << std::endl;

    std::cout << "• 所有基类和成员都是字面值类型" << std::endl;
    std::cout << "• 有 constexpr 构造函数" << std::endl;
    std::cout << "• 析构函数平凡 (trivial)" << std::endl;

    std::cout << "\n内置类型（int, double）都是字面值类型" << std::endl;
}

// ============ 简单 constexpr 类 ============

class Point {
public:
    constexpr Point(int x, int y) : x_(x), y_(y) {}

    constexpr int x() const { return x_; }
    constexpr int y() const { return y_; }

    constexpr int distanceSquared() const {
        return x_ * x_ + y_ * y_;
    }

private:
    int x_, y_;
};

void demonstrateSimpleClass() {
    printSeparator("简单 constexpr 类");

    std::cout << "--- 定义 ---" << std::endl << std::endl;

    std::cout << "class Point {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    constexpr Point(int x, int y) : x_(x), y_(y) {}" << std::endl;
    std::cout << std::endl;
    std::cout << "    constexpr int x() const { return x_; }" << std::endl;
    std::cout << "    constexpr int distanceSquared() const {" << std::endl;
    std::cout << "        return x_ * x_ + y_ * y_;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    int x_, y_;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 编译期使用 ---" << std::endl << std::endl;

    constexpr Point p1(3, 4);
    constexpr int x = p1.x();
    constexpr int dist_sq = p1.distanceSquared();

    std::cout << "constexpr Point p1(3, 4);" << std::endl;
    std::cout << "p1.x() = " << x << std::endl;
    std::cout << "p1.distanceSquared() = " << dist_sq << std::endl;

    std::cout << "\n--- 运行期使用 ---" << std::endl << std::endl;

    Point p2(5, 12);
    std::cout << "Point p2(5, 12);  // 运行期对象" << std::endl;
    std::cout << "p2.distanceSquared() = " << p2.distanceSquared() << std::endl;

    std::cout << "\n同一个类，编译期和运行期都能用" << std::endl;
}

// ============ 复数类 ============

class Complex {
public:
    constexpr Complex(double r = 0, double i = 0) : real_(r), imag_(i) {}

    constexpr double real() const { return real_; }
    constexpr double imag() const { return imag_; }

    constexpr double magnitude() const {
        return real_ * real_ + imag_ * imag_;
    }

    constexpr Complex conjugate() const {
        return Complex(real_, -imag_);
    }

private:
    double real_, imag_;
};

// constexpr 运算符重载
constexpr Complex operator+(const Complex& a, const Complex& b) {
    return Complex(a.real() + b.real(), a.imag() + b.imag());
}

constexpr Complex operator*(const Complex& a, const Complex& b) {
    return Complex(
        a.real() * b.real() - a.imag() * b.imag(),
        a.real() * b.imag() + a.imag() * b.real()
    );
}

void demonstrateComplexNumbers() {
    printSeparator("复数类示例");

    std::cout << "完整的 constexpr 数学类" << std::endl << std::endl;

    std::cout << "--- 编译期计算 ---" << std::endl << std::endl;

    constexpr Complex c1(3, 4);
    constexpr Complex c2(1, 2);
    constexpr Complex sum = c1 + c2;
    constexpr Complex product = c1 * c2;

    std::cout << "c1 = (3, 4i)" << std::endl;
    std::cout << "c2 = (1, 2i)" << std::endl;
    std::cout << "c1 + c2 = (" << sum.real() << ", " << sum.imag() << "i)" << std::endl;
    std::cout << "c1 * c2 = (" << product.real() << ", " << product.imag() << "i)" << std::endl;

    constexpr Complex conj = c1.conjugate();
    std::cout << "c1.conjugate() = (" << conj.real() << ", " << conj.imag() << "i)" << std::endl;

    std::cout << "\n所有运算在编译期完成！" << std::endl;
}

// ============ 矩形类 ============

class Rectangle {
public:
    constexpr Rectangle(int w, int h) : width_(w), height_(h) {}

    constexpr int width() const { return width_; }
    constexpr int height() const { return height_; }

    constexpr int area() const { return width_ * height_; }
    constexpr int perimeter() const { return 2 * (width_ + height_); }

    constexpr bool isSquare() const { return width_ == height_; }

private:
    int width_, height_;
};

void demonstrateRectangle() {
    printSeparator("矩形类示例");

    std::cout << "--- 编译期矩形 ---" << std::endl << std::endl;

    constexpr Rectangle r1(5, 10);
    constexpr int area = r1.area();
    constexpr int perim = r1.perimeter();
    constexpr bool is_sq = r1.isSquare();

    std::cout << "Rectangle r1(5, 10);" << std::endl;
    std::cout << "面积 = " << area << std::endl;
    std::cout << "周长 = " << perim << std::endl;
    std::cout << "是正方形? " << std::boolalpha << is_sq << std::endl;

    constexpr Rectangle r2(4, 4);
    constexpr bool is_sq2 = r2.isSquare();

    std::cout << "\nRectangle r2(4, 4);" << std::endl;
    std::cout << "是正方形? " << is_sq2 << std::endl;

    std::cout << "\n--- 数组大小 ---" << std::endl << std::endl;

    int arr[r1.area()];

    std::cout << "int arr[r1.area()];  // 大小 = " << r1.area() << std::endl;
    std::cout << "constexpr 对象可以用于编译期常量" << std::endl;
}

// ============ constexpr 成员函数限制 ============

void demonstrateMemberFunctionRestrictions() {
    printSeparator("C++11 成员函数限制");

    std::cout << "C++11 constexpr 成员函数必须是 const" << std::endl << std::endl;

    std::cout << "✅ 允许:" << std::endl;
    std::cout << "class Example {" << std::endl;
    std::cout << "    constexpr int get() const { return value_; }  // OK" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n❌ 不允许:" << std::endl;
    std::cout << "class Example {" << std::endl;
    std::cout << "    // constexpr void set(int v) { value_ = v; }  // 错误！" << std::endl;
    std::cout << "    // constexpr 成员函数在 C++11 中必须是 const" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n注意: C++14 允许 constexpr 成员函数修改成员变量" << std::endl;
}

// ============ 编译期数组 ============

template<std::size_t N>
class ConstexprArray {
public:
    constexpr ConstexprArray() : data_{} {}

    constexpr int operator[](std::size_t i) const { return data_[i]; }

    constexpr std::size_t size() const { return N; }

private:
    int data_[N];
};

void demonstrateConstexprArray() {
    printSeparator("编译期数组");

    std::cout << "constexpr 对象数组" << std::endl << std::endl;

    constexpr Point points[] = {
        Point(0, 0),
        Point(1, 1),
        Point(2, 4),
        Point(3, 9)
    };

    std::cout << "constexpr Point points[] = {" << std::endl;
    std::cout << "    Point(0, 0), Point(1, 1)," << std::endl;
    std::cout << "    Point(2, 4), Point(3, 9)" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n编译期访问:" << std::endl;
    constexpr int x2 = points[2].x();
    constexpr int y3 = points[3].y();

    std::cout << "points[2].x() = " << x2 << std::endl;
    std::cout << "points[3].y() = " << y3 << std::endl;

    std::cout << "\n整个数组在编译期构造" << std::endl;
}

// ============ 实际应用：时间类 ============

class Duration {
public:
    constexpr Duration(int hours, int minutes, int seconds)
        : total_seconds_(hours * 3600 + minutes * 60 + seconds) {}

    constexpr int hours() const { return total_seconds_ / 3600; }
    constexpr int minutes() const { return (total_seconds_ % 3600) / 60; }
    constexpr int seconds() const { return total_seconds_ % 60; }

    constexpr int totalSeconds() const { return total_seconds_; }

private:
    int total_seconds_;
};

constexpr Duration operator+(const Duration& a, const Duration& b) {
    int total = a.totalSeconds() + b.totalSeconds();
    return Duration(0, 0, total);
}

void demonstratePracticalExample() {
    printSeparator("实际应用：时间类");

    std::cout << "编译期时间计算" << std::endl << std::endl;

    constexpr Duration d1(1, 30, 45);  // 1小时30分45秒
    constexpr Duration d2(0, 45, 30);  // 45分30秒

    std::cout << "d1 = 1:30:45" << std::endl;
    std::cout << "d2 = 0:45:30" << std::endl;

    constexpr Duration sum = d1 + d2;

    std::cout << "\nd1 + d2 = "
              << sum.hours() << ":"
              << sum.minutes() << ":"
              << sum.seconds() << std::endl;

    std::cout << "总秒数: " << sum.totalSeconds() << std::endl;

    std::cout << "\n所有计算在编译期完成" << std::endl;
}

// ============ 比较运算 ============

class Version {
public:
    constexpr Version(int major, int minor, int patch)
        : major_(major), minor_(minor), patch_(patch) {}

    constexpr int major() const { return major_; }
    constexpr int minor() const { return minor_; }
    constexpr int patch() const { return patch_; }

private:
    int major_, minor_, patch_;
};

constexpr bool operator==(const Version& a, const Version& b) {
    return a.major() == b.major() &&
           a.minor() == b.minor() &&
           a.patch() == b.patch();
}

constexpr bool operator<(const Version& a, const Version& b) {
    return (a.major() < b.major()) ? true :
           (a.major() > b.major()) ? false :
           (a.minor() < b.minor()) ? true :
           (a.minor() > b.minor()) ? false :
           (a.patch() < b.patch());
}

void demonstrateComparison() {
    printSeparator("比较运算");

    std::cout << "编译期比较" << std::endl << std::endl;

    constexpr Version v1(1, 2, 3);
    constexpr Version v2(1, 2, 4);
    constexpr Version v3(1, 2, 3);

    constexpr bool eq = (v1 == v3);
    constexpr bool lt = (v1 < v2);

    std::cout << "Version(1, 2, 3) == Version(1, 2, 3): "
              << std::boolalpha << eq << std::endl;
    std::cout << "Version(1, 2, 3) < Version(1, 2, 4): "
              << lt << std::endl;

    std::cout << "\n可用于编译期条件" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 数学类使用 constexpr 构造函数" << std::endl;
    std::cout << "   class Point, class Complex, class Vector" << std::endl;

    std::cout << "\n2. 成员函数也声明为 constexpr" << std::endl;
    std::cout << "   constexpr int getValue() const { return value_; }" << std::endl;

    std::cout << "\n3. 运算符重载也可以 constexpr" << std::endl;
    std::cout << "   constexpr Point operator+(const Point& a, const Point& b);" << std::endl;

    std::cout << "\n4. 使用成员初始化列表" << std::endl;
    std::cout << "   constexpr Point(int x, int y) : x_(x), y_(y) {}" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. C++11 构造函数体必须为空" << std::endl;
    std::cout << "   constexpr Point() : x_(0), y_(0) { }  // OK" << std::endl;
    std::cout << "   // 不能在函数体中赋值" << std::endl;

    std::cout << "\n2. 成员函数必须是 const（C++11）" << std::endl;
    std::cout << "   constexpr int get() const;  // OK" << std::endl;
    std::cout << "   // constexpr void set(int);  // 错误！" << std::endl;

    std::cout << "\n3. 所有成员必须是字面值类型" << std::endl;
    std::cout << "   int, double, Point ✅" << std::endl;
    std::cout << "   std::string, std::vector ❌" << std::endl;

    std::cout << "\n4. 析构函数必须平凡" << std::endl;
    std::cout << "   通常编译器自动生成的析构函数即可" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 数学类 (Point, Vector, Matrix)" << std::endl;
    std::cout << "  • 物理单位 (Distance, Duration)" << std::endl;
    std::cout << "  • 版本号、范围等值对象" << std::endl;
    std::cout << "  • 编译期配置" << std::endl;
    std::cout << "  • 性能关键的小对象" << std::endl;

    std::cout << "\nconstexpr 构造函数：零运行时开销的对象！" << std::endl;
}

int main() {
    std::cout << "=== C++11: constexpr 构造函数 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateSimpleClass();
    demonstrateComplexNumbers();
    demonstrateRectangle();
    demonstrateMemberFunctionRestrictions();
    demonstrateConstexprArray();
    demonstratePracticalExample();
    demonstrateComparison();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. constexpr 构造函数允许编译期创建对象" << std::endl;
    std::cout << "2. 类必须是字面值类型" << std::endl;
    std::cout << "3. 成员必须是字面值类型" << std::endl;
    std::cout << "4. C++11 构造函数体必须为空" << std::endl;
    std::cout << "5. C++11 成员函数必须是 const" << std::endl;
    std::cout << "6. 可以重载运算符为 constexpr" << std::endl;
    std::cout << "7. constexpr 对象可用于编译期常量" << std::endl;
    std::cout << "8. 同一个类编译期和运行期都能用" << std::endl;
    std::cout << "\nconstexpr 构造函数：编译期对象的基石！" << std::endl;

    return 0;
}
