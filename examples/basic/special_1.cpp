/**
 * 示例: basic_special_1.cpp
 * 主题: 拷贝构造和拷贝赋值运算符
 *
 * 知识点:
 * - 拷贝构造函数
 * - 拷贝赋值运算符
 * - 深拷贝 vs 浅拷贝
 * - 自赋值检查
 * - 三法则（Rule of Three）
 *
 * 编译运行:
 * make basic_special_1
 */

#include <iostream>
#include <cstring>

// 浅拷贝的问题示例
class ShallowCopy {
public:
    ShallowCopy(const char* str) {
        size_ = strlen(str) + 1;
        data_ = new char[size_];
        strcpy(data_, str);
        std::cout << "构造: " << data_ << " (地址: " << (void*)data_ << ")" << std::endl;
    }

    // 编译器生成的默认拷贝构造（浅拷贝）
    // ShallowCopy(const ShallowCopy& other) = default;

    ~ShallowCopy() {
        std::cout << "析构: " << data_ << " (地址: " << (void*)data_ << ")" << std::endl;
        delete[] data_;
    }

    const char* getData() const { return data_; }

private:
    char* data_;
    size_t size_;
};

// 正确的深拷贝实现
class DeepCopy {
public:
    DeepCopy(const char* str) {
        size_ = strlen(str) + 1;
        data_ = new char[size_];
        strcpy(data_, str);
        std::cout << "构造: " << data_ << " (地址: " << (void*)data_ << ")" << std::endl;
    }

    // 拷贝构造函数（深拷贝）
    DeepCopy(const DeepCopy& other) {
        size_ = other.size_;
        data_ = new char[size_];  // 分配新内存
        strcpy(data_, other.data_);
        std::cout << "拷贝构造: " << data_ << " (地址: " << (void*)data_ << ")" << std::endl;
    }

    // 拷贝赋值运算符（深拷贝）
    DeepCopy& operator=(const DeepCopy& other) {
        std::cout << "拷贝赋值: " << other.data_ << " -> " << data_ << std::endl;

        // 1. 自赋值检查
        if (this == &other) {
            std::cout << "  检测到自赋值，直接返回" << std::endl;
            return *this;
        }

        // 2. 释放旧资源
        delete[] data_;

        // 3. 分配新资源并拷贝
        size_ = other.size_;
        data_ = new char[size_];
        strcpy(data_, other.data_);

        std::cout << "  新地址: " << (void*)data_ << std::endl;

        // 4. 返回 *this
        return *this;
    }

    ~DeepCopy() {
        std::cout << "析构: " << data_ << " (地址: " << (void*)data_ << ")" << std::endl;
        delete[] data_;
    }

    const char* getData() const { return data_; }
    void setData(const char* str) {
        delete[] data_;
        size_ = strlen(str) + 1;
        data_ = new char[size_];
        strcpy(data_, str);
    }

private:
    char* data_;
    size_t size_;
};

// 演示浅拷贝的问题
void demonstrateShallowCopyProblem() {
    std::cout << "=== 浅拷贝的问题 ===" << std::endl << std::endl;

    std::cout << "警告: 以下代码可能崩溃（演示目的）" << std::endl;
    std::cout << "问题: 两个对象共享同一块内存，析构时会重复释放" << std::endl << std::endl;

    // 实际使用中不要这样做！
    // {
    //     ShallowCopy s1("Hello");
    //     ShallowCopy s2 = s1;  // 浅拷贝：s2.data_ 指向 s1.data_
    //     // 离开作用域：先析构 s2，释放内存
    //     // 然后析构 s1，再次释放同一块内存 -> 崩溃！
    // }
}

// 演示深拷贝
void demonstrateDeepCopy() {
    std::cout << "\n\n=== 深拷贝的正确实现 ===" << std::endl << std::endl;

    std::cout << "--- 拷贝构造 ---" << std::endl;
    DeepCopy d1("Hello");
    DeepCopy d2 = d1;  // 调用拷贝构造函数
    DeepCopy d3(d1);   // 同样调用拷贝构造函数

    std::cout << "\nd1: " << d1.getData() << std::endl;
    std::cout << "d2: " << d2.getData() << std::endl;
    std::cout << "d3: " << d3.getData() << std::endl;

    // 修改 d2 不影响 d1
    d2.setData("World");
    std::cout << "\n修改 d2 后:" << std::endl;
    std::cout << "d1: " << d1.getData() << std::endl;
    std::cout << "d2: " << d2.getData() << std::endl;

    std::cout << "\n--- 拷贝赋值 ---" << std::endl;
    DeepCopy d4("C++");
    std::cout << "赋值前 d4: " << d4.getData() << std::endl;

    d4 = d1;  // 调用拷贝赋值运算符
    std::cout << "赋值后 d4: " << d4.getData() << std::endl;

    // 自赋值测试
    std::cout << "\n--- 自赋值测试 ---" << std::endl;
    d4 = d4;  // 自赋值

    std::cout << "\n--- 析构（离开作用域） ---" << std::endl;
}

// 三法则
void explainRuleOfThree() {
    std::cout << "\n\n=== 三法则（Rule of Three）===" << std::endl << std::endl;

    std::cout << "如果一个类需要以下任何一个，通常需要全部三个：" << std::endl;
    std::cout << "1. 析构函数" << std::endl;
    std::cout << "2. 拷贝构造函数" << std::endl;
    std::cout << "3. 拷贝赋值运算符" << std::endl;

    std::cout << "\n原因:" << std::endl;
    std::cout << "- 如果需要自定义析构函数，说明对象管理资源" << std::endl;
    std::cout << "- 管理资源的对象需要深拷贝" << std::endl;
    std::cout << "- 默认拷贝是浅拷贝，会导致问题" << std::endl;

    std::cout << "\n拷贝赋值运算符的标准模式:" << std::endl;
    std::cout << "T& operator=(const T& other) {" << std::endl;
    std::cout << "    if (this != &other) {  // 1. 自赋值检查" << std::endl;
    std::cout << "        // 2. 释放旧资源" << std::endl;
    std::cout << "        // 3. 分配并拷贝新资源" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "    return *this;          // 4. 返回 *this" << std::endl;
    std::cout << "}" << std::endl;
}

int main() {
    std::cout << "=== 拷贝构造和拷贝赋值 ===" << std::endl << std::endl;

    demonstrateShallowCopyProblem();
    demonstrateDeepCopy();
    explainRuleOfThree();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 拷贝构造函数: T(const T& other)" << std::endl;
    std::cout << "2. 拷贝赋值运算符: T& operator=(const T& other)" << std::endl;
    std::cout << "3. 默认拷贝是浅拷贝（成员逐个拷贝）" << std::endl;
    std::cout << "4. 管理资源的类需要深拷贝" << std::endl;
    std::cout << "5. 拷贝赋值必须检查自赋值" << std::endl;
    std::cout << "6. 遵循三法则：析构、拷贝构造、拷贝赋值" << std::endl;
    std::cout << "7. C++11 扩展为五法则（加移动构造和移动赋值）" << std::endl;

    return 0;
}
