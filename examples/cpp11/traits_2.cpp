/**
 * 示例: cpp11_traits_2.cpp
 * 主题: 类型特征 - 类型转换
 *
 * 知识点:
 * - remove_const, remove_volatile
 * - remove_reference
 * - remove_pointer
 * - add_const, add_volatile
 * - add_pointer, add_lvalue_reference
 * - decay
 * - common_type
 * - 实际应用
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_traits_2
 */

#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("类型转换特征基础");

    std::cout << "类型转换特征:" << std::endl;
    std::cout << "• 在编译期转换类型" << std::endl;
    std::cout << "• remove_* 移除修饰符" << std::endl;
    std::cout << "• add_* 添加修饰符" << std::endl;
    std::cout << "• decay 模拟传值退化" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "// 获取转换后的类型" << std::endl;
    std::cout << "std::remove_const<const int>::type  // int" << std::endl;
    std::cout << "std::add_pointer<int>::type         // int*" << std::endl;

    std::cout << "\n// C++14 简化 (本例用 C++11)" << std::endl;
    std::cout << "// std::remove_const_t<const int>  // C++14" << std::endl;

    std::cout << "\n使用 ::type 获取转换后的类型" << std::endl;
}

// ============ remove_const ============

template<typename T>
void showRemoveConst() {
    using Removed = typename std::remove_const<T>::type;
    std::cout << "  原类型是 const: " << std::boolalpha
              << std::is_const<T>::value << std::endl;
    std::cout << "  移除后是 const: "
              << std::is_const<Removed>::value << std::endl;
}

void demonstrateRemoveConst() {
    printSeparator("remove_const");

    std::cout << "移除顶层 const" << std::endl << std::endl;

    std::cout << "--- const int ---" << std::endl;
    showRemoveConst<const int>();

    std::cout << "\n--- int (无 const) ---" << std::endl;
    showRemoveConst<int>();

    std::cout << "\n--- const int* (指针指向 const) ---" << std::endl;
    showRemoveConst<const int*>();
    std::cout << "  注意: 只移除顶层 const，不影响指向的类型" << std::endl;

    std::cout << "\n--- int* const (const 指针) ---" << std::endl;
    showRemoveConst<int* const>();

    std::cout << "\nremove_const 只移除顶层 const" << std::endl;
}

// ============ remove_volatile ============

template<typename T>
void showRemoveVolatile() {
    using Removed = typename std::remove_volatile<T>::type;
    std::cout << "  原类型是 volatile: " << std::boolalpha
              << std::is_volatile<T>::value << std::endl;
    std::cout << "  移除后是 volatile: "
              << std::is_volatile<Removed>::value << std::endl;
}

void demonstrateRemoveVolatile() {
    printSeparator("remove_volatile");

    std::cout << "移除顶层 volatile" << std::endl << std::endl;

    std::cout << "--- volatile int ---" << std::endl;
    showRemoveVolatile<volatile int>();

    std::cout << "\n--- const volatile int ---" << std::endl;
    showRemoveVolatile<const volatile int>();
    std::cout << "  注意: remove_volatile 只移除 volatile，保留 const" << std::endl;

    std::cout << "\nremove_cv 同时移除 const 和 volatile" << std::endl;
}

// ============ remove_cv ============

template<typename T>
void showRemoveCV() {
    using Removed = typename std::remove_cv<T>::type;
    std::cout << "  原类型: is_const=" << std::boolalpha
              << std::is_const<T>::value
              << ", is_volatile=" << std::is_volatile<T>::value << std::endl;
    std::cout << "  移除后: is_const="
              << std::is_const<Removed>::value
              << ", is_volatile=" << std::is_volatile<Removed>::value << std::endl;
}

void demonstrateRemoveCV() {
    printSeparator("remove_cv");

    std::cout << "同时移除 const 和 volatile" << std::endl << std::endl;

    std::cout << "--- const volatile int ---" << std::endl;
    showRemoveCV<const volatile int>();

    std::cout << "\n--- const int ---" << std::endl;
    showRemoveCV<const int>();

    std::cout << "\nremove_cv = remove_const + remove_volatile" << std::endl;
}

// ============ remove_reference ============

template<typename T>
void showRemoveReference() {
    using Removed = typename std::remove_reference<T>::type;
    std::cout << "  原类型是引用: " << std::boolalpha
              << std::is_reference<T>::value << std::endl;
    std::cout << "  移除后是引用: "
              << std::is_reference<Removed>::value << std::endl;
}

void demonstrateRemoveReference() {
    printSeparator("remove_reference");

    std::cout << "移除左值和右值引用" << std::endl << std::endl;

    std::cout << "--- int& (左值引用) ---" << std::endl;
    showRemoveReference<int&>();

    std::cout << "\n--- int&& (右值引用) ---" << std::endl;
    showRemoveReference<int&&>();

    std::cout << "\n--- const int& ---" << std::endl;
    showRemoveReference<const int&>();
    std::cout << "  注意: const 保留" << std::endl;

    std::cout << "\n--- int (非引用) ---" << std::endl;
    showRemoveReference<int>();

    std::cout << "\nremove_reference 用于完美转发实现" << std::endl;
}

// ============ remove_pointer ============

template<typename T>
void showRemovePointer() {
    using Removed = typename std::remove_pointer<T>::type;
    std::cout << "  原类型是指针: " << std::boolalpha
              << std::is_pointer<T>::value << std::endl;
    std::cout << "  移除后是指针: "
              << std::is_pointer<Removed>::value << std::endl;
}

void demonstrateRemovePointer() {
    printSeparator("remove_pointer");

    std::cout << "移除一层指针" << std::endl << std::endl;

    std::cout << "--- int* ---" << std::endl;
    showRemovePointer<int*>();

    std::cout << "\n--- int** (多层指针) ---" << std::endl;
    showRemovePointer<int**>();
    std::cout << "  只移除一层" << std::endl;

    std::cout << "\n--- const int* ---" << std::endl;
    showRemovePointer<const int*>();

    std::cout << "\n--- int& (引用，非指针) ---" << std::endl;
    showRemovePointer<int&>();

    std::cout << "\nremove_pointer 只移除一层指针" << std::endl;
}

// ============ add_const, add_volatile, add_cv ============

template<typename T>
void showAddConst() {
    using Added = typename std::add_const<T>::type;
    std::cout << "  原类型是 const: " << std::boolalpha
              << std::is_const<T>::value << std::endl;
    std::cout << "  添加后是 const: "
              << std::is_const<Added>::value << std::endl;
}

void demonstrateAddConst() {
    printSeparator("add_const, add_volatile, add_cv");

    std::cout << "添加 const/volatile 修饰" << std::endl << std::endl;

    std::cout << "--- add_const<int> ---" << std::endl;
    showAddConst<int>();

    std::cout << "\n--- add_const<const int> (已有 const) ---" << std::endl;
    showAddConst<const int>();

    std::cout << "\n--- add_const<int&> (引用类型) ---" << std::endl;
    showAddConst<int&>();
    std::cout << "  引用不能是 const" << std::endl;

    std::cout << "\n其他:" << std::endl;
    std::cout << "• add_volatile 添加 volatile" << std::endl;
    std::cout << "• add_cv 同时添加 const 和 volatile" << std::endl;
}

// ============ add_pointer ============

template<typename T>
void showAddPointer() {
    using Added = typename std::add_pointer<T>::type;
    std::cout << "  原类型是指针: " << std::boolalpha
              << std::is_pointer<T>::value << std::endl;
    std::cout << "  添加后是指针: "
              << std::is_pointer<Added>::value << std::endl;
}

void demonstrateAddPointer() {
    printSeparator("add_pointer");

    std::cout << "添加一层指针" << std::endl << std::endl;

    std::cout << "--- add_pointer<int> → int* ---" << std::endl;
    showAddPointer<int>();

    std::cout << "\n--- add_pointer<int*> → int** ---" << std::endl;
    showAddPointer<int*>();

    std::cout << "\n--- add_pointer<int&> → int* ---" << std::endl;
    showAddPointer<int&>();
    std::cout << "  先移除引用，再添加指针" << std::endl;

    std::cout << "\nadd_pointer 对引用先移除引用再加指针" << std::endl;
}

// ============ add_lvalue_reference, add_rvalue_reference ============

template<typename T>
void showAddReference() {
    using LRef = typename std::add_lvalue_reference<T>::type;
    using RRef = typename std::add_rvalue_reference<T>::type;

    std::cout << "  add_lvalue_reference: is_lvalue_ref="
              << std::boolalpha << std::is_lvalue_reference<LRef>::value << std::endl;
    std::cout << "  add_rvalue_reference: is_rvalue_ref="
              << std::is_rvalue_reference<RRef>::value << std::endl;
}

void demonstrateAddReference() {
    printSeparator("add_lvalue_reference, add_rvalue_reference");

    std::cout << "添加引用" << std::endl << std::endl;

    std::cout << "--- int ---" << std::endl;
    showAddReference<int>();

    std::cout << "\n--- int& (已是左值引用) ---" << std::endl;
    showAddReference<int&>();
    std::cout << "  引用折叠: T& + & = T&" << std::endl;

    std::cout << "\n--- int&& (右值引用) ---" << std::endl;
    showAddReference<int&&>();
    std::cout << "  引用折叠: T&& + & = T&" << std::endl;

    std::cout << "\n--- void ---" << std::endl;
    showAddReference<void>();
    std::cout << "  void 不能有引用" << std::endl;

    std::cout << "\nadd_*_reference 遵循引用折叠规则" << std::endl;
}

// ============ decay ============

template<typename T>
void showDecay() {
    using Decayed = typename std::decay<T>::type;

    std::cout << "  原类型特性:" << std::endl;
    std::cout << "    is_array: " << std::boolalpha
              << std::is_array<T>::value << std::endl;
    std::cout << "    is_function: " << std::is_function<T>::value << std::endl;
    std::cout << "    is_reference: " << std::is_reference<T>::value << std::endl;
    std::cout << "    is_const: " << std::is_const<T>::value << std::endl;

    std::cout << "  decay 后:" << std::endl;
    std::cout << "    is_pointer: " << std::is_pointer<Decayed>::value << std::endl;
    std::cout << "    is_const: " << std::is_const<Decayed>::value << std::endl;
}

void demonstrateDecay() {
    printSeparator("decay");

    std::cout << "模拟按值传递时的类型退化" << std::endl << std::endl;

    std::cout << "decay 执行以下转换:" << std::endl;
    std::cout << "1. 移除引用" << std::endl;
    std::cout << "2. 数组退化为指针" << std::endl;
    std::cout << "3. 函数退化为函数指针" << std::endl;
    std::cout << "4. 移除顶层 const/volatile" << std::endl;

    std::cout << "\n--- const int& ---" << std::endl;
    showDecay<const int&>();

    std::cout << "\n--- int[5] (数组) ---" << std::endl;
    showDecay<int[5]>();

    std::cout << "\n--- int(int) (函数类型) ---" << std::endl;
    showDecay<int(int)>();

    std::cout << "\ndecay 模拟函数参数传递的类型转换" << std::endl;
}

// ============ common_type ============

void demonstrateCommonType() {
    printSeparator("common_type");

    std::cout << "确定多个类型的公共类型" << std::endl << std::endl;

    std::cout << "--- common_type<int, long> ---" << std::endl;
    using Common1 = std::common_type<int, long>::type;
    std::cout << "  结果是 long: " << std::boolalpha
              << std::is_same<Common1, long>::value << std::endl;

    std::cout << "\n--- common_type<int, double> ---" << std::endl;
    using Common2 = std::common_type<int, double>::type;
    std::cout << "  结果是 double: "
              << std::is_same<Common2, double>::value << std::endl;

    std::cout << "\n--- common_type<int, int, long> ---" << std::endl;
    using Common3 = std::common_type<int, int, long>::type;
    std::cout << "  结果是 long: "
              << std::is_same<Common3, long>::value << std::endl;

    std::cout << "\ncommon_type 用于模板中确定返回类型" << std::endl;
}

// ============ 实际应用：完美转发辅助 ============

template<typename T>
void processImpl(T&& arg) {
    using DecayedT = typename std::decay<T>::type;

    std::cout << "  decay 后类型:" << std::endl;
    std::cout << "    is_integral: " << std::boolalpha
              << std::is_integral<DecayedT>::value << std::endl;
    std::cout << "    is_pointer: "
              << std::is_pointer<DecayedT>::value << std::endl;
}

void demonstratePracticalForwarding() {
    printSeparator("实际应用：完美转发");

    std::cout << "使用 decay 处理转发参数" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void process(T&& arg) {" << std::endl;
    std::cout << "    using DecayedT = typename std::decay<T>::type;" << std::endl;
    std::cout << "    // 使用 DecayedT 进行类型判断" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 传入 int ---" << std::endl;
    int x = 42;
    processImpl(x);

    std::cout << "\n--- 传入数组 ---" << std::endl;
    int arr[5] = {};
    processImpl(arr);

    std::cout << "\ndecay 让类型判断更可靠" << std::endl;
}

// ============ 实际应用：类型安全工厂 ============

template<typename T>
typename std::add_pointer<T>::type
createOnHeap() {
    return new typename std::remove_cv<T>::type();
}

void demonstrateFactory() {
    printSeparator("实际应用：工厂函数");

    std::cout << "使用类型转换特征实现工厂" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "typename std::add_pointer<T>::type" << std::endl;
    std::cout << "createOnHeap() {" << std::endl;
    std::cout << "    return new typename std::remove_cv<T>::type();" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    int* p1 = createOnHeap<int>();
    std::cout << "createOnHeap<int>(): " << p1 << std::endl;
    delete p1;

    // 即使传入 const int，也能创建非 const 对象
    int* p2 = createOnHeap<const int>();
    std::cout << "createOnHeap<const int>(): " << p2 << std::endl;
    delete p2;

    std::cout << "\nremove_cv 移除 const 以允许创建对象" << std::endl;
}

// ============ conditional ============

template<bool Cond, typename T, typename F>
void showConditional() {
    using Result = typename std::conditional<Cond, T, F>::type;
    std::cout << "  条件: " << std::boolalpha << Cond << std::endl;
    std::cout << "  选择第一个类型: " << std::is_same<Result, T>::value << std::endl;
}

void demonstrateConditional() {
    printSeparator("conditional");

    std::cout << "编译期条件类型选择" << std::endl << std::endl;

    std::cout << "std::conditional<Cond, TrueType, FalseType>::type" << std::endl;

    std::cout << "\n--- conditional<true, int, double> ---" << std::endl;
    showConditional<true, int, double>();

    std::cout << "\n--- conditional<false, int, double> ---" << std::endl;
    showConditional<false, int, double>();

    std::cout << "\n--- 实际应用 ---" << std::endl << std::endl;

    std::cout << "// 根据平台选择整数类型" << std::endl;
    std::cout << "using IntType = std::conditional<" << std::endl;
    std::cout << "    sizeof(void*) == 8," << std::endl;
    std::cout << "    long long," << std::endl;
    std::cout << "    int" << std::endl;
    std::cout << ">::type;" << std::endl;

    std::cout << "\nconditional 用于编译期类型选择" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 完美转发前用 decay" << std::endl;
    std::cout << "   using T = typename std::decay<Arg>::type;" << std::endl;

    std::cout << "\n2. 组合使用转换" << std::endl;
    std::cout << "   remove_cv<remove_reference<T>>" << std::endl;

    std::cout << "\n3. 用 conditional 代替 #ifdef" << std::endl;
    std::cout << "   类型安全的条件编译" << std::endl;

    std::cout << "\n4. 用 common_type 确定返回类型" << std::endl;
    std::cout << "   template 函数的返回类型推导" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. ::type 是嵌套类型" << std::endl;
    std::cout << "   需要 typename" << std::endl;

    std::cout << "\n2. C++14 提供 _t 别名" << std::endl;
    std::cout << "   std::remove_const_t<T>  // C++14" << std::endl;

    std::cout << "\n3. 转换顺序重要" << std::endl;
    std::cout << "   remove_reference 通常先于 remove_cv" << std::endl;

    std::cout << "\n4. 引用不能是 const" << std::endl;
    std::cout << "   add_const<int&>::type 仍是 int&" << std::endl;

    std::cout << "\n5. void 不能有引用" << std::endl;
    std::cout << "   add_lvalue_reference<void>::type 是 void" << std::endl;

    std::cout << "\n\n💡 常用组合:" << std::endl;
    std::cout << "  • decay: 模拟按值传递" << std::endl;
    std::cout << "  • remove_cvref (C++20): remove_cv + remove_reference" << std::endl;
    std::cout << "  • conditional: 类型级 if-else" << std::endl;

    std::cout << "\n类型转换特征：模板元编程的瑞士军刀！" << std::endl;
}

void demonstrateSummary() {
    printSeparator("类型转换总结");

    std::cout << "┌────────────────────────┬─────────────────────────┐" << std::endl;
    std::cout << "│    转换特征            │   功能                  │" << std::endl;
    std::cout << "├────────────────────────┼─────────────────────────┤" << std::endl;
    std::cout << "│ remove_const           │ 移除 const              │" << std::endl;
    std::cout << "│ remove_volatile        │ 移除 volatile           │" << std::endl;
    std::cout << "│ remove_cv              │ 移除 const 和 volatile  │" << std::endl;
    std::cout << "│ remove_reference       │ 移除引用                │" << std::endl;
    std::cout << "│ remove_pointer         │ 移除指针                │" << std::endl;
    std::cout << "│ add_const              │ 添加 const              │" << std::endl;
    std::cout << "│ add_pointer            │ 添加指针                │" << std::endl;
    std::cout << "│ add_lvalue_reference   │ 添加左值引用            │" << std::endl;
    std::cout << "│ decay                  │ 模拟传值退化            │" << std::endl;
    std::cout << "│ conditional            │ 条件类型选择            │" << std::endl;
    std::cout << "│ common_type            │ 公共类型                │" << std::endl;
    std::cout << "└────────────────────────┴─────────────────────────┘" << std::endl;

    std::cout << "\n推荐: 使用 decay 处理转发参数" << std::endl;
}

int main() {
    std::cout << "=== C++11: 类型特征 - 类型转换 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateRemoveConst();
    demonstrateRemoveVolatile();
    demonstrateRemoveCV();
    demonstrateRemoveReference();
    demonstrateRemovePointer();
    demonstrateAddConst();
    demonstrateAddPointer();
    demonstrateAddReference();
    demonstrateDecay();
    demonstrateCommonType();
    demonstrateConditional();
    demonstratePracticalForwarding();
    demonstrateFactory();
    demonstrateSummary();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. remove_* 移除类型修饰符" << std::endl;
    std::cout << "2. add_* 添加类型修饰符" << std::endl;
    std::cout << "3. decay 模拟按值传递的退化" << std::endl;
    std::cout << "4. conditional 编译期条件选择" << std::endl;
    std::cout << "5. common_type 确定公共类型" << std::endl;
    std::cout << "6. 使用 ::type 获取结果类型" << std::endl;
    std::cout << "7. 注意转换顺序（引用优先于cv）" << std::endl;
    std::cout << "8. C++14 提供 _t 别名简化语法" << std::endl;
    std::cout << "\n类型转换特征：灵活操控类型！" << std::endl;

    return 0;
}
