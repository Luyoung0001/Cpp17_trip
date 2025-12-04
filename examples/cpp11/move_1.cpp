/**
 * 示例: cpp11_move_1.cpp
 * 主题: 左值和右值基础
 *
 * 知识点:
 * - 什么是左值（lvalue）和右值（rvalue）
 * - 左值引用和右值引用
 * - 值类别（value categories）
 * - 为什么需要右值引用
 * - 实际示例与识别
 *
 * 编译运行:
 * make cpp11_move_1
 */

#include <iostream>
#include <string>
#include <vector>
#include <cstring>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcepts() {
    printSeparator("左值和右值的基本概念");

    std::cout << "简单理解：" << std::endl << std::endl;

    std::cout << "左值（lvalue - \"left value\"）：" << std::endl;
    std::cout << "  • 有名字、有地址" << std::endl;
    std::cout << "  • 可以取地址（&x 合法）" << std::endl;
    std::cout << "  • 持久存在" << std::endl;
    std::cout << "  • 可以出现在赋值号左边" << std::endl;

    std::cout << "\n右值（rvalue - \"right value\"）：" << std::endl;
    std::cout << "  • 临时对象、字面量" << std::endl;
    std::cout << "  • 不能取地址" << std::endl;
    std::cout << "  • 即将被销毁" << std::endl;
    std::cout << "  • 只能出现在赋值号右边" << std::endl;

    std::cout << "\n--- 左值示例 ---" << std::endl << std::endl;

    int x = 10;
    int* px = &x;  // 可以取地址

    std::cout << "int x = 10;        // x 是左值" << std::endl;
    std::cout << "int* px = &x;      // 可以取地址" << std::endl;
    std::cout << "x = 20;            // 可以被赋值" << std::endl;
    x = 20;
    std::cout << "x = " << x << std::endl;

    std::string str = "Hello";
    std::cout << "\nstd::string str = \"Hello\";  // str 是左值" << std::endl;
    std::cout << "&str: " << &str << std::endl;

    std::cout << "\n--- 右值示例 ---" << std::endl << std::endl;

    std::cout << "42                 // 整数字面量，右值" << std::endl;
    std::cout << "3.14               // 浮点字面量，右值" << std::endl;
    std::cout << "\"Hello\"            // 字符串字面量，右值" << std::endl;
    std::cout << "x + 5              // 表达式结果，临时对象，右值" << std::endl;
    std::cout << "std::string(\"Hi\")  // 临时对象，右值" << std::endl;

    // int* p = &42;  // 错误！不能取右值的地址
    std::cout << "\n// int* p = &42;  // 错误！不能取右值的地址" << std::endl;

    // 10 = x;  // 错误！不能给右值赋值
    std::cout << "// 10 = x;  // 错误！不能给右值赋值" << std::endl;

    (void)px;  // 避免未使用警告
}

void demonstrateLvalueReference() {
    printSeparator("左值引用（C++03）");

    std::cout << "左值引用使用 &：" << std::endl << std::endl;

    int x = 10;
    int& ref = x;  // 绑定到左值

    std::cout << "int x = 10;" << std::endl;
    std::cout << "int& ref = x;  // ref 是 x 的别名" << std::endl;
    std::cout << std::endl;

    ref = 20;
    std::cout << "ref = 20;" << std::endl;
    std::cout << "x = " << x << "  // 修改 ref 会修改 x" << std::endl;

    std::cout << "\n--- 左值引用的限制 ---" << std::endl << std::endl;

    // int& ref2 = 42;  // 错误！不能绑定到右值
    std::cout << "// int& ref2 = 42;  // 错误！左值引用不能绑定到右值" << std::endl;

    // 例外：const 左值引用可以绑定到右值
    const int& cref = 42;  // OK
    std::cout << "\nconst int& cref = 42;  // OK，const 引用可以绑定到右值" << std::endl;
    std::cout << "cref = " << cref << std::endl;

    const std::string& sref = std::string("Hello");
    std::cout << "\nconst string& sref = string(\"Hello\");  // OK" << std::endl;
    std::cout << "sref = \"" << sref << "\"" << std::endl;

    std::cout << "\n说明：" << std::endl;
    std::cout << "  const 左值引用会延长临时对象的生命周期" << std::endl;
    std::cout << "  但仍然不能修改" << std::endl;
}

void demonstrateRvalueReference() {
    printSeparator("右值引用（C++11）");

    std::cout << "右值引用使用 &&：" << std::endl << std::endl;

    // 绑定到右值
    int&& rref1 = 42;  // OK，右值引用绑定到右值
    std::cout << "int&& rref1 = 42;  // 右值引用绑定到右值" << std::endl;
    std::cout << "rref1 = " << rref1 << std::endl;

    // 可以修改
    rref1 = 100;
    std::cout << "\nrref1 = 100;  // 可以修改" << std::endl;
    std::cout << "rref1 = " << rref1 << std::endl;

    // 绑定到临时对象
    std::string&& rref2 = std::string("Hello");
    std::cout << "\nstring&& rref2 = string(\"Hello\");  // 绑定到临时对象" << std::endl;
    std::cout << "rref2 = \"" << rref2 << "\"" << std::endl;

    // 延长生命周期
    rref2 += " World";
    std::cout << "\nrref2 += \" World\";  // 临时对象生命周期被延长" << std::endl;
    std::cout << "rref2 = \"" << rref2 << "\"" << std::endl;

    std::cout << "\n--- 右值引用的限制 ---" << std::endl << std::endl;

    int x = 10;
    // int&& rref3 = x;  // 错误！不能绑定到左值

    std::cout << "int x = 10;" << std::endl;
    std::cout << "// int&& rref3 = x;  // 错误！右值引用不能直接绑定到左值" << std::endl;

    std::cout << "\n⭐ 关键点：" << std::endl;
    std::cout << "  • 左值引用 &  绑定到左值" << std::endl;
    std::cout << "  • 右值引用 && 绑定到右值" << std::endl;
    std::cout << "  • 这是移动语义的基础！" << std::endl;

    (void)x;  // 避免未使用警告
}

void demonstrateReferenceCollapsing() {
    printSeparator("引用的本质");

    std::cout << "重要概念：引用一旦绑定，自己就变成了左值！" << std::endl << std::endl;

    int&& rref = 42;

    std::cout << "int&& rref = 42;  // rref 绑定到右值 42" << std::endl;
    std::cout << std::endl;

    std::cout << "但是，rref 自己是左值！" << std::endl;
    std::cout << "  • rref 有名字" << std::endl;
    std::cout << "  • 可以取地址: &rref" << std::endl;
    std::cout << "  • rref 持续存在" << std::endl;

    int* p = &rref;  // OK，rref 是左值，可以取地址
    std::cout << "\nint* p = &rref;  // OK，rref 是左值" << std::endl;
    std::cout << "&rref = " << p << std::endl;

    // 另一个右值引用不能绑定到 rref
    // int&& rref2 = rref;  // 错误！rref 是左值

    std::cout << "\n// int&& rref2 = rref;  // 错误！rref 是左值，不能绑定" << std::endl;

    // 但左值引用可以
    int& lref = rref;  // OK
    std::cout << "\nint& lref = rref;  // OK，左值引用绑定到左值" << std::endl;
    std::cout << "lref = " << lref << std::endl;

    std::cout << "\n⚠️  关键理解：" << std::endl;
    std::cout << "  • int&& 是类型，表示\"右值引用类型\"" << std::endl;
    std::cout << "  • 但变量 rref 本身是左值" << std::endl;
    std::cout << "  • 这个区别很重要，是理解移动语义的关键" << std::endl;
}

void demonstratePracticalExamples() {
    printSeparator("实际示例与识别");

    std::cout << "--- 函数返回值 ---" << std::endl << std::endl;

    auto getValue = []() -> int {
        return 42;
    };

    auto getString = []() -> std::string {
        return "Hello";
    };

    std::cout << "int getValue() { return 42; }" << std::endl;
    std::cout << std::endl;

    int x = getValue();  // getValue() 返回右值
    std::cout << "int x = getValue();  // getValue() 返回右值" << std::endl;
    std::cout << "x = " << x << std::endl;

    // const int& ref1 = getValue();  // OK，const 引用延长生命周期
    // int&& rref = getValue();  // OK，右值引用绑定到右值

    std::cout << "\nconst int& ref = getValue();  // OK" << std::endl;
    std::cout << "int&& rref = getValue();       // OK" << std::endl;

    std::cout << "\n--- 表达式 ---" << std::endl << std::endl;

    int a = 10, b = 20;

    std::cout << "int a = 10, b = 20;" << std::endl;
    std::cout << std::endl;

    std::cout << "a           // 左值（变量）" << std::endl;
    std::cout << "a + b       // 右值（表达式结果是临时对象）" << std::endl;
    std::cout << "++a         // 左值（返回变量引用）" << std::endl;
    std::cout << "a++         // 右值（返回旧值的副本）" << std::endl;

    int& ref1 = ++a;  // OK，++a 返回左值
    std::cout << "\nint& ref1 = ++a;  // OK，++a 是左值" << std::endl;

    // int& ref2 = a++;  // 错误！a++ 是右值
    std::cout << "// int& ref2 = a++;  // 错误！a++ 是右值" << std::endl;

    int&& rref = a++;  // OK，a++ 是右值
    std::cout << "\nint&& rref = a++;  // OK，a++ 是右值" << std::endl;

    std::cout << "\n--- 类型转换 ---" << std::endl << std::endl;

    std::cout << "static_cast<int>(3.14)        // 右值" << std::endl;
    std::cout << "static_cast<int&&>(a)         // 右值引用" << std::endl;

    int&& rref2 = static_cast<int>(3.14);
    std::cout << "\nint&& rref2 = static_cast<int>(3.14);  // OK" << std::endl;

    std::cout << "\n--- 容器操作 ---" << std::endl << std::endl;

    std::vector<int> vec{1, 2, 3};

    std::cout << "vector<int> vec{1, 2, 3};" << std::endl;
    std::cout << std::endl;

    std::cout << "vec          // 左值（容器变量）" << std::endl;
    std::cout << "vec[0]       // 左值（返回引用）" << std::endl;
    std::cout << "vector<int>{1, 2, 3}  // 右值（临时对象）" << std::endl;

    int& elem = vec[0];  // OK
    std::cout << "\nint& elem = vec[0];  // OK，vec[0] 返回左值引用" << std::endl;

    (void)elem; (void)ref1; (void)rref; (void)rref2; (void)getString;  // 避免未使用警告
}

void demonstrateWhyRvalueReference() {
    printSeparator("为什么需要右值引用？");

    std::cout << "C++03 的问题：不必要的拷贝" << std::endl << std::endl;

    std::cout << "例子：函数返回大对象" << std::endl;
    std::cout << std::endl;

    std::cout << "vector<int> createVector() {" << std::endl;
    std::cout << "    vector<int> v{1, 2, 3, ...};  // 创建" << std::endl;
    std::cout << "    return v;                     // 返回副本？" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    std::cout << "vector<int> result = createVector();  // 拷贝？" << std::endl;

    std::cout << "\n问题：" << std::endl;
    std::cout << "  • 返回的 v 是临时对象，马上被销毁" << std::endl;
    std::cout << "  • 拷贝临时对象很浪费" << std::endl;
    std::cout << "  • 大对象拷贝开销很大" << std::endl;

    std::cout << "\n解决方案：移动语义！" << std::endl;
    std::cout << "  • 识别临时对象（右值）" << std::endl;
    std::cout << "  • \"偷走\"临时对象的资源，而不是拷贝" << std::endl;
    std::cout << "  • 临时对象反正要被销毁，不如利用它" << std::endl;

    std::cout << "\n右值引用 && 让我们能够：" << std::endl;
    std::cout << "  1. 重载函数，区分左值和右值参数" << std::endl;
    std::cout << "  2. 为右值提供特殊的\"移动\"实现" << std::endl;
    std::cout << "  3. 避免不必要的深拷贝" << std::endl;

    std::cout << "\n示例：" << std::endl;
    std::cout << "class MyClass {" << std::endl;
    std::cout << "    MyClass(const MyClass&);   // 拷贝构造（左值）" << std::endl;
    std::cout << "    MyClass(MyClass&&);        // 移动构造（右值）⭐ 新！" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n当传入右值时，调用移动构造函数，高效！" << std::endl;
}

void demonstrateQuickReference() {
    printSeparator("快速参考");

    std::cout << "┌─────────────────┬────────┬──────────┬─────────┐" << std::endl;
    std::cout << "│   表达式         │ 左/右值│ 能否取址 │ 能否赋值│" << std::endl;
    std::cout << "├─────────────────┼────────┼──────────┼─────────┤" << std::endl;
    std::cout << "│ 变量 x           │ 左值   │   能     │   能    │" << std::endl;
    std::cout << "│ 字面量 42        │ 右值   │  不能    │  不能   │" << std::endl;
    std::cout << "│ ++x              │ 左值   │   能     │   能    │" << std::endl;
    std::cout << "│ x++              │ 右值   │  不能    │  不能   │" << std::endl;
    std::cout << "│ x + y            │ 右值   │  不能    │  不能   │" << std::endl;
    std::cout << "│ func()返回值      │ 右值   │  不能    │  不能   │" << std::endl;
    std::cout << "│ func()返回引用    │ 左值   │   能     │   能    │" << std::endl;
    std::cout << "│ string(\"hi\")     │ 右值   │  不能    │  不能   │" << std::endl;
    std::cout << "│ vec[0]           │ 左值   │   能     │   能    │" << std::endl;
    std::cout << "└─────────────────┴────────┴──────────┴─────────┘" << std::endl;

    std::cout << "\n引用类型：" << std::endl;
    std::cout << "┌──────────────┬──────────┬─────────────────┐" << std::endl;
    std::cout << "│   类型        │ 绑定对象  │     说明        │" << std::endl;
    std::cout << "├──────────────┼──────────┼─────────────────┤" << std::endl;
    std::cout << "│ T&           │  左值    │ 左值引用        │" << std::endl;
    std::cout << "│ const T&     │ 左值+右值│ const 左值引用  │" << std::endl;
    std::cout << "│ T&&          │  右值    │ 右值引用 ⭐     │" << std::endl;
    std::cout << "└──────────────┴──────────┴─────────────────┘" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("理解要点");

    std::cout << "⭐ 核心概念：" << std::endl << std::endl;

    std::cout << "1. 左值 = 有名字、持久、可取地址" << std::endl;
    std::cout << "   右值 = 临时、即将销毁、不可取地址" << std::endl;

    std::cout << "\n2. 左值引用 &  绑定左值" << std::endl;
    std::cout << "   右值引用 && 绑定右值（C++11 新增）" << std::endl;

    std::cout << "\n3. 右值引用变量自己是左值！" << std::endl;
    std::cout << "   int&& rref = 42;  // rref 是左值" << std::endl;

    std::cout << "\n4. 右值引用的目的：" << std::endl;
    std::cout << "   • 识别临时对象" << std::endl;
    std::cout << "   • 实现移动语义" << std::endl;
    std::cout << "   • 避免不必要拷贝" << std::endl;

    std::cout << "\n5. 常见误区：" << std::endl;
    std::cout << "   ❌ 右值引用就是指针 → 不是，它是引用" << std::endl;
    std::cout << "   ❌ 右值引用变量是右值 → 不是，它是左值" << std::endl;
    std::cout << "   ❌ 只有字面量是右值 → 不是，临时对象也是" << std::endl;

    std::cout << "\n\n⭐ 下一步：" << std::endl;
    std::cout << "  理解了左值/右值，就可以学习移动语义了！" << std::endl;
    std::cout << "  移动语义是 C++11 最重要的特性之一" << std::endl;
}

int main() {
    std::cout << "=== C++11: 左值和右值基础 ===" << std::endl;

    demonstrateBasicConcepts();
    demonstrateLvalueReference();
    demonstrateRvalueReference();
    demonstrateReferenceCollapsing();
    demonstratePracticalExamples();
    demonstrateWhyRvalueReference();
    demonstrateQuickReference();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 左值：有名字、可取地址、持久存在" << std::endl;
    std::cout << "2. 右值：临时对象、字面量、即将被销毁" << std::endl;
    std::cout << "3. 左值引用 T& 绑定左值" << std::endl;
    std::cout << "4. 右值引用 T&& 绑定右值（C++11 新增）" << std::endl;
    std::cout << "5. 右值引用变量自己是左值" << std::endl;
    std::cout << "6. 右值引用是移动语义的基础" << std::endl;

    return 0;
}
