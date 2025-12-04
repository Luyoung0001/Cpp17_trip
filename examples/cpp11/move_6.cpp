/**
 * 示例: cpp11_move_6.cpp
 * 主题: 移动语义与异常安全
 *
 * 知识点:
 * - noexcept 说明符
 * - 为什么移动操作应该是 noexcept
 * - 异常安全保证（基本、强、不抛出）
 * - std::move_if_noexcept
 * - 容器对 noexcept 的依赖
 * - noexcept 与性能优化
 * - 实现异常安全的移动操作
 *
 * 编译运行:
 * make cpp11_move_6
 */

#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <type_traits>
#include <cstring>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateNoexceptBasics() {
    printSeparator("noexcept 基础");

    std::cout << "什么是 noexcept？" << std::endl << std::endl;

    std::cout << "定义：" << std::endl;
    std::cout << "  • 函数说明符，表示函数不会抛出异常" << std::endl;
    std::cout << "  • C++11 引入，替代 throw()" << std::endl;
    std::cout << "  • 编译器可以据此优化" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "1. 基本形式：" << std::endl;
    std::cout << "   void func() noexcept;  // 不抛异常" << std::endl;

    std::cout << "\n2. 条件形式：" << std::endl;
    std::cout << "   void func() noexcept(true);   // 不抛异常" << std::endl;
    std::cout << "   void func() noexcept(false);  // 可能抛异常" << std::endl;

    std::cout << "\n3. 条件推导：" << std::endl;
    std::cout << "   template<typename T>" << std::endl;
    std::cout << "   void func(T&& t) noexcept(noexcept(t.method())) {" << std::endl;
    std::cout << "       // 根据 t.method() 是否 noexcept 来决定" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n--- noexcept 的作用 ---" << std::endl << std::endl;

    std::cout << "1. 编译时检查：" << std::endl;
    std::cout << "   • noexcept(expression) 可以查询是否 noexcept" << std::endl;
    std::cout << "   • 编译时常量，用于模板元编程" << std::endl;

    std::cout << "\n2. 运行时行为：" << std::endl;
    std::cout << "   • noexcept 函数抛异常 → 调用 std::terminate()" << std::endl;
    std::cout << "   • 程序直接终止，不展开栈" << std::endl;

    std::cout << "\n3. 性能优化：" << std::endl;
    std::cout << "   • 编译器可以跳过异常处理代码" << std::endl;
    std::cout << "   • 容器可以选择更高效的移动策略" << std::endl;

    std::cout << "\n--- 检测 noexcept ---" << std::endl << std::endl;

    auto func1 = []() noexcept { return 42; };
    auto func2 = []() { return 42; };

    std::cout << "auto func1 = []() noexcept { return 42; };" << std::endl;
    std::cout << "auto func2 = []() { return 42; };" << std::endl;
    std::cout << std::endl;

    std::cout << "noexcept(func1()): " << std::boolalpha << noexcept(func1()) << std::endl;
    std::cout << "noexcept(func2()): " << noexcept(func2()) << std::endl;

    std::cout << "\n检测类型特征：" << std::endl;
    std::cout << "is_nothrow_move_constructible<string>: "
              << std::is_nothrow_move_constructible<std::string>::value << std::endl;
    std::cout << "is_nothrow_move_assignable<string>: "
              << std::is_nothrow_move_assignable<std::string>::value << std::endl;
}

// 不同异常安全级别的示例类
class BasicSafety {
public:
    BasicSafety() : data_(new int[100]) {
        std::cout << "  [构造] BasicSafety" << std::endl;
    }

    // 移动构造：可能抛异常（没有 noexcept）
    BasicSafety(BasicSafety&& other) {
        std::cout << "  [移动构造-可能抛异常] BasicSafety" << std::endl;
        data_ = other.data_;
        other.data_ = nullptr;
        // 如果这里抛异常，对象状态不确定
    }

    ~BasicSafety() {
        std::cout << "  [析构] BasicSafety" << std::endl;
        delete[] data_;
    }

private:
    int* data_;
};

class NoThrowSafety {
public:
    NoThrowSafety() : data_(new int[100]) {
        std::cout << "  [构造] NoThrowSafety" << std::endl;
    }

    // 移动构造：noexcept 保证
    NoThrowSafety(NoThrowSafety&& other) noexcept {
        std::cout << "  [移动构造-noexcept] NoThrowSafety" << std::endl;
        data_ = other.data_;
        other.data_ = nullptr;
    }

    ~NoThrowSafety() {
        std::cout << "  [析构] NoThrowSafety" << std::endl;
        delete[] data_;
    }

private:
    int* data_;
};

void demonstrateExceptionSafety() {
    printSeparator("异常安全保证");

    std::cout << "异常安全的三个级别：" << std::endl << std::endl;

    std::cout << "1. 基本保证（Basic Guarantee）：" << std::endl;
    std::cout << "   • 异常发生后，对象仍然有效" << std::endl;
    std::cout << "   • 没有资源泄漏" << std::endl;
    std::cout << "   • 但状态可能改变" << std::endl;

    std::cout << "\n2. 强保证（Strong Guarantee）：" << std::endl;
    std::cout << "   • 异常发生后，状态不变" << std::endl;
    std::cout << "   • 提交或回滚语义" << std::endl;
    std::cout << "   • 要么成功，要么恢复原状" << std::endl;

    std::cout << "\n3. 不抛出保证（No-throw Guarantee）：" << std::endl;
    std::cout << "   • 绝不抛出异常" << std::endl;
    std::cout << "   • 标记为 noexcept" << std::endl;
    std::cout << "   • 最强的保证" << std::endl;

    std::cout << "\n--- 移动操作的异常安全要求 ---" << std::endl << std::endl;

    std::cout << "⭐ 移动操作应该是 noexcept：" << std::endl;
    std::cout << std::endl;

    std::cout << "原因：" << std::endl;
    std::cout << "  1. 移动通常修改源对象" << std::endl;
    std::cout << "  2. 如果移动抛异常，难以恢复" << std::endl;
    std::cout << "  3. 容器需要 noexcept 才使用移动" << std::endl;
    std::cout << "  4. 性能优化依赖 noexcept" << std::endl;

    std::cout << "\n--- 检测异常安全性 ---" << std::endl << std::endl;

    std::cout << "BasicSafety (没有 noexcept)：" << std::endl;
    std::cout << "  is_nothrow_move_constructible: "
              << std::boolalpha
              << std::is_nothrow_move_constructible<BasicSafety>::value << std::endl;

    std::cout << "\nNoThrowSafety (有 noexcept)：" << std::endl;
    std::cout << "  is_nothrow_move_constructible: "
              << std::is_nothrow_move_constructible<NoThrowSafety>::value << std::endl;
}

void demonstrateVectorBehavior() {
    printSeparator("容器对 noexcept 的依赖");

    std::cout << "vector 扩容时的行为：" << std::endl << std::endl;

    std::cout << "--- 场景 1: 移动构造不是 noexcept ---" << std::endl << std::endl;

    std::cout << "class MyClass {" << std::endl;
    std::cout << "    MyClass(MyClass&&);  // 没有 noexcept" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    std::cout << "vector<MyClass> vec;" << std::endl;
    std::cout << "vec.reserve(10);" << std::endl;
    std::cout << "// 填充元素..." << std::endl;
    std::cout << "vec.push_back(obj);  // 触发扩容" << std::endl;
    std::cout << std::endl;

    std::cout << "行为：" << std::endl;
    std::cout << "  • vector 不能使用移动（不安全）" << std::endl;
    std::cout << "  • 必须拷贝所有元素" << std::endl;
    std::cout << "  • 如果拷贝失败，可以保持原状（强保证）" << std::endl;

    std::cout << "\n--- 场景 2: 移动构造是 noexcept ---" << std::endl << std::endl;

    std::cout << "class MyClass {" << std::endl;
    std::cout << "    MyClass(MyClass&&) noexcept;  // noexcept" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;

    std::cout << "行为：" << std::endl;
    std::cout << "  • vector 可以安全使用移动" << std::endl;
    std::cout << "  • 移动所有元素（高效）" << std::endl;
    std::cout << "  • 不会抛异常，无需回滚" << std::endl;

    std::cout << "\n--- 实际演示 ---" << std::endl << std::endl;

    std::vector<BasicSafety> vec1;
    vec1.reserve(2);

    std::cout << "vector<BasicSafety> vec1;  // 移动不是 noexcept" << std::endl;
    std::cout << "添加元素..." << std::endl;
    vec1.emplace_back();
    vec1.emplace_back();

    std::cout << "\n触发扩容（会拷贝，但我们的类没实现拷贝构造，所以仍然移动）：" << std::endl;
    vec1.emplace_back();

    std::cout << "\nvector<NoThrowSafety> vec2;  // 移动是 noexcept" << std::endl;
    std::vector<NoThrowSafety> vec2;
    vec2.reserve(2);

    std::cout << "添加元素..." << std::endl;
    vec2.emplace_back();
    vec2.emplace_back();

    std::cout << "\n触发扩容（会移动）：" << std::endl;
    vec2.emplace_back();

    std::cout << "\n⭐ noexcept 让容器可以放心使用移动优化" << std::endl;
}

void demonstrateMoveIfNoexcept() {
    printSeparator("std::move_if_noexcept");

    std::cout << "std::move_if_noexcept 的作用：" << std::endl << std::endl;

    std::cout << "定义：" << std::endl;
    std::cout << "  • 条件性地转换为右值引用" << std::endl;
    std::cout << "  • 如果移动是 noexcept，返回 T&&" << std::endl;
    std::cout << "  • 否则，返回 const T&（拷贝）" << std::endl;

    std::cout << "\n--- 实现逻辑 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "constexpr conditional_t<" << std::endl;
    std::cout << "    !is_nothrow_move_constructible_v<T> &&" << std::endl;
    std::cout << "     is_copy_constructible_v<T>," << std::endl;
    std::cout << "    const T&," << std::endl;
    std::cout << "    T&&" << std::endl;
    std::cout << "> move_if_noexcept(T& x) noexcept;" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    BasicSafety bs;
    NoThrowSafety nts;

    std::cout << "BasicSafety bs;" << std::endl;
    std::cout << "NoThrowSafety nts;" << std::endl;
    std::cout << std::endl;

    std::cout << "move_if_noexcept(bs) 返回类型：" << std::endl;
    using Type1 = decltype(std::move_if_noexcept(bs));
    std::cout << "  is_rvalue_reference: "
              << std::boolalpha << std::is_rvalue_reference<Type1>::value << std::endl;
    std::cout << "  is_lvalue_reference: "
              << std::is_lvalue_reference<Type1>::value << std::endl;

    std::cout << "\nmove_if_noexcept(nts) 返回类型：" << std::endl;
    using Type2 = decltype(std::move_if_noexcept(nts));
    std::cout << "  is_rvalue_reference: "
              << std::is_rvalue_reference<Type2>::value << std::endl;

    std::cout << "\n--- 容器内部使用 ---" << std::endl << std::endl;

    std::cout << "vector 扩容时的伪代码：" << std::endl;
    std::cout << std::endl;
    std::cout << "void vector::reallocate() {" << std::endl;
    std::cout << "    T* new_data = allocate(new_capacity);" << std::endl;
    std::cout << "    for (size_t i = 0; i < size_; ++i) {" << std::endl;
    std::cout << "        // 如果移动是 noexcept，移动；否则拷贝" << std::endl;
    std::cout << "        new_data[i] = T(std::move_if_noexcept(old_data[i]));" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "    deallocate(old_data);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n⭐ move_if_noexcept 确保异常安全" << std::endl;
}

void demonstrateImplementingNoexceptMove() {
    printSeparator("实现 noexcept 移动操作");

    std::cout << "正确实现 noexcept 移动构造和赋值：" << std::endl << std::endl;

    std::cout << "--- 移动构造函数 ---" << std::endl << std::endl;

    std::cout << "class MyClass {" << std::endl;
    std::cout << "    int* data_;" << std::endl;
    std::cout << "    size_t size_;" << std::endl;
    std::cout << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    // ✅ 正确：标记 noexcept" << std::endl;
    std::cout << "    MyClass(MyClass&& other) noexcept" << std::endl;
    std::cout << "        : data_(other.data_), size_(other.size_) {" << std::endl;
    std::cout << "        other.data_ = nullptr;  // 不会抛异常" << std::endl;
    std::cout << "        other.size_ = 0;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n关键点：" << std::endl;
    std::cout << "  1. 只做指针转移，不分配内存" << std::endl;
    std::cout << "  2. 不调用可能抛异常的函数" << std::endl;
    std::cout << "  3. 将源对象置为有效状态" << std::endl;
    std::cout << "  4. 所有操作都不抛异常" << std::endl;

    std::cout << "\n--- 移动赋值运算符 ---" << std::endl << std::endl;

    std::cout << "MyClass& operator=(MyClass&& other) noexcept {" << std::endl;
    std::cout << "    if (this != &other) {" << std::endl;
    std::cout << "        delete[] data_;  // 不抛异常" << std::endl;
    std::cout << "        data_ = other.data_;" << std::endl;
    std::cout << "        size_ = other.size_;" << std::endl;
    std::cout << "        other.data_ = nullptr;" << std::endl;
    std::cout << "        other.size_ = 0;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "    return *this;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 常见错误 ---" << std::endl << std::endl;

    std::cout << "❌ 错误 1: 在移动中分配内存" << std::endl;
    std::cout << std::endl;
    std::cout << "MyClass(MyClass&& other) noexcept {" << std::endl;
    std::cout << "    data_ = new int[other.size_];  // ❌ 可能抛 bad_alloc" << std::endl;
    std::cout << "    // ..." << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n❌ 错误 2: 调用可能抛异常的函数" << std::endl;
    std::cout << std::endl;
    std::cout << "MyClass(MyClass&& other) noexcept {" << std::endl;
    std::cout << "    str_ = other.str_;  // ❌ string 赋值可能抛异常" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n✅ 正确：使用成员的 noexcept 移动" << std::endl;
    std::cout << std::endl;
    std::cout << "MyClass(MyClass&& other) noexcept" << std::endl;
    std::cout << "    : str_(std::move(other.str_)) {  // ✅ string 移动是 noexcept" << std::endl;
    std::cout << "}" << std::endl;
}

void demonstrateConditionalNoexcept() {
    printSeparator("条件 noexcept");

    std::cout << "根据成员的 noexcept 特性决定自己的 noexcept：" << std::endl << std::endl;

    std::cout << "--- 模式 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "class Container {" << std::endl;
    std::cout << "    T data_;" << std::endl;
    std::cout << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    // 如果 T 的移动是 noexcept，这个也是" << std::endl;
    std::cout << "    Container(Container&& other)" << std::endl;
    std::cout << "        noexcept(std::is_nothrow_move_constructible<T>::value)" << std::endl;
    std::cout << "        : data_(std::move(other.data_)) {}" << std::endl;
    std::cout << std::endl;
    std::cout << "    // 或者更简洁：" << std::endl;
    std::cout << "    Container(Container&& other)" << std::endl;
    std::cout << "        noexcept(noexcept(T(std::move(other.data_))))" << std::endl;
    std::cout << "        : data_(std::move(other.data_)) {}" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n说明：" << std::endl;
    std::cout << "  • 外层 noexcept(...) 是说明符" << std::endl;
    std::cout << "  • 内层 noexcept(...) 是查询操作符" << std::endl;
    std::cout << "  • 根据 T 的特性自动决定" << std::endl;

    std::cout << "\n--- 实际示例 ---" << std::endl << std::endl;

    std::cout << "Container<string> c1;" << std::endl;
    std::cout << "is_nothrow_move_constructible: "
              << std::boolalpha
              << std::is_nothrow_move_constructible<std::string>::value << std::endl;

    std::cout << "\nContainer<vector<int>> c2;" << std::endl;
    std::cout << "is_nothrow_move_constructible: "
              << std::is_nothrow_move_constructible<std::vector<int>>::value << std::endl;
}

void demonstratePerformanceImpact() {
    printSeparator("noexcept 的性能影响");

    std::cout << "noexcept 如何提升性能：" << std::endl << std::endl;

    std::cout << "1. 减少异常处理开销" << std::endl;
    std::cout << "   • 编译器不生成异常处理代码" << std::endl;
    std::cout << "   • 减少代码大小" << std::endl;
    std::cout << "   • 提高执行速度" << std::endl;

    std::cout << "\n2. 允许更激进的优化" << std::endl;
    std::cout << "   • 不需要保存状态用于栈展开" << std::endl;
    std::cout << "   • 可以重排指令" << std::endl;
    std::cout << "   • 更好的内联" << std::endl;

    std::cout << "\n3. 容器优化" << std::endl;
    std::cout << "   • vector 扩容时使用移动而非拷贝" << std::endl;
    std::cout << "   • 算法可以选择更快的实现" << std::endl;

    std::cout << "\n--- 性能对比 ---" << std::endl << std::endl;

    std::cout << "场景：vector<string> 从 1000 个元素扩容到 2000" << std::endl;
    std::cout << std::endl;

    std::cout << "如果 string 移动是 noexcept：" << std::endl;
    std::cout << "  • 移动 1000 个字符串" << std::endl;
    std::cout << "  • 只转移指针，极快" << std::endl;
    std::cout << "  • 时间复杂度：O(n)，但常数很小" << std::endl;

    std::cout << "\n如果 string 移动不是 noexcept：" << std::endl;
    std::cout << "  • 拷贝 1000 个字符串" << std::endl;
    std::cout << "  • 每个都分配内存、复制数据" << std::endl;
    std::cout << "  • 时间复杂度：O(n)，但常数很大" << std::endl;

    std::cout << "\n性能差异：可能是 10-100 倍！" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 移动语义与异常安全：" << std::endl << std::endl;

    std::cout << "1. 总是将移动操作标记为 noexcept" << std::endl;
    std::cout << "   MyClass(MyClass&&) noexcept = default;" << std::endl;
    std::cout << "   MyClass& operator=(MyClass&&) noexcept = default;" << std::endl;

    std::cout << "\n2. 确保移动操作不抛异常" << std::endl;
    std::cout << "   • 只做指针/句柄转移" << std::endl;
    std::cout << "   • 不分配内存" << std::endl;
    std::cout << "   • 不调用可能抛异常的函数" << std::endl;

    std::cout << "\n3. 如果无法做到 noexcept" << std::endl;
    std::cout << "   • 考虑重新设计" << std::endl;
    std::cout << "   • 或者接受性能损失" << std::endl;
    std::cout << "   • 不要虚假标记 noexcept" << std::endl;

    std::cout << "\n4. 使用类型特征检测" << std::endl;
    std::cout << "   is_nothrow_move_constructible<T>::value" << std::endl;
    std::cout << "   is_nothrow_move_assignable<T>::value" << std::endl;

    std::cout << "\n5. 析构函数应该是 noexcept" << std::endl;
    std::cout << "   • 默认就是 noexcept" << std::endl;
    std::cout << "   • 永远不要让析构抛异常" << std::endl;

    std::cout << "\n6. swap 应该是 noexcept" << std::endl;
    std::cout << "   void swap(MyClass& other) noexcept {" << std::endl;
    std::cout << "       using std::swap;" << std::endl;
    std::cout << "       swap(data_, other.data_);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n\n⚠️  警告：" << std::endl << std::endl;

    std::cout << "1. 不要虚假承诺 noexcept" << std::endl;
    std::cout << "   • 如果抛异常，程序会 terminate" << std::endl;
    std::cout << "   • 难以调试" << std::endl;

    std::cout << "\n2. 注意隐式 noexcept" << std::endl;
    std::cout << "   • 析构函数默认 noexcept" << std::endl;
    std::cout << "   • = default 的特殊成员函数条件 noexcept" << std::endl;

    std::cout << "\n3. 不要过度使用 noexcept" << std::endl;
    std::cout << "   • 只对移动、swap、析构等关键操作" << std::endl;
    std::cout << "   • 普通函数不一定需要" << std::endl;

    std::cout << "\n\n⭐ 记住：" << std::endl;
    std::cout << "  • noexcept 移动操作是现代 C++ 的基石" << std::endl;
    std::cout << "  • 容器性能依赖于 noexcept" << std::endl;
    std::cout << "  • 异常安全和性能可以兼得" << std::endl;
    std::cout << "  • 移动语义 + noexcept = 高效 C++" << std::endl;
}

int main() {
    std::cout << "=== C++11: 移动语义与异常安全 ===" << std::endl;

    demonstrateNoexceptBasics();
    demonstrateExceptionSafety();
    demonstrateVectorBehavior();
    demonstrateMoveIfNoexcept();
    demonstrateImplementingNoexceptMove();
    demonstrateConditionalNoexcept();
    demonstratePerformanceImpact();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. noexcept 说明函数不抛出异常" << std::endl;
    std::cout << "2. 移动操作应该标记为 noexcept" << std::endl;
    std::cout << "3. 容器依赖 noexcept 来使用移动优化" << std::endl;
    std::cout << "4. std::move_if_noexcept 保证异常安全" << std::endl;
    std::cout << "5. noexcept 移动操作只做资源转移" << std::endl;
    std::cout << "6. 条件 noexcept 根据成员特性决定" << std::endl;
    std::cout << "7. noexcept 带来显著性能提升" << std::endl;
    std::cout << "8. 析构和 swap 也应该是 noexcept" << std::endl;

    return 0;
}
