/**
 * 示例: cpp11_variadic_5.cpp
 * 主题: 实现 tuple - 可变参数模板的综合应用
 *
 * 知识点:
 * - tuple 的递归继承实现
 * - 模板特化与参数包
 * - get<N> 的实现原理
 * - tuple_size 和 tuple_element
 * - make_tuple 实现
 * - tie 和结构化绑定的基础
 * - 完整的 tuple 实现
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_variadic_5
 */

#include <iostream>
#include <string>
#include <utility>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("tuple 基本概念");

    std::cout << "tuple (元组):" << std::endl;
    std::cout << "• 异质容器，可存储不同类型的元素" << std::endl;
    std::cout << "• 固定大小，编译期确定" << std::endl;
    std::cout << "• 可变参数模板的经典应用" << std::endl;
    std::cout << "• C++11 标准库提供 std::tuple" << std::endl;

    std::cout << "\n--- 基本用法 ---" << std::endl << std::endl;

    std::cout << "std::tuple<int, double, std::string> t(42, 3.14, \"hello\");" << std::endl;
    std::cout << "auto value = std::get<0>(t);  // 获取第 0 个元素" << std::endl;

    std::cout << "\n实现原理：递归继承 + 模板特化" << std::endl;
}

// ============ 简单 tuple 实现 v1 ============

// 前向声明
template<typename... Types>
class Tuple;

// 空 tuple（基础情况）
template<>
class Tuple<> {
public:
    Tuple() {
        std::cout << "  [Tuple<>] 空元组构造" << std::endl;
    }
};

// 递归情况
template<typename Head, typename... Tail>
class Tuple<Head, Tail...> : public Tuple<Tail...> {
public:
    Tuple(Head head, Tail... tail)
        : Tuple<Tail...>(tail...), head_(head) {
        std::cout << "  [Tuple] 添加元素: " << head_ << std::endl;
    }

    Head& head() { return head_; }
    const Head& head() const { return head_; }

    Tuple<Tail...>& tail() { return *this; }
    const Tuple<Tail...>& tail() const { return *this; }

private:
    Head head_;
};

void demonstrateSimpleTuple() {
    printSeparator("简单 tuple 实现");

    std::cout << "--- 递归继承结构 ---" << std::endl << std::endl;

    std::cout << "template<typename... Types>" << std::endl;
    std::cout << "class Tuple;" << std::endl << std::endl;

    std::cout << "// 空元组（终止情况）" << std::endl;
    std::cout << "template<>" << std::endl;
    std::cout << "class Tuple<> { };" << std::endl << std::endl;

    std::cout << "// 递归情况" << std::endl;
    std::cout << "template<typename Head, typename... Tail>" << std::endl;
    std::cout << "class Tuple<Head, Tail...> : public Tuple<Tail...> {" << std::endl;
    std::cout << "    Head head_;  // 存储第一个元素" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 创建 tuple ---" << std::endl << std::endl;

    std::cout << "Tuple<int, double, std::string> t(42, 3.14, \"hello\"):" << std::endl;
    Tuple<int, double, std::string> t(42, 3.14, "hello");

    std::cout << "\n继承层次:" << std::endl;
    std::cout << "Tuple<int, double, string>" << std::endl;
    std::cout << "  └─ Tuple<double, string>" << std::endl;
    std::cout << "      └─ Tuple<string>" << std::endl;
    std::cout << "          └─ Tuple<>" << std::endl;

    std::cout << "\n访问元素:" << std::endl;
    std::cout << "t.head() = " << t.head() << std::endl;
    std::cout << "t.tail().head() = " << t.tail().head() << std::endl;
    std::cout << "t.tail().tail().head() = " << t.tail().tail().head() << std::endl;
}

// ============ tuple_size 实现 ============

template<typename T>
struct tuple_size;

template<typename... Types>
struct tuple_size<Tuple<Types...>> {
    static constexpr size_t value = sizeof...(Types);
};

// 辅助变量模板 (C++14 风格，但可以在 C++11 中模拟)
template<typename T>
constexpr size_t tuple_size_v = tuple_size<T>::value;

void demonstrateTupleSize() {
    printSeparator("tuple_size 实现");

    std::cout << "tuple_size: 获取 tuple 的元素个数" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename... Types>" << std::endl;
    std::cout << "struct tuple_size<Tuple<Types...>> {" << std::endl;
    std::cout << "    static constexpr size_t value = sizeof...(Types);" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    using T1 = Tuple<int, double, std::string>;
    using T2 = Tuple<char, bool>;
    using T3 = Tuple<>;

    std::cout << "Tuple<int, double, string>::size = "
              << tuple_size<T1>::value << std::endl;
    std::cout << "Tuple<char, bool>::size = "
              << tuple_size<T2>::value << std::endl;
    std::cout << "Tuple<>::size = "
              << tuple_size<T3>::value << std::endl;

    std::cout << "\n编译期常量，零运行时开销" << std::endl;
}

// ============ tuple_element 实现 ============

template<size_t N, typename T>
struct tuple_element;

// 基础情况：N = 0
template<typename Head, typename... Tail>
struct tuple_element<0, Tuple<Head, Tail...>> {
    using type = Head;
};

// 递归情况：N > 0
template<size_t N, typename Head, typename... Tail>
struct tuple_element<N, Tuple<Head, Tail...>> {
    using type = typename tuple_element<N - 1, Tuple<Tail...>>::type;
};

// 辅助类型别名
template<size_t N, typename T>
using tuple_element_t = typename tuple_element<N, T>::type;

void demonstrateTupleElement() {
    printSeparator("tuple_element 实现");

    std::cout << "tuple_element: 获取 tuple 中第 N 个元素的类型" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "// 基础情况：N = 0" << std::endl;
    std::cout << "template<typename Head, typename... Tail>" << std::endl;
    std::cout << "struct tuple_element<0, Tuple<Head, Tail...>> {" << std::endl;
    std::cout << "    using type = Head;" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "// 递归情况：N > 0" << std::endl;
    std::cout << "template<size_t N, typename Head, typename... Tail>" << std::endl;
    std::cout << "struct tuple_element<N, Tuple<Head, Tail...>> {" << std::endl;
    std::cout << "    using type = typename tuple_element<N-1, Tuple<Tail...>>::type;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    using T = Tuple<int, double, std::string, char>;

    std::cout << "Tuple<int, double, string, char>" << std::endl;
    std::cout << "element<0> = " << typeid(tuple_element_t<0, T>).name()
              << " (int)" << std::endl;
    std::cout << "element<1> = " << typeid(tuple_element_t<1, T>).name()
              << " (double)" << std::endl;
    std::cout << "element<2> = " << typeid(tuple_element_t<2, T>).name()
              << " (string)" << std::endl;
    std::cout << "element<3> = " << typeid(tuple_element_t<3, T>).name()
              << " (char)" << std::endl;

    std::cout << "\n编译期类型计算，递归展开" << std::endl;
}

// ============ get<N> 实现 ============

// 前向声明
template<size_t N, typename... Types>
tuple_element_t<N, Tuple<Types...>>& get(Tuple<Types...>& t);

template<size_t N, typename... Types>
const tuple_element_t<N, Tuple<Types...>>& get(const Tuple<Types...>& t);

// get<0> 基础情况
template<typename Head, typename... Tail>
Head& get_impl(Tuple<Head, Tail...>& t, std::integral_constant<size_t, 0>) {
    return t.head();
}

template<typename Head, typename... Tail>
const Head& get_impl(const Tuple<Head, Tail...>& t, std::integral_constant<size_t, 0>) {
    return t.head();
}

// get<N> 递归情况
template<size_t N, typename Head, typename... Tail>
auto get_impl(Tuple<Head, Tail...>& t, std::integral_constant<size_t, N>)
    -> tuple_element_t<N, Tuple<Head, Tail...>>& {
    return get_impl(t.tail(), std::integral_constant<size_t, N - 1>{});
}

template<size_t N, typename Head, typename... Tail>
auto get_impl(const Tuple<Head, Tail...>& t, std::integral_constant<size_t, N>)
    -> const tuple_element_t<N, Tuple<Head, Tail...>>& {
    return get_impl(t.tail(), std::integral_constant<size_t, N - 1>{});
}

// 对外接口
template<size_t N, typename... Types>
tuple_element_t<N, Tuple<Types...>>& get(Tuple<Types...>& t) {
    return get_impl(t, std::integral_constant<size_t, N>{});
}

template<size_t N, typename... Types>
const tuple_element_t<N, Tuple<Types...>>& get(const Tuple<Types...>& t) {
    return get_impl(t, std::integral_constant<size_t, N>{});
}

void demonstrateGet() {
    printSeparator("get<N> 实现");

    std::cout << "get<N>: 获取 tuple 中第 N 个元素" << std::endl << std::endl;

    std::cout << "--- 实现原理 ---" << std::endl << std::endl;

    std::cout << "使用递归和 integral_constant 标签分发:" << std::endl;
    std::cout << "1. get<N> 调用 get_impl(t, integral_constant<size_t, N>)" << std::endl;
    std::cout << "2. N = 0: 返回 t.head()" << std::endl;
    std::cout << "3. N > 0: 递归 get_impl(t.tail(), integral_constant<N-1>)" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    Tuple<int, double, std::string, char> t(42, 3.14, "hello", 'x');

    std::cout << "Tuple<int, double, string, char> t(42, 3.14, \"hello\", 'x');" << std::endl << std::endl;

    std::cout << "get<0>(t) = " << get<0>(t) << std::endl;
    std::cout << "get<1>(t) = " << get<1>(t) << std::endl;
    std::cout << "get<2>(t) = " << get<2>(t) << std::endl;
    std::cout << "get<3>(t) = " << get<3>(t) << std::endl;

    std::cout << "\n--- 修改元素 ---" << std::endl << std::endl;

    get<0>(t) = 100;
    get<2>(t) = "world";

    std::cout << "修改后:" << std::endl;
    std::cout << "get<0>(t) = " << get<0>(t) << std::endl;
    std::cout << "get<2>(t) = " << get<2>(t) << std::endl;

    std::cout << "\nget 通过编译期递归访问元素" << std::endl;
}

// ============ make_tuple 实现 ============

template<typename... Types>
Tuple<Types...> make_tuple(Types&&... args) {
    return Tuple<Types...>(std::forward<Types>(args)...);
}

void demonstrateMakeTuple() {
    printSeparator("make_tuple 实现");

    std::cout << "make_tuple: 工厂函数，自动推导类型" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename... Types>" << std::endl;
    std::cout << "Tuple<Types...> make_tuple(Types&&... args) {" << std::endl;
    std::cout << "    return Tuple<Types...>(std::forward<Types>(args)...);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "auto t1 = make_tuple(42, 3.14, \"hello\"):" << std::endl;
    auto t1 = make_tuple(42, 3.14, "hello");
    std::cout << "类型自动推导为 Tuple<int, double, const char*>" << std::endl;

    std::cout << "\nt1 内容:" << std::endl;
    std::cout << "  [0] = " << get<0>(t1) << std::endl;
    std::cout << "  [1] = " << get<1>(t1) << std::endl;
    std::cout << "  [2] = " << get<2>(t1) << std::endl;

    std::cout << "\nauto t2 = make_tuple(1, 'x', true):" << std::endl;
    auto t2 = make_tuple(1, 'x', true);
    std::cout << "  [0] = " << get<0>(t2) << std::endl;
    std::cout << "  [1] = " << get<1>(t2) << std::endl;
    std::cout << "  [2] = " << get<2>(t2) << std::endl;

    std::cout << "\n避免手动指定类型" << std::endl;
}

// ============ 改进的 tuple（完美转发）============

template<typename... Types>
class BetterTuple;

template<>
class BetterTuple<> {
public:
    BetterTuple() = default;
};

template<typename Head, typename... Tail>
class BetterTuple<Head, Tail...> : public BetterTuple<Tail...> {
public:
    // 完美转发构造
    template<typename H, typename... T>
    BetterTuple(H&& head, T&&... tail)
        : BetterTuple<Tail...>(std::forward<T>(tail)...),
          head_(std::forward<H>(head)) {}

    Head& head() { return head_; }
    const Head& head() const { return head_; }

    BetterTuple<Tail...>& tail() { return *this; }
    const BetterTuple<Tail...>& tail() const { return *this; }

private:
    Head head_;
};

void demonstrateBetterTuple() {
    printSeparator("改进的 tuple - 完美转发");

    std::cout << "使用完美转发避免不必要的拷贝" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename H, typename... T>" << std::endl;
    std::cout << "BetterTuple(H&& head, T&&... tail)" << std::endl;
    std::cout << "    : BetterTuple<Tail...>(std::forward<T>(tail)...)," << std::endl;
    std::cout << "      head_(std::forward<H>(head)) {}" << std::endl;

    std::cout << "\n--- 优势 ---" << std::endl << std::endl;

    std::cout << "1. 左值参数：保持为左值" << std::endl;
    std::cout << "2. 右值参数：保持为右值（移动构造）" << std::endl;
    std::cout << "3. 零额外开销" << std::endl;

    std::cout << "\n这是 std::tuple 的实际实现方式" << std::endl;
}

// ============ 打印 tuple ============

// 辅助函数：打印单个元素
template<size_t N, typename... Types>
void printTupleElement(const Tuple<Types...>& t, std::true_type) {
    // 最后一个元素
    std::cout << get<N>(t);
}

template<size_t N, typename... Types>
void printTupleElement(const Tuple<Types...>& t, std::false_type) {
    // 非最后一个元素
    std::cout << get<N>(t) << ", ";
    printTupleElement<N + 1>(t,
        std::integral_constant<bool, N + 1 == tuple_size<Tuple<Types...>>::value>{});
}

template<typename... Types>
void printTuple(const Tuple<Types...>& t) {
    std::cout << "(";
    if (sizeof...(Types) > 0) {
        printTupleElement<0>(t,
            std::integral_constant<bool, sizeof...(Types) == 1>{});
    }
    std::cout << ")";
}

void demonstratePrintTuple() {
    printSeparator("打印 tuple");

    std::cout << "递归打印 tuple 的所有元素" << std::endl << std::endl;

    std::cout << "--- 实现原理 ---" << std::endl << std::endl;

    std::cout << "1. 使用模板递归遍历索引" << std::endl;
    std::cout << "2. 通过 integral_constant 判断是否最后一个元素" << std::endl;
    std::cout << "3. get<N> 获取每个元素并输出" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    auto t1 = make_tuple(1, 2, 3);
    std::cout << "t1 = ";
    printTuple(t1);
    std::cout << std::endl;

    auto t2 = make_tuple(42, 3.14, "hello", 'x');
    std::cout << "t2 = ";
    printTuple(t2);
    std::cout << std::endl;

    auto t3 = make_tuple(std::string("C++"), 11, true);
    std::cout << "t3 = ";
    printTuple(t3);
    std::cout << std::endl;

    std::cout << "\n编译期展开，零运行时递归开销" << std::endl;
}

// ============ 实际应用 ============

// 函数返回多个值
Tuple<int, int, int> divmod(int a, int b) {
    return make_tuple(a / b, a % b, a);
}

void demonstratePracticalUse() {
    printSeparator("实际应用");

    std::cout << "--- 返回多个值 ---" << std::endl << std::endl;

    std::cout << "Tuple<int, int, int> divmod(int a, int b) {" << std::endl;
    std::cout << "    return make_tuple(a / b, a % b, a);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\nauto result = divmod(17, 5):" << std::endl;
    auto result = divmod(17, 5);

    std::cout << "商 = " << get<0>(result) << std::endl;
    std::cout << "余数 = " << get<1>(result) << std::endl;
    std::cout << "被除数 = " << get<2>(result) << std::endl;

    std::cout << "\n--- 存储异质数据 ---" << std::endl << std::endl;

    using PersonInfo = Tuple<std::string, int, double>;
    PersonInfo person = make_tuple(std::string("Alice"), 25, 1.65);

    std::cout << "PersonInfo person = make_tuple(\"Alice\", 25, 1.65);" << std::endl;
    std::cout << "姓名: " << get<0>(person) << std::endl;
    std::cout << "年龄: " << get<1>(person) << std::endl;
    std::cout << "身高: " << get<2>(person) << " m" << std::endl;

    std::cout << "\ntuple 是轻量级的数据聚合工具" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ tuple 实现的关键技术:" << std::endl << std::endl;

    std::cout << "1. 递归继承" << std::endl;
    std::cout << "   • Tuple<Head, Tail...> : Tuple<Tail...>" << std::endl;
    std::cout << "   • 每层继承存储一个元素" << std::endl;

    std::cout << "\n2. 模板特化" << std::endl;
    std::cout << "   • 空 tuple 作为终止情况" << std::endl;
    std::cout << "   • 递归情况处理非空 tuple" << std::endl;

    std::cout << "\n3. 编译期递归" << std::endl;
    std::cout << "   • tuple_element<N> 递归计算类型" << std::endl;
    std::cout << "   • get<N> 递归访问元素" << std::endl;

    std::cout << "\n4. 完美转发" << std::endl;
    std::cout << "   • 构造函数使用 std::forward" << std::endl;
    std::cout << "   • 避免不必要的拷贝" << std::endl;

    std::cout << "\n\n⚠️  std::tuple 的额外特性:" << std::endl << std::endl;

    std::cout << "1. 比较运算符" << std::endl;
    std::cout << "   • operator==, operator<, 等" << std::endl;

    std::cout << "\n2. std::tie" << std::endl;
    std::cout << "   • 创建左值引用的 tuple" << std::endl;
    std::cout << "   • 用于解包" << std::endl;

    std::cout << "\n3. std::tuple_cat" << std::endl;
    std::cout << "   • 连接多个 tuple" << std::endl;

    std::cout << "\n4. std::apply (C++17)" << std::endl;
    std::cout << "   • 将 tuple 展开为函数参数" << std::endl;

    std::cout << "\n5. 结构化绑定 (C++17)" << std::endl;
    std::cout << "   • auto [a, b, c] = tuple;" << std::endl;

    std::cout << "\n\n💡 设计模式:" << std::endl;
    std::cout << "  • 递归继承：每层存储一个元素" << std::endl;
    std::cout << "  • 编译期递归：索引计算和类型推导" << std::endl;
    std::cout << "  • 标签分发：使用 integral_constant" << std::endl;
    std::cout << "  • SFINAE：enable_if 控制重载" << std::endl;

    std::cout << "\ntuple 是可变参数模板的经典应用！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 实现 tuple ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateSimpleTuple();
    demonstrateTupleSize();
    demonstrateTupleElement();
    demonstrateGet();
    demonstrateMakeTuple();
    demonstrateBetterTuple();
    demonstratePrintTuple();
    demonstratePracticalUse();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. tuple 通过递归继承实现" << std::endl;
    std::cout << "2. Tuple<Head, Tail...> : Tuple<Tail...>" << std::endl;
    std::cout << "3. 空 tuple Tuple<> 作为递归终止" << std::endl;
    std::cout << "4. tuple_size 获取元素个数" << std::endl;
    std::cout << "5. tuple_element<N> 获取第 N 个元素的类型" << std::endl;
    std::cout << "6. get<N> 通过编译期递归访问元素" << std::endl;
    std::cout << "7. make_tuple 工厂函数自动推导类型" << std::endl;
    std::cout << "8. 可变参数模板 + 递归 = 强大抽象" << std::endl;
    std::cout << "\ntuple：可变参数模板的杰作！" << std::endl;

    return 0;
}
