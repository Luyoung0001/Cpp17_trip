/**
 * 示例: cpp14_var_template_2.cpp
 * 主题: 类型特征简化 (_v 后缀)
 *
 * 知识点:
 * - 变量模板简化类型特征
 * - _v 后缀约定
 * - 标准库类型特征
 * - 自定义类型特征
 * - SFINAE 应用
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_var_template_2
 */

#include <iostream>
#include <type_traits>
#include <string>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// ============ 类型特征变量模板 ============

// C++14 风格的类型特征变量模板
template<typename T>
constexpr bool is_integral_v = std::is_integral<T>::value;

template<typename T>
constexpr bool is_floating_point_v = std::is_floating_point<T>::value;

template<typename T>
constexpr bool is_arithmetic_v = std::is_arithmetic<T>::value;

template<typename T>
constexpr bool is_pointer_v = std::is_pointer<T>::value;

template<typename T>
constexpr bool is_reference_v = std::is_reference<T>::value;

template<typename T>
constexpr bool is_const_v = std::is_const<T>::value;

template<typename T>
constexpr bool is_array_v = std::is_array<T>::value;

template<typename T>
constexpr bool is_class_v = std::is_class<T>::value;

template<typename T>
constexpr bool is_enum_v = std::is_enum<T>::value;

template<typename T>
constexpr bool is_void_v = std::is_void<T>::value;

void demonstrateBasicConcept() {
    printSeparator("类型特征简化基础");

    std::cout << "传统写法 (C++11):" << std::endl;
    std::cout << "std::is_integral<T>::value" << std::endl;
    std::cout << std::endl;

    std::cout << "变量模板写法 (C++14):" << std::endl;
    std::cout << "is_integral_v<T>" << std::endl;
    std::cout << std::endl;

    std::cout << "定义:" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "constexpr bool is_integral_v = std::is_integral<T>::value;" << std::endl;
}

void demonstrateComparison() {
    printSeparator("传统写法 vs 变量模板");

    std::cout << "--- 判断 int 是否为整数类型 ---" << std::endl << std::endl;

    // C++11 风格
    bool result1 = std::is_integral<int>::value;
    std::cout << "C++11: std::is_integral<int>::value = " << result1 << std::endl;

    // C++14 风格
    bool result2 = is_integral_v<int>;
    std::cout << "C++14: is_integral_v<int> = " << result2 << std::endl;

    std::cout << "\n--- 复杂条件判断 ---" << std::endl << std::endl;

    std::cout << "C++11 风格:" << std::endl;
    std::cout << "std::is_integral<T>::value && std::is_signed<T>::value" << std::endl;

    std::cout << "\nC++14 风格:" << std::endl;
    std::cout << "is_integral_v<T> && is_signed_v<T>" << std::endl;

    std::cout << "\n变量模板更简洁易读" << std::endl;
}

// ============ 类型关系特征 ============

template<typename T, typename U>
constexpr bool is_same_v = std::is_same<T, U>::value;

template<typename Base, typename Derived>
constexpr bool is_base_of_v = std::is_base_of<Base, Derived>::value;

template<typename From, typename To>
constexpr bool is_convertible_v = std::is_convertible<From, To>::value;

class Base {};
class Derived : public Base {};
class Unrelated {};

void demonstrateTypeRelations() {
    printSeparator("类型关系特征");

    std::cout << "--- is_same_v ---" << std::endl << std::endl;

    std::cout << "is_same_v<int, int> = " << is_same_v<int, int> << std::endl;
    std::cout << "is_same_v<int, long> = " << is_same_v<int, long> << std::endl;
    std::cout << "is_same_v<int, const int> = " << is_same_v<int, const int> << std::endl;

    std::cout << "\n--- is_base_of_v ---" << std::endl << std::endl;

    std::cout << "is_base_of_v<Base, Derived> = " << is_base_of_v<Base, Derived> << std::endl;
    std::cout << "is_base_of_v<Derived, Base> = " << is_base_of_v<Derived, Base> << std::endl;
    std::cout << "is_base_of_v<Base, Unrelated> = " << is_base_of_v<Base, Unrelated> << std::endl;

    std::cout << "\n--- is_convertible_v ---" << std::endl << std::endl;

    std::cout << "is_convertible_v<int, double> = " << is_convertible_v<int, double> << std::endl;
    std::cout << "is_convertible_v<double, int> = " << is_convertible_v<double, int> << std::endl;
    std::cout << "is_convertible_v<Derived*, Base*> = " << is_convertible_v<Derived*, Base*> << std::endl;
}

// ============ 属性查询特征 ============

template<typename T>
constexpr bool is_signed_v = std::is_signed<T>::value;

template<typename T>
constexpr bool is_unsigned_v = std::is_unsigned<T>::value;

template<typename T>
constexpr bool is_trivial_v = std::is_trivial<T>::value;

template<typename T>
constexpr bool is_standard_layout_v = std::is_standard_layout<T>::value;

template<typename T>
constexpr bool is_pod_v = std::is_pod<T>::value;

template<typename T>
constexpr bool is_empty_v = std::is_empty<T>::value;

template<typename T>
constexpr bool is_polymorphic_v = std::is_polymorphic<T>::value;

template<typename T>
constexpr bool is_abstract_v = std::is_abstract<T>::value;

class EmptyClass {};
class NonEmptyClass { int x; };
class PolymorphicClass { virtual void foo() {} };
class AbstractClass { virtual void foo() = 0; };

void demonstratePropertyTraits() {
    printSeparator("属性查询特征");

    std::cout << "--- 符号特征 ---" << std::endl << std::endl;

    std::cout << "is_signed_v<int> = " << is_signed_v<int> << std::endl;
    std::cout << "is_signed_v<unsigned int> = " << is_signed_v<unsigned int> << std::endl;
    std::cout << "is_unsigned_v<unsigned int> = " << is_unsigned_v<unsigned int> << std::endl;

    std::cout << "\n--- 类特征 ---" << std::endl << std::endl;

    std::cout << "is_empty_v<EmptyClass> = " << is_empty_v<EmptyClass> << std::endl;
    std::cout << "is_empty_v<NonEmptyClass> = " << is_empty_v<NonEmptyClass> << std::endl;
    std::cout << "is_polymorphic_v<PolymorphicClass> = " << is_polymorphic_v<PolymorphicClass> << std::endl;
    std::cout << "is_abstract_v<AbstractClass> = " << is_abstract_v<AbstractClass> << std::endl;

    std::cout << "\n--- POD 特征 ---" << std::endl << std::endl;

    std::cout << "is_trivial_v<int> = " << is_trivial_v<int> << std::endl;
    std::cout << "is_standard_layout_v<int> = " << is_standard_layout_v<int> << std::endl;
    std::cout << "is_pod_v<int> = " << is_pod_v<int> << std::endl;
}

// ============ 构造/析构特征 ============

template<typename T>
constexpr bool is_default_constructible_v = std::is_default_constructible<T>::value;

template<typename T>
constexpr bool is_copy_constructible_v = std::is_copy_constructible<T>::value;

template<typename T>
constexpr bool is_move_constructible_v = std::is_move_constructible<T>::value;

template<typename T>
constexpr bool is_destructible_v = std::is_destructible<T>::value;

template<typename T>
constexpr bool is_nothrow_default_constructible_v = std::is_nothrow_default_constructible<T>::value;

template<typename T>
constexpr bool is_nothrow_copy_constructible_v = std::is_nothrow_copy_constructible<T>::value;

template<typename T>
constexpr bool is_nothrow_move_constructible_v = std::is_nothrow_move_constructible<T>::value;

class DefaultOnly {
public:
    DefaultOnly() = default;
    DefaultOnly(const DefaultOnly&) = delete;
};

class NonDefaultConstructible {
public:
    NonDefaultConstructible(int) {}
};

void demonstrateConstructionTraits() {
    printSeparator("构造/析构特征");

    std::cout << "--- 基本构造特征 ---" << std::endl << std::endl;

    std::cout << "is_default_constructible_v<int> = " << is_default_constructible_v<int> << std::endl;
    std::cout << "is_copy_constructible_v<int> = " << is_copy_constructible_v<int> << std::endl;
    std::cout << "is_move_constructible_v<int> = " << is_move_constructible_v<int> << std::endl;

    std::cout << "\n--- 自定义类型 ---" << std::endl << std::endl;

    std::cout << "is_default_constructible_v<DefaultOnly> = "
              << is_default_constructible_v<DefaultOnly> << std::endl;
    std::cout << "is_copy_constructible_v<DefaultOnly> = "
              << is_copy_constructible_v<DefaultOnly> << std::endl;

    std::cout << "\nis_default_constructible_v<NonDefaultConstructible> = "
              << is_default_constructible_v<NonDefaultConstructible> << std::endl;

    std::cout << "\n--- noexcept 特征 ---" << std::endl << std::endl;

    std::cout << "is_nothrow_default_constructible_v<int> = "
              << is_nothrow_default_constructible_v<int> << std::endl;
    std::cout << "is_nothrow_move_constructible_v<std::string> = "
              << is_nothrow_move_constructible_v<std::string> << std::endl;
}

// ============ 自定义类型特征 ============

// 检测是否有 size() 方法
template<typename T, typename = void>
struct has_size : std::false_type {};

template<typename T>
struct has_size<T, decltype(std::declval<T>().size(), void())> : std::true_type {};

template<typename T>
constexpr bool has_size_v = has_size<T>::value;

// 检测是否可迭代
template<typename T, typename = void>
struct is_iterable : std::false_type {};

template<typename T>
struct is_iterable<T, decltype(std::begin(std::declval<T>()), std::end(std::declval<T>()), void())>
    : std::true_type {};

template<typename T>
constexpr bool is_iterable_v = is_iterable<T>::value;

// 检测是否有 push_back
template<typename T, typename = void>
struct has_push_back : std::false_type {};

template<typename T>
struct has_push_back<T, decltype(std::declval<T>().push_back(std::declval<typename T::value_type>()), void())>
    : std::true_type {};

template<typename T>
constexpr bool has_push_back_v = has_push_back<T>::value;

void demonstrateCustomTraits() {
    printSeparator("自定义类型特征");

    std::cout << "--- has_size_v ---" << std::endl << std::endl;

    std::cout << "has_size_v<std::vector<int>> = " << has_size_v<std::vector<int>> << std::endl;
    std::cout << "has_size_v<std::string> = " << has_size_v<std::string> << std::endl;
    std::cout << "has_size_v<int> = " << has_size_v<int> << std::endl;

    std::cout << "\n--- is_iterable_v ---" << std::endl << std::endl;

    std::cout << "is_iterable_v<std::vector<int>> = " << is_iterable_v<std::vector<int>> << std::endl;
    std::cout << "is_iterable_v<int[5]> = " << is_iterable_v<int[5]> << std::endl;
    std::cout << "is_iterable_v<int> = " << is_iterable_v<int> << std::endl;

    std::cout << "\n--- has_push_back_v ---" << std::endl << std::endl;

    std::cout << "has_push_back_v<std::vector<int>> = " << has_push_back_v<std::vector<int>> << std::endl;
    std::cout << "has_push_back_v<std::string> = " << has_push_back_v<std::string> << std::endl;
}

// ============ SFINAE 应用 ============

// 使用 enable_if_v 简化 SFINAE
template<bool B, typename T = void>
using enable_if_t = typename std::enable_if<B, T>::type;

// 只接受整数类型
template<typename T>
enable_if_t<is_integral_v<T>, T> double_value(T value) {
    std::cout << "整数版本: ";
    return value * 2;
}

// 只接受浮点类型
template<typename T>
enable_if_t<is_floating_point_v<T>, T> double_value(T value) {
    std::cout << "浮点版本: ";
    return value * 2.0;
}

// 只接受容器类型
template<typename Container>
enable_if_t<has_size_v<Container>, typename Container::size_type>
get_size(const Container& c) {
    return c.size();
}

void demonstrateSFINAE() {
    printSeparator("SFINAE 应用");

    std::cout << "--- enable_if 与变量模板 ---" << std::endl << std::endl;

    std::cout << "double_value(5) = ";
    std::cout << double_value(5) << std::endl;

    std::cout << "double_value(3.14) = ";
    std::cout << double_value(3.14) << std::endl;

    std::cout << "\n--- 容器约束 ---" << std::endl << std::endl;

    std::vector<int> vec = {1, 2, 3, 4, 5};
    std::cout << "get_size(vector) = " << get_size(vec) << std::endl;

    std::string str = "Hello";
    std::cout << "get_size(string) = " << get_size(str) << std::endl;

    std::cout << "\n变量模板简化 SFINAE 条件" << std::endl;
}

// ============ 实际应用 ============

// 类型安全的打印函数
template<typename T>
void safe_print(const T& value) {
    if constexpr (is_arithmetic_v<T>) {
        std::cout << "数值: " << value << std::endl;
    } else if constexpr (is_pointer_v<T>) {
        std::cout << "指针: " << static_cast<const void*>(value) << std::endl;
    } else if constexpr (has_size_v<T>) {
        std::cout << "容器 (大小=" << value.size() << ")" << std::endl;
    } else {
        std::cout << "未知类型" << std::endl;
    }
}

// 注意: if constexpr 是 C++17 特性，这里仅作演示
// C++14 中需要使用 tag dispatch 或其他技术

void demonstratePracticalUse() {
    printSeparator("实际应用");

    std::cout << "类型特征变量模板在以下场景有用:" << std::endl << std::endl;

    std::cout << "1. 简化模板约束条件" << std::endl;
    std::cout << "   enable_if<is_integral_v<T>>" << std::endl;

    std::cout << "\n2. static_assert 断言" << std::endl;
    std::cout << "   static_assert(is_copy_constructible_v<T>, \"...\");" << std::endl;

    std::cout << "\n3. 条件编译 (C++17 if constexpr)" << std::endl;
    std::cout << "   if constexpr (is_arithmetic_v<T>) { ... }" << std::endl;

    std::cout << "\n4. 类型安全接口" << std::endl;
    std::cout << "   使用类型特征约束函数参数" << std::endl;

    // 演示 static_assert
    static_assert(is_integral_v<int>, "int must be integral");
    static_assert(is_floating_point_v<double>, "double must be floating point");

    std::cout << "\nstatic_assert 验证通过！" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 使用 _v 后缀变量模板" << std::endl;
    std::cout << "   is_integral_v<T> 代替 is_integral<T>::value" << std::endl;

    std::cout << "\n2. C++17 标准库已提供 _v 后缀" << std::endl;
    std::cout << "   std::is_integral_v<T>" << std::endl;

    std::cout << "\n3. 自定义特征也使用 _v 约定" << std::endl;
    std::cout << "   has_size_v, is_iterable_v" << std::endl;

    std::cout << "\n4. 配合 static_assert 使用" << std::endl;
    std::cout << "   编译期类型检查" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. C++14 标准库没有 _v 版本" << std::endl;
    std::cout << "   需要自己定义或等 C++17" << std::endl;

    std::cout << "\n2. 确保特征正确实现" << std::endl;
    std::cout << "   错误的特征会导致编译或运行时问题" << std::endl;

    std::cout << "\n类型特征变量模板：简洁的类型查询！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 类型特征简化 (_v 后缀) ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateComparison();
    demonstrateTypeRelations();
    demonstratePropertyTraits();
    demonstrateConstructionTraits();
    demonstrateCustomTraits();
    demonstrateSFINAE();
    demonstratePracticalUse();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 变量模板简化类型特征访问" << std::endl;
    std::cout << "2. _v 后缀是约定俗成" << std::endl;
    std::cout << "3. 减少 ::value 样板代码" << std::endl;
    std::cout << "4. 可自定义类型特征" << std::endl;
    std::cout << "5. 配合 SFINAE 使用" << std::endl;
    std::cout << "6. static_assert 类型检查" << std::endl;
    std::cout << "7. C++17 标准库提供 _v 版本" << std::endl;
    std::cout << "\n_v 后缀：类型特征的现代写法！" << std::endl;

    return 0;
}
