/**
 * 示例: cpp14_lambda_2.cpp
 * 主题: 泛型 Lambda - 与模板配合
 *
 * 知识点:
 * - 泛型 lambda 在模板中使用
 * - 作为模板参数
 * - 类型推导规则
 * - 与函数模板对比
 * - STL 容器和算法
 * - 嵌套泛型 lambda
 * - decltype 与 auto
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_lambda_2
 */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("泛型 Lambda 与模板");

    std::cout << "泛型 lambda 可以与模板无缝配合:" << std::endl;
    std::cout << "• 作为模板函数参数" << std::endl;
    std::cout << "• 在模板类中使用" << std::endl;
    std::cout << "• 类型自动推导" << std::endl;
    std::cout << "• 简化模板代码" << std::endl;

    std::cout << "\n--- 与函数模板对比 ---" << std::endl << std::endl;

    std::cout << "函数模板:" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void process(T value) { ... }" << std::endl;

    std::cout << "\n泛型 lambda:" << std::endl;
    std::cout << "auto process = [](auto value) { ... };" << std::endl;

    std::cout << "\n两者都实现泛型，lambda 更灵活" << std::endl;
}

// ============ 作为模板参数 ============

template<typename Func>
void applyToInts(Func func) {
    std::vector<int> data = {1, 2, 3, 4, 5};
    for (int x : data) {
        func(x);
    }
}

template<typename Func>
void applyToStrings(Func func) {
    std::vector<std::string> data = {"hello", "world", "cpp14"};
    for (const auto& s : data) {
        func(s);
    }
}

template<typename Container, typename Func>
void processContainer(const Container& cont, Func func) {
    for (const auto& item : cont) {
        func(item);
    }
}

void demonstrateAsTemplateParam() {
    printSeparator("作为模板参数");

    std::cout << "--- 传递给模板函数 ---" << std::endl << std::endl;

    auto printer = [](const auto& value) {
        std::cout << "  " << value << std::endl;
    };

    std::cout << "auto printer = [](const auto& value) { cout << value; };" << std::endl << std::endl;

    std::cout << "applyToInts(printer):" << std::endl;
    applyToInts(printer);

    std::cout << "\napplyToStrings(printer):" << std::endl;
    applyToStrings(printer);

    std::cout << "\n--- 通用容器处理 ---" << std::endl << std::endl;

    std::vector<int> ints = {10, 20, 30};
    std::vector<double> doubles = {1.1, 2.2, 3.3};

    auto square_printer = [](const auto& x) {
        std::cout << "  " << x * x << std::endl;
    };

    std::cout << "int 容器:" << std::endl;
    processContainer(ints, square_printer);

    std::cout << "\ndouble 容器:" << std::endl;
    processContainer(doubles, square_printer);

    std::cout << "\n一个 lambda 用于所有容器类型" << std::endl;
}

// ============ 返回泛型 Lambda ============

template<typename Op>
auto makeTransformer(Op op) {
    return [op](auto x) {
        return op(x, x);
    };
}

auto makeAdder(int base) {
    return [base](auto x) {
        return x + base;
    };
}

void demonstrateReturnLambda() {
    printSeparator("返回泛型 Lambda");

    std::cout << "--- 工厂函数 ---" << std::endl << std::endl;

    auto add5 = makeAdder(5);

    std::cout << "auto add5 = makeAdder(5);" << std::endl;
    std::cout << "add5(10) = " << add5(10) << "      // int" << std::endl;
    std::cout << "add5(2.5) = " << add5(2.5) << "    // double" << std::endl;

    std::cout << "\n--- 组合操作 ---" << std::endl << std::endl;

    auto multiply_op = [](auto a, auto b) { return a * b; };
    auto square = makeTransformer(multiply_op);

    std::cout << "auto square = makeTransformer(multiply_op);" << std::endl;
    std::cout << "square(5) = " << square(5) << std::endl;
    std::cout << "square(3.5) = " << square(3.5) << std::endl;

    std::cout << "\n返回的 lambda 继承泛型特性" << std::endl;
}

// ============ decltype 与类型推导 ============

template<typename Func, typename T>
auto applyAndGet(Func func, T value) -> decltype(func(value)) {
    return func(value);
}

template<typename Func>
void printResultType(Func func) {
    auto result_int = func(42);
    auto result_double = func(3.14);

    std::cout << "  func(42) 类型: "
              << (std::is_same<decltype(result_int), int>::value ? "int" : "其他")
              << ", 值: " << result_int << std::endl;

    std::cout << "  func(3.14) 类型: "
              << (std::is_same<decltype(result_double), double>::value ? "double" : "其他")
              << ", 值: " << result_double << std::endl;
}

void demonstrateDecltype() {
    printSeparator("decltype 与类型推导");

    std::cout << "--- 推导返回类型 ---" << std::endl << std::endl;

    auto doubler = [](auto x) { return x * 2; };

    std::cout << "auto doubler = [](auto x) { return x * 2; };" << std::endl << std::endl;

    std::cout << "使用 decltype 推导:" << std::endl;
    printResultType(doubler);

    std::cout << "\n--- 精确类型匹配 ---" << std::endl << std::endl;

    auto result1 = applyAndGet(doubler, 10);
    auto result2 = applyAndGet(doubler, 2.5);

    std::cout << "applyAndGet(doubler, 10) = " << result1 << "  // int" << std::endl;
    std::cout << "applyAndGet(doubler, 2.5) = " << result2 << " // double" << std::endl;

    std::cout << "\ndecltype 保持精确类型信息" << std::endl;
}

// ============ 嵌套泛型 Lambda ============

void demonstrateNested() {
    printSeparator("嵌套泛型 Lambda");

    std::cout << "--- 外层和内层都泛型 ---" << std::endl << std::endl;

    auto outer = [](auto x) {
        return [x](auto y) {
            return x + y;
        };
    };

    std::cout << "auto outer = [](auto x) {" << std::endl;
    std::cout << "    return [x](auto y) { return x + y; };" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    auto add10 = outer(10);
    auto add_hello = outer(std::string("Hello"));

    std::cout << "add10(5) = " << add10(5) << "               // int + int" << std::endl;
    std::cout << "add10(2.5) = " << add10(2.5) << "           // int + double" << std::endl;
    std::cout << "add_hello(\" World\") = " << add_hello(" World") << " // string + string" << std::endl;

    std::cout << "\n--- 创建操作表 ---" << std::endl << std::endl;

    auto make_binary_op = [](auto op) {
        return [op](auto a, auto b) {
            return op(a, b);
        };
    };

    auto add = make_binary_op([](auto x, auto y) { return x + y; });
    auto multiply = make_binary_op([](auto x, auto y) { return x * y; });

    std::cout << "add(3, 4) = " << add(3, 4) << std::endl;
    std::cout << "multiply(3, 4) = " << multiply(3, 4) << std::endl;
    std::cout << "add(1.5, 2.5) = " << add(1.5, 2.5) << std::endl;

    std::cout << "\n嵌套 lambda 增强灵活性" << std::endl;
}

// ============ 与 STL 深度集成 ============

template<typename T>
class Container {
public:
    void add(const T& value) {
        data_.push_back(value);
    }

    template<typename Func>
    void forEach(Func func) const {
        for (const auto& item : data_) {
            func(item);
        }
    }

    template<typename Func>
    Container<T> transform(Func func) const {
        Container<T> result;
        for (const auto& item : data_) {
            result.add(func(item));
        }
        return result;
    }

private:
    std::vector<T> data_;
};

void demonstrateSTLIntegration() {
    printSeparator("与 STL 深度集成");

    std::cout << "--- 自定义容器 ---" << std::endl << std::endl;

    Container<int> ints;
    ints.add(1);
    ints.add(2);
    ints.add(3);

    auto printer = [](const auto& x) {
        std::cout << x << " ";
    };

    std::cout << "int 容器: ";
    ints.forEach(printer);
    std::cout << std::endl;

    std::cout << "\n--- transform ---" << std::endl << std::endl;

    auto doubled = ints.transform([](auto x) { return x * 2; });

    std::cout << "翻倍后: ";
    doubled.forEach(printer);
    std::cout << std::endl;

    std::cout << "\n--- 多阶段处理 ---" << std::endl << std::endl;

    std::vector<int> data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    auto is_even = [](auto x) { return x % 2 == 0; };
    auto square = [](auto x) { return x * x; };

    std::vector<int> evens;
    std::copy_if(data.begin(), data.end(), std::back_inserter(evens), is_even);

    std::vector<int> squares;
    std::transform(evens.begin(), evens.end(), std::back_inserter(squares), square);

    std::cout << "偶数的平方: ";
    std::for_each(squares.begin(), squares.end(), printer);
    std::cout << std::endl;

    std::cout << "\n泛型 lambda 简化 STL 操作" << std::endl;
}

// ============ 类型萃取与约束 ============

template<typename Func>
void callWithDifferentTypes(Func func) {
    std::cout << "  func(42): " << func(42) << std::endl;
    std::cout << "  func(3.14): " << func(3.14) << std::endl;
    std::cout << "  func(\"text\"): " << func("text") << std::endl;
}

template<typename Func, typename T>
auto safeCall(Func func, T value) -> typename std::enable_if<
    std::is_arithmetic<T>::value,
    decltype(func(value))
>::type {
    return func(value);
}

void demonstrateTypeTraits() {
    printSeparator("类型萃取与约束");

    std::cout << "--- 多类型测试 ---" << std::endl << std::endl;

    auto to_string = [](const auto& x) -> std::string {
        return std::to_string(x);
    };

    std::cout << "auto to_string = [](const auto& x) -> string {" << std::endl;
    std::cout << "    return std::to_string(x);" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "to_string(42) = " << to_string(42) << std::endl;
    std::cout << "to_string(3.14) = " << to_string(3.14) << std::endl;

    std::cout << "\n--- SFINAE 约束 ---" << std::endl << std::endl;

    auto doubler = [](auto x) { return x * 2; };

    std::cout << "只接受算术类型的 safe Call:" << std::endl;
    std::cout << "safeCall(doubler, 10) = " << safeCall(doubler, 10) << std::endl;
    std::cout << "safeCall(doubler, 3.14) = " << safeCall(doubler, 3.14) << std::endl;

    // safeCall(doubler, "text");  // 编译错误：SFINAE

    std::cout << "\n结合类型萃取约束使用" << std::endl;
}

// ============ 实际应用 ============

template<typename T>
class DataProcessor {
public:
    void addData(const T& value) {
        data_.push_back(value);
    }

    template<typename FilterFunc, typename TransformFunc>
    std::vector<T> process(FilterFunc filter, TransformFunc transform) {
        std::vector<T> result;
        for (const auto& item : data_) {
            if (filter(item)) {
                result.push_back(transform(item));
            }
        }
        return result;
    }

private:
    std::vector<T> data_;
};

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- 数据处理管道 ---" << std::endl << std::endl;

    DataProcessor<int> processor;
    for (int i = 1; i <= 10; ++i) {
        processor.addData(i);
    }

    auto is_even = [](auto x) { return x % 2 == 0; };
    auto square = [](auto x) { return x * x; };

    auto result = processor.process(is_even, square);

    std::cout << "偶数的平方: ";
    for (int x : result) {
        std::cout << x << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- 灵活的比较 ---" << std::endl << std::endl;

    std::vector<int> nums = {3, 1, 4, 1, 5, 9, 2, 6};

    auto by_value = [](const auto& a, const auto& b) {
        return a < b;
    };

    auto by_abs = [](const auto& a, const auto& b) {
        return std::abs(a) < std::abs(b);
    };

    std::sort(nums.begin(), nums.end(), by_value);
    std::cout << "按值排序: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << std::endl;

    std::vector<int> nums2 = {-5, 2, -8, 1, -3};
    std::sort(nums2.begin(), nums2.end(), by_abs);
    std::cout << "按绝对值: ";
    for (int n : nums2) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n泛型 lambda 提升代码复用性" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 作为模板函数参数" << std::endl;
    std::cout << "   简化模板接口" << std::endl;

    std::cout << "\n2. 嵌套使用增强表达力" << std::endl;
    std::cout << "   但注意可读性" << std::endl;

    std::cout << "\n3. 结合 decltype 推导类型" << std::endl;
    std::cout << "   确保类型正确" << std::endl;

    std::cout << "\n4. 配合 type_traits 约束" << std::endl;
    std::cout << "   SFINAE 和 enable_if" << std::endl;

    std::cout << "\n5. 优先使用 const auto&" << std::endl;
    std::cout << "   避免不必要的拷贝" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 嵌套不要太深" << std::endl;
    std::cout << "   影响可读性" << std::endl;

    std::cout << "\n2. 注意类型推导规则" << std::endl;
    std::cout << "   auto 去除引用和 const" << std::endl;

    std::cout << "\n3. 显式指定返回类型" << std::endl;
    std::cout << "   必要时使用 -> 语法" << std::endl;

    std::cout << "\n4. 避免过度泛化" << std::endl;
    std::cout << "   明确类型更好时就用明确类型" << std::endl;

    std::cout << "\n5. 考虑编译时间" << std::endl;
    std::cout << "   模板实例化有开销" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 模板函数参数" << std::endl;
    std::cout << "  • 容器操作" << std::endl;
    std::cout << "  • 算法谓词" << std::endl;
    std::cout << "  • 类型擦除" << std::endl;

    std::cout << "\n泛型 Lambda 与模板：完美组合！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 泛型 Lambda 与模板 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateAsTemplateParam();
    demonstrateReturnLambda();
    demonstrateDecltype();
    demonstrateNested();
    demonstrateSTLIntegration();
    demonstrateTypeTraits();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 泛型 lambda 作为模板参数" << std::endl;
    std::cout << "2. 可以从模板函数返回" << std::endl;
    std::cout << "3. decltype 推导精确类型" << std::endl;
    std::cout << "4. 支持嵌套泛型 lambda" << std::endl;
    std::cout << "5. 与 STL 无缝集成" << std::endl;
    std::cout << "6. 结合 type_traits 约束" << std::endl;
    std::cout << "7. 简化模板代码" << std::endl;
    std::cout << "8. 提升代码复用性" << std::endl;
    std::cout << "\n泛型 Lambda：模板编程的利器！" << std::endl;

    return 0;
}
