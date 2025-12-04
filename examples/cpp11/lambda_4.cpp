/**
 * 示例: cpp11_lambda_4.cpp
 * 主题: Lambda 与函数对象
 *
 * 知识点:
 * - Lambda 的本质是函数对象
 * - 编译器如何实现 Lambda
 * - Lambda vs 函数对象 vs 函数指针
 * - std::function 存储可调用对象
 * - 性能比较
 * - 选择合适的方式
 *
 * 编译运行:
 * make cpp11_lambda_4
 */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <functional>
#include <chrono>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateLambdaEssence() {
    printSeparator("Lambda 的本质");

    std::cout << "Lambda 本质上是函数对象（仿函数）的语法糖" << std::endl << std::endl;

    std::cout << "--- Lambda 代码 ---" << std::endl << std::endl;

    std::cout << "int x = 10;" << std::endl;
    std::cout << "auto lambda = [x](int y) { return x + y; };" << std::endl;
    std::cout << "lambda(5);  // 返回 15" << std::endl;

    int x = 10;
    auto lambda = [x](int y) { return x + y; };
    std::cout << "\n结果: " << lambda(5) << std::endl;

    std::cout << "\n--- 等价的函数对象 ---" << std::endl << std::endl;

    std::cout << "class __LambdaClass {" << std::endl;
    std::cout << "    int x_;  // 捕获的变量" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    __LambdaClass(int x) : x_(x) {}" << std::endl;
    std::cout << "    int operator()(int y) const {" << std::endl;
    std::cout << "        return x_ + y;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    // 等价的函数对象
    class LambdaEquivalent {
        int x_;
    public:
        LambdaEquivalent(int x) : x_(x) {}
        int operator()(int y) const {
            return x_ + y;
        }
    };

    LambdaEquivalent functor(x);
    std::cout << "\n函数对象结果: " << functor(5) << std::endl;

    std::cout << "\n⭐ 编译器将 Lambda 转换为匿名类" << std::endl;
}

// 函数
int add_function(int a, int b) {
    return a + b;
}

// 函数对象
struct AddFunctor {
    int operator()(int a, int b) const {
        return a + b;
    }
};

void demonstrateComparison() {
    printSeparator("三种方式对比");

    std::cout << "--- 1. 普通函数 ---" << std::endl << std::endl;

    std::cout << "int add_function(int a, int b) {" << std::endl;
    std::cout << "    return a + b;" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << "add_function(3, 4) = " << add_function(3, 4) << std::endl;

    std::cout << "\n--- 2. 函数对象 ---" << std::endl << std::endl;

    std::cout << "struct AddFunctor {" << std::endl;
    std::cout << "    int operator()(int a, int b) const {" << std::endl;
    std::cout << "        return a + b;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;
    AddFunctor functor;
    std::cout << "AddFunctor()(3, 4) = " << functor(3, 4) << std::endl;

    std::cout << "\n--- 3. Lambda ---" << std::endl << std::endl;

    auto add_lambda = [](int a, int b) { return a + b; };
    std::cout << "auto add_lambda = [](int a, int b) { return a + b; };" << std::endl;
    std::cout << "add_lambda(3, 4) = " << add_lambda(3, 4) << std::endl;

    std::cout << "\n--- 特点对比 ---" << std::endl << std::endl;

    std::cout << "┌────────────┬─────────┬────────────┬────────────┐" << std::endl;
    std::cout << "│  特点      │ 普通函数│ 函数对象   │  Lambda    │" << std::endl;
    std::cout << "├────────────┼─────────┼────────────┼────────────┤" << std::endl;
    std::cout << "│ 状态       │  无     │  可以有    │  可以有    │" << std::endl;
    std::cout << "│ 定义位置   │  全局   │  需定义类  │  就地      │" << std::endl;
    std::cout << "│ 类型       │  已知   │  已知      │  匿名      │" << std::endl;
    std::cout << "│ 函数指针   │  可转换 │  不能      │  无捕获可以│" << std::endl;
    std::cout << "│ 可内联     │  可能   │  通常可以  │  通常可以  │" << std::endl;
    std::cout << "└────────────┴─────────┴────────────┴────────────┘" << std::endl;
}

void demonstrateStatefulFunctor() {
    printSeparator("有状态的函数对象");

    std::cout << "--- 函数对象可以有状态 ---" << std::endl << std::endl;

    // 计数器函数对象
    struct Counter {
        int count_ = 0;
        int operator()() {
            return ++count_;
        }
    };

    Counter counter;
    std::cout << "Counter counter;" << std::endl;
    std::cout << "counter() = " << counter() << std::endl;
    std::cout << "counter() = " << counter() << std::endl;
    std::cout << "counter() = " << counter() << std::endl;

    std::cout << "\n--- 等价的 Lambda (mutable) ---" << std::endl << std::endl;

    auto lambdaCounter = [count = 0]() mutable {
        return ++count;
    };

    std::cout << "auto counter = [count = 0]() mutable { return ++count; };" << std::endl;
    std::cout << "counter() = " << lambdaCounter() << std::endl;
    std::cout << "counter() = " << lambdaCounter() << std::endl;
    std::cout << "counter() = " << lambdaCounter() << std::endl;

    std::cout << "\n--- 累加器示例 ---" << std::endl << std::endl;

    struct Accumulator {
        int sum_ = 0;
        void operator()(int n) {
            sum_ += n;
        }
    };

    std::vector<int> vec{1, 2, 3, 4, 5};
    Accumulator acc = std::for_each(vec.begin(), vec.end(), Accumulator());
    std::cout << "使用函数对象累加: " << acc.sum_ << std::endl;

    int sum = 0;
    std::for_each(vec.begin(), vec.end(), [&sum](int n) { sum += n; });
    std::cout << "使用 Lambda 累加: " << sum << std::endl;
}

void demonstrateStdFunction() {
    printSeparator("std::function");

    std::cout << "std::function 可以存储任何可调用对象：" << std::endl << std::endl;

    std::cout << "--- 存储不同类型 ---" << std::endl << std::endl;

    // 存储普通函数
    std::function<int(int, int)> f1 = add_function;
    std::cout << "存储函数: f1(3, 4) = " << f1(3, 4) << std::endl;

    // 存储函数对象
    std::function<int(int, int)> f2 = AddFunctor();
    std::cout << "存储函数对象: f2(3, 4) = " << f2(3, 4) << std::endl;

    // 存储 Lambda
    std::function<int(int, int)> f3 = [](int a, int b) { return a + b; };
    std::cout << "存储 Lambda: f3(3, 4) = " << f3(3, 4) << std::endl;

    // 存储有捕获的 Lambda
    int base = 10;
    std::function<int(int)> f4 = [base](int x) { return base + x; };
    std::cout << "存储有捕获的 Lambda: f4(5) = " << f4(5) << std::endl;

    std::cout << "\n--- 回调机制 ---" << std::endl << std::endl;

    auto execute = [](std::function<void()> callback) {
        std::cout << "  执行回调..." << std::endl;
        callback();
    };

    execute([]() { std::cout << "  回调 1 执行" << std::endl; });
    execute([]() { std::cout << "  回调 2 执行" << std::endl; });

    std::cout << "\n--- 存储到容器 ---" << std::endl << std::endl;

    std::vector<std::function<int(int, int)>> operations;
    operations.push_back([](int a, int b) { return a + b; });
    operations.push_back([](int a, int b) { return a - b; });
    operations.push_back([](int a, int b) { return a * b; });

    int x = 10, y = 3;
    std::cout << "对 " << x << " 和 " << y << " 执行操作:" << std::endl;
    for (const auto& op : operations) {
        std::cout << "  结果: " << op(x, y) << std::endl;
    }
}

void demonstrateFunctionPointer() {
    printSeparator("函数指针");

    std::cout << "无捕获的 Lambda 可以转换为函数指针：" << std::endl << std::endl;

    std::cout << "--- 转换示例 ---" << std::endl << std::endl;

    // Lambda 到函数指针
    int (*fp)(int, int) = [](int a, int b) { return a + b; };
    std::cout << "int (*fp)(int, int) = [](int a, int b) { return a + b; };" << std::endl;
    std::cout << "fp(3, 4) = " << fp(3, 4) << std::endl;

    std::cout << "\n--- C 风格回调 ---" << std::endl << std::endl;

    // 模拟 C 风格 API
    auto c_style_api = [](int (*callback)(int)) {
        return callback(42);
    };

    int result = c_style_api([](int x) { return x * 2; });
    std::cout << "C 风格 API 结果: " << result << std::endl;

    std::cout << "\n--- 有捕获则不能转换 ---" << std::endl << std::endl;

    int n = 10;
    auto capturedLambda = [n](int x) { return x + n; };
    // int (*fp2)(int) = capturedLambda;  // 错误！
    std::cout << "// int (*fp)(int) = [n](int x) { return x + n; };  // 错误！" << std::endl;
    std::cout << "有捕获的 Lambda 需要存储状态，不能转为函数指针" << std::endl;

    (void)capturedLambda;  // 避免警告
}

void demonstratePerformance() {
    printSeparator("性能考虑");

    std::cout << "性能对比：" << std::endl << std::endl;

    std::cout << "1. Lambda 和函数对象" << std::endl;
    std::cout << "   • 编译器通常可以内联" << std::endl;
    std::cout << "   • 性能接近原生代码" << std::endl;
    std::cout << "   • 无额外开销" << std::endl;

    std::cout << "\n2. std::function" << std::endl;
    std::cout << "   • 有类型擦除开销" << std::endl;
    std::cout << "   • 可能有堆分配" << std::endl;
    std::cout << "   • 间接调用，难以内联" << std::endl;
    std::cout << "   • 灵活性换取一些性能" << std::endl;

    std::cout << "\n3. 函数指针" << std::endl;
    std::cout << "   • 间接调用" << std::endl;
    std::cout << "   • 通常不能内联" << std::endl;
    std::cout << "   • 与 C 代码兼容" << std::endl;

    std::cout << "\n--- 性能建议 ---" << std::endl << std::endl;

    std::cout << "• 模板参数（编译时确定）：最快" << std::endl;
    std::cout << "  template<typename Func>" << std::endl;
    std::cout << "  void process(Func f) { f(); }" << std::endl;

    std::cout << "\n• Lambda 直接传递：快" << std::endl;
    std::cout << "  sort(v.begin(), v.end(), [](int a, int b) { ... });" << std::endl;

    std::cout << "\n• std::function：灵活但有开销" << std::endl;
    std::cout << "  void setCallback(std::function<void()> cb);" << std::endl;

    std::cout << "\n⭐ 优先使用模板和 Lambda，需要存储时用 std::function" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 何时使用 Lambda：" << std::endl << std::endl;

    std::cout << "1. STL 算法的谓词/操作" << std::endl;
    std::cout << "   sort(v.begin(), v.end(), [](int a, int b) { return a > b; });" << std::endl;

    std::cout << "\n2. 短小的回调" << std::endl;
    std::cout << "   button.onClick([]() { doAction(); });" << std::endl;

    std::cout << "\n3. 需要捕获局部变量" << std::endl;
    std::cout << "   int threshold = 5;" << std::endl;
    std::cout << "   find_if(v.begin(), v.end(), [threshold](int n) { ... });" << std::endl;

    std::cout << "\n✅ 何时使用函数对象：" << std::endl << std::endl;

    std::cout << "1. 需要重用的复杂逻辑" << std::endl;
    std::cout << "   struct ComplexPredicate { ... };" << std::endl;

    std::cout << "\n2. 需要多个重载的 operator()" << std::endl;
    std::cout << "   struct MultiOp { void operator()(int); void operator()(string); };" << std::endl;

    std::cout << "\n3. 需要额外的成员函数" << std::endl;
    std::cout << "   struct Processor { void process(); void reset(); };" << std::endl;

    std::cout << "\n✅ 何时使用 std::function：" << std::endl << std::endl;

    std::cout << "1. 需要存储可调用对象" << std::endl;
    std::cout << "   class Button { std::function<void()> onClick_; };" << std::endl;

    std::cout << "\n2. 运行时多态的回调" << std::endl;
    std::cout << "   std::vector<std::function<void()>> callbacks;" << std::endl;

    std::cout << "\n3. 函数参数需要接受不同类型的可调用对象" << std::endl;
    std::cout << "   void execute(std::function<int(int)> f);" << std::endl;

    std::cout << "\n\n⭐ 总结：" << std::endl;
    std::cout << "  • Lambda：简洁、就地、高效" << std::endl;
    std::cout << "  • 函数对象：可重用、有状态" << std::endl;
    std::cout << "  • std::function：灵活、可存储、有开销" << std::endl;
    std::cout << "  • 函数指针：C 兼容、无状态" << std::endl;
}

int main() {
    std::cout << "=== C++11: Lambda 与函数对象 ===" << std::endl;

    demonstrateLambdaEssence();
    demonstrateComparison();
    demonstrateStatefulFunctor();
    demonstrateStdFunction();
    demonstrateFunctionPointer();
    demonstratePerformance();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. Lambda 本质是编译器生成的函数对象" << std::endl;
    std::cout << "2. 捕获变量成为类的成员" << std::endl;
    std::cout << "3. operator() 实现调用语义" << std::endl;
    std::cout << "4. std::function 可存储任何可调用对象" << std::endl;
    std::cout << "5. 无捕获 Lambda 可转为函数指针" << std::endl;
    std::cout << "6. Lambda 和函数对象通常可以内联" << std::endl;
    std::cout << "7. std::function 有类型擦除开销" << std::endl;
    std::cout << "8. 根据场景选择合适的方式" << std::endl;

    return 0;
}
