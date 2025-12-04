/**
 * 示例: cpp11_lambda_6.cpp
 * 主题: Lambda 高级技巧与陷阱
 *
 * 知识点:
 * - Lambda 的陷阱与常见错误
 * - Lambda 调试技巧
 * - Lambda 性能优化
 * - Lambda 与泛型编程
 * - 递归 Lambda
 * - Lambda 最佳实践总结
 *
 * 编译运行:
 * make cpp11_lambda_6
 */

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <memory>
#include <algorithm>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateCommonPitfalls() {
    printSeparator("常见陷阱");

    std::cout << "--- 陷阱 1: 捕获临时对象 ---" << std::endl << std::endl;

    std::cout << "❌ 危险代码：" << std::endl;
    std::cout << "std::function<void()> createBadLambda() {" << std::endl;
    std::cout << "    std::string str = \"local\";" << std::endl;
    std::cout << "    return [&str]() {" << std::endl;
    std::cout << "        cout << str;  // ❌ str 已销毁！" << std::endl;
    std::cout << "    };" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n✅ 正确代码：" << std::endl;
    std::cout << "std::function<void()> createGoodLambda() {" << std::endl;
    std::cout << "    std::string str = \"local\";" << std::endl;
    std::cout << "    return [str]() {" << std::endl;
    std::cout << "        cout << str;  // ✅ 值捕获，安全" << std::endl;
    std::cout << "    };" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 陷阱 2: this 指针失效 ---" << std::endl << std::endl;

    std::cout << "class Widget {" << std::endl;
    std::cout << "    int value_;" << std::endl;
    std::cout << "    std::function<int()> createGetter() {" << std::endl;
    std::cout << "        return [this]() { return value_; };  // ❌ this 可能失效" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n问题：如果 Widget 对象销毁，Lambda 持有悬空 this" << std::endl;

    std::cout << "\n解决：" << std::endl;
    std::cout << "• C++14: [*this] 值捕获对象" << std::endl;
    std::cout << "• C++11: [value = value_] 显式捕获成员" << std::endl;

    std::cout << "\n--- 陷阱 3: 意外的值捕获 ---" << std::endl << std::endl;

    int x = 10;
    auto lambda = [x]() {
        // x++;  // 错误！值捕获默认 const
        return x;
    };

    x = 100;  // 修改外部
    std::cout << "外部 x = " << x << std::endl;
    std::cout << "Lambda 看到 x = " << lambda() << " (捕获时的值)" << std::endl;

    std::cout << "\n--- 陷阱 4: [=] 隐式捕获太多 ---" << std::endl << std::endl;

    std::cout << "void func() {" << std::endl;
    std::cout << "    LargeObject obj1, obj2, obj3;  // 大对象" << std::endl;
    std::cout << "    auto lambda = [=]() {  // ❌ 捕获所有！" << std::endl;
    std::cout << "        return obj1.getValue();" << std::endl;
    std::cout << "    };" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n问题：[=] 捕获了所有对象，即使只用 obj1" << std::endl;

    std::cout << "\n✅ 显式捕获：" << std::endl;
    std::cout << "auto lambda = [&obj1]() { return obj1.getValue(); };" << std::endl;
}

void demonstrateLifetimeIssues() {
    printSeparator("生命周期问题");

    std::cout << "--- 问题场景 ---" << std::endl << std::endl;

    std::cout << "class Button {" << std::endl;
    std::cout << "    std::function<void()> onClick_;" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    void setOnClick(std::function<void()> f) { onClick_ = f; }" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;
    std::cout << "void setupButton(Button& btn) {" << std::endl;
    std::cout << "    int* data = new int(42);" << std::endl;
    std::cout << "    btn.setOnClick([data]() {" << std::endl;
    std::cout << "        cout << *data;  // ❌ 内存泄漏！" << std::endl;
    std::cout << "    });" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n问题：data 永远不会被 delete" << std::endl;

    std::cout << "\n--- 解决方案 ---" << std::endl << std::endl;

    std::cout << "1. 使用智能指针：" << std::endl;
    std::cout << "   auto data = make_shared<int>(42);" << std::endl;
    std::cout << "   btn.setOnClick([data]() { cout << *data; });" << std::endl;

    std::cout << "\n2. 不捕获动态内存：" << std::endl;
    std::cout << "   int value = 42;" << std::endl;
    std::cout << "   btn.setOnClick([value]() { cout << value; });" << std::endl;

    std::cout << "\n--- 示例：正确使用 shared_ptr ---" << std::endl << std::endl;

    auto data = std::make_shared<int>(42);
    auto lambda = [data]() {
        std::cout << "  访问共享数据: " << *data << std::endl;
    };

    lambda();
    std::cout << "data.use_count() = " << data.use_count() << std::endl;
}

void demonstrateRecursiveLambda() {
    printSeparator("递归 Lambda");

    std::cout << "Lambda 递归需要特殊处理：" << std::endl << std::endl;

    std::cout << "--- 错误方式 ---" << std::endl << std::endl;

    std::cout << "auto factorial = [](int n) {" << std::endl;
    std::cout << "    return n <= 1 ? 1 : n * factorial(n - 1);  // ❌ factorial 未定义" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 解决方案 1: std::function ---" << std::endl << std::endl;

    std::function<int(int)> factorial = [&factorial](int n) {
        return n <= 1 ? 1 : n * factorial(n - 1);
    };

    std::cout << "std::function<int(int)> factorial = [&factorial](int n) {" << std::endl;
    std::cout << "    return n <= 1 ? 1 : n * factorial(n - 1);" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "\nfactorial(5) = " << factorial(5) << std::endl;

    std::cout << "\n--- 解决方案 2: Y 组合子 ---" << std::endl << std::endl;

    auto Ycombinator = [](auto f) {
        return [f](auto... args) {
            return f(f, args...);
        };
    };

    auto fact = Ycombinator([](auto self, int n) -> int {
        return n <= 1 ? 1 : n * self(self, n - 1);
    });

    std::cout << "使用 Y 组合子实现递归" << std::endl;
    std::cout << "fact(5) = " << fact(5) << std::endl;

    std::cout << "\n⭐ 递归 Lambda 需要 std::function 或 Y 组合子" << std::endl;
}

void demonstrateGenericLambda() {
    printSeparator("泛型 Lambda (C++14)");

    std::cout << "C++14 引入泛型 Lambda (auto 参数)：" << std::endl << std::endl;

    std::cout << "// C++14 语法（预告）" << std::endl;
    std::cout << "auto generic = [](auto x, auto y) {" << std::endl;
    std::cout << "    return x + y;  // 适用于任何支持 + 的类型" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\ngeneric(3, 4);         // int + int" << std::endl;
    std::cout << "generic(3.14, 2.86);   // double + double" << std::endl;
    std::cout << "generic(string(\"Hello\"), string(\" World\"));  // string + string" << std::endl;

    std::cout << "\n--- C++11 的替代方案 ---" << std::endl << std::endl;

    std::cout << "使用模板函数：" << std::endl;
    std::cout << "template<typename T, typename U>" << std::endl;
    std::cout << "auto add(T a, U b) -> decltype(a + b) {" << std::endl;
    std::cout << "    return a + b;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n或者使用函数对象：" << std::endl;
    std::cout << "struct GenericAdd {" << std::endl;
    std::cout << "    template<typename T, typename U>" << std::endl;
    std::cout << "    auto operator()(T a, U b) -> decltype(a + b) {" << std::endl;
    std::cout << "        return a + b;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;
}

void demonstratePerformanceOptimization() {
    printSeparator("性能优化");

    std::cout << "--- 技巧 1: 避免 std::function 的开销 ---" << std::endl << std::endl;

    std::cout << "❌ 有开销：" << std::endl;
    std::cout << "void process(std::function<int(int)> f) {" << std::endl;
    std::cout << "    // ..." << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n✅ 零开销：" << std::endl;
    std::cout << "template<typename Func>" << std::endl;
    std::cout << "void process(Func f) {" << std::endl;
    std::cout << "    // 编译器可以内联" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 技巧 2: 减少捕获 ---" << std::endl << std::endl;

    std::cout << "❌ 捕获大对象：" << std::endl;
    std::cout << "LargeObject obj;" << std::endl;
    std::cout << "auto lambda = [obj]() { ... };  // 拷贝大对象" << std::endl;

    std::cout << "\n✅ 捕获引用或指针：" << std::endl;
    std::cout << "auto lambda = [&obj]() { ... };  // 只存储引用" << std::endl;

    std::cout << "\n--- 技巧 3: 就地使用，避免存储 ---" << std::endl << std::endl;

    std::vector<int> vec{1, 2, 3, 4, 5};

    std::cout << "✅ 就地使用（可内联）：" << std::endl;
    std::cout << "sort(v.begin(), v.end(), [](int a, int b) { return a > b; });" << std::endl;

    std::sort(vec.begin(), vec.end(), [](int a, int b) { return a > b; });

    std::cout << "\n❌ 存储后使用（std::function 开销）：" << std::endl;
    std::cout << "std::function<bool(int, int)> cmp = [](int a, int b) { return a > b; };" << std::endl;
    std::cout << "sort(v.begin(), v.end(), cmp);" << std::endl;

    std::cout << "\n⭐ 模板 + Lambda 可以零开销抽象" << std::endl;
}

void demonstrateDebuggingTips() {
    printSeparator("调试技巧");

    std::cout << "--- 技巧 1: 打印类型信息 ---" << std::endl << std::endl;

    auto lambda = [x = 42](int y) { return x + y; };

    std::cout << "使用 typeid 查看类型：" << std::endl;
    std::cout << "typeid(lambda).name(): " << typeid(lambda).name() << std::endl;

    std::cout << "\n--- 技巧 2: 命名 Lambda ---" << std::endl << std::endl;

    std::cout << "为复杂 Lambda 命名，方便调试：" << std::endl;
    std::cout << "auto calculateDiscount = [threshold = 100.0](double price) {" << std::endl;
    std::cout << "    return price > threshold ? price * 0.9 : price;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 技巧 3: 拆分复杂 Lambda ---" << std::endl << std::endl;

    std::cout << "❌ 复杂 Lambda：" << std::endl;
    std::cout << "sort(v.begin(), v.end(), [](const Item& a, const Item& b) {" << std::endl;
    std::cout << "    // 30 行复杂逻辑..." << std::endl;
    std::cout << "});" << std::endl;

    std::cout << "\n✅ 提取为函数：" << std::endl;
    std::cout << "bool compareItems(const Item& a, const Item& b) {" << std::endl;
    std::cout << "    // 30 行逻辑，易于调试和测试" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << "sort(v.begin(), v.end(), compareItems);" << std::endl;

    std::cout << "\n--- 技巧 4: 静态断言检查 ---" << std::endl << std::endl;

    std::cout << "template<typename Func>" << std::endl;
    std::cout << "void process(Func f) {" << std::endl;
    std::cout << "    static_assert(std::is_callable<Func, int>::value," << std::endl;
    std::cout << "                  \"Func must be callable with int\");" << std::endl;
    std::cout << "    // ..." << std::endl;
    std::cout << "}" << std::endl;
}

void demonstrateBestPracticesSummary() {
    printSeparator("Lambda 最佳实践总结");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 捕获原则" << std::endl;
    std::cout << "   • 显式捕获优于默认捕获 [=] 或 [&]" << std::endl;
    std::cout << "   • 返回 Lambda 必须用值捕获" << std::endl;
    std::cout << "   • 长生命周期 Lambda 小心引用捕获" << std::endl;
    std::cout << "   • 捕获智能指针而非裸指针" << std::endl;

    std::cout << "\n2. 性能原则" << std::endl;
    std::cout << "   • 优先使用模板而非 std::function" << std::endl;
    std::cout << "   • 就地定义，让编译器内联" << std::endl;
    std::cout << "   • 避免捕获大对象（用引用或指针）" << std::endl;

    std::cout << "\n3. 可读性原则" << std::endl;
    std::cout << "   • 短小的 Lambda 写在使用处" << std::endl;
    std::cout << "   • 复杂逻辑提取为命名函数" << std::endl;
    std::cout << "   • 为重要 Lambda 命名" << std::endl;

    std::cout << "\n4. 安全原则" << std::endl;
    std::cout << "   • 注意 this 指针的生命周期" << std::endl;
    std::cout << "   • 避免悬空引用" << std::endl;
    std::cout << "   • 使用 RAII 管理资源" << std::endl;

    std::cout << "\n\n⚠️  常见错误：" << std::endl << std::endl;

    std::cout << "1. [&] 捕获局部变量然后返回 Lambda" << std::endl;
    std::cout << "2. 捕获 this 但对象可能销毁" << std::endl;
    std::cout << "3. [=] 隐式捕获太多变量" << std::endl;
    std::cout << "4. 忘记 mutable 导致不能修改值捕获" << std::endl;
    std::cout << "5. 直接递归调用（需要 std::function）" << std::endl;
    std::cout << "6. 在 Lambda 中抛异常不处理" << std::endl;

    std::cout << "\n\n⭐ Lambda 编程准则：" << std::endl;
    std::cout << "  • 简洁：Lambda 应该短小精悍" << std::endl;
    std::cout << "  • 就地：逻辑靠近使用点" << std::endl;
    std::cout << "  • 安全：注意生命周期和异常" << std::endl;
    std::cout << "  • 高效：让编译器优化" << std::endl;
    std::cout << "  • 清晰：意图明确易懂" << std::endl;

    std::cout << "\n\n⭐ Lambda 让 C++ 更现代、更表达力！" << std::endl;
}

int main() {
    std::cout << "=== C++11: Lambda 高级技巧与陷阱 ===" << std::endl;

    demonstrateCommonPitfalls();
    demonstrateLifetimeIssues();
    demonstrateRecursiveLambda();
    demonstrateGenericLambda();
    demonstratePerformanceOptimization();
    demonstrateDebuggingTips();
    demonstrateBestPracticesSummary();

    std::cout << "\n\n=== Lambda 完整总结 ===" << std::endl;
    std::cout << "1. 注意捕获变量的生命周期" << std::endl;
    std::cout << "2. 避免捕获临时对象和 this 指针" << std::endl;
    std::cout << "3. 递归需要 std::function" << std::endl;
    std::cout << "4. 泛型 Lambda 在 C++14 引入" << std::endl;
    std::cout << "5. 模板优于 std::function（性能）" << std::endl;
    std::cout << "6. 复杂 Lambda 应提取为函数" << std::endl;
    std::cout << "7. 显式捕获比默认捕获更安全" << std::endl;
    std::cout << "8. Lambda 是现代 C++ 的核心特性" << std::endl;
    std::cout << "\n恭喜！你已经完全掌握了 C++11 的 Lambda 表达式！" << std::endl;

    return 0;
}
