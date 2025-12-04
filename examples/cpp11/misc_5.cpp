/**
 * 示例: cpp11_misc_5.cpp
 * 主题: 其他特性 - tuple 元组
 *
 * 知识点:
 * - std::tuple 基本用法
 * - make_tuple 创建
 * - get<> 访问元素
 * - tie 解包
 * - tuple_size 和 tuple_element
 * - tuple 比较
 * - 函数返回多值
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_misc_5
 */

#include <iostream>
#include <tuple>
#include <string>
#include <vector>
#include <functional>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("tuple 元组基础");

    std::cout << "std::tuple:" << std::endl;
    std::cout << "• 固定大小的异构容器" << std::endl;
    std::cout << "• 可存储不同类型元素" << std::endl;
    std::cout << "• 编译期确定类型和数量" << std::endl;
    std::cout << "• <tuple> 头文件" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "std::tuple<int, double, std::string> t(1, 2.5, \"hello\");" << std::endl;
    std::cout << "auto t2 = std::make_tuple(1, 2.5, \"hello\");" << std::endl;
}

// ============ 创建和访问 ============

void demonstrateCreate() {
    printSeparator("创建和访问");

    std::cout << "--- 直接构造 ---" << std::endl << std::endl;

    std::tuple<int, double, std::string> t1(42, 3.14, "hello");

    std::cout << "tuple<int, double, string> t1(42, 3.14, \"hello\")" << std::endl;
    std::cout << "get<0>(t1): " << std::get<0>(t1) << std::endl;
    std::cout << "get<1>(t1): " << std::get<1>(t1) << std::endl;
    std::cout << "get<2>(t1): " << std::get<2>(t1) << std::endl;

    std::cout << "\n--- make_tuple ---" << std::endl << std::endl;

    auto t2 = std::make_tuple(100, 'A', true);

    std::cout << "auto t2 = make_tuple(100, 'A', true)" << std::endl;
    std::cout << "get<0>(t2): " << std::get<0>(t2) << std::endl;
    std::cout << "get<1>(t2): " << std::get<1>(t2) << std::endl;
    std::cout << "get<2>(t2): " << std::boolalpha << std::get<2>(t2) << std::endl;

    std::cout << "\n--- 修改元素 ---" << std::endl << std::endl;

    std::get<0>(t1) = 100;
    std::cout << "get<0>(t1) = 100 后: " << std::get<0>(t1) << std::endl;
}

// ============ tie 解包 ============

void demonstrateTie() {
    printSeparator("tie 解包");

    std::cout << "std::tie 将 tuple 解包到变量" << std::endl << std::endl;

    auto t = std::make_tuple(42, 3.14, "hello");

    int i;
    double d;
    std::string s;

    std::tie(i, d, s) = t;

    std::cout << "auto t = make_tuple(42, 3.14, \"hello\")" << std::endl;
    std::cout << "tie(i, d, s) = t" << std::endl;
    std::cout << "i = " << i << std::endl;
    std::cout << "d = " << d << std::endl;
    std::cout << "s = " << s << std::endl;

    std::cout << "\n--- 忽略某些元素 ---" << std::endl << std::endl;

    int x;
    std::string str;
    std::tie(x, std::ignore, str) = t;

    std::cout << "tie(x, std::ignore, str) = t" << std::endl;
    std::cout << "x = " << x << ", str = " << str << std::endl;
}

// ============ 返回多值 ============

std::tuple<bool, std::string, int> processData(int input) {
    if (input < 0) {
        return std::make_tuple(false, "输入不能为负数", 0);
    }
    return std::make_tuple(true, "处理成功", input * 2);
}

void demonstrateMultiReturn() {
    printSeparator("函数返回多值");

    std::cout << "tuple 用于返回多个值" << std::endl << std::endl;

    std::cout << "tuple<bool, string, int> processData(int input);" << std::endl;

    std::cout << "\n--- 测试正数 ---" << std::endl << std::endl;

    bool success;
    std::string msg;
    int result;

    std::tie(success, msg, result) = processData(10);

    std::cout << "processData(10):" << std::endl;
    std::cout << "  成功: " << std::boolalpha << success << std::endl;
    std::cout << "  消息: " << msg << std::endl;
    std::cout << "  结果: " << result << std::endl;

    std::cout << "\n--- 测试负数 ---" << std::endl << std::endl;

    std::tie(success, msg, result) = processData(-5);

    std::cout << "processData(-5):" << std::endl;
    std::cout << "  成功: " << success << std::endl;
    std::cout << "  消息: " << msg << std::endl;
}

// ============ tuple 元信息 ============

void demonstrateMetaInfo() {
    printSeparator("tuple 元信息");

    using MyTuple = std::tuple<int, double, std::string>;

    std::cout << "tuple<int, double, string>" << std::endl << std::endl;

    std::cout << "tuple_size: " << std::tuple_size<MyTuple>::value << std::endl;

    std::cout << "\ntuple_element:" << std::endl;
    std::cout << "  类型 0: " << typeid(std::tuple_element<0, MyTuple>::type).name() << std::endl;
    std::cout << "  类型 1: " << typeid(std::tuple_element<1, MyTuple>::type).name() << std::endl;
    std::cout << "  类型 2: " << typeid(std::tuple_element<2, MyTuple>::type).name() << std::endl;
}

// ============ tuple 比较 ============

void demonstrateComparison() {
    printSeparator("tuple 比较");

    auto t1 = std::make_tuple(1, 2, 3);
    auto t2 = std::make_tuple(1, 2, 3);
    auto t3 = std::make_tuple(1, 2, 4);
    auto t4 = std::make_tuple(2, 1, 1);

    std::cout << "t1 = (1, 2, 3)" << std::endl;
    std::cout << "t2 = (1, 2, 3)" << std::endl;
    std::cout << "t3 = (1, 2, 4)" << std::endl;
    std::cout << "t4 = (2, 1, 1)" << std::endl << std::endl;

    std::cout << "t1 == t2: " << std::boolalpha << (t1 == t2) << std::endl;
    std::cout << "t1 < t3: " << (t1 < t3) << " (字典序比较)" << std::endl;
    std::cout << "t1 < t4: " << (t1 < t4) << " (第一个元素决定)" << std::endl;
}

// ============ tuple_cat 合并 ============

void demonstrateTupleCat() {
    printSeparator("tuple_cat 合并");

    auto t1 = std::make_tuple(1, 2);
    auto t2 = std::make_tuple("hello", 3.14);
    auto t3 = std::tuple_cat(t1, t2);

    std::cout << "t1 = (1, 2)" << std::endl;
    std::cout << "t2 = (\"hello\", 3.14)" << std::endl;
    std::cout << "t3 = tuple_cat(t1, t2)" << std::endl << std::endl;

    std::cout << "t3 元素:" << std::endl;
    std::cout << "  [0]: " << std::get<0>(t3) << std::endl;
    std::cout << "  [1]: " << std::get<1>(t3) << std::endl;
    std::cout << "  [2]: " << std::get<2>(t3) << std::endl;
    std::cout << "  [3]: " << std::get<3>(t3) << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 返回多值用 tuple" << std::endl;
    std::cout << "   比 out 参数更清晰" << std::endl;

    std::cout << "\n2. 用 tie 解包" << std::endl;
    std::cout << "   比 get<> 更简洁" << std::endl;

    std::cout << "\n3. 用 auto 接收 make_tuple" << std::endl;
    std::cout << "   避免重复写类型" << std::endl;

    std::cout << "\n4. 简单情况考虑 struct" << std::endl;
    std::cout << "   有意义的字段名更好" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. get<> 索引必须是常量" << std::endl;
    std::cout << "   不能是运行时变量" << std::endl;

    std::cout << "\n2. 元素没有名字" << std::endl;
    std::cout << "   可读性不如 struct" << std::endl;

    std::cout << "\n3. C++17 有结构化绑定" << std::endl;
    std::cout << "   auto [a, b, c] = tuple" << std::endl;

    std::cout << "\ntuple：灵活的数据组合方式！" << std::endl;
}

int main() {
    std::cout << "=== C++11: tuple 元组 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateCreate();
    demonstrateTie();
    demonstrateMultiReturn();
    demonstrateMetaInfo();
    demonstrateComparison();
    demonstrateTupleCat();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. tuple 存储异构数据" << std::endl;
    std::cout << "2. make_tuple 创建" << std::endl;
    std::cout << "3. get<N> 访问元素" << std::endl;
    std::cout << "4. tie 解包到变量" << std::endl;
    std::cout << "5. std::ignore 忽略元素" << std::endl;
    std::cout << "6. 适合函数返回多值" << std::endl;
    std::cout << "\ntuple：类型安全的数据组合！" << std::endl;

    return 0;
}
