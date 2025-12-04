/**
 * 示例: basic_operator_3.cpp
 * 主题: 下标和函数调用运算符
 *
 * 知识点:
 * - 重载下标运算符 []
 * - 重载函数调用运算符 ()
 * - const 和非 const 版本
 * - 多维数组访问
 *
 * 编译运行:
 * make basic_operator_3
 */

#include <iostream>
#include <stdexcept>
#include <cstddef>

// 动态数组类
class Array {
public:
    explicit Array(size_t size) : size_(size), data_(new int[size]) {
        for (size_t i = 0; i < size_; ++i) {
            data_[i] = 0;
        }
    }

    ~Array() {
        delete[] data_;
    }

    // 下标运算符（非 const 版本）
    int& operator[](size_t index) {
        if (index >= size_) {
            throw std::out_of_range("索引越界");
        }
        return data_[index];
    }

    // 下标运算符（const 版本）
    const int& operator[](size_t index) const {
        if (index >= size_) {
            throw std::out_of_range("索引越界");
        }
        return data_[index];
    }

    size_t size() const { return size_; }

private:
    size_t size_;
    int* data_;
};

// 二维矩阵类
class Matrix {
public:
    Matrix(size_t rows, size_t cols)
        : rows_(rows), cols_(cols), data_(new double[rows * cols]) {
        for (size_t i = 0; i < rows * cols; ++i) {
            data_[i] = 0.0;
        }
    }

    ~Matrix() {
        delete[] data_;
    }

    // 使用函数调用运算符访问元素
    double& operator()(size_t row, size_t col) {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("索引越界");
        }
        return data_[row * cols_ + col];
    }

    const double& operator()(size_t row, size_t col) const {
        if (row >= rows_ || col >= cols_) {
            throw std::out_of_range("索引越界");
        }
        return data_[row * cols_ + col];
    }

    void print() const {
        for (size_t i = 0; i < rows_; ++i) {
            for (size_t j = 0; j < cols_; ++j) {
                std::cout << (*this)(i, j) << " ";
            }
            std::cout << std::endl;
        }
    }

    size_t rows() const { return rows_; }
    size_t cols() const { return cols_; }

private:
    size_t rows_, cols_;
    double* data_;
};

// 函数对象（仿函数）
class Multiplier {
public:
    Multiplier(int factor) : factor_(factor) {}

    // 函数调用运算符
    int operator()(int x) const {
        return x * factor_;
    }

private:
    int factor_;
};

// 累加器（有状态的函数对象）
class Accumulator {
public:
    Accumulator() : sum_(0) {}

    void operator()(int value) {
        sum_ += value;
    }

    int getSum() const { return sum_; }

private:
    int sum_;
};

// 演示下标运算符
void demonstrateSubscript() {
    std::cout << "=== 下标运算符 [] ===" << std::endl << std::endl;

    Array arr(5);

    // 写入
    for (size_t i = 0; i < arr.size(); ++i) {
        arr[i] = i * 10;
    }

    // 读取
    std::cout << "数组内容: ";
    for (size_t i = 0; i < arr.size(); ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;

    // const 对象
    const Array constArr(3);
    std::cout << "const 数组: " << constArr[0] << std::endl;

    // 越界检查
    try {
        arr[10] = 100;  // 抛出异常
    } catch (const std::out_of_range& e) {
        std::cout << "异常: " << e.what() << std::endl;
    }
}

// 演示函数调用运算符（二维数组）
void demonstrateFunctionCall() {
    std::cout << "\n\n=== 函数调用运算符 () - 二维矩阵 ===" << std::endl << std::endl;

    Matrix mat(3, 3);

    // 设置值
    for (size_t i = 0; i < 3; ++i) {
        for (size_t j = 0; j < 3; ++j) {
            mat(i, j) = i * 3 + j + 1;
        }
    }

    std::cout << "矩阵内容:" << std::endl;
    mat.print();

    std::cout << "\nmat(1, 2) = " << mat(1, 2) << std::endl;
}

// 演示函数对象
void demonstrateFunctor() {
    std::cout << "\n\n=== 函数对象（仿函数）===" << std::endl << std::endl;

    Multiplier times3(3);

    std::cout << "times3(5) = " << times3(5) << std::endl;
    std::cout << "times3(10) = " << times3(10) << std::endl;

    Multiplier times5(5);
    std::cout << "times5(4) = " << times5(4) << std::endl;

    // 累加器
    std::cout << "\n累加器:" << std::endl;
    Accumulator acc;
    acc(10);
    acc(20);
    acc(30);
    std::cout << "总和: " << acc.getSum() << std::endl;
}

int main() {
    std::cout << "=== 下标和函数调用运算符 ===" << std::endl << std::endl;

    demonstrateSubscript();
    demonstrateFunctionCall();
    demonstrateFunctor();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "下标运算符 []:" << std::endl;
    std::cout << "1. 必须是成员函数" << std::endl;
    std::cout << "2. 通常提供 const 和非 const 版本" << std::endl;
    std::cout << "3. 用于类似数组的访问" << std::endl;
    std::cout << "4. 只能接受一个参数" << std::endl;

    std::cout << "\n函数调用运算符 ():" << std::endl;
    std::cout << "1. 必须是成员函数" << std::endl;
    std::cout << "2. 可以接受任意数量的参数" << std::endl;
    std::cout << "3. 用于多维数组访问或创建函数对象" << std::endl;
    std::cout << "4. 函数对象可以有状态，比普通函数更灵活" << std::endl;

    return 0;
}
