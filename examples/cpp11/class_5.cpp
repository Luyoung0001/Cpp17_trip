/**
 * 示例: cpp11_class_5.cpp
 * 主题: 显式转换运算符 explicit conversion operator
 *
 * 知识点:
 * - explicit 修饰转换运算符
 * - 隐式转换的问题
 * - bool 转换的特殊性
 * - safe bool idiom
 * - explicit operator bool()
 * - 与传统类型转换对比
 * - 实际应用
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_class_5
 */

#include <iostream>
#include <string>
#include <memory>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("显式转换运算符基础");

    std::cout << "转换运算符 (Conversion Operator):" << std::endl;
    std::cout << "• 允许对象隐式或显式转换为其他类型" << std::endl;
    std::cout << "• 隐式转换可能导致意外行为" << std::endl;
    std::cout << "• C++11 引入 explicit 转换运算符" << std::endl;
    std::cout << "• 最常用于 operator bool()" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "隐式转换运算符（C++03）:" << std::endl;
    std::cout << "operator int() const { return value; }" << std::endl;

    std::cout << "\n显式转换运算符（C++11）:" << std::endl;
    std::cout << "explicit operator int() const { return value; }" << std::endl;
}

// ============ 隐式转换的问题 ============

class OldSmartPtr {
public:
    OldSmartPtr(int* ptr) : ptr_(ptr) {}
    ~OldSmartPtr() { delete ptr_; }

    // ❌ 隐式 bool 转换（C++03 风格）
    operator bool() const { return ptr_ != nullptr; }

    int operator*() const { return *ptr_; }

private:
    int* ptr_;
};

void demonstrateImplicitConversionProblem() {
    printSeparator("隐式转换的问题");

    std::cout << "--- C++03 隐式 bool 转换 ---" << std::endl << std::endl;

    std::cout << "class SmartPtr {" << std::endl;
    std::cout << "    operator bool() const { return ptr_ != nullptr; }" << std::endl;
    std::cout << "};" << std::endl;

    OldSmartPtr ptr1(new int(42));
    OldSmartPtr ptr2(new int(100));

    std::cout << "\n--- 预期用法 ---" << std::endl << std::endl;

    if (ptr1) {
        std::cout << "✅ if (ptr): " << *ptr1 << std::endl;
    }

    std::cout << "\n--- 意外用法（隐式转换导致） ---" << std::endl << std::endl;

    std::cout << "// bool 可以转换为 int" << std::endl;
    std::cout << "// int result = ptr1 + ptr2;  // ❌ 编译通过但语义错误！" << std::endl;
    std::cout << "// 等价于: int result = 1 + 1;" << std::endl;

    std::cout << "\n// bool 可以用于算术运算" << std::endl;
    std::cout << "// int x = ptr1 * 10;  // ❌ 编译通过！" << std::endl;

    std::cout << "\n隐式转换允许了不应该的操作" << std::endl;
}

// ============ 显式转换运算符 ============

class NewSmartPtr {
public:
    NewSmartPtr(int* ptr) : ptr_(ptr) {}
    ~NewSmartPtr() { delete ptr_; }

    // ✅ 显式 bool 转换（C++11）
    explicit operator bool() const { return ptr_ != nullptr; }

    int operator*() const { return *ptr_; }

private:
    int* ptr_;
};

void demonstrateExplicitConversion() {
    printSeparator("显式转换运算符");

    std::cout << "--- C++11 explicit operator bool() ---" << std::endl << std::endl;

    std::cout << "class NewSmartPtr {" << std::endl;
    std::cout << "    explicit operator bool() const { return ptr_ != nullptr; }" << std::endl;
    std::cout << "};" << std::endl;

    NewSmartPtr ptr1(new int(42));
    NewSmartPtr ptr2(new int(100));

    std::cout << "\n--- ✅ 允许的用法 ---" << std::endl << std::endl;

    if (ptr1) {
        std::cout << "if (ptr): " << *ptr1 << std::endl;
    }

    bool b = static_cast<bool>(ptr1);
    std::cout << "bool b = static_cast<bool>(ptr): " << std::boolalpha << b << std::endl;

    std::cout << "\n--- ❌ 禁止的用法（编译错误）---" << std::endl << std::endl;

    std::cout << "// int x = ptr1;              // 错误！" << std::endl;
    std::cout << "// int result = ptr1 + ptr2;  // 错误！" << std::endl;
    std::cout << "// int x = ptr1 * 10;         // 错误！" << std::endl;

    std::cout << "\nexplicit 防止了意外的隐式转换" << std::endl;
}

// ============ safe bool idiom (C++03) vs explicit bool (C++11) ============

// C++03 safe bool idiom（复杂）
class OldSafeBool {
private:
    typedef void (OldSafeBool::*bool_type)() const;
    void this_type_does_not_support_comparisons() const {}

public:
    OldSafeBool(bool valid) : valid_(valid) {}

    operator bool_type() const {
        return valid_ ? &OldSafeBool::this_type_does_not_support_comparisons : nullptr;
    }

private:
    bool valid_;
};

// C++11 explicit bool（简单）
class NewSafeBool {
public:
    NewSafeBool(bool valid) : valid_(valid) {}

    explicit operator bool() const { return valid_; }

private:
    bool valid_;
};

void demonstrateSafeBool() {
    printSeparator("safe bool idiom vs explicit bool");

    std::cout << "--- C++03 safe bool idiom （复杂）---" << std::endl << std::endl;

    std::cout << "class SafeBool {" << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    typedef void (SafeBool::*bool_type)() const;" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    operator bool_type() const {" << std::endl;
    std::cout << "        return valid_ ? &SafeBool::dummy : nullptr;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n问题: 语法复杂，难以理解和维护" << std::endl;

    std::cout << "\n--- C++11 explicit operator bool() （简单）---" << std::endl << std::endl;

    std::cout << "class NewSafeBool {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    explicit operator bool() const { return valid_; }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n使用:" << std::endl;
    NewSafeBool obj(true);

    if (obj) {
        std::cout << "if (obj): 对象有效" << std::endl;
    }

    std::cout << "\nC++11 方式简洁明了" << std::endl;
}

// ============ 其他类型的显式转换 ============

class Fraction {
public:
    Fraction(int numerator, int denominator)
        : num_(numerator), denom_(denominator) {}

    // 显式转换为 double
    explicit operator double() const {
        return static_cast<double>(num_) / denom_;
    }

    // 显式转换为 int（截断）
    explicit operator int() const {
        return num_ / denom_;
    }

    int numerator() const { return num_; }
    int denominator() const { return denom_; }

private:
    int num_, denom_;
};

void demonstrateOtherConversions() {
    printSeparator("其他类型的显式转换");

    std::cout << "explicit 也可用于其他类型转换" << std::endl << std::endl;

    std::cout << "class Fraction {" << std::endl;
    std::cout << "    explicit operator double() const;" << std::endl;
    std::cout << "    explicit operator int() const;" << std::endl;
    std::cout << "};" << std::endl;

    Fraction f(3, 4);

    std::cout << "\n--- 显式转换 ---" << std::endl << std::endl;

    double d = static_cast<double>(f);
    int i = static_cast<int>(f);

    std::cout << "Fraction(3, 4):" << std::endl;
    std::cout << "static_cast<double>(f) = " << d << std::endl;
    std::cout << "static_cast<int>(f) = " << i << std::endl;

    std::cout << "\n--- 禁止隐式转换 ---" << std::endl << std::endl;

    std::cout << "// double d2 = f;      // ❌ 编译错误" << std::endl;
    std::cout << "// int i2 = f;         // ❌ 编译错误" << std::endl;
    std::cout << "// double result = f + 1.0;  // ❌ 编译错误" << std::endl;

    std::cout << "\n必须显式转换" << std::endl;
}

// ============ 智能指针示例 ============

template<typename T>
class SimplePtr {
public:
    SimplePtr(T* ptr = nullptr) : ptr_(ptr) {}

    ~SimplePtr() { delete ptr_; }

    // 禁止拷贝
    SimplePtr(const SimplePtr&) = delete;
    SimplePtr& operator=(const SimplePtr&) = delete;

    // 允许移动
    SimplePtr(SimplePtr&& other) noexcept : ptr_(other.ptr_) {
        other.ptr_ = nullptr;
    }

    SimplePtr& operator=(SimplePtr&& other) noexcept {
        if (this != &other) {
            delete ptr_;
            ptr_ = other.ptr_;
            other.ptr_ = nullptr;
        }
        return *this;
    }

    // 显式 bool 转换
    explicit operator bool() const { return ptr_ != nullptr; }

    T& operator*() const { return *ptr_; }
    T* operator->() const { return ptr_; }

    T* get() const { return ptr_; }

private:
    T* ptr_;
};

void demonstrateSmartPointer() {
    printSeparator("智能指针应用");

    std::cout << "显式 bool 转换在智能指针中的应用" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "class SimplePtr {" << std::endl;
    std::cout << "    explicit operator bool() const { return ptr_ != nullptr; }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    SimplePtr<int> ptr1(new int(42));
    SimplePtr<int> ptr2;

    std::cout << "SimplePtr<int> ptr1(new int(42));" << std::endl;
    std::cout << "SimplePtr<int> ptr2;  // 空指针" << std::endl;

    std::cout << "\nif (ptr1): ";
    if (ptr1) {
        std::cout << "指向值 " << *ptr1 << std::endl;
    }

    std::cout << "if (!ptr2): ";
    if (!ptr2) {
        std::cout << "空指针" << std::endl;
    }

    std::cout << "\n--- 禁止的操作 ---" << std::endl << std::endl;

    std::cout << "// if (ptr1 == 1) { }     // ❌ 编译错误" << std::endl;
    std::cout << "// int x = ptr1;          // ❌ 编译错误" << std::endl;
    std::cout << "// ptr1 + ptr2;           // ❌ 编译错误" << std::endl;

    std::cout << "\nstd::unique_ptr 和 std::shared_ptr 都使用 explicit operator bool()" << std::endl;
}

// ============ 实际应用：可选值 ============

template<typename T>
class Optional {
public:
    Optional() : has_value_(false) {}

    Optional(const T& value) : has_value_(true) {
        new (&storage_) T(value);
    }

    ~Optional() {
        if (has_value_) {
            reinterpret_cast<T*>(&storage_)->~T();
        }
    }

    explicit operator bool() const { return has_value_; }

    T& value() {
        if (!has_value_) {
            throw std::runtime_error("Optional is empty");
        }
        return *reinterpret_cast<T*>(&storage_);
    }

    const T& value() const {
        if (!has_value_) {
            throw std::runtime_error("Optional is empty");
        }
        return *reinterpret_cast<const T*>(&storage_);
    }

private:
    bool has_value_;
    alignas(T) unsigned char storage_[sizeof(T)];
};

void demonstrateOptional() {
    printSeparator("可选值类型");

    std::cout << "类似 std::optional (C++17)" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "class Optional {" << std::endl;
    std::cout << "    explicit operator bool() const { return has_value_; }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    Optional<int> opt1(42);
    Optional<int> opt2;

    std::cout << "Optional<int> opt1(42);" << std::endl;
    std::cout << "Optional<int> opt2;  // 空" << std::endl;

    std::cout << "\nif (opt1): ";
    if (opt1) {
        std::cout << "有值 " << opt1.value() << std::endl;
    }

    std::cout << "if (!opt2): ";
    if (!opt2) {
        std::cout << "无值" << std::endl;
    }

    std::cout << "\nexplicit bool 让语义更清晰" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. operator bool() 总是使用 explicit" << std::endl;
    std::cout << "   explicit operator bool() const;" << std::endl;

    std::cout << "\n2. 其他转换运算符优先考虑 explicit" << std::endl;
    std::cout << "   explicit operator int() const;" << std::endl;
    std::cout << "   除非有充分理由允许隐式转换" << std::endl;

    std::cout << "\n3. 智能指针、Optional 等使用 explicit bool" << std::endl;
    std::cout << "   检查是否有效" << std::endl;

    std::cout << "\n4. 废弃 safe bool idiom" << std::endl;
    std::cout << "   使用 explicit operator bool() 替代" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. explicit 上下文" << std::endl;
    std::cout << "   • if, while, for 条件" << std::endl;
    std::cout << "   • !, &&, || 运算符" << std::endl;
    std::cout << "   • static_cast 显式转换" << std::endl;

    std::cout << "\n2. 不要提供多个 bool 转换" << std::endl;
    std::cout << "   // ❌ operator bool() const;" << std::endl;
    std::cout << "   // ❌ operator void*() const;" << std::endl;
    std::cout << "   会导致歧义" << std::endl;

    std::cout << "\n3. const 成员函数" << std::endl;
    std::cout << "   转换运算符通常应该是 const" << std::endl;

    std::cout << "\n4. 返回类型" << std::endl;
    std::cout << "   转换运算符没有显式返回类型" << std::endl;
    std::cout << "   operator int() const;  // 不是 int operator int()" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 智能指针 (unique_ptr, shared_ptr)" << std::endl;
    std::cout << "  • Optional/Maybe 类型" << std::endl;
    std::cout << "  • 文件句柄包装器" << std::endl;
    std::cout << "  • 数据库连接" << std::endl;
    std::cout << "  • 网络套接字" << std::endl;
    std::cout << "  • 任何需要检查有效性的类" << std::endl;

    std::cout << "\nexplicit operator bool()：C++11 的重要改进！" << std::endl;
}

void demonstrateComparison() {
    printSeparator("总结对比");

    std::cout << "┌────────────────────┬─────────────┬─────────────┐" << std::endl;
    std::cout << "│      特性          │ 隐式转换    │ 显式转换    │" << std::endl;
    std::cout << "├────────────────────┼─────────────┼─────────────┤" << std::endl;
    std::cout << "│ if 条件            │     ✅      │     ✅      │" << std::endl;
    std::cout << "│ while 条件         │     ✅      │     ✅      │" << std::endl;
    std::cout << "│ !, &&, || 运算     │     ✅      │     ✅      │" << std::endl;
    std::cout << "│ static_cast        │     ✅      │     ✅      │" << std::endl;
    std::cout << "│ 赋值给 bool        │     ✅      │     ❌      │" << std::endl;
    std::cout << "│ 算术运算           │     ✅      │     ❌      │" << std::endl;
    std::cout << "│ 比较运算           │     ✅      │     ❌      │" << std::endl;
    std::cout << "└────────────────────┴─────────────┴─────────────┘" << std::endl;

    std::cout << "\n推荐: 总是使用 explicit operator bool()" << std::endl;
}

int main() {
    std::cout << "=== C++11: 显式转换运算符 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateImplicitConversionProblem();
    demonstrateExplicitConversion();
    demonstrateSafeBool();
    demonstrateOtherConversions();
    demonstrateSmartPointer();
    demonstrateOptional();
    demonstrateComparison();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. explicit 修饰转换运算符" << std::endl;
    std::cout << "2. 防止意外的隐式转换" << std::endl;
    std::cout << "3. operator bool() 总是使用 explicit" << std::endl;
    std::cout << "4. if/while 等上下文仍然可用" << std::endl;
    std::cout << "5. 替代 C++03 safe bool idiom" << std::endl;
    std::cout << "6. 智能指针和 Optional 的标准做法" << std::endl;
    std::cout << "7. 其他转换也优先考虑 explicit" << std::endl;
    std::cout << "8. 更安全、更清晰的类型转换" << std::endl;
    std::cout << "\nexplicit operator：类型安全的守护者！" << std::endl;

    return 0;
}
