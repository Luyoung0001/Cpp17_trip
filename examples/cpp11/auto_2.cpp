/**
 * 示例: cpp11_auto_2.cpp
 * 主题: auto 与引用、指针、const
 *
 * 知识点:
 * - auto 的类型推导规则
 * - auto 会丢失 const 和引用
 * - const auto、auto&、const auto& 的区别
 * - auto* 指针推导
 * - 最佳实践与常见陷阱
 *
 * 编译运行:
 * make cpp11_auto_2
 */

#include <iostream>
#include <vector>
#include <string>
#include <typeinfo>

// 用于演示的辅助函数
void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateAutoDropsConst() {
    printSeparator("auto 丢失 const 限定符");

    const int x = 10;
    auto y = x;  // y 是 int，不是 const int！

    std::cout << "const int x = 10;" << std::endl;
    std::cout << "auto y = x;  // y 的类型是 int，不是 const int！" << std::endl;
    std::cout << std::endl;

    // 证明 y 不是 const
    y = 20;  // OK，y 可以被修改
    std::cout << "y = 20;  // OK，y 可以修改" << std::endl;
    std::cout << "y = " << y << std::endl;
    std::cout << "x = " << x << " (x 仍然是 const)" << std::endl;

    std::cout << "\n⚠️  重要：auto 会丢弃顶层 const！" << std::endl;
    std::cout << "    如果需要 const，必须显式添加：const auto y = x;" << std::endl;
}

void demonstrateConstAuto() {
    printSeparator("const auto - 显式添加 const");

    int x = 10;
    const auto y = x;  // y 是 const int

    std::cout << "int x = 10;" << std::endl;
    std::cout << "const auto y = x;  // y 是 const int" << std::endl;
    std::cout << std::endl;

    // y = 20;  // 错误！y 是 const
    std::cout << "// y = 20;  // 编译错误！y 是 const" << std::endl;

    std::cout << "\n推荐：当不需要修改变量时，使用 const auto" << std::endl;
    std::cout << "好处：" << std::endl;
    std::cout << "  1. 防止意外修改" << std::endl;
    std::cout << "  2. 表明意图" << std::endl;
    std::cout << "  3. 可能有编译器优化" << std::endl;
}

void demonstrateAutoDropsReference() {
    printSeparator("auto 丢失引用");

    int x = 10;
    int& ref = x;
    auto y = ref;  // y 是 int，不是 int&！

    std::cout << "int x = 10;" << std::endl;
    std::cout << "int& ref = x;" << std::endl;
    std::cout << "auto y = ref;  // y 是 int，不是 int&！" << std::endl;
    std::cout << std::endl;

    y = 20;  // 修改的是 y 的副本，不是 x
    std::cout << "y = 20;  // 修改的是 y，不影响 x" << std::endl;
    std::cout << "x = " << x << std::endl;
    std::cout << "y = " << y << std::endl;

    std::cout << "\n⚠️  重要：auto 会丢弃引用！变量变成值类型" << std::endl;
}

void demonstrateAutoReference() {
    printSeparator("auto& - 推导为引用类型");

    int x = 10;
    auto& ref = x;  // ref 是 int&

    std::cout << "int x = 10;" << std::endl;
    std::cout << "auto& ref = x;  // ref 是 int&" << std::endl;
    std::cout << std::endl;

    ref = 20;  // 修改 ref 会修改 x
    std::cout << "ref = 20;  // 修改 ref 会修改 x" << std::endl;
    std::cout << "x = " << x << std::endl;
    std::cout << "ref = " << ref << std::endl;

    std::cout << "\n使用场景：" << std::endl;
    std::cout << "  1. 需要修改原始对象" << std::endl;
    std::cout << "  2. 避免拷贝大对象" << std::endl;

    // 范围 for 循环中的应用
    std::cout << "\n--- 范围 for 循环应用 ---" << std::endl;
    std::vector<int> vec = {1, 2, 3, 4, 5};

    std::cout << "修改前: ";
    for (auto val : vec) std::cout << val << " ";
    std::cout << std::endl;

    // 使用 auto& 可以修改元素
    for (auto& val : vec) {
        val *= 2;
    }

    std::cout << "修改后: ";
    for (auto val : vec) std::cout << val << " ";
    std::cout << std::endl;
}

void demonstrateConstAutoReference() {
    printSeparator("const auto& - 最佳实践");

    std::vector<std::string> names = {"Alice", "Bob", "Charlie"};

    std::cout << "--- 三种遍历方式对比 ---" << std::endl << std::endl;

    // 1. 值拷贝（低效）
    std::cout << "1. for (auto name : names)" << std::endl;
    std::cout << "   - 每次循环都拷贝 string 对象" << std::endl;
    std::cout << "   - 对于大对象很低效" << std::endl;
    std::cout << "   - 无法修改原始元素" << std::endl;

    // 2. 引用（可修改）
    std::cout << "\n2. for (auto& name : names)" << std::endl;
    std::cout << "   - 无拷贝，高效" << std::endl;
    std::cout << "   - 可以修改原始元素" << std::endl;
    std::cout << "   - 如果不小心可能误修改" << std::endl;

    // 3. const 引用（推荐）
    std::cout << "\n3. for (const auto& name : names)  ✅ 推荐" << std::endl;
    std::cout << "   - 无拷贝，高效" << std::endl;
    std::cout << "   - 防止意外修改" << std::endl;
    std::cout << "   - 意图清晰" << std::endl;

    std::cout << "\n实际输出:" << std::endl;
    for (const auto& name : names) {
        std::cout << "  " << name << std::endl;
    }

    std::cout << "\n⭐ 最佳实践：只读遍历容器时，使用 const auto&" << std::endl;
}

void demonstrateAutoWithPointers() {
    printSeparator("auto 与指针");

    int x = 10;
    int* ptr = &x;

    // auto 可以推导指针类型
    auto p1 = ptr;  // p1 是 int*
    auto* p2 = ptr; // p2 是 int*（显式指定）

    std::cout << "int x = 10;" << std::endl;
    std::cout << "int* ptr = &x;" << std::endl;
    std::cout << std::endl;

    std::cout << "auto p1 = ptr;   // p1 是 int*" << std::endl;
    std::cout << "auto* p2 = ptr;  // p2 是 int*（显式）" << std::endl;
    std::cout << std::endl;

    *p1 = 20;
    std::cout << "*p1 = 20;" << std::endl;
    std::cout << "x = " << x << " (通过 p1 修改)" << std::endl;

    *p2 = 30;
    std::cout << "*p2 = 30;" << std::endl;
    std::cout << "x = " << x << " (通过 p2 修改)" << std::endl;

    // const 指针的几种情况
    std::cout << "\n--- const 指针的情况 ---" << std::endl;

    const int y = 100;
    auto p3 = &y;  // p3 是 const int*（保留底层 const）

    std::cout << "\nconst int y = 100;" << std::endl;
    std::cout << "auto p3 = &y;  // p3 是 const int*" << std::endl;
    std::cout << std::endl;

    std::cout << "*p3 = " << *p3 << std::endl;
    // *p3 = 200;  // 错误！不能通过 const int* 修改
    std::cout << "// *p3 = 200;  // 错误！不能修改 const int" << std::endl;

    std::cout << "\n说明：" << std::endl;
    std::cout << "  - auto 丢弃顶层 const（变量本身的 const）" << std::endl;
    std::cout << "  - auto 保留底层 const（指针指向的对象的 const）" << std::endl;
}

void demonstrateTopLevelVsLowLevel() {
    printSeparator("顶层 const vs 底层 const");

    std::cout << "--- 术语解释 ---" << std::endl << std::endl;

    std::cout << "顶层 const (Top-level const):" << std::endl;
    std::cout << "  - 变量本身是 const" << std::endl;
    std::cout << "  - 例如：const int x = 10;  // x 本身不能改" << std::endl;
    std::cout << "  - 例如：int* const p = &x; // p 本身不能改（指针是 const）" << std::endl;

    std::cout << "\n底层 const (Low-level const):" << std::endl;
    std::cout << "  - 指针/引用指向的对象是 const" << std::endl;
    std::cout << "  - 例如：const int* p = &x; // 不能通过 p 修改 x" << std::endl;
    std::cout << "  - 例如：const int& r = x;  // 不能通过 r 修改 x" << std::endl;

    std::cout << "\n--- auto 的行为 ---" << std::endl << std::endl;

    int x = 10;

    // 1. 顶层 const 会被丢弃
    const int y = 20;
    auto a = y;  // a 是 int，不是 const int
    a = 30;      // OK
    std::cout << "const int y = 20;" << std::endl;
    std::cout << "auto a = y;  // a 是 int（丢弃顶层 const）" << std::endl;
    std::cout << "a = 30;      // OK" << std::endl;

    // 2. 底层 const 会被保留
    const int* p1 = &x;
    auto p2 = p1;  // p2 是 const int*（保留底层 const）
    // *p2 = 40;   // 错误！
    std::cout << "\nconst int* p1 = &x;" << std::endl;
    std::cout << "auto p2 = p1;  // p2 是 const int*（保留底层 const）" << std::endl;
    std::cout << "// *p2 = 40;   // 错误！" << std::endl;

    std::cout << "\n⭐ 记忆要点：" << std::endl;
    std::cout << "   auto 丢弃顶层，保留底层" << std::endl;
}

void demonstrateComplexExamples() {
    printSeparator("复杂示例与实践");

    std::cout << "--- 示例 1: 容器元素访问 ---" << std::endl << std::endl;

    std::vector<std::string> vec = {"Hello", "World", "C++17"};

    // 错误做法：不必要的拷贝
    std::cout << "❌ 不推荐：" << std::endl;
    std::cout << "for (auto str : vec) {  // 每次都拷贝 string！" << std::endl;
    std::cout << "    process(str);" << std::endl;
    std::cout << "}" << std::endl;

    // 推荐做法
    std::cout << "\n✅ 推荐：" << std::endl;
    std::cout << "for (const auto& str : vec) {  // 无拷贝，只读" << std::endl;
    std::cout << "    process(str);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 示例 2: 函数返回值 ---" << std::endl << std::endl;

    auto getValue = []() -> const int { return 42; };

    auto x = getValue();  // x 是 int，不是 const int
    x = 100;              // OK

    std::cout << "auto getValue = []() -> const int { return 42; };" << std::endl;
    std::cout << "auto x = getValue();  // x 是 int（丢弃返回值的 const）" << std::endl;
    std::cout << "x = 100;              // OK" << std::endl;

    const auto y = getValue();  // y 是 const int
    // y = 100;                 // 错误！

    std::cout << "\nconst auto y = getValue();  // y 是 const int" << std::endl;
    std::cout << "// y = 100;                 // 错误！" << std::endl;

    std::cout << "\n--- 示例 3: 使用 decltype 保留所有类型信息 ---" << std::endl << std::endl;

    const int z = 50;
    decltype(z) w = 60;  // w 是 const int（保留 const）
    // w = 70;           // 错误！

    std::cout << "const int z = 50;" << std::endl;
    std::cout << "decltype(z) w = 60;  // w 是 const int" << std::endl;
    std::cout << "// w = 70;           // 错误！" << std::endl;
    std::cout << "\n提示：decltype 不同于 auto，会保留所有类型信息" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践总结");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 遍历容器（只读）：" << std::endl;
    std::cout << "   for (const auto& item : container) { ... }" << std::endl;
    std::cout << "   // 无拷贝，防止修改" << std::endl;

    std::cout << "\n2. 遍历容器（需要修改）：" << std::endl;
    std::cout << "   for (auto& item : container) { ... }" << std::endl;
    std::cout << "   // 无拷贝，可修改" << std::endl;

    std::cout << "\n3. 不需要修改的局部变量：" << std::endl;
    std::cout << "   const auto value = getValue();" << std::endl;
    std::cout << "   // 表明意图，防止误修改" << std::endl;

    std::cout << "\n4. 迭代器：" << std::endl;
    std::cout << "   auto it = container.begin();" << std::endl;
    std::cout << "   // 迭代器通常不需要 const 或 &" << std::endl;

    std::cout << "\n\n❌ 常见错误：" << std::endl << std::endl;

    std::cout << "1. 遍历时忘记使用引用：" << std::endl;
    std::cout << "   for (auto obj : bigContainer) { ... }  // 每次都拷贝！" << std::endl;
    std::cout << "   应该：for (const auto& obj : bigContainer) { ... }" << std::endl;

    std::cout << "\n2. 期望 auto 保留 const：" << std::endl;
    std::cout << "   const int x = 10;" << std::endl;
    std::cout << "   auto y = x;  // y 不是 const！" << std::endl;
    std::cout << "   应该：const auto y = x;" << std::endl;

    std::cout << "\n3. 期望 auto 保留引用：" << std::endl;
    std::cout << "   int& ref = x;" << std::endl;
    std::cout << "   auto y = ref;  // y 不是引用！" << std::endl;
    std::cout << "   应该：auto& y = ref;" << std::endl;
}

void demonstrateQuickReference() {
    printSeparator("快速参考表");

    std::cout << "┌─────────────────┬──────────────┬─────────────┬───────────┐" << std::endl;
    std::cout << "│  声明方式        │   推导类型    │  可修改变量  │  可修改对象│" << std::endl;
    std::cout << "├─────────────────┼──────────────┼─────────────┼───────────┤" << std::endl;
    std::cout << "│ auto x = value  │  值类型       │     是      │    是     │" << std::endl;
    std::cout << "│ const auto x    │  const 值类型 │     否      │    -      │" << std::endl;
    std::cout << "│ auto& x         │  引用         │     -       │    是     │" << std::endl;
    std::cout << "│ const auto& x   │  const 引用   │     -       │    否     │" << std::endl;
    std::cout << "│ auto* x         │  指针         │     是      │    是     │" << std::endl;
    std::cout << "│ const auto* x   │  const 指针   │     是      │    否     │" << std::endl;
    std::cout << "│ auto* const x   │  指针 const   │     否      │    是     │" << std::endl;
    std::cout << "└─────────────────┴──────────────┴─────────────┴───────────┘" << std::endl;

    std::cout << "\n推导规则总结：" << std::endl;
    std::cout << "  • auto 丢弃顶层 const" << std::endl;
    std::cout << "  • auto 丢弃引用" << std::endl;
    std::cout << "  • auto 保留底层 const" << std::endl;
    std::cout << "  • 需要 const 或引用时必须显式添加" << std::endl;
}

int main() {
    std::cout << "=== C++11: auto 与引用、指针、const ===" << std::endl;

    demonstrateAutoDropsConst();
    demonstrateConstAuto();
    demonstrateAutoDropsReference();
    demonstrateAutoReference();
    demonstrateConstAutoReference();
    demonstrateAutoWithPointers();
    demonstrateTopLevelVsLowLevel();
    demonstrateComplexExamples();
    demonstrateBestPractices();
    demonstrateQuickReference();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. auto 会丢弃顶层 const 和引用" << std::endl;
    std::cout << "2. auto 会保留底层 const（指针指向的对象）" << std::endl;
    std::cout << "3. 需要 const 或引用必须显式添加：const auto、auto&、const auto&" << std::endl;
    std::cout << "4. 遍历容器最佳实践：const auto&（只读）或 auto&（修改）" << std::endl;
    std::cout << "5. 理解顶层 const 和底层 const 的区别至关重要" << std::endl;

    return 0;
}
