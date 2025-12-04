/**
 * 示例: cpp14_constexpr_2.cpp
 * 主题: constexpr 成员函数
 *
 * 知识点:
 * - constexpr 成员函数
 * - constexpr 构造函数
 * - constexpr 对象
 * - 修改成员变量
 * - getter/setter
 * - 编译期对象
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_constexpr_2
 */

#include <iostream>
#include <string>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("constexpr 成员函数基础");

    std::cout << "C++14 constexpr 成员函数:" << std::endl;
    std::cout << "• constexpr 构造函数" << std::endl;
    std::cout << "• constexpr 成员函数可修改成员" << std::endl;
    std::cout << "• 创建编译期对象" << std::endl;
    std::cout << "• C++11 constexpr 成员函数隐式 const" << std::endl;
    std::cout << "• C++14 取消此限制" << std::endl;
}

// ============ 基本 constexpr 类 ============

class Point {
public:
    constexpr Point(int x, int y) : x_(x), y_(y) {}

    constexpr int getX() const { return x_; }
    constexpr int getY() const { return y_; }

    constexpr void setX(int x) { x_ = x; }  // C++14: 可修改
    constexpr void setY(int y) { y_ = y; }

    constexpr void move(int dx, int dy) {
        x_ += dx;
        y_ += dy;
    }

private:
    int x_, y_;
};

void demonstrateBasicClass() {
    printSeparator("基本 constexpr 类");

    std::cout << "--- 编译期对象 ---" << std::endl << std::endl;

    constexpr Point p1(10, 20);
    std::cout << "constexpr Point p1(10, 20);" << std::endl;
    std::cout << "p1.getX() = " << p1.getX() << std::endl;
    std::cout << "p1.getY() = " << p1.getY() << std::endl;

    std::cout << "\n--- 编译期修改 ---" << std::endl << std::endl;

    constexpr Point p2 = []() {
        Point p(5, 10);
        p.setX(15);
        p.move(5, 5);
        return p;
    }();

    std::cout << "编译期计算后:" << std::endl;
    std::cout << "p2.getX() = " << p2.getX() << std::endl;
    std::cout << "p2.getY() = " << p2.getY() << std::endl;

    std::cout << "\n成员函数可以修改对象" << std::endl;
}

// ============ 复数类 ============

class Complex {
public:
    constexpr Complex(double r = 0, double i = 0) : real_(r), imag_(i) {}

    constexpr double real() const { return real_; }
    constexpr double imag() const { return imag_; }

    constexpr Complex operator+(const Complex& other) const {
        return Complex(real_ + other.real_, imag_ + other.imag_);
    }

    constexpr Complex operator*(const Complex& other) const {
        return Complex(
            real_ * other.real_ - imag_ * other.imag_,
            real_ * other.imag_ + imag_ * other.real_
        );
    }

    constexpr double abs() const {
        return real_ * real_ + imag_ * imag_;  // 平方和
    }

private:
    double real_, imag_;
};

void demonstrateComplexClass() {
    printSeparator("复数类");

    constexpr Complex c1(3, 4);
    constexpr Complex c2(1, 2);

    std::cout << "c1 = 3 + 4i" << std::endl;
    std::cout << "c2 = 1 + 2i" << std::endl << std::endl;

    constexpr auto sum = c1 + c2;
    std::cout << "c1 + c2 = " << sum.real() << " + " << sum.imag() << "i" << std::endl;

    constexpr auto product = c1 * c2;
    std::cout << "c1 * c2 = " << product.real() << " + " << product.imag() << "i" << std::endl;

    constexpr double abs_val = c1.abs();
    std::cout << "|c1|² = " << abs_val << std::endl;

    std::cout << "\n编译期复数运算" << std::endl;
}

// ============ 数组包装类 ============

template<typename T, std::size_t N>
class Array {
public:
    constexpr Array() : data_{} {}

    constexpr T& operator[](std::size_t i) { return data_[i]; }
    constexpr const T& operator[](std::size_t i) const { return data_[i]; }

    constexpr std::size_t size() const { return N; }

    constexpr void fill(const T& value) {
        for (std::size_t i = 0; i < N; ++i) {
            data_[i] = value;
        }
    }

private:
    T data_[N];
};

template<std::size_t N>
constexpr Array<int, N> generateSequence() {
    Array<int, N> arr;
    for (std::size_t i = 0; i < N; ++i) {
        arr[i] = static_cast<int>(i);
    }
    return arr;
}

void demonstrateArrayClass() {
    printSeparator("数组包装类");

    constexpr auto arr = generateSequence<10>();

    std::cout << "编译期生成序列: ";
    for (std::size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;

    constexpr Array<int, 5> arr2 = []() {
        Array<int, 5> a;
        a.fill(42);
        return a;
    }();

    std::cout << "\n编译期填充: ";
    for (std::size_t i = 0; i < arr2.size(); ++i) {
        std::cout << arr2[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "\nconstexpr 容器类" << std::endl;
}

// ============ 计数器类 ============

class Counter {
public:
    constexpr Counter() : count_(0) {}

    constexpr void increment() { ++count_; }
    constexpr void decrement() { --count_; }
    constexpr void add(int n) { count_ += n; }

    constexpr int get() const { return count_; }

private:
    int count_;
};

constexpr int computeWithCounter() {
    Counter c;
    c.add(10);
    c.increment();
    c.increment();
    c.decrement();
    return c.get();
}

void demonstrateStatefulClass() {
    printSeparator("有状态的类");

    constexpr int result = computeWithCounter();
    std::cout << "computeWithCounter() = " << result << std::endl;

    constexpr Counter c = []() {
        Counter counter;
        for (int i = 0; i < 100; ++i) {
            counter.increment();
        }
        return counter;
    }();

    std::cout << "循环计数 100 次: " << c.get() << std::endl;

    std::cout << "\n编译期状态变化" << std::endl;
}

// ============ 实际应用 ============

class Rational {
public:
    constexpr Rational(int num, int den) : num_(num), den_(den) {
        normalize();
    }

    constexpr int numerator() const { return num_; }
    constexpr int denominator() const { return den_; }

    constexpr Rational operator+(const Rational& other) const {
        return Rational(
            num_ * other.den_ + other.num_ * den_,
            den_ * other.den_
        );
    }

    constexpr Rational operator*(const Rational& other) const {
        return Rational(num_ * other.num_, den_ * other.den_);
    }

private:
    int num_, den_;

    constexpr void normalize() {
        int g = gcd(num_, den_);
        num_ /= g;
        den_ /= g;
        if (den_ < 0) {
            num_ = -num_;
            den_ = -den_;
        }
    }

    static constexpr int gcd(int a, int b) {
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a < 0 ? -a : a;
    }
};

void demonstratePractical() {
    printSeparator("实际应用 - 有理数");

    constexpr Rational r1(1, 2);
    constexpr Rational r2(1, 3);

    std::cout << "r1 = 1/2" << std::endl;
    std::cout << "r2 = 1/3" << std::endl << std::endl;

    constexpr auto sum = r1 + r2;
    std::cout << "r1 + r2 = " << sum.numerator() << "/" << sum.denominator() << std::endl;

    constexpr auto product = r1 * r2;
    std::cout << "r1 * r2 = " << product.numerator() << "/" << product.denominator() << std::endl;

    constexpr Rational r3(6, 8);
    std::cout << "\nRational(6, 8) 约分为: "
              << r3.numerator() << "/" << r3.denominator() << std::endl;

    std::cout << "\n编译期有理数运算" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. constexpr 构造函数" << std::endl;
    std::cout << "   创建编译期对象" << std::endl;

    std::cout << "\n2. constexpr getter" << std::endl;
    std::cout << "   编译期访问数据" << std::endl;

    std::cout << "\n3. C++14 可修改成员" << std::endl;
    std::cout << "   更灵活的编译期计算" << std::endl;

    std::cout << "\n4. 运算符重载 constexpr" << std::endl;
    std::cout << "   支持编译期运算" << std::endl;

    std::cout << "\n5. 编译期数据生成" << std::endl;
    std::cout << "   预计算结果" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 所有成员函数都可 constexpr" << std::endl;
    std::cout << "   不限于 const 函数" << std::endl;

    std::cout << "\n2. 构造函数需初始化所有成员" << std::endl;
    std::cout << "   或有默认值" << std::endl;

    std::cout << "\n3. 不能有虚函数" << std::endl;
    std::cout << "   constexpr 限制" << std::endl;

    std::cout << "\n4. 编译时间考虑" << std::endl;
    std::cout << "   复杂计算耗时" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 数学类型（复数、有理数）" << std::endl;
    std::cout << "  • 几何类型（点、向量）" << std::endl;
    std::cout << "  • 编译期容器" << std::endl;
    std::cout << "  • 配置类" << std::endl;

    std::cout << "\nconstexpr 成员函数：编译期 OOP！" << std::endl;
}

int main() {
    std::cout << "=== C++14: constexpr 成员函数 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicClass();
    demonstrateComplexClass();
    demonstrateArrayClass();
    demonstrateStatefulClass();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. constexpr 构造函数" << std::endl;
    std::cout << "2. constexpr 成员函数可修改" << std::endl;
    std::cout << "3. 创建编译期对象" << std::endl;
    std::cout << "4. 运算符重载支持" << std::endl;
    std::cout << "5. 编译期 OOP" << std::endl;
    std::cout << "6. 不再隐式 const" << std::endl;
    std::cout << "7. 复杂类型支持" << std::endl;
    std::cout << "8. 预计算优化" << std::endl;
    std::cout << "\nconstexpr 类：强大的编译期工具！" << std::endl;

    return 0;
}
