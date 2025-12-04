/**
 * 示例: basic_special_2.cpp
 * 主题: 三法则和五法则
 *
 * 知识点:
 * - 三法则（Rule of Three）
 * - 五法则（Rule of Five）- C++11
 * - 零法则（Rule of Zero）
 * - 何时需要自定义特殊成员函数
 *
 * 编译运行:
 * make basic_special_2
 */

#include <iostream>
#include <cstring>
#include <algorithm>

// ========== 三法则示例 ==========

class String {
public:
    // 1. 析构函数
    ~String() {
        std::cout << "析构: " << (data_ ? data_ : "null") << std::endl;
        delete[] data_;
    }

    // 普通构造函数
    String(const char* str = "") {
        if (str) {
            size_ = strlen(str) + 1;
            data_ = new char[size_];
            strcpy(data_, str);
            std::cout << "构造: " << data_ << std::endl;
        } else {
            size_ = 1;
            data_ = new char[1];
            data_[0] = '\0';
            std::cout << "构造: (空)" << std::endl;
        }
    }

    // 2. 拷贝构造函数
    String(const String& other) {
        size_ = other.size_;
        data_ = new char[size_];
        strcpy(data_, other.data_);
        std::cout << "拷贝构造: " << data_ << std::endl;
    }

    // 3. 拷贝赋值运算符
    String& operator=(const String& other) {
        std::cout << "拷贝赋值: " << other.data_ << " -> " << data_ << std::endl;

        if (this != &other) {
            delete[] data_;

            size_ = other.size_;
            data_ = new char[size_];
            strcpy(data_, other.data_);
        }

        return *this;
    }

    const char* c_str() const { return data_; }

private:
    char* data_;
    size_t size_;
};

// ========== 五法则示例（预览 C++11）==========

class Buffer {
public:
    // 普通构造
    Buffer(size_t size = 0) : size_(size), data_(size ? new int[size] : nullptr) {
        std::cout << "构造 Buffer, size=" << size_ << std::endl;
        if (data_) {
            for (size_t i = 0; i < size_; ++i) data_[i] = 0;
        }
    }

    // 1. 析构函数
    ~Buffer() {
        std::cout << "析构 Buffer, size=" << size_ << std::endl;
        delete[] data_;
    }

    // 2. 拷贝构造
    Buffer(const Buffer& other) : size_(other.size_), data_(size_ ? new int[size_] : nullptr) {
        std::cout << "拷贝构造 Buffer, size=" << size_ << std::endl;
        if (data_) {
            for (size_t i = 0; i < size_; ++i) {
                data_[i] = other.data_[i];
            }
        }
    }

    // 3. 拷贝赋值
    Buffer& operator=(const Buffer& other) {
        std::cout << "拷贝赋值 Buffer, size=" << other.size_ << std::endl;

        if (this != &other) {
            delete[] data_;

            size_ = other.size_;
            data_ = size_ ? new int[size_] : nullptr;

            if (data_) {
                for (size_t i = 0; i < size_; ++i) {
                    data_[i] = other.data_[i];
                }
            }
        }

        return *this;
    }

    // 4. 移动构造（C++11 预览）
    // Buffer(Buffer&& other) noexcept
    //     : size_(other.size_), data_(other.data_) {
    //     other.size_ = 0;
    //     other.data_ = nullptr;
    //     std::cout << "移动构造 Buffer" << std::endl;
    // }

    // 5. 移动赋值（C++11 预览）
    // Buffer& operator=(Buffer&& other) noexcept {
    //     if (this != &other) {
    //         delete[] data_;
    //         size_ = other.size_;
    //         data_ = other.data_;
    //         other.size_ = 0;
    //         other.data_ = nullptr;
    //         std::cout << "移动赋值 Buffer" << std::endl;
    //     }
    //     return *this;
    // }

    size_t size() const { return size_; }
    int& operator[](size_t i) { return data_[i]; }
    const int& operator[](size_t i) const { return data_[i]; }

private:
    size_t size_;
    int* data_;
};

// ========== 零法则示例 ==========

// 不管理资源的类，使用默认生成的特殊成员函数
class Point {
public:
    Point(int x = 0, int y = 0) : x_(x), y_(y) {}

    // 使用编译器生成的默认版本
    // ~Point() = default;
    // Point(const Point&) = default;
    // Point& operator=(const Point&) = default;

    void print() const {
        std::cout << "(" << x_ << ", " << y_ << ")" << std::endl;
    }

private:
    int x_, y_;
};

// 使用 RAII 的类（推荐方式）
#include <string>
#include <vector>

class BetterString {
public:
    BetterString(const char* str = "") : data_(str ? str : "") {}

    // 不需要自定义任何特殊成员函数！
    // std::string 会自动管理内存

    const char* c_str() const { return data_.c_str(); }

private:
    std::string data_;  // 使用 std::string 而不是 char*
};

// 演示三法则
void demonstrateRuleOfThree() {
    std::cout << "=== 三法则演示 ===" << std::endl << std::endl;

    String s1("Hello");
    String s2 = s1;  // 拷贝构造
    String s3("World");
    s3 = s1;  // 拷贝赋值

    std::cout << "\ns1: " << s1.c_str() << std::endl;
    std::cout << "s2: " << s2.c_str() << std::endl;
    std::cout << "s3: " << s3.c_str() << std::endl;

    std::cout << "\n析构开始..." << std::endl;
}

// 演示 Buffer 类
void demonstrateBuffer() {
    std::cout << "\n\n=== Buffer 类演示 ===" << std::endl << std::endl;

    Buffer b1(5);
    for (size_t i = 0; i < b1.size(); ++i) {
        b1[i] = i * 10;
    }

    Buffer b2 = b1;  // 拷贝构造

    std::cout << "b2 内容: ";
    for (size_t i = 0; i < b2.size(); ++i) {
        std::cout << b2[i] << " ";
    }
    std::cout << std::endl;

    Buffer b3(3);
    b3 = b1;  // 拷贝赋值

    std::cout << "\n析构开始..." << std::endl;
}

// 演示零法则
void demonstrateRuleOfZero() {
    std::cout << "\n\n=== 零法则演示 ===" << std::endl << std::endl;

    std::cout << "Point 类不需要自定义特殊成员函数:" << std::endl;
    Point p1(1, 2);
    Point p2 = p1;  // 默认拷贝构造OK
    Point p3(0, 0);
    p3 = p1;  // 默认拷贝赋值OK

    p1.print();
    p2.print();
    p3.print();

    std::cout << "\nBetterString 类使用 std::string 管理内存:" << std::endl;
    BetterString bs1("Hello");
    BetterString bs2 = bs1;  // 自动深拷贝
    std::cout << "bs1: " << bs1.c_str() << std::endl;
    std::cout << "bs2: " << bs2.c_str() << std::endl;
}

// 规则总结
void summarizeRules() {
    std::cout << "\n\n=== 规则总结 ===" << std::endl << std::endl;

    std::cout << "三法则（Rule of Three）:" << std::endl;
    std::cout << "如果需要以下之一，通常需要全部:" << std::endl;
    std::cout << "1. 析构函数" << std::endl;
    std::cout << "2. 拷贝构造函数" << std::endl;
    std::cout << "3. 拷贝赋值运算符" << std::endl;

    std::cout << "\n五法则（Rule of Five，C++11）:" << std::endl;
    std::cout << "在三法则基础上，还需要:" << std::endl;
    std::cout << "4. 移动构造函数" << std::endl;
    std::cout << "5. 移动赋值运算符" << std::endl;

    std::cout << "\n零法则（Rule of Zero）:" << std::endl;
    std::cout << "- 尽量不要手动管理资源" << std::endl;
    std::cout << "- 使用 std::string, std::vector 等 RAII 类" << std::endl;
    std::cout << "- 让编译器生成默认的特殊成员函数" << std::endl;
    std::cout << "- 这是最推荐的方式！" << std::endl;

    std::cout << "\n何时使用哪个规则:" << std::endl;
    std::cout << "1. 优先使用零法则（不管理资源）" << std::endl;
    std::cout << "2. 如果必须管理资源，使用五法则（C++11）" << std::endl;
    std::cout << "3. C++11 之前，使用三法则" << std::endl;

    std::cout << "\n= default 和 = delete (C++11):" << std::endl;
    std::cout << "- = default: 显式要求编译器生成默认版本" << std::endl;
    std::cout << "- = delete: 删除函数，禁止使用" << std::endl;
    std::cout << "例如: Buffer(const Buffer&) = delete;  // 禁止拷贝" << std::endl;
}

int main() {
    std::cout << "=== 三法则和五法则 ===" << std::endl << std::endl;

    demonstrateRuleOfThree();
    demonstrateBuffer();
    demonstrateRuleOfZero();
    summarizeRules();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 三法则: 析构、拷贝构造、拷贝赋值" << std::endl;
    std::cout << "2. 五法则: 三法则 + 移动构造 + 移动赋值" << std::endl;
    std::cout << "3. 零法则: 不管理资源，使用 RAII" << std::endl;
    std::cout << "4. 现代 C++ 优先使用零法则" << std::endl;
    std::cout << "5. 使用智能指针和标准库容器自动管理资源" << std::endl;

    return 0;
}
