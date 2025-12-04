/**
 * 示例: cpp11_nullptr_2.cpp
 * 主题: nullptr vs NULL vs 0
 *
 * 知识点:
 * - NULL、0、nullptr 的本质区别
 * - 函数重载中的行为差异
 * - 模板编程中的问题
 * - 为什么要废弃 NULL
 * - 迁移建议
 *
 * 编译运行:
 * make cpp11_nullptr_2
 */

#include <iostream>
#include <string>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateTypes() {
    printSeparator("NULL、0、nullptr 的类型");

    std::cout << "--- 三者的本质类型 ---" << std::endl << std::endl;

    // 0 的类型
    std::cout << "1. 整数字面量 0：" << std::endl;
    std::cout << "   类型: int" << std::endl;
    std::cout << "   is_integral: " << std::boolalpha
              << std::is_integral<decltype(0)>::value << std::endl;
    std::cout << "   is_pointer: "
              << std::is_pointer<decltype(0)>::value << std::endl;

    // NULL 的类型
    std::cout << "\n2. NULL 宏：" << std::endl;
    std::cout << "   通常定义为: #define NULL 0" << std::endl;
    std::cout << "   或: #define NULL ((void*)0)  // C 风格" << std::endl;
    std::cout << "   在 C++ 中，NULL 通常就是 0" << std::endl;
    std::cout << "   类型: int (或 long)" << std::endl;

    // nullptr 的类型
    std::cout << "\n3. nullptr 关键字：" << std::endl;
    std::cout << "   类型: std::nullptr_t" << std::endl;
    std::cout << "   is_null_pointer: "
              << std::is_null_pointer<decltype(nullptr)>::value << std::endl;
    std::cout << "   is_integral: "
              << std::is_integral<decltype(nullptr)>::value << std::endl;
    std::cout << "   is_pointer: "
              << std::is_pointer<decltype(nullptr)>::value << std::endl;

    std::cout << "\n--- 关键差异 ---" << std::endl << std::endl;

    std::cout << "┌──────────┬───────────┬─────────────┬────────────┐" << std::endl;
    std::cout << "│   特性    │     0     │    NULL     │  nullptr   │" << std::endl;
    std::cout << "├──────────┼───────────┼─────────────┼────────────┤" << std::endl;
    std::cout << "│ 类型     │    int    │  int/long   │ nullptr_t  │" << std::endl;
    std::cout << "│ 是整数   │    是     │     是      │    否      │" << std::endl;
    std::cout << "│ 是指针   │    否     │     否      │   特殊     │" << std::endl;
    std::cout << "│ 类型安全 │    否     │     否      │    是      │" << std::endl;
    std::cout << "└──────────┴───────────┴─────────────┴────────────┘" << std::endl;
}

void demonstrateOverloadResolution() {
    printSeparator("函数重载解析");

    std::cout << "定义三个重载函数：" << std::endl << std::endl;

    auto funcInt = [](int x) {
        std::cout << "  调用 func(int): " << x << std::endl;
    };

    auto funcPtr = [](int* p) {
        std::cout << "  调用 func(int*): "
                  << (p ? std::to_string(*p) : "nullptr") << std::endl;
    };

    auto funcNullptr = [](std::nullptr_t) {
        std::cout << "  调用 func(nullptr_t)" << std::endl;
    };

    std::cout << "void func(int x);" << std::endl;
    std::cout << "void func(int* p);" << std::endl;
    std::cout << "void func(std::nullptr_t);" << std::endl;
    std::cout << std::endl;

    // 使用 0
    std::cout << "--- 使用 0 ---" << std::endl;
    std::cout << "func(0);" << std::endl;
    funcInt(0);
    std::cout << "结果：调用 func(int)" << std::endl;
    std::cout << "原因：0 是 int 类型，精确匹配" << std::endl;

    // 使用 NULL
    std::cout << "\n--- 使用 NULL ---" << std::endl;
    std::cout << "func(NULL);" << std::endl;
    funcInt(NULL);
    std::cout << "结果：调用 func(int)" << std::endl;
    std::cout << "原因：NULL 通常是 int，精确匹配" << std::endl;
    std::cout << "⚠️  问题：明明想传指针，却调用了 int 版本！" << std::endl;

    // 使用 nullptr
    std::cout << "\n--- 使用 nullptr ---" << std::endl;
    std::cout << "func(nullptr);" << std::endl;

    // 如果有 nullptr_t 重载，优先匹配
    funcNullptr(nullptr);
    std::cout << "结果：优先调用 func(nullptr_t)" << std::endl;

    // 如果没有 nullptr_t 重载，转换为指针类型
    std::cout << "\n如果没有 nullptr_t 重载：" << std::endl;
    std::cout << "func(nullptr);  // 调用 func(int*)" << std::endl;
    funcPtr(nullptr);
    std::cout << "原因：nullptr 可以隐式转换为任何指针类型" << std::endl;

    std::cout << "\n--- 结论 ---" << std::endl;
    std::cout << "✅ nullptr 总是做正确的事" << std::endl;
    std::cout << "❌ NULL 和 0 可能导致意外调用" << std::endl;
}

void demonstrateAmbiguityProblems() {
    printSeparator("歧义问题示例");

    std::cout << "--- 场景：只有两个重载 ---" << std::endl << std::endl;

    std::cout << "void process(int value);" << std::endl;
    std::cout << "void process(char* str);" << std::endl;
    std::cout << std::endl;

    auto processInt = [](int value) {
        std::cout << "  处理整数: " << value << std::endl;
    };

    auto processStr = [](char* str) {
        std::cout << "  处理字符串: " << (str ? str : "nullptr") << std::endl;
    };

    // 使用 0
    std::cout << "process(0);" << std::endl;
    processInt(0);
    std::cout << "→ 调用 process(int)" << std::endl;
    std::cout << "  符合预期，传入整数 0" << std::endl;

    // 使用 NULL
    std::cout << "\nprocess(NULL);" << std::endl;
    processInt(NULL);
    std::cout << "→ 调用 process(int)" << std::endl;
    std::cout << "  ⚠️  可能不符合预期！想传空指针，却调用了 int 版本" << std::endl;

    // 使用 nullptr
    std::cout << "\nprocess(nullptr);" << std::endl;
    processStr(nullptr);
    std::cout << "→ 调用 process(char*)" << std::endl;
    std::cout << "  ✅ 符合预期！明确传递空指针" << std::endl;

    // 真实例子：标准库函数
    std::cout << "\n--- 标准库实例 ---" << std::endl << std::endl;

    std::cout << "std::string s1(10, 'A');  // 10 个 'A'" << std::endl;
    std::string s1(10, 'A');
    std::cout << "s1 = \"" << s1 << "\"" << std::endl;

    std::cout << "\nstd::string s2(NULL, 'A');  // ⚠️  危险！" << std::endl;
    std::cout << "// NULL 是整数，可能被解释为大小，导致崩溃或未定义行为" << std::endl;

    std::cout << "\n// std::string s3(nullptr, 'A');  // 编译错误！" << std::endl;
    std::cout << "// nullptr 不能隐式转换为整数，编译器阻止错误" << std::endl;
}

void demonstrateTemplateProblems() {
    printSeparator("模板中的问题");

    std::cout << "--- 模板函数传递空指针 ---" << std::endl << std::endl;

    // 模板函数
    auto callFunc = [](auto f, auto arg) {
        f(arg);
    };

    auto target = [](int* p) {
        std::cout << "  目标函数被调用，参数: "
                  << (p ? std::to_string(*p) : "nullptr") << std::endl;
    };

    std::cout << "template<typename F, typename T>" << std::endl;
    std::cout << "void callFunc(F f, T arg) {" << std::endl;
    std::cout << "    f(arg);" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    std::cout << "void target(int* p);" << std::endl;
    std::cout << std::endl;

    // 使用 0
    std::cout << "--- 使用 0 ---" << std::endl;
    std::cout << "callFunc(target, 0);" << std::endl;
    std::cout << "问题：T 被推导为 int，传递给 int*，可能编译错误或警告" << std::endl;
    // callFunc(target, 0);  // 可能无法编译

    // 使用 NULL
    std::cout << "\n--- 使用 NULL ---" << std::endl;
    std::cout << "callFunc(target, NULL);" << std::endl;
    std::cout << "问题：NULL 是 int/long，同样问题" << std::endl;

    // 使用 nullptr
    std::cout << "\n--- 使用 nullptr ---" << std::endl;
    std::cout << "callFunc(target, nullptr);" << std::endl;
    callFunc(target, nullptr);
    std::cout << "✅ 正确：nullptr_t 可以转换为 int*" << std::endl;

    std::cout << "\n--- 类型推导差异 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void deduce(T value);" << std::endl;
    std::cout << std::endl;

    std::cout << "deduce(0);        // T = int" << std::endl;
    std::cout << "deduce(NULL);     // T = int/long" << std::endl;
    std::cout << "deduce(nullptr);  // T = std::nullptr_t" << std::endl;

    std::cout << "\n只有 nullptr 推导出明确的指针语义类型" << std::endl;
}

void demonstrateConversionRules() {
    printSeparator("类型转换规则");

    std::cout << "--- 0 的转换规则 ---" << std::endl << std::endl;

    std::cout << "int x = 0;        // OK，整数" << std::endl;
    int x = 0;

    std::cout << "int* p = 0;       // OK，整数 0 可以转换为空指针" << std::endl;
    int* p = 0;

    std::cout << "bool b = 0;       // OK，0 转换为 false" << std::endl;
    bool b = 0;

    std::cout << "// char c = 0;    // OK，但可能不是你想要的" << std::endl;

    std::cout << "\n结论：0 太灵活，可以转换为多种类型" << std::endl;

    std::cout << "\n--- NULL 的转换规则 ---" << std::endl << std::endl;

    std::cout << "int y = NULL;     // OK，NULL 是整数" << std::endl;
    int y = NULL;
    (void)y;

    std::cout << "int* q = NULL;    // OK，转换为空指针" << std::endl;
    int* q = NULL;
    (void)q;

    std::cout << "bool c = NULL;    // OK，NULL(0) 转换为 false" << std::endl;
    bool c = NULL;
    (void)c;

    std::cout << "\n结论：NULL 本质是 0，行为相同" << std::endl;

    std::cout << "\n--- nullptr 的转换规则 ---" << std::endl << std::endl;

    // int z = nullptr;  // 错误！不能转换为整数
    std::cout << "// int z = nullptr;     // 编译错误！" << std::endl;
    std::cout << "// error: cannot convert 'std::nullptr_t' to 'int'" << std::endl;

    std::cout << "\nint* r = nullptr;       // OK，转换为空指针" << std::endl;
    int* r = nullptr;
    (void)r;

    std::cout << "bool d = nullptr;       // OK，转换为 false" << std::endl;
    bool d = (nullptr);  // 需要括号避免解析问题
    (void)d;

    std::cout << "void* vp = nullptr;     // OK，转换为 void*" << std::endl;
    void* vp = nullptr;
    (void)vp;

    std::cout << "\n结论：nullptr 只能转换为指针和 bool，类型安全" << std::endl;

    std::cout << "\n--- 对比总结 ---" << std::endl << std::endl;

    std::cout << "┌────────────────┬─────┬───────┬──────────┐" << std::endl;
    std::cout << "│   转换目标      │  0  │ NULL  │ nullptr  │" << std::endl;
    std::cout << "├────────────────┼─────┼───────┼──────────┤" << std::endl;
    std::cout << "│ int            │ OK  │  OK   │   错误   │" << std::endl;
    std::cout << "│ int*           │ OK  │  OK   │   OK     │" << std::endl;
    std::cout << "│ bool           │ OK  │  OK   │   OK     │" << std::endl;
    std::cout << "│ void*          │ OK  │  OK   │   OK     │" << std::endl;
    std::cout << "└────────────────┴─────┴───────┴──────────┘" << std::endl;

    std::cout << "\n⭐ nullptr 最严格，避免意外转换" << std::endl;
}

void demonstrateWhyDeprecateNull() {
    printSeparator("为什么要废弃 NULL");

    std::cout << "原因 1: 类型不安全" << std::endl;
    std::cout << "  NULL 是整数，可以意外用于算术运算" << std::endl;
    std::cout << "  int x = 10 + NULL;  // 合法但无意义" << std::endl;

    std::cout << "\n原因 2: 重载歧义" << std::endl;
    std::cout << "  void func(int x);" << std::endl;
    std::cout << "  void func(int* p);" << std::endl;
    std::cout << "  func(NULL);  // 调用哪个？通常是 int 版本" << std::endl;

    std::cout << "\n原因 3: 模板推导问题" << std::endl;
    std::cout << "  template<typename T> void f(T x);" << std::endl;
    std::cout << "  f(NULL);  // T = int，不是指针类型" << std::endl;

    std::cout << "\n原因 4: 代码意图不清晰" << std::endl;
    std::cout << "  int* p = NULL;  // NULL 看起来像指针，但本质是整数" << std::endl;

    std::cout << "\n原因 5: 平台差异" << std::endl;
    std::cout << "  不同平台 NULL 定义可能不同" << std::endl;
    std::cout << "  可能是 0、0L、((void*)0) 等" << std::endl;

    std::cout << "\n--- nullptr 的优势 ---" << std::endl << std::endl;

    std::cout << "✅ 专用类型 std::nullptr_t" << std::endl;
    std::cout << "✅ 只能用于指针上下文" << std::endl;
    std::cout << "✅ 重载解析正确" << std::endl;
    std::cout << "✅ 模板推导明确" << std::endl;
    std::cout << "✅ 代码意图清晰" << std::endl;
    std::cout << "✅ 跨平台一致" << std::endl;
}

void demonstrateMigrationGuide() {
    printSeparator("迁移指南");

    std::cout << "从 NULL/0 迁移到 nullptr：" << std::endl << std::endl;

    std::cout << "--- 步骤 1: 查找替换 ---" << std::endl;
    std::cout << "  • 全局搜索 NULL" << std::endl;
    std::cout << "  • 替换为 nullptr（指针上下文）" << std::endl;
    std::cout << "  • 不要替换整数 0" << std::endl;

    std::cout << "\n--- 步骤 2: 编译检查 ---" << std::endl;
    std::cout << "  • 启用警告：-Wall -Wextra" << std::endl;
    std::cout << "  • 检查重载解析变化" << std::endl;
    std::cout << "  • 测试模板实例化" << std::endl;

    std::cout << "\n--- 步骤 3: 代码审查 ---" << std::endl;
    std::cout << "  • 确认函数调用正确" << std::endl;
    std::cout << "  • 检查模板代码" << std::endl;
    std::cout << "  • 验证智能指针使用" << std::endl;

    std::cout << "\n--- 常见替换模式 ---" << std::endl << std::endl;

    std::cout << "指针初始化：" << std::endl;
    std::cout << "  int* p = NULL;      →  int* p = nullptr;" << std::endl;

    std::cout << "\n指针比较：" << std::endl;
    std::cout << "  if (p == NULL)      →  if (p == nullptr)" << std::endl;
    std::cout << "  if (p != NULL)      →  if (p != nullptr)" << std::endl;

    std::cout << "\n指针重置：" << std::endl;
    std::cout << "  p = NULL;           →  p = nullptr;" << std::endl;

    std::cout << "\n函数参数：" << std::endl;
    std::cout << "  func(NULL);         →  func(nullptr);" << std::endl;

    std::cout << "\n返回值：" << std::endl;
    std::cout << "  return NULL;        →  return nullptr;" << std::endl;

    std::cout << "\n--- 保留 0 的情况 ---" << std::endl << std::endl;

    std::cout << "整数上下文（保持 0）：" << std::endl;
    std::cout << "  int x = 0;          // 保持不变" << std::endl;
    std::cout << "  for (int i = 0; ...)  // 保持不变" << std::endl;
    std::cout << "  array[0]            // 保持不变" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 永远使用 nullptr，不要用 NULL 或 0 表示空指针" << std::endl;
    std::cout << "   int* p = nullptr;  ✅" << std::endl;
    std::cout << "   int* p = NULL;     ❌" << std::endl;
    std::cout << "   int* p = 0;        ❌" << std::endl;

    std::cout << "\n2. 新代码全部使用 nullptr" << std::endl;
    std::cout << "   • 初始化" << std::endl;
    std::cout << "   • 赋值" << std::endl;
    std::cout << "   • 比较" << std::endl;
    std::cout << "   • 函数参数/返回值" << std::endl;

    std::cout << "\n3. 逐步迁移旧代码" << std::endl;
    std::cout << "   • 修改文件时顺手替换" << std::endl;
    std::cout << "   • 定期重构" << std::endl;
    std::cout << "   • 使用自动化工具" << std::endl;

    std::cout << "\n4. 编码规范" << std::endl;
    std::cout << "   • 团队统一使用 nullptr" << std::endl;
    std::cout << "   • 代码审查检查" << std::endl;
    std::cout << "   • 静态分析工具" << std::endl;

    std::cout << "\n\n⭐ 记住：" << std::endl;
    std::cout << "  nullptr 不只是 NULL 的替代品" << std::endl;
    std::cout << "  它是类型安全的空指针，解决了 C++ 长期存在的问题" << std::endl;
    std::cout << "  在现代 C++ 中，nullptr 是唯一正确的选择" << std::endl;
}

int main() {
    std::cout << "=== C++11: nullptr vs NULL vs 0 ===" << std::endl;

    demonstrateTypes();
    demonstrateOverloadResolution();
    demonstrateAmbiguityProblems();
    demonstrateTemplateProblems();
    demonstrateConversionRules();
    demonstrateWhyDeprecateNull();
    demonstrateMigrationGuide();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. NULL 和 0 本质是整数，不是指针类型" << std::endl;
    std::cout << "2. nullptr 是 std::nullptr_t 类型，专门的空指针" << std::endl;
    std::cout << "3. nullptr 避免重载歧义和模板推导问题" << std::endl;
    std::cout << "4. nullptr 类型安全，不能隐式转换为整数" << std::endl;
    std::cout << "5. nullptr 是现代 C++ 的标准做法" << std::endl;
    std::cout << "6. 应该完全用 nullptr 替代 NULL 和 0（指针上下文）" << std::endl;

    return 0;
}
