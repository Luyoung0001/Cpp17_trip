/**
 * 示例: cpp11_traits_4.cpp
 * 主题: 类型特征 - 实际应用与高级技巧
 *
 * 知识点:
 * - enable_if SFINAE
 * - 标签分发 (Tag Dispatch)
 * - 编译期优化
 * - 容器类型约束
 * - 工厂模式改进
 * - 序列化类型检测
 * - 自定义类型特征
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_traits_4
 */

#include <iostream>
#include <string>
#include <type_traits>
#include <vector>
#include <memory>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("类型特征实际应用");

    std::cout << "类型特征的主要应用:" << std::endl;
    std::cout << "• SFINAE 实现条件重载" << std::endl;
    std::cout << "• 标签分发选择算法" << std::endl;
    std::cout << "• 编译期优化决策" << std::endl;
    std::cout << "• 模板参数约束" << std::endl;
    std::cout << "• 自定义类型特征" << std::endl;

    std::cout << "\n本节展示实际工程中的应用模式" << std::endl;
}

// ============ enable_if SFINAE ============

// 只接受整数类型
template<typename T>
typename std::enable_if<std::is_integral<T>::value, T>::type
safeMultiply(T a, T b) {
    std::cout << "  [整数乘法] ";
    return a * b;
}

// 只接受浮点类型
template<typename T>
typename std::enable_if<std::is_floating_point<T>::value, T>::type
safeMultiply(T a, T b) {
    std::cout << "  [浮点乘法] ";
    return a * b;
}

void demonstrateEnableIf() {
    printSeparator("enable_if SFINAE");

    std::cout << "使用 enable_if 实现类型重载" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "typename std::enable_if<std::is_integral<T>::value, T>::type" << std::endl;
    std::cout << "safeMultiply(T a, T b) { ... }" << std::endl;

    std::cout << "\ntemplate<typename T>" << std::endl;
    std::cout << "typename std::enable_if<std::is_floating_point<T>::value, T>::type" << std::endl;
    std::cout << "safeMultiply(T a, T b) { ... }" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::cout << "safeMultiply(5, 3): ";
    std::cout << safeMultiply(5, 3) << std::endl;

    std::cout << "safeMultiply(2.5, 4.0): ";
    std::cout << safeMultiply(2.5, 4.0) << std::endl;

    std::cout << "\n编译器根据类型选择正确的重载" << std::endl;
}

// ============ 标签分发 ============

// 标签类型
struct integral_tag {};
struct floating_point_tag {};
struct class_tag {};

// 标签选择器
template<typename T>
struct type_tag {
    using type = typename std::conditional<
        std::is_integral<T>::value,
        integral_tag,
        typename std::conditional<
            std::is_floating_point<T>::value,
            floating_point_tag,
            class_tag
        >::type
    >::type;
};

// 分发实现
template<typename T>
void processImpl(T value, integral_tag) {
    std::cout << "  处理整数: " << value << std::endl;
}

template<typename T>
void processImpl(T value, floating_point_tag) {
    std::cout << "  处理浮点: " << value << std::endl;
}

template<typename T>
void processImpl(const T& value, class_tag) {
    std::cout << "  处理类对象" << std::endl;
}

// 统一接口
template<typename T>
void process(T value) {
    processImpl(value, typename type_tag<T>::type{});
}

void demonstrateTagDispatch() {
    printSeparator("标签分发");

    std::cout << "使用标签类型选择实现" << std::endl << std::endl;

    std::cout << "struct integral_tag {};" << std::endl;
    std::cout << "struct floating_point_tag {};" << std::endl;
    std::cout << "struct class_tag {};" << std::endl;

    std::cout << "\ntemplate<typename T>" << std::endl;
    std::cout << "void processImpl(T, integral_tag) { ... }" << std::endl;

    std::cout << "\ntemplate<typename T>" << std::endl;
    std::cout << "void process(T value) {" << std::endl;
    std::cout << "    processImpl(value, typename type_tag<T>::type{});" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::cout << "process(42):" << std::endl;
    process(42);

    std::cout << "\nprocess(3.14):" << std::endl;
    process(3.14);

    std::cout << "\nprocess(std::string{}):" << std::endl;
    process(std::string{});

    std::cout << "\n标签分发比 enable_if 更清晰" << std::endl;
}

// ============ 编译期优化 ============

template<typename T>
void copyElements(T* dest, const T* src, std::size_t count) {
    // 编译期选择优化策略
    if (std::is_trivially_copyable<T>::value) {
        std::cout << "  优化: 使用 memcpy（平凡类型）" << std::endl;
        // std::memcpy(dest, src, count * sizeof(T));
    } else {
        std::cout << "  标准: 逐元素拷贝（非平凡类型）" << std::endl;
        // for (size_t i = 0; i < count; ++i) dest[i] = src[i];
    }
}

template<typename T>
void destroyElements(T* ptr, std::size_t count) {
    if (std::is_trivially_destructible<T>::value) {
        std::cout << "  优化: 跳过析构（平凡析构）" << std::endl;
        // 什么都不做
    } else {
        std::cout << "  标准: 调用析构函数" << std::endl;
        // for (size_t i = 0; i < count; ++i) ptr[i].~T();
    }
}

void demonstrateCompileTimeOptimization() {
    printSeparator("编译期优化");

    std::cout << "根据类型特征选择优化策略" << std::endl << std::endl;

    std::cout << "--- copyElements ---" << std::endl << std::endl;

    int arr1[10], arr2[10];
    std::cout << "copyElements<int>:" << std::endl;
    copyElements(arr1, arr2, 10);

    std::string str1[10], str2[10];
    std::cout << "\ncopyElements<std::string>:" << std::endl;
    copyElements(str1, str2, 10);

    std::cout << "\n--- destroyElements ---" << std::endl << std::endl;

    std::cout << "destroyElements<int>:" << std::endl;
    destroyElements(arr1, 10);

    std::cout << "\ndestroyElements<std::string>:" << std::endl;
    destroyElements(str1, 10);

    std::cout << "\n编译器会优化掉不需要的分支" << std::endl;
}

// ============ 容器类型约束 ============

template<typename T, typename = void>
class Container {
public:
    void push_back(const T& value) {
        std::cout << "  通用容器: 存储副本" << std::endl;
    }
};

// 特化: 只移动类型
template<typename T>
class Container<T, typename std::enable_if<
    !std::is_copy_constructible<T>::value &&
    std::is_move_constructible<T>::value
>::type> {
public:
    void push_back(T&& value) {
        std::cout << "  移动专用容器: 移动存储" << std::endl;
    }
};

void demonstrateContainerConstraints() {
    printSeparator("容器类型约束");

    std::cout << "根据类型特征选择容器实现" << std::endl << std::endl;

    std::cout << "template<typename T, typename = void>" << std::endl;
    std::cout << "class Container { ... };" << std::endl;

    std::cout << "\n// 只移动类型的特化" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "class Container<T, enable_if<" << std::endl;
    std::cout << "    !is_copy_constructible && is_move_constructible" << std::endl;
    std::cout << ">> { ... };" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    Container<int> intContainer;
    std::cout << "Container<int>:" << std::endl;
    intContainer.push_back(42);

    std::cout << "\n类型约束确保容器正确处理元素" << std::endl;
}

// ============ 工厂模式改进 ============

template<typename T, typename... Args>
typename std::enable_if<
    std::is_constructible<T, Args...>::value,
    std::unique_ptr<T>
>::type
makeObject(Args&&... args) {
    std::cout << "  工厂: 创建对象" << std::endl;
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

// 不可构造时的友好错误
template<typename T, typename... Args>
typename std::enable_if<
    !std::is_constructible<T, Args...>::value,
    std::unique_ptr<T>
>::type
makeObject(Args&&...) {
    static_assert(std::is_constructible<T, Args...>::value,
                  "无法使用给定参数构造对象");
    return nullptr;
}

class Widget {
public:
    Widget() { std::cout << "  Widget()" << std::endl; }
    Widget(int x) { std::cout << "  Widget(" << x << ")" << std::endl; }
    Widget(int x, double y) {
        std::cout << "  Widget(" << x << ", " << y << ")" << std::endl;
    }
};

void demonstrateFactory() {
    printSeparator("工厂模式改进");

    std::cout << "使用类型特征约束工厂函数" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "enable_if<is_constructible<T, Args...>::value," << std::endl;
    std::cout << "          unique_ptr<T>>::type" << std::endl;
    std::cout << "makeObject(Args&&... args) { ... }" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::cout << "makeObject<Widget>():" << std::endl;
    auto w1 = makeObject<Widget>();

    std::cout << "\nmakeObject<Widget>(42):" << std::endl;
    auto w2 = makeObject<Widget>(42);

    std::cout << "\nmakeObject<Widget>(42, 3.14):" << std::endl;
    auto w3 = makeObject<Widget>(42, 3.14);

    std::cout << "\n// makeObject<Widget>(\"invalid\");  // 编译错误" << std::endl;

    std::cout << "\n工厂在编译期检查参数有效性" << std::endl;
}

// ============ 序列化类型检测 ============

// 自定义类型特征: 是否可序列化
template<typename T>
struct is_serializable {
    static constexpr bool value =
        std::is_trivially_copyable<T>::value ||
        std::is_same<T, std::string>::value;
};

template<typename T>
typename std::enable_if<is_serializable<T>::value>::type
serialize(const T& value) {
    if (std::is_trivially_copyable<T>::value) {
        std::cout << "  二进制序列化: " << sizeof(T) << " 字节" << std::endl;
    } else {
        std::cout << "  字符串序列化" << std::endl;
    }
}

template<typename T>
typename std::enable_if<!is_serializable<T>::value>::type
serialize(const T&) {
    std::cout << "  不支持序列化此类型" << std::endl;
}

void demonstrateSerialization() {
    printSeparator("序列化类型检测");

    std::cout << "自定义类型特征: is_serializable" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "struct is_serializable {" << std::endl;
    std::cout << "    static constexpr bool value =" << std::endl;
    std::cout << "        is_trivially_copyable<T>::value ||" << std::endl;
    std::cout << "        is_same<T, std::string>::value;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::cout << "serialize(int{42}):" << std::endl;
    serialize(int{42});

    std::cout << "\nserialize(double{3.14}):" << std::endl;
    serialize(double{3.14});

    std::cout << "\nserialize(std::string{}):" << std::endl;
    serialize(std::string{});

    std::cout << "\nserialize(std::vector<int>{}):" << std::endl;
    serialize(std::vector<int>{});

    std::cout << "\n自定义类型特征扩展检测能力" << std::endl;
}

// ============ 成员检测 ============

// 检测是否有 size() 成员
template<typename T>
class has_size_method {
private:
    template<typename U>
    static auto test(int) -> decltype(std::declval<U>().size(), std::true_type{});

    template<typename>
    static std::false_type test(...);

public:
    static constexpr bool value = decltype(test<T>(0))::value;
};

template<typename T>
typename std::enable_if<has_size_method<T>::value>::type
printSize(const T& container) {
    std::cout << "  大小: " << container.size() << std::endl;
}

template<typename T>
typename std::enable_if<!has_size_method<T>::value>::type
printSize(const T&) {
    std::cout << "  此类型没有 size() 方法" << std::endl;
}

void demonstrateMemberDetection() {
    printSeparator("成员检测");

    std::cout << "检测类型是否有特定成员" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "class has_size_method {" << std::endl;
    std::cout << "    template<typename U>" << std::endl;
    std::cout << "    static auto test(int) ->" << std::endl;
    std::cout << "        decltype(declval<U>().size(), true_type{});" << std::endl;
    std::cout << "    ..." << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::cout << "has_size_method<std::vector<int>>: "
              << std::boolalpha << has_size_method<std::vector<int>>::value << std::endl;

    std::cout << "has_size_method<std::string>: "
              << has_size_method<std::string>::value << std::endl;

    std::cout << "has_size_method<int>: "
              << has_size_method<int>::value << std::endl;

    std::cout << "\nprintSize(std::vector<int>{1, 2, 3}):" << std::endl;
    printSize(std::vector<int>{1, 2, 3});

    std::cout << "\nprintSize(42):" << std::endl;
    printSize(42);

    std::cout << "\nSFINAE 检测任意成员的存在" << std::endl;
}

// ============ 结果类型推导 ============

template<typename T, typename U>
typename std::common_type<T, U>::type
safeAdd(T a, U b) {
    return a + b;
}

void demonstrateResultType() {
    printSeparator("结果类型推导");

    std::cout << "使用 common_type 推导返回类型" << std::endl << std::endl;

    std::cout << "template<typename T, typename U>" << std::endl;
    std::cout << "typename std::common_type<T, U>::type" << std::endl;
    std::cout << "safeAdd(T a, U b) {" << std::endl;
    std::cout << "    return a + b;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    auto r1 = safeAdd(1, 2.5);
    std::cout << "safeAdd(1, 2.5) = " << r1
              << " (类型: double)" << std::endl;

    auto r2 = safeAdd(1L, 2);
    std::cout << "safeAdd(1L, 2) = " << r2
              << " (类型: long)" << std::endl;

    std::cout << "\ncommon_type 自动推导最合适的返回类型" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. enable_if 用于简单条件" << std::endl;
    std::cout << "   少量重载时使用" << std::endl;

    std::cout << "\n2. 标签分发用于多条件" << std::endl;
    std::cout << "   更清晰，易维护" << std::endl;

    std::cout << "\n3. 优先使用标准类型特征" << std::endl;
    std::cout << "   is_integral, is_class, etc." << std::endl;

    std::cout << "\n4. 自定义特征命名 is_xxx" << std::endl;
    std::cout << "   保持一致性" << std::endl;

    std::cout << "\n5. static_assert 提供友好错误" << std::endl;
    std::cout << "   编译期检查失败时" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. enable_if 错误信息难懂" << std::endl;
    std::cout << "   配合 static_assert 使用" << std::endl;

    std::cout << "\n2. SFINAE 可能导致编译慢" << std::endl;
    std::cout << "   大量重载时考虑标签分发" << std::endl;

    std::cout << "\n3. C++14/17 有更好的工具" << std::endl;
    std::cout << "   if constexpr, concepts (C++20)" << std::endl;

    std::cout << "\n4. 测试边界情况" << std::endl;
    std::cout << "   const, volatile, 引用类型" << std::endl;

    std::cout << "\n\n💡 选择指南:" << std::endl;
    std::cout << "  • 2-3 个重载 → enable_if" << std::endl;
    std::cout << "  • 多个重载 → 标签分发" << std::endl;
    std::cout << "  • 简单检查 → static_assert" << std::endl;
    std::cout << "  • 性能优化 → if + 类型特征" << std::endl;

    std::cout << "\n类型特征：模板元编程的核心工具！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 类型特征 - 实际应用 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateEnableIf();
    demonstrateTagDispatch();
    demonstrateCompileTimeOptimization();
    demonstrateContainerConstraints();
    demonstrateFactory();
    demonstrateSerialization();
    demonstrateMemberDetection();
    demonstrateResultType();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. enable_if 实现 SFINAE 重载" << std::endl;
    std::cout << "2. 标签分发选择算法实现" << std::endl;
    std::cout << "3. 编译期优化决策（平凡类型）" << std::endl;
    std::cout << "4. 容器类型约束（拷贝/移动）" << std::endl;
    std::cout << "5. 工厂模式参数验证" << std::endl;
    std::cout << "6. 自定义类型特征扩展" << std::endl;
    std::cout << "7. 成员检测 SFINAE 技巧" << std::endl;
    std::cout << "8. common_type 推导返回类型" << std::endl;
    std::cout << "\n类型特征：让模板更智能更安全！" << std::endl;

    return 0;
}
