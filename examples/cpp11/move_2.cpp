/**
 * 示例: cpp11_move_2.cpp
 * 主题: std::move 和移动语义详解
 *
 * 知识点:
 * - std::move 的本质与作用
 * - 移动构造函数详解
 * - 移动赋值运算符详解
 * - 移动语义的性能优势
 * - 移动后状态管理
 * - 五法则（Rule of Five）
 *
 * 编译运行:
 * make cpp11_move_2
 */

#include <iostream>
#include <string>
#include <vector>
#include <utility>  // std::move
#include <cstring>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateStdMove() {
    printSeparator("std::move 的本质");

    std::cout << "std::move 是什么？" << std::endl << std::endl;

    std::cout << "错误理解：" << std::endl;
    std::cout << "  ❌ std::move 会移动对象" << std::endl;
    std::cout << "  ❌ std::move 会修改对象" << std::endl;
    std::cout << "  ❌ std::move 会做任何事情" << std::endl;

    std::cout << "\n正确理解：" << std::endl;
    std::cout << "  ✅ std::move 只是类型转换（cast）" << std::endl;
    std::cout << "  ✅ 将左值转换为右值引用" << std::endl;
    std::cout << "  ✅ 告诉编译器：这个对象可以被移动" << std::endl;

    std::cout << "\n--- 简化的 std::move 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "typename remove_reference<T>::type&& move(T&& t) {" << std::endl;
    std::cout << "    return static_cast<typename remove_reference<T>::type&&>(t);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n本质就是一个 static_cast！" << std::endl;

    std::cout << "\n--- 实际演示 ---" << std::endl << std::endl;

    std::string s1 = "Hello";
    std::cout << "string s1 = \"Hello\";" << std::endl;
    std::cout << "s1 = \"" << s1 << "\"" << std::endl;

    std::string&& rref = std::move(s1);
    std::cout << "\nstring&& rref = std::move(s1);" << std::endl;
    std::cout << "// std::move 只是返回了 s1 的右值引用" << std::endl;
    std::cout << "s1 = \"" << s1 << "\" (没有变化！)" << std::endl;
    std::cout << "rref = \"" << rref << "\"" << std::endl;

    std::cout << "\n⚠️  重要：std::move 本身不移动任何东西！" << std::endl;
    std::cout << "    真正的移动发生在移动构造/赋值函数中" << std::endl;
}

void demonstrateWhenMoveHappens() {
    printSeparator("移动何时发生");

    std::cout << "移动发生的时机：" << std::endl << std::endl;

    std::cout << "1. 调用移动构造函数" << std::endl;
    std::cout << "   MyClass obj2(std::move(obj1));" << std::endl;
    std::cout << "   MyClass obj3 = std::move(obj1);" << std::endl;

    std::cout << "\n2. 调用移动赋值运算符" << std::endl;
    std::cout << "   obj2 = std::move(obj1);" << std::endl;

    std::cout << "\n3. 容器操作" << std::endl;
    std::cout << "   vec.push_back(std::move(obj));" << std::endl;
    std::cout << "   vec.emplace_back(std::move(obj));" << std::endl;

    std::cout << "\n4. 函数返回值（自动）" << std::endl;
    std::cout << "   return localObject;  // 编译器自动移动" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    std::string s1 = "Original";
    std::cout << "string s1 = \"Original\";" << std::endl;
    std::cout << "s1 = \"" << s1 << "\"" << std::endl;

    // 只转换类型，不移动
    std::string&& rref = std::move(s1);
    std::cout << "\nstring&& rref = std::move(s1);  // 只是类型转换" << std::endl;
    std::cout << "s1 = \"" << s1 << "\" (未改变)" << std::endl;

    // 真正移动：调用移动构造
    std::string s2 = std::move(s1);
    std::cout << "\nstring s2 = std::move(s1);  // 调用移动构造，真正移动" << std::endl;
    std::cout << "s1 = \"" << s1 << "\" (被移走，处于有效但未指定状态)" << std::endl;
    std::cout << "s2 = \"" << s2 << "\" (获得资源)" << std::endl;

    (void)rref;  // 避免未使用警告
}

// 演示类：带完整的移动语义
class MyString {
public:
    // 1. 构造函数
    MyString(const char* str = "") {
        size_ = std::strlen(str);
        data_ = new char[size_ + 1];
        std::strcpy(data_, str);
        std::cout << "  [构造] \"" << data_ << "\" (地址: " << static_cast<void*>(data_) << ")" << std::endl;
    }

    // 2. 拷贝构造函数
    MyString(const MyString& other) {
        std::cout << "  [拷贝构造] \"" << other.data_ << "\" -> 新对象" << std::endl;
        size_ = other.size_;
        data_ = new char[size_ + 1];  // 分配新内存
        std::strcpy(data_, other.data_);  // 深拷贝
        std::cout << "    新地址: " << static_cast<void*>(data_) << std::endl;
    }

    // 3. 移动构造函数 ⭐
    MyString(MyString&& other) noexcept {
        std::cout << "  [移动构造] \"" << (other.data_ ? other.data_ : "null") << "\" -> 新对象" << std::endl;
        std::cout << "    原地址: " << static_cast<void*>(other.data_) << std::endl;

        // 直接"偷走"资源指针，不需要分配新内存
        size_ = other.size_;
        data_ = other.data_;

        // 将源对象置为有效但未指定状态
        other.data_ = nullptr;
        other.size_ = 0;

        std::cout << "    偷走后，源对象 data_ = nullptr" << std::endl;
    }

    // 4. 拷贝赋值运算符
    MyString& operator=(const MyString& other) {
        std::cout << "  [拷贝赋值] \"" << other.data_ << "\"" << std::endl;

        if (this != &other) {
            delete[] data_;  // 释放旧资源

            size_ = other.size_;
            data_ = new char[size_ + 1];  // 分配新内存
            std::strcpy(data_, other.data_);  // 深拷贝
        }
        return *this;
    }

    // 5. 移动赋值运算符 ⭐
    MyString& operator=(MyString&& other) noexcept {
        std::cout << "  [移动赋值] \"" << (other.data_ ? other.data_ : "null") << "\"" << std::endl;

        if (this != &other) {
            delete[] data_;  // 释放旧资源

            // "偷走"资源
            size_ = other.size_;
            data_ = other.data_;

            // 置空源对象
            other.data_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    // 6. 析构函数
    ~MyString() {
        std::cout << "  [析构] \"" << (data_ ? data_ : "null") << "\"";
        if (data_) {
            std::cout << " (地址: " << static_cast<void*>(data_) << ")";
        }
        std::cout << std::endl;
        delete[] data_;
    }

    const char* c_str() const { return data_ ? data_ : ""; }
    size_t size() const { return size_; }

private:
    char* data_;
    size_t size_;
};

void demonstrateMoveConstructor() {
    printSeparator("移动构造函数详解");

    std::cout << "移动构造函数签名：" << std::endl;
    std::cout << "  MyClass(MyClass&& other) noexcept;" << std::endl;
    std::cout << std::endl;

    std::cout << "关键点：" << std::endl;
    std::cout << "  • 参数是右值引用 &&" << std::endl;
    std::cout << "  • 应该标记为 noexcept" << std::endl;
    std::cout << "  • \"偷走\"资源，不分配新内存" << std::endl;
    std::cout << "  • 将源对象置为有效但未指定状态" << std::endl;

    std::cout << "\n--- 对比拷贝和移动 ---" << std::endl << std::endl;

    std::cout << "1. 创建原对象：" << std::endl;
    MyString s1("Hello World");

    std::cout << "\n2. 拷贝构造（深拷贝）：" << std::endl;
    MyString s2 = s1;  // 拷贝构造
    std::cout << "   s1 = \"" << s1.c_str() << "\"" << std::endl;
    std::cout << "   s2 = \"" << s2.c_str() << "\"" << std::endl;
    std::cout << "   结果：两个独立副本，s1 未改变" << std::endl;

    std::cout << "\n3. 移动构造（浅拷贝+重置）：" << std::endl;
    MyString s3 = std::move(s1);  // 移动构造
    std::cout << "   s1 = \"" << s1.c_str() << "\" (被移走)" << std::endl;
    std::cout << "   s3 = \"" << s3.c_str() << "\" (获得资源)" << std::endl;
    std::cout << "   结果：s3 获得资源，s1 被置空" << std::endl;

    std::cout << "\n4. 性能差异：" << std::endl;
    std::cout << "   拷贝：分配新内存 + 复制数据（慢）" << std::endl;
    std::cout << "   移动：转移指针（快）" << std::endl;

    std::cout << "\n析构顺序：" << std::endl;
}

void demonstrateMoveAssignment() {
    printSeparator("移动赋值运算符详解");

    std::cout << "移动赋值运算符签名：" << std::endl;
    std::cout << "  MyClass& operator=(MyClass&& other) noexcept;" << std::endl;
    std::cout << std::endl;

    std::cout << "与移动构造的区别：" << std::endl;
    std::cout << "  • 需要先释放当前对象的资源" << std::endl;
    std::cout << "  • 需要检查自赋值（虽然罕见）" << std::endl;

    std::cout << "\n--- 演示 ---" << std::endl << std::endl;

    std::cout << "创建两个对象：" << std::endl;
    MyString s1("First");
    MyString s2("Second");

    std::cout << "\n拷贝赋值：" << std::endl;
    MyString s3("Temp");
    s3 = s2;  // 拷贝赋值
    std::cout << "s3 = \"" << s3.c_str() << "\"" << std::endl;

    std::cout << "\n移动赋值：" << std::endl;
    s3 = std::move(s1);  // 移动赋值
    std::cout << "s1 = \"" << s1.c_str() << "\" (被移走)" << std::endl;
    std::cout << "s3 = \"" << s3.c_str() << "\" (获得资源)" << std::endl;

    std::cout << "\n步骤分析：" << std::endl;
    std::cout << "  1. 释放 s3 原有的 \"Temp\" 资源" << std::endl;
    std::cout << "  2. \"偷走\" s1 的资源" << std::endl;
    std::cout << "  3. 将 s1 置空" << std::endl;

    std::cout << "\n析构：" << std::endl;
}

void demonstrateMovedFromState() {
    printSeparator("移动后状态");

    std::cout << "移动后对象的状态：" << std::endl << std::endl;

    std::cout << "C++ 标准规定：" << std::endl;
    std::cout << "  \"有效但未指定状态 (valid but unspecified state)\"" << std::endl;

    std::cout << "\n这意味着：" << std::endl;
    std::cout << "  ✅ 可以安全地析构" << std::endl;
    std::cout << "  ✅ 可以赋新值" << std::endl;
    std::cout << "  ✅ 可以调用不依赖状态的成员函数" << std::endl;
    std::cout << "  ❌ 不能假设具体的值" << std::endl;
    std::cout << "  ❌ 不应该使用其内容" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    MyString s1("Original");
    std::cout << "s1 = \"" << s1.c_str() << "\"" << std::endl;

    MyString s2 = std::move(s1);
    std::cout << "\ns2 = std::move(s1);" << std::endl;
    std::cout << "s1 = \"" << s1.c_str() << "\" (有效但未指定)" << std::endl;

    // 可以赋新值
    s1 = MyString("New Value");
    std::cout << "\ns1 = MyString(\"New Value\");" << std::endl;
    std::cout << "s1 = \"" << s1.c_str() << "\" (重新赋值后正常)" << std::endl;

    std::cout << "\n最佳实践：" << std::endl;
    std::cout << "  • 移动后不要再使用对象" << std::endl;
    std::cout << "  • 或者立即赋新值" << std::endl;
    std::cout << "  • 命名变量暗示：movedFrom, old, etc." << std::endl;

    std::cout << "\n析构：" << std::endl;
}

void demonstrateRuleOfFive() {
    printSeparator("五法则（Rule of Five）");

    std::cout << "三法则（C++03）：" << std::endl;
    std::cout << "  如果需要自定义以下之一，通常三个都需要：" << std::endl;
    std::cout << "  1. 析构函数" << std::endl;
    std::cout << "  2. 拷贝构造函数" << std::endl;
    std::cout << "  3. 拷贝赋值运算符" << std::endl;

    std::cout << "\n五法则（C++11）：" << std::endl;
    std::cout << "  在三法则基础上，增加：" << std::endl;
    std::cout << "  4. 移动构造函数" << std::endl;
    std::cout << "  5. 移动赋值运算符" << std::endl;

    std::cout << "\n--- 完整示例 ---" << std::endl << std::endl;

    std::cout << "class MyClass {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    // 1. 析构函数" << std::endl;
    std::cout << "    ~MyClass() { delete[] data_; }" << std::endl;
    std::cout << std::endl;

    std::cout << "    // 2. 拷贝构造函数" << std::endl;
    std::cout << "    MyClass(const MyClass& other) {" << std::endl;
    std::cout << "        data_ = new int[other.size_];" << std::endl;
    std::cout << "        std::copy(other.data_, other.data_ + other.size_, data_);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << std::endl;

    std::cout << "    // 3. 拷贝赋值运算符" << std::endl;
    std::cout << "    MyClass& operator=(const MyClass& other) {" << std::endl;
    std::cout << "        if (this != &other) {" << std::endl;
    std::cout << "            delete[] data_;" << std::endl;
    std::cout << "            data_ = new int[other.size_];" << std::endl;
    std::cout << "            std::copy(other.data_, other.data_ + other.size_, data_);" << std::endl;
    std::cout << "        }" << std::endl;
    std::cout << "        return *this;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << std::endl;

    std::cout << "    // 4. 移动构造函数 ⭐" << std::endl;
    std::cout << "    MyClass(MyClass&& other) noexcept" << std::endl;
    std::cout << "        : data_(other.data_), size_(other.size_) {" << std::endl;
    std::cout << "        other.data_ = nullptr;" << std::endl;
    std::cout << "        other.size_ = 0;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << std::endl;

    std::cout << "    // 5. 移动赋值运算符 ⭐" << std::endl;
    std::cout << "    MyClass& operator=(MyClass&& other) noexcept {" << std::endl;
    std::cout << "        if (this != &other) {" << std::endl;
    std::cout << "            delete[] data_;" << std::endl;
    std::cout << "            data_ = other.data_;" << std::endl;
    std::cout << "            size_ = other.size_;" << std::endl;
    std::cout << "            other.data_ = nullptr;" << std::endl;
    std::cout << "            other.size_ = 0;" << std::endl;
    std::cout << "        }" << std::endl;
    std::cout << "        return *this;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n⭐ 现代 C++ 建议：" << std::endl;
    std::cout << "  • 尽量使用 RAII 和智能指针" << std::endl;
    std::cout << "  • 编译器会自动生成移动操作（如果可以）" << std::endl;
    std::cout << "  • 只在必要时手动实现五法则" << std::endl;
}

void demonstratePerformance() {
    printSeparator("性能对比");

    std::cout << "--- 场景：向 vector 添加元素 ---" << std::endl << std::endl;

    std::vector<MyString> vec;

    std::cout << "1. push_back 左值（拷贝）：" << std::endl;
    MyString s1("Copy Me");
    vec.push_back(s1);  // 调用拷贝构造
    std::cout << "   s1 仍然有效: \"" << s1.c_str() << "\"" << std::endl;

    std::cout << "\n2. push_back 临时对象（自动移动）：" << std::endl;
    vec.push_back(MyString("Temporary"));  // 调用移动构造

    std::cout << "\n3. push_back std::move（显式移动）：" << std::endl;
    MyString s2("Move Me");
    vec.push_back(std::move(s2));  // 调用移动构造
    std::cout << "   s2 被移走: \"" << s2.c_str() << "\"" << std::endl;

    std::cout << "\n性能分析：" << std::endl;
    std::cout << "  拷贝：分配内存 + 复制数据" << std::endl;
    std::cout << "  移动：只转移指针" << std::endl;
    std::cout << "  大对象时，移动比拷贝快几个数量级！" << std::endl;

    std::cout << "\nvector 清理：" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 何时使用 std::move：" << std::endl << std::endl;

    std::cout << "1. 明确知道不再需要对象时" << std::endl;
    std::cout << "   vec.push_back(std::move(largeObject));" << std::endl;

    std::cout << "\n2. 实现移动语义时" << std::endl;
    std::cout << "   T(T&& other) : data_(std::move(other.data_)) {}" << std::endl;

    std::cout << "\n3. 返回值优化失败时（少见）" << std::endl;
    std::cout << "   return std::move(local);  // 通常不需要" << std::endl;

    std::cout << "\n\n❌ 何时不用 std::move：" << std::endl << std::endl;

    std::cout << "1. 返回局部变量（编译器自动优化）" << std::endl;
    std::cout << "   return local;  // 不要写 std::move(local)" << std::endl;

    std::cout << "\n2. 还需要使用对象时" << std::endl;
    std::cout << "   process(std::move(data));" << std::endl;
    std::cout << "   // data.use();  // 危险！data 已被移走" << std::endl;

    std::cout << "\n3. const 对象（无法移动）" << std::endl;
    std::cout << "   const T obj;" << std::endl;
    std::cout << "   func(std::move(obj));  // 仍然是拷贝！" << std::endl;

    std::cout << "\n\n⭐ 实现移动操作的要点：" << std::endl << std::endl;

    std::cout << "1. 标记为 noexcept" << std::endl;
    std::cout << "   • 容器需要 noexcept 才会使用移动" << std::endl;
    std::cout << "   • 提高异常安全性" << std::endl;

    std::cout << "\n2. 将源对象置为有效状态" << std::endl;
    std::cout << "   • 通常是空/默认状态" << std::endl;
    std::cout << "   • 必须能够安全析构" << std::endl;

    std::cout << "\n3. 检查自赋值（移动赋值）" << std::endl;
    std::cout << "   if (this != &other) { ... }" << std::endl;

    std::cout << "\n4. 先释放旧资源（移动赋值）" << std::endl;
    std::cout << "   delete[] data_;  // 释放当前资源" << std::endl;
}

int main() {
    std::cout << "=== C++11: std::move 和移动语义详解 ===" << std::endl;

    demonstrateStdMove();
    demonstrateWhenMoveHappens();
    demonstrateMoveConstructor();
    demonstrateMoveAssignment();
    demonstrateMovedFromState();
    demonstrateRuleOfFive();
    demonstratePerformance();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. std::move 只是类型转换，将左值转为右值引用" << std::endl;
    std::cout << "2. 真正的移动发生在移动构造/赋值函数中" << std::endl;
    std::cout << "3. 移动构造：MyClass(MyClass&& other) noexcept" << std::endl;
    std::cout << "4. 移动赋值：MyClass& operator=(MyClass&& other) noexcept" << std::endl;
    std::cout << "5. 移动操作应标记为 noexcept" << std::endl;
    std::cout << "6. 移动后对象处于\"有效但未指定\"状态" << std::endl;
    std::cout << "7. 五法则：析构、拷贝构造、拷贝赋值、移动构造、移动赋值" << std::endl;
    std::cout << "8. 移动语义大幅提升大对象的操作性能" << std::endl;

    return 0;
}
