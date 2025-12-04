/**
 * 示例: cpp11_nullptr_3.cpp
 * 主题: nullptr 的类型安全
 *
 * 知识点:
 * - std::nullptr_t 类型详解
 * - nullptr 的类型转换规则
 * - 防止的常见错误
 * - 与智能指针的配合
 * - 实际编程中的类型安全保障
 *
 * 编译运行:
 * make cpp11_nullptr_3
 */

#include <iostream>
#include <string>
#include <memory>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateNullptrType() {
    printSeparator("std::nullptr_t 类型详解");

    std::cout << "nullptr 的类型是 std::nullptr_t：" << std::endl << std::endl;

    // 类型特征
    std::cout << "--- 类型特征 ---" << std::endl << std::endl;

    std::cout << "std::is_null_pointer<std::nullptr_t>: "
              << std::boolalpha
              << std::is_null_pointer<std::nullptr_t>::value << std::endl;

    std::cout << "std::is_pointer<std::nullptr_t>: "
              << std::is_pointer<std::nullptr_t>::value << std::endl;

    std::cout << "std::is_integral<std::nullptr_t>: "
              << std::is_integral<std::nullptr_t>::value << std::endl;

    std::cout << "std::is_arithmetic<std::nullptr_t>: "
              << std::is_arithmetic<std::nullptr_t>::value << std::endl;

    std::cout << "\n结论：" << std::endl;
    std::cout << "  • nullptr_t 是专门的空指针类型" << std::endl;
    std::cout << "  • 不是整数类型" << std::endl;
    std::cout << "  • 不是算术类型" << std::endl;
    std::cout << "  • 不是普通指针类型" << std::endl;

    // 声明 nullptr_t 变量
    std::cout << "\n--- 声明 nullptr_t 变量 ---" << std::endl << std::endl;

    std::nullptr_t np1 = nullptr;
    std::nullptr_t np2;  // 自动初始化为 nullptr

    std::cout << "std::nullptr_t np1 = nullptr;" << std::endl;
    std::cout << "std::nullptr_t np2;  // 自动初始化" << std::endl;
    std::cout << std::endl;

    std::cout << "np1 == np2: " << (np1 == np2) << std::endl;
    std::cout << "np1 == nullptr: " << (np1 == nullptr) << std::endl;

    // 转换为指针
    int* p = np1;
    std::cout << "\nint* p = np1;  // OK，隐式转换" << std::endl;
    std::cout << "p == nullptr: " << (p == nullptr) << std::endl;
}

void demonstrateTypeConversion() {
    printSeparator("类型转换规则");

    std::cout << "--- 允许的转换 ---" << std::endl << std::endl;

    // 1. 转换为任何指针类型
    std::cout << "1. 转换为任何指针类型：" << std::endl;

    int* p1 = nullptr;
    double* p2 = nullptr;
    void* p3 = nullptr;
    char* p4 = nullptr;

    std::cout << "   int* p1 = nullptr;     ✅" << std::endl;
    std::cout << "   double* p2 = nullptr;  ✅" << std::endl;
    std::cout << "   void* p3 = nullptr;    ✅" << std::endl;
    std::cout << "   char* p4 = nullptr;    ✅" << std::endl;

    // 2. 成员指针
    std::cout << "\n2. 成员指针：" << std::endl;

    struct MyClass {
        int value;
        void func() {}
    };

    int MyClass::*mp = nullptr;
    void (MyClass::*mfp)() = nullptr;

    std::cout << "   int MyClass::*mp = nullptr;         ✅" << std::endl;
    std::cout << "   void (MyClass::*mfp)() = nullptr;   ✅" << std::endl;

    // 3. 转换为 bool
    std::cout << "\n3. 转换为 bool：" << std::endl;

    bool b1 = (nullptr);  // false
    bool b2 = !nullptr;   // true

    std::cout << "   bool b = nullptr;   // false  ✅" << std::endl;
    std::cout << "   b1 = " << b1 << ", b2 = " << b2 << std::endl;

    std::cout << "\n--- 禁止的转换 ---" << std::endl << std::endl;

    // 1. 不能转换为整数
    std::cout << "1. 不能转换为整数：" << std::endl;
    std::cout << "   // int x = nullptr;  ❌ 编译错误" << std::endl;
    std::cout << "   // error: cannot convert 'std::nullptr_t' to 'int'" << std::endl;

    // 2. 不能参与算术运算
    std::cout << "\n2. 不能参与算术运算：" << std::endl;
    std::cout << "   // int x = nullptr + 1;  ❌ 编译错误" << std::endl;
    std::cout << "   // error: invalid operands to binary +" << std::endl;

    // 3. 不能转换为 char
    std::cout << "\n3. 不能转换为 char：" << std::endl;
    std::cout << "   // char c = nullptr;  ❌ 编译错误" << std::endl;

    std::cout << "\n⭐ 总结：nullptr 只能用于指针相关的上下文" << std::endl;
}

void demonstratePreventingErrors() {
    printSeparator("防止的常见错误");

    std::cout << "--- 错误 1: 空指针参与算术运算 ---" << std::endl << std::endl;

    std::cout << "C++03 可能的错误：" << std::endl;
    std::cout << "int* p = NULL;  // NULL 是 0" << std::endl;
    std::cout << "int offset = 10;" << std::endl;
    std::cout << "int index = NULL + offset;  // ⚠️  合法！但毫无意义" << std::endl;

    int offset = 10;
    int index_old = NULL + offset;  // 合法，结果是 10
    std::cout << "结果: " << index_old << "（错误代码编译通过）" << std::endl;

    std::cout << "\nC++11 使用 nullptr：" << std::endl;
    std::cout << "// int index = nullptr + offset;  ❌ 编译错误" << std::endl;
    std::cout << "编译器阻止这种错误！" << std::endl;

    std::cout << "\n--- 错误 2: 意外的整数转换 ---" << std::endl << std::endl;

    auto process = [](int value) {
        std::cout << "  处理整数: " << value << std::endl;
    };

    std::cout << "void process(int value);" << std::endl;
    std::cout << std::endl;

    std::cout << "C++03：" << std::endl;
    std::cout << "process(NULL);  // 合法，NULL 是整数" << std::endl;
    process(NULL);
    std::cout << "⚠️  可能不是预期行为" << std::endl;

    std::cout << "\nC++11：" << std::endl;
    std::cout << "// process(nullptr);  ❌ 编译错误" << std::endl;
    std::cout << "// error: cannot convert 'std::nullptr_t' to 'int'" << std::endl;

    std::cout << "\n--- 错误 3: 数组索引错误 ---" << std::endl << std::endl;

    int arr[10] = {0};

    std::cout << "int arr[10];" << std::endl;
    std::cout << std::endl;

    std::cout << "C++03：" << std::endl;
    std::cout << "arr[NULL] = 42;  // 合法，NULL 是 0" << std::endl;
    arr[NULL] = 42;
    std::cout << "结果: arr[0] = " << arr[0] << std::endl;
    std::cout << "⚠️  可能是拼写错误，但编译通过" << std::endl;

    std::cout << "\nC++11：" << std::endl;
    std::cout << "// arr[nullptr] = 42;  ❌ 编译错误" << std::endl;
    std::cout << "// error: invalid types for array subscript" << std::endl;

    std::cout << "\n--- 错误 4: switch 语句 ---" << std::endl << std::endl;

    int status = 0;

    std::cout << "int status = getStatus();" << std::endl;
    std::cout << "switch (status) {" << std::endl;
    std::cout << "    case NULL:  // C++03 合法，NULL 是 0" << std::endl;
    std::cout << "        break;" << std::endl;
    std::cout << "}" << std::endl;

    switch (status) {
        case NULL:  // NULL 是 0，合法但意图不明
            std::cout << "进入 case NULL（实际是 case 0）" << std::endl;
            break;
    }

    std::cout << "\n// case nullptr:  ❌ C++11 编译错误" << std::endl;
    std::cout << "// error: nullptr cannot be used as constant expression" << std::endl;
}

void demonstrateWithSmartPointers() {
    printSeparator("与智能指针的配合");

    std::cout << "--- unique_ptr ---" << std::endl << std::endl;

    std::unique_ptr<int> up1 = nullptr;
    std::unique_ptr<int> up2(nullptr);
    std::unique_ptr<int> up3;  // 默认为 nullptr

    std::cout << "std::unique_ptr<int> up1 = nullptr;" << std::endl;
    std::cout << "std::unique_ptr<int> up2(nullptr);" << std::endl;
    std::cout << "std::unique_ptr<int> up3;  // 默认 nullptr" << std::endl;
    std::cout << std::endl;

    std::cout << "up1 == nullptr: " << std::boolalpha << (up1 == nullptr) << std::endl;
    std::cout << "up2 == nullptr: " << (up2 == nullptr) << std::endl;
    std::cout << "up3 == nullptr: " << (up3 == nullptr) << std::endl;

    // 重置
    auto up4 = std::make_unique<int>(42);
    std::cout << "\nauto up4 = make_unique<int>(42);" << std::endl;
    std::cout << "up4 == nullptr: " << (up4 == nullptr) << std::endl;

    up4 = nullptr;  // 等价于 up4.reset()
    std::cout << "\nup4 = nullptr;  // 释放资源" << std::endl;
    std::cout << "up4 == nullptr: " << (up4 == nullptr) << std::endl;

    std::cout << "\n--- shared_ptr ---" << std::endl << std::endl;

    std::shared_ptr<std::string> sp1 = nullptr;
    std::shared_ptr<std::string> sp2(nullptr);

    std::cout << "std::shared_ptr<string> sp1 = nullptr;" << std::endl;
    std::cout << "sp1 == nullptr: " << (sp1 == nullptr) << std::endl;

    auto sp3 = std::make_shared<std::string>("Hello");
    std::cout << "\nauto sp3 = make_shared<string>(\"Hello\");" << std::endl;
    std::cout << "sp3.use_count() = " << sp3.use_count() << std::endl;

    sp3 = nullptr;
    std::cout << "\nsp3 = nullptr;" << std::endl;
    std::cout << "sp3 == nullptr: " << (sp3 == nullptr) << std::endl;

    std::cout << "\n--- weak_ptr ---" << std::endl << std::endl;

    auto sp4 = std::make_shared<int>(100);
    std::weak_ptr<int> wp = sp4;

    std::cout << "auto sp4 = make_shared<int>(100);" << std::endl;
    std::cout << "weak_ptr<int> wp = sp4;" << std::endl;
    std::cout << "wp.expired() = " << std::boolalpha << wp.expired() << std::endl;

    sp4 = nullptr;
    std::cout << "\nsp4 = nullptr;  // 释放资源" << std::endl;
    std::cout << "wp.expired() = " << wp.expired() << std::endl;

    std::cout << "\n⭐ nullptr 与智能指针无缝配合" << std::endl;
}

void demonstrateTypeSafetyBenefits() {
    printSeparator("类型安全的实际好处");

    std::cout << "1. 编译时错误检测" << std::endl << std::endl;

    std::cout << "示例：防止整数指针混淆" << std::endl;
    std::cout << "// void func(int* ptr);" << std::endl;
    std::cout << "// int value = 0;" << std::endl;
    std::cout << "// func(value);  // 错误，类型不匹配" << std::endl;
    std::cout << "// func(nullptr);  // OK，明确传递空指针" << std::endl;

    std::cout << "\n2. API 清晰性" << std::endl << std::endl;

    std::cout << "使用 nullptr 让代码意图更明确：" << std::endl;
    std::cout << std::endl;
    std::cout << "不清晰：setCallback(NULL);  // NULL 可能被误解" << std::endl;
    std::cout << "清晰：  setCallback(nullptr);  // 明确是空指针" << std::endl;

    std::cout << "\n3. 模板安全" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void process(T value) {" << std::endl;
    std::cout << "    if constexpr (std::is_pointer_v<T>) {" << std::endl;
    std::cout << "        // 处理指针" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "process(nullptr);  // T = std::nullptr_t，明确语义" << std::endl;
    std::cout << "process(NULL);     // T = int，可能出错" << std::endl;

    std::cout << "\n4. 重载安全" << std::endl << std::endl;

    auto log = [](const char* msg) {
        if (msg) {
            std::cout << "  日志: " << msg << std::endl;
        } else {
            std::cout << "  空日志" << std::endl;
        }
    };

    auto logInt = [](int code) {
        std::cout << "  错误代码: " << code << std::endl;
    };

    std::cout << "void log(const char* msg);" << std::endl;
    std::cout << "void log(int code);" << std::endl;
    std::cout << std::endl;

    std::cout << "log(nullptr);  // 调用 log(const char*)" << std::endl;
    log(nullptr);

    std::cout << "log(NULL);     // 可能调用 log(int)！" << std::endl;
    logInt(NULL);

    std::cout << "\n5. 减少运行时错误" << std::endl << std::endl;

    std::cout << "通过编译时检查，避免运行时错误：" << std::endl;
    std::cout << "  • 空指针误用" << std::endl;
    std::cout << "  • 类型转换错误" << std::endl;
    std::cout << "  • 意外的算术运算" << std::endl;
}

void demonstrateAdvancedUsage() {
    printSeparator("高级用法");

    std::cout << "--- 作为函数返回类型 ---" << std::endl << std::endl;

    auto alwaysNull = []() -> std::nullptr_t {
        return nullptr;
    };

    std::cout << "std::nullptr_t alwaysNull() {" << std::endl;
    std::cout << "    return nullptr;" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    int* p = alwaysNull();
    std::cout << "int* p = alwaysNull();  // 自动转换" << std::endl;
    std::cout << "p == nullptr: " << std::boolalpha << (p == nullptr) << std::endl;

    std::cout << "\n--- 作为模板参数 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void inspect(T value) {" << std::endl;
    std::cout << "    if constexpr (std::is_same_v<T, std::nullptr_t>) {" << std::endl;
    std::cout << "        std::cout << \"Received nullptr\" << std::endl;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    auto inspect = [](auto value) {
        using T = decltype(value);
        if constexpr (std::is_same_v<T, std::nullptr_t>) {
            std::cout << "  Received nullptr" << std::endl;
        } else if constexpr (std::is_pointer_v<T>) {
            std::cout << "  Received pointer" << std::endl;
        } else {
            std::cout << "  Received other type" << std::endl;
        }
    };

    std::cout << "\ninspect(nullptr);" << std::endl;
    inspect(nullptr);

    int x = 0;
    std::cout << "inspect(&x);" << std::endl;
    inspect(&x);

    std::cout << "inspect(0);" << std::endl;
    inspect(0);

    std::cout << "\n--- 用于类型特征检测 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "constexpr bool accepts_nullptr = " << std::endl;
    std::cout << "    std::is_assignable_v<T&, std::nullptr_t>;" << std::endl;
    std::cout << std::endl;

    std::cout << "accepts_nullptr<int*>:  "
              << std::boolalpha
              << std::is_assignable<int*&, std::nullptr_t>::value << std::endl;

    std::cout << "accepts_nullptr<int>:   "
              << std::is_assignable<int&, std::nullptr_t>::value << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践总结");

    std::cout << "✅ 类型安全使用 nullptr：" << std::endl << std::endl;

    std::cout << "1. 指针上下文总是用 nullptr" << std::endl;
    std::cout << "   int* p = nullptr;  // 不要用 NULL 或 0" << std::endl;

    std::cout << "\n2. 利用编译器类型检查" << std::endl;
    std::cout << "   让编译器帮你发现类型错误" << std::endl;

    std::cout << "\n3. 智能指针初始化和重置" << std::endl;
    std::cout << "   unique_ptr<T> p = nullptr;" << std::endl;
    std::cout << "   p = nullptr;  // 等价于 reset()" << std::endl;

    std::cout << "\n4. 函数接口明确化" << std::endl;
    std::cout << "   使用 nullptr 让指针参数意图清晰" << std::endl;

    std::cout << "\n5. 模板编程" << std::endl;
    std::cout << "   在模板中正确传递空指针语义" << std::endl;

    std::cout << "\n\n⭐ 类型安全的核心价值：" << std::endl;
    std::cout << "  • 将运行时错误提前到编译时" << std::endl;
    std::cout << "  • 让代码意图更明确" << std::endl;
    std::cout << "  • 提高代码可维护性" << std::endl;
    std::cout << "  • 减少 bug 和调试时间" << std::endl;

    std::cout << "\n\n⭐ 记住：" << std::endl;
    std::cout << "  nullptr 的类型安全特性是现代 C++ 的基石之一" << std::endl;
    std::cout << "  它不仅仅是语法糖，而是实质性地提升了代码质量" << std::endl;
}

int main() {
    std::cout << "=== C++11: nullptr 的类型安全 ===" << std::endl;

    demonstrateNullptrType();
    demonstrateTypeConversion();
    demonstratePreventingErrors();
    demonstrateWithSmartPointers();
    demonstrateTypeSafetyBenefits();
    demonstrateAdvancedUsage();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. nullptr 类型是 std::nullptr_t，专门的空指针类型" << std::endl;
    std::cout << "2. 不能转换为整数，防止与整数混淆" << std::endl;
    std::cout << "3. 只能用于指针相关上下文，类型安全" << std::endl;
    std::cout << "4. 编译时捕获类型错误，减少运行时 bug" << std::endl;
    std::cout << "5. 与智能指针完美配合" << std::endl;
    std::cout << "6. 类型安全是 nullptr 的核心价值" << std::endl;

    return 0;
}
