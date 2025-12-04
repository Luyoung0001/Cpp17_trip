/**
 * 示例: cpp11_traits_3.cpp
 * 主题: 类型特征 - 复合类型检测与类型关系
 *
 * 知识点:
 * - is_same 类型相同检测
 * - is_base_of 继承关系
 * - is_convertible 可转换性
 * - is_constructible 可构造性
 * - is_assignable 可赋值性
 * - is_trivially_* 平凡性检测
 * - is_standard_layout 标准布局
 * - 实际应用
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_traits_3
 */

#include <iostream>
#include <string>
#include <type_traits>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("复合类型特征基础");

    std::cout << "复合类型特征:" << std::endl;
    std::cout << "• 检测类型之间的关系" << std::endl;
    std::cout << "• 判断可构造性、可赋值性" << std::endl;
    std::cout << "• 检测特殊属性（平凡、标准布局）" << std::endl;
    std::cout << "• 用于模板约束和优化" << std::endl;

    std::cout << "\n--- 主要类别 ---" << std::endl << std::endl;

    std::cout << "1. 类型关系: is_same, is_base_of, is_convertible" << std::endl;
    std::cout << "2. 构造性: is_constructible, is_copy_constructible" << std::endl;
    std::cout << "3. 赋值性: is_assignable, is_copy_assignable" << std::endl;
    std::cout << "4. 特殊属性: is_trivial, is_standard_layout" << std::endl;
}

// ============ is_same ============

template<typename T, typename U>
void checkSame() {
    std::cout << "  is_same: " << std::boolalpha
              << std::is_same<T, U>::value << std::endl;
}

void demonstrateIsSame() {
    printSeparator("is_same");

    std::cout << "检测两个类型是否完全相同" << std::endl << std::endl;

    std::cout << "--- is_same<int, int> ---" << std::endl;
    checkSame<int, int>();

    std::cout << "\n--- is_same<int, long> ---" << std::endl;
    checkSame<int, long>();

    std::cout << "\n--- is_same<int, const int> ---" << std::endl;
    checkSame<int, const int>();
    std::cout << "  const int 和 int 是不同类型！" << std::endl;

    std::cout << "\n--- is_same<int&, int> ---" << std::endl;
    checkSame<int&, int>();

    std::cout << "\n--- is_same<int*, int*> ---" << std::endl;
    checkSame<int*, int*>();

    std::cout << "\nis_same 严格匹配，包括 cv 修饰符" << std::endl;
}

// ============ is_base_of ============

class Base {};
class Derived : public Base {};
class Unrelated {};

template<typename B, typename D>
void checkBaseOf() {
    std::cout << "  is_base_of: " << std::boolalpha
              << std::is_base_of<B, D>::value << std::endl;
}

void demonstrateIsBaseOf() {
    printSeparator("is_base_of");

    std::cout << "检测继承关系" << std::endl << std::endl;

    std::cout << "class Base {};" << std::endl;
    std::cout << "class Derived : public Base {};" << std::endl;
    std::cout << "class Unrelated {};" << std::endl;

    std::cout << "\n--- is_base_of<Base, Derived> ---" << std::endl;
    checkBaseOf<Base, Derived>();

    std::cout << "\n--- is_base_of<Derived, Base> ---" << std::endl;
    checkBaseOf<Derived, Base>();

    std::cout << "\n--- is_base_of<Base, Base> ---" << std::endl;
    checkBaseOf<Base, Base>();
    std::cout << "  类是自己的基类！" << std::endl;

    std::cout << "\n--- is_base_of<Base, Unrelated> ---" << std::endl;
    checkBaseOf<Base, Unrelated>();

    std::cout << "\nis_base_of 检测 B 是否是 D 的基类" << std::endl;
}

// ============ is_convertible ============

class Convertible {
public:
    operator int() const { return 0; }
};

template<typename From, typename To>
void checkConvertible() {
    std::cout << "  is_convertible: " << std::boolalpha
              << std::is_convertible<From, To>::value << std::endl;
}

void demonstrateIsConvertible() {
    printSeparator("is_convertible");

    std::cout << "检测类型是否可隐式转换" << std::endl << std::endl;

    std::cout << "--- is_convertible<int, double> ---" << std::endl;
    checkConvertible<int, double>();

    std::cout << "\n--- is_convertible<double, int> ---" << std::endl;
    checkConvertible<double, int>();

    std::cout << "\n--- is_convertible<Derived*, Base*> ---" << std::endl;
    checkConvertible<Derived*, Base*>();

    std::cout << "\n--- is_convertible<Base*, Derived*> ---" << std::endl;
    checkConvertible<Base*, Derived*>();
    std::cout << "  向下转换不能隐式进行" << std::endl;

    std::cout << "\n--- is_convertible<Convertible, int> ---" << std::endl;
    checkConvertible<Convertible, int>();
    std::cout << "  自定义转换运算符" << std::endl;

    std::cout << "\n--- is_convertible<int*, void*> ---" << std::endl;
    checkConvertible<int*, void*>();

    std::cout << "\nis_convertible 检测隐式转换" << std::endl;
}

// ============ is_constructible ============

class Constructible {
public:
    Constructible() = default;
    Constructible(int) {}
    Constructible(int, double) {}
};

class NonDefaultConstructible {
public:
    NonDefaultConstructible(int) {}
};

template<typename T, typename... Args>
void checkConstructible() {
    std::cout << "  is_constructible: " << std::boolalpha
              << std::is_constructible<T, Args...>::value << std::endl;
}

void demonstrateIsConstructible() {
    printSeparator("is_constructible");

    std::cout << "检测能否用给定参数构造" << std::endl << std::endl;

    std::cout << "--- is_constructible<Constructible> ---" << std::endl;
    checkConstructible<Constructible>();

    std::cout << "\n--- is_constructible<Constructible, int> ---" << std::endl;
    checkConstructible<Constructible, int>();

    std::cout << "\n--- is_constructible<Constructible, int, double> ---" << std::endl;
    checkConstructible<Constructible, int, double>();

    std::cout << "\n--- is_constructible<Constructible, std::string> ---" << std::endl;
    checkConstructible<Constructible, std::string>();

    std::cout << "\n--- is_constructible<NonDefaultConstructible> ---" << std::endl;
    checkConstructible<NonDefaultConstructible>();
    std::cout << "  没有默认构造函数" << std::endl;

    std::cout << "\n--- is_default_constructible<Constructible> ---" << std::endl;
    std::cout << "  is_default_constructible: "
              << std::is_default_constructible<Constructible>::value << std::endl;

    std::cout << "\nis_constructible 检测构造可能性" << std::endl;
}

// ============ is_copy_constructible, is_move_constructible ============

class CopyOnly {
public:
    CopyOnly() = default;
    CopyOnly(const CopyOnly&) = default;
    CopyOnly(CopyOnly&&) = delete;
};

class MoveOnly {
public:
    MoveOnly() = default;
    MoveOnly(const MoveOnly&) = delete;
    MoveOnly(MoveOnly&&) = default;
};

template<typename T>
void checkCopyMove() {
    std::cout << "  is_copy_constructible: " << std::boolalpha
              << std::is_copy_constructible<T>::value << std::endl;
    std::cout << "  is_move_constructible: "
              << std::is_move_constructible<T>::value << std::endl;
}

void demonstrateCopyMove() {
    printSeparator("is_copy_constructible, is_move_constructible");

    std::cout << "检测拷贝/移动构造能力" << std::endl << std::endl;

    std::cout << "--- int ---" << std::endl;
    checkCopyMove<int>();

    std::cout << "\n--- std::string ---" << std::endl;
    checkCopyMove<std::string>();

    std::cout << "\n--- CopyOnly ---" << std::endl;
    checkCopyMove<CopyOnly>();

    std::cout << "\n--- MoveOnly ---" << std::endl;
    checkCopyMove<MoveOnly>();

    std::cout << "\n用于约束容器元素类型" << std::endl;
}

// ============ is_assignable ============

template<typename T, typename U>
void checkAssignable() {
    std::cout << "  is_assignable: " << std::boolalpha
              << std::is_assignable<T, U>::value << std::endl;
}

void demonstrateIsAssignable() {
    printSeparator("is_assignable");

    std::cout << "检测赋值可能性" << std::endl << std::endl;

    std::cout << "is_assignable<T, U> 检测能否执行:" << std::endl;
    std::cout << "declval<T>() = declval<U>()" << std::endl;

    std::cout << "\n--- is_assignable<int&, int> ---" << std::endl;
    checkAssignable<int&, int>();

    std::cout << "\n--- is_assignable<int, int> ---" << std::endl;
    checkAssignable<int, int>();
    std::cout << "  右值不能被赋值！" << std::endl;

    std::cout << "\n--- is_assignable<const int&, int> ---" << std::endl;
    checkAssignable<const int&, int>();
    std::cout << "  const 不能被赋值" << std::endl;

    std::cout << "\n--- is_copy_assignable<int> ---" << std::endl;
    std::cout << "  is_copy_assignable: "
              << std::is_copy_assignable<int>::value << std::endl;

    std::cout << "\nis_assignable 的第一个参数通常是引用" << std::endl;
}

// ============ is_trivially_* ============

struct Trivial {
    int x;
    double y;
};

struct NonTrivial {
    NonTrivial() : x(0) {}
    int x;
};

template<typename T>
void checkTrivial() {
    std::cout << "  is_trivial: " << std::boolalpha
              << std::is_trivial<T>::value << std::endl;
    std::cout << "  is_trivially_copyable: "
              << std::is_trivially_copyable<T>::value << std::endl;
    std::cout << "  is_trivially_default_constructible: "
              << std::is_trivially_default_constructible<T>::value << std::endl;
}

void demonstrateIsTrivial() {
    printSeparator("is_trivially_*");

    std::cout << "检测平凡性（可用 memcpy 等优化）" << std::endl << std::endl;

    std::cout << "平凡类型可以:" << std::endl;
    std::cout << "• 使用 memcpy 拷贝" << std::endl;
    std::cout << "• 不需要构造/析构" << std::endl;
    std::cout << "• 更高效地处理" << std::endl;

    std::cout << "\n--- int ---" << std::endl;
    checkTrivial<int>();

    std::cout << "\n--- Trivial (POD) ---" << std::endl;
    checkTrivial<Trivial>();

    std::cout << "\n--- NonTrivial (有构造函数) ---" << std::endl;
    checkTrivial<NonTrivial>();

    std::cout << "\n--- std::string (复杂类) ---" << std::endl;
    checkTrivial<std::string>();

    std::cout << "\nis_trivially_copyable 用于优化拷贝操作" << std::endl;
}

// ============ is_standard_layout ============

struct StandardLayout {
    int x;
    int y;
};

struct NonStandardLayout {
    int x;
private:
    int y;  // 混合访问控制
};

class VirtualClass {
public:
    virtual void foo() {}
};

template<typename T>
void checkStandardLayout() {
    std::cout << "  is_standard_layout: " << std::boolalpha
              << std::is_standard_layout<T>::value << std::endl;
}

void demonstrateIsStandardLayout() {
    printSeparator("is_standard_layout");

    std::cout << "标准布局类型可以与 C 兼容" << std::endl << std::endl;

    std::cout << "标准布局要求:" << std::endl;
    std::cout << "• 所有非静态成员有相同访问控制" << std::endl;
    std::cout << "• 没有虚函数或虚基类" << std::endl;
    std::cout << "• 没有引用成员" << std::endl;
    std::cout << "• 基类和派生类只有一个有非静态成员" << std::endl;

    std::cout << "\n--- int ---" << std::endl;
    checkStandardLayout<int>();

    std::cout << "\n--- StandardLayout ---" << std::endl;
    checkStandardLayout<StandardLayout>();

    std::cout << "\n--- NonStandardLayout (混合访问) ---" << std::endl;
    checkStandardLayout<NonStandardLayout>();

    std::cout << "\n--- VirtualClass ---" << std::endl;
    checkStandardLayout<VirtualClass>();

    std::cout << "\n标准布局用于 C 兼容性和内存布局" << std::endl;
}

// ============ is_pod ============

template<typename T>
void checkPOD() {
    std::cout << "  is_trivial: " << std::boolalpha
              << std::is_trivial<T>::value << std::endl;
    std::cout << "  is_standard_layout: "
              << std::is_standard_layout<T>::value << std::endl;
    std::cout << "  POD (trivial && standard_layout): "
              << (std::is_trivial<T>::value && std::is_standard_layout<T>::value)
              << std::endl;
}

void demonstrateIsPOD() {
    printSeparator("POD 类型");

    std::cout << "POD = Plain Old Data" << std::endl;
    std::cout << "POD = is_trivial && is_standard_layout" << std::endl << std::endl;

    std::cout << "--- int ---" << std::endl;
    checkPOD<int>();

    std::cout << "\n--- Trivial ---" << std::endl;
    checkPOD<Trivial>();

    std::cout << "\n--- std::string (非 POD) ---" << std::endl;
    checkPOD<std::string>();

    std::cout << "\nPOD 类型可以安全地与 C 代码交互" << std::endl;
}

// ============ 实际应用 ============

template<typename T>
void optimizedCopy(T* dest, const T* src, std::size_t count) {
    if (std::is_trivially_copyable<T>::value) {
        std::cout << "  使用 memcpy 优化" << std::endl;
        // 实际应用: std::memcpy(dest, src, count * sizeof(T));
    } else {
        std::cout << "  使用逐个元素拷贝" << std::endl;
        // 实际应用: for (size_t i = 0; i < count; ++i) dest[i] = src[i];
    }
}

void demonstratePracticalApplication() {
    printSeparator("实际应用：优化拷贝");

    std::cout << "根据类型特征选择优化策略" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void optimizedCopy(T* dest, const T* src, size_t count) {" << std::endl;
    std::cout << "    if (std::is_trivially_copyable<T>::value) {" << std::endl;
    std::cout << "        std::memcpy(dest, src, count * sizeof(T));" << std::endl;
    std::cout << "    } else {" << std::endl;
    std::cout << "        for (size_t i = 0; i < count; ++i)" << std::endl;
    std::cout << "            dest[i] = src[i];" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 拷贝 int[] ---" << std::endl;
    int arr1[10], arr2[10];
    optimizedCopy(arr1, arr2, 10);

    std::cout << "\n--- 拷贝 std::string[] ---" << std::endl;
    std::string str1[10], str2[10];
    optimizedCopy(str1, str2, 10);

    std::cout << "\n平凡类型可以使用 memcpy 优化" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 用 is_same 检查类型" << std::endl;
    std::cout << "   static_assert(std::is_same<T, int>::value, ...);" << std::endl;

    std::cout << "\n2. 用 is_base_of 约束继承关系" << std::endl;
    std::cout << "   enable_if<is_base_of<Base, T>::value>" << std::endl;

    std::cout << "\n3. 用 is_trivially_copyable 优化" << std::endl;
    std::cout << "   使用 memcpy 代替逐元素拷贝" << std::endl;

    std::cout << "\n4. 用 is_constructible 检查工厂" << std::endl;
    std::cout << "   确保能用给定参数构造对象" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. is_same 严格匹配" << std::endl;
    std::cout << "   const int != int" << std::endl;

    std::cout << "\n2. is_base_of 包含自身" << std::endl;
    std::cout << "   is_base_of<T, T>::value == true" << std::endl;

    std::cout << "\n3. is_convertible 检测隐式转换" << std::endl;
    std::cout << "   不包括显式转换" << std::endl;

    std::cout << "\n4. is_assignable 第一参数是左值引用" << std::endl;
    std::cout << "   is_assignable<int&, int> 而非 is_assignable<int, int>" << std::endl;

    std::cout << "\n\n💡 应用场景:" << std::endl;
    std::cout << "  • 容器优化（根据平凡性选择算法）" << std::endl;
    std::cout << "  • 工厂模式（检查可构造性）" << std::endl;
    std::cout << "  • 序列化（POD 类型可直接序列化）" << std::endl;
    std::cout << "  • C 兼容（标准布局检查）" << std::endl;

    std::cout << "\n复合类型特征：深入了解类型属性！" << std::endl;
}

void demonstrateSummary() {
    printSeparator("复合类型特征总结");

    std::cout << "┌────────────────────────────┬──────────────────────────┐" << std::endl;
    std::cout << "│    类型特征                │   功能                   │" << std::endl;
    std::cout << "├────────────────────────────┼──────────────────────────┤" << std::endl;
    std::cout << "│ is_same                    │ 类型完全相同             │" << std::endl;
    std::cout << "│ is_base_of                 │ 继承关系                 │" << std::endl;
    std::cout << "│ is_convertible             │ 隐式转换                 │" << std::endl;
    std::cout << "│ is_constructible           │ 可用参数构造             │" << std::endl;
    std::cout << "│ is_copy_constructible      │ 可拷贝构造               │" << std::endl;
    std::cout << "│ is_move_constructible      │ 可移动构造               │" << std::endl;
    std::cout << "│ is_assignable              │ 可赋值                   │" << std::endl;
    std::cout << "│ is_trivial                 │ 平凡类型                 │" << std::endl;
    std::cout << "│ is_trivially_copyable      │ 平凡可拷贝               │" << std::endl;
    std::cout << "│ is_standard_layout         │ 标准布局                 │" << std::endl;
    std::cout << "└────────────────────────────┴──────────────────────────┘" << std::endl;

    std::cout << "\n推荐: 使用类型特征约束和优化模板代码" << std::endl;
}

int main() {
    std::cout << "=== C++11: 类型特征 - 复合类型检测 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateIsSame();
    demonstrateIsBaseOf();
    demonstrateIsConvertible();
    demonstrateIsConstructible();
    demonstrateCopyMove();
    demonstrateIsAssignable();
    demonstrateIsTrivial();
    demonstrateIsStandardLayout();
    demonstrateIsPOD();
    demonstratePracticalApplication();
    demonstrateSummary();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. is_same 检测类型完全相同" << std::endl;
    std::cout << "2. is_base_of 检测继承关系" << std::endl;
    std::cout << "3. is_convertible 检测隐式转换" << std::endl;
    std::cout << "4. is_constructible 检测可构造性" << std::endl;
    std::cout << "5. is_trivially_copyable 用于优化" << std::endl;
    std::cout << "6. is_standard_layout 用于 C 兼容" << std::endl;
    std::cout << "7. POD = trivial + standard_layout" << std::endl;
    std::cout << "8. 根据类型特征选择优化策略" << std::endl;
    std::cout << "\n复合类型特征：类型关系的全面检测！" << std::endl;

    return 0;
}
