/**
 * 示例: basic_operator_1.cpp
 * 主题: 算术运算符重载
 *
 * 知识点:
 * - 重载算术运算符 (+, -, *, /, %)
 * - 成员函数 vs 非成员函数
 * - 返回值优化
 * - 复合赋值运算符
 *
 * 编译运行:
 * make basic_operator_1
 */

#include <iostream>

// 复数类
class Complex {
public:
    Complex(double real = 0.0, double imag = 0.0)
        : real_(real), imag_(imag) {}

    // 成员函数形式的运算符重载
    Complex operator+(const Complex& other) const {
        return Complex(real_ + other.real_, imag_ + other.imag_);
    }

    Complex operator-(const Complex& other) const {
        return Complex(real_ - other.real_, imag_ - other.imag_);
    }

    // 复合赋值运算符（总是成员函数）
    Complex& operator+=(const Complex& other) {
        real_ += other.real_;
        imag_ += other.imag_;
        return *this;
    }

    Complex& operator-=(const Complex& other) {
        real_ -= other.real_;
        imag_ -= other.imag_;
        return *this;
    }

    // 一元运算符
    Complex operator-() const {
        return Complex(-real_, -imag_);
    }

    Complex operator+() const {
        return *this;
    }

    void print() const {
        std::cout << real_;
        if (imag_ >= 0) std::cout << "+";
        std::cout << imag_ << "i";
    }

    double getReal() const { return real_; }
    double getImag() const { return imag_; }

private:
    double real_;
    double imag_;
};

// 非成员函数形式的运算符重载
Complex operator*(const Complex& lhs, const Complex& rhs) {
    return Complex(
        lhs.getReal() * rhs.getReal() - lhs.getImag() * rhs.getImag(),
        lhs.getReal() * rhs.getImag() + lhs.getImag() * rhs.getReal()
    );
}

// 向量类
class Vector2D {
public:
    Vector2D(double x = 0.0, double y = 0.0) : x_(x), y_(y) {}

    // 向量加法
    Vector2D operator+(const Vector2D& other) const {
        return Vector2D(x_ + other.x_, y_ + other.y_);
    }

    // 向量减法
    Vector2D operator-(const Vector2D& other) const {
        return Vector2D(x_ - other.x_, y_ - other.y_);
    }

    // 数乘（成员函数）
    Vector2D operator*(double scalar) const {
        return Vector2D(x_ * scalar, y_ * scalar);
    }

    // 点积
    double dot(const Vector2D& other) const {
        return x_ * other.x_ + y_ * other.y_;
    }

    void print() const {
        std::cout << "(" << x_ << ", " << y_ << ")";
    }

    double getX() const { return x_; }
    double getY() const { return y_; }

private:
    double x_, y_;
};

// 数乘（非成员函数，支持 scalar * vector）
Vector2D operator*(double scalar, const Vector2D& vec) {
    return vec * scalar;
}

// 演示复数运算
void demonstrateComplex() {
    std::cout << "=== 复数运算 ===" << std::endl << std::endl;

    Complex c1(3.0, 4.0);
    Complex c2(1.0, 2.0);

    std::cout << "c1 = "; c1.print(); std::cout << std::endl;
    std::cout << "c2 = "; c2.print(); std::cout << std::endl << std::endl;

    Complex sum = c1 + c2;
    std::cout << "c1 + c2 = "; sum.print(); std::cout << std::endl;

    Complex diff = c1 - c2;
    std::cout << "c1 - c2 = "; diff.print(); std::cout << std::endl;

    Complex prod = c1 * c2;
    std::cout << "c1 * c2 = "; prod.print(); std::cout << std::endl;

    Complex neg = -c1;
    std::cout << "-c1 = "; neg.print(); std::cout << std::endl << std::endl;

    // 复合赋值
    c1 += c2;
    std::cout << "c1 += c2: "; c1.print(); std::cout << std::endl;
}

// 演示向量运算
void demonstrateVector() {
    std::cout << "\n\n=== 向量运算 ===" << std::endl << std::endl;

    Vector2D v1(3.0, 4.0);
    Vector2D v2(1.0, 2.0);

    std::cout << "v1 = "; v1.print(); std::cout << std::endl;
    std::cout << "v2 = "; v2.print(); std::cout << std::endl << std::endl;

    Vector2D sum = v1 + v2;
    std::cout << "v1 + v2 = "; sum.print(); std::cout << std::endl;

    Vector2D diff = v1 - v2;
    std::cout << "v1 - v2 = "; diff.print(); std::cout << std::endl;

    Vector2D scaled1 = v1 * 2.0;
    std::cout << "v1 * 2.0 = "; scaled1.print(); std::cout << std::endl;

    Vector2D scaled2 = 3.0 * v1;
    std::cout << "3.0 * v1 = "; scaled2.print(); std::cout << std::endl;

    double dotProd = v1.dot(v2);
    std::cout << "v1 · v2 = " << dotProd << std::endl;
}

int main() {
    std::cout << "=== 算术运算符重载 ===" << std::endl << std::endl;

    demonstrateComplex();
    demonstrateVector();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 二元运算符可以作为成员或非成员函数" << std::endl;
    std::cout << "2. 成员函数形式: obj.operator+(other)" << std::endl;
    std::cout << "3. 非成员函数形式: operator+(lhs, rhs)" << std::endl;
    std::cout << "4. 复合赋值运算符(+=, -=)应该是成员函数并返回*this" << std::endl;
    std::cout << "5. 一元运算符(+, -)通常是成员函数" << std::endl;
    std::cout << "6. 非成员函数支持对称操作（如 2.0 * vec）" << std::endl;

    return 0;
}
