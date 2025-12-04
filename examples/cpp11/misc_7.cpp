/**
 * 示例: cpp11_misc_7.cpp
 * 主题: 其他特性 - bind 绑定器
 *
 * 知识点:
 * - std::bind 基本用法
 * - 参数绑定和重排
 * - std::placeholders
 * - 绑定成员函数
 * - 绑定引用
 * - std::ref 和 std::cref
 * - 嵌套绑定
 * - bind vs lambda
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_misc_7
 */

#include <iostream>
#include <functional>
#include <string>
#include <vector>
#include <algorithm>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("bind 绑定器基础");

    std::cout << "std::bind:" << std::endl;
    std::cout << "• 函数适配器" << std::endl;
    std::cout << "• 绑定参数到可调用对象" << std::endl;
    std::cout << "• 参数重排和部分应用" << std::endl;
    std::cout << "• <functional> 头文件" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "auto new_func = std::bind(原函数, 参数...);" << std::endl;
    std::cout << std::endl;
    std::cout << "参数可以是:" << std::endl;
    std::cout << "• 具体值 - 固定绑定" << std::endl;
    std::cout << "• std::placeholders::_1, _2... - 占位符" << std::endl;
    std::cout << "• std::ref/cref - 引用包装" << std::endl;

    std::cout << "\n--- 简单示例 ---" << std::endl << std::endl;

    std::cout << "int add(int a, int b) { return a + b; }" << std::endl;
    std::cout << std::endl;
    std::cout << "auto add5 = bind(add, _1, 5);  // 固定第二个参数为 5" << std::endl;
    std::cout << "add5(10) → add(10, 5) → 15" << std::endl;
}

// ============ 基本绑定 ============

int subtract(int a, int b) {
    return a - b;
}

void demonstrateBasicBind() {
    printSeparator("基本绑定");

    using namespace std::placeholders;

    std::cout << "int subtract(int a, int b) { return a - b; }" << std::endl << std::endl;

    std::cout << "--- 绑定具体值 ---" << std::endl << std::endl;

    // 绑定第二个参数
    auto subtract_from_10 = std::bind(subtract, 10, _1);

    std::cout << "auto subtract_from_10 = bind(subtract, 10, _1);" << std::endl;
    std::cout << "subtract_from_10(3) = " << subtract_from_10(3) << "  // 10 - 3" << std::endl;
    std::cout << "subtract_from_10(7) = " << subtract_from_10(7) << "  // 10 - 7" << std::endl;

    std::cout << "\n--- 绑定多个参数 ---" << std::endl << std::endl;

    auto always_5 = std::bind(subtract, 10, 5);

    std::cout << "auto always_5 = bind(subtract, 10, 5);" << std::endl;
    std::cout << "always_5() = " << always_5() << "  // 10 - 5" << std::endl;

    std::cout << "\n绑定的参数在调用时固定" << std::endl;
}

// ============ 占位符和参数重排 ============

int divide(int a, int b) {
    return a / b;
}

void print3(int a, int b, int c) {
    std::cout << "a=" << a << ", b=" << b << ", c=" << c << std::endl;
}

void demonstratePlaceholders() {
    printSeparator("占位符和参数重排");

    using namespace std::placeholders;

    std::cout << "占位符 _1, _2, _3... 表示新函数的参数位置" << std::endl << std::endl;

    std::cout << "--- 参数重排 ---" << std::endl << std::endl;

    std::cout << "int divide(int a, int b) { return a / b; }" << std::endl << std::endl;

    auto normal_divide = std::bind(divide, _1, _2);
    auto reverse_divide = std::bind(divide, _2, _1);

    std::cout << "normal_divide = bind(divide, _1, _2)" << std::endl;
    std::cout << "normal_divide(10, 2) = " << normal_divide(10, 2) << "  // 10 / 2" << std::endl;

    std::cout << "\nreverse_divide = bind(divide, _2, _1)" << std::endl;
    std::cout << "reverse_divide(10, 2) = " << reverse_divide(10, 2) << "  // 2 / 10" << std::endl;

    std::cout << "\n--- 多参数重排 ---" << std::endl << std::endl;

    std::cout << "void print3(int a, int b, int c)" << std::endl << std::endl;

    auto reorder = std::bind(print3, _3, _1, _2);

    std::cout << "reorder = bind(print3, _3, _1, _2)" << std::endl;
    std::cout << "reorder(1, 2, 3):  // 调用 print3(3, 1, 2)" << std::endl;
    std::cout << "  ";
    reorder(1, 2, 3);

    std::cout << "\n--- 忽略参数 ---" << std::endl << std::endl;

    auto ignore_second = std::bind(print3, _1, 999, _2);

    std::cout << "ignore_second = bind(print3, _1, 999, _2)" << std::endl;
    std::cout << "ignore_second(10, 20):  // 调用 print3(10, 999, 20)" << std::endl;
    std::cout << "  ";
    ignore_second(10, 20);

    std::cout << "\n占位符实现灵活的参数映射" << std::endl;
}

// ============ 绑定成员函数 ============

class Calculator {
public:
    int add(int a, int b) const {
        return a + b;
    }

    int multiply(int a, int b) const {
        return a * b;
    }

    void setBase(int b) {
        base_ = b;
    }

    int addToBase(int x) const {
        return base_ + x;
    }

    int getBase() const {
        return base_;
    }

private:
    int base_ = 0;
};

void demonstrateBindMember() {
    printSeparator("绑定成员函数");

    using namespace std::placeholders;

    std::cout << "成员函数的第一个参数是对象指针/引用" << std::endl << std::endl;

    Calculator calc;

    std::cout << "--- 绑定对象 ---" << std::endl << std::endl;

    auto calc_add = std::bind(&Calculator::add, &calc, _1, _2);

    std::cout << "auto calc_add = bind(&Calculator::add, &calc, _1, _2);" << std::endl;
    std::cout << "calc_add(3, 4) = " << calc_add(3, 4) << std::endl;

    std::cout << "\n--- 部分绑定 ---" << std::endl << std::endl;

    calc.setBase(100);
    auto add_to_base = std::bind(&Calculator::addToBase, &calc, _1);

    std::cout << "calc.setBase(100);" << std::endl;
    std::cout << "auto add_to_base = bind(&Calculator::addToBase, &calc, _1);" << std::endl;
    std::cout << "add_to_base(5) = " << add_to_base(5) << std::endl;

    std::cout << "\n--- 对象作为参数 ---" << std::endl << std::endl;

    auto call_add = std::bind(&Calculator::add, _1, _2, _3);

    std::cout << "auto call_add = bind(&Calculator::add, _1, _2, _3);" << std::endl;
    std::cout << "call_add(&calc, 10, 20) = " << call_add(&calc, 10, 20) << std::endl;

    std::cout << "\n--- 配合标准库 ---" << std::endl << std::endl;

    std::vector<Calculator> calculators(3);
    for (auto& c : calculators) {
        c.setBase(10);
    }

    std::vector<int> results;
    std::transform(
        calculators.begin(), calculators.end(),
        std::back_inserter(results),
        std::bind(&Calculator::getBase, _1)
    );

    std::cout << "提取 base 值: ";
    for (int r : results) std::cout << r << " ";
    std::cout << std::endl;

    std::cout << "\nbind 简化成员函数调用" << std::endl;
}

// ============ 引用绑定 ============

void increment(int& x) {
    ++x;
}

void printValue(const std::string& s, int value) {
    std::cout << s << ": " << value << std::endl;
}

void demonstrateRefBind() {
    printSeparator("引用绑定");

    using namespace std::placeholders;

    std::cout << "默认情况下 bind 按值复制参数" << std::endl << std::endl;

    std::cout << "--- 问题：按值绑定 ---" << std::endl << std::endl;

    int n = 10;

    std::cout << "void increment(int& x) { ++x; }" << std::endl;
    std::cout << "int n = 10;" << std::endl << std::endl;

    // 错误：按值绑定，increment 修改的是副本
    // auto inc_wrong = std::bind(increment, n);  // 编译错误

    std::cout << "bind(increment, n) 会编译错误" << std::endl;
    std::cout << "因为 n 被复制，不能绑定到引用参数" << std::endl;

    std::cout << "\n--- 解决：std::ref ---" << std::endl << std::endl;

    auto inc_ref = std::bind(increment, std::ref(n));

    std::cout << "auto inc_ref = bind(increment, std::ref(n));" << std::endl;
    std::cout << "n = " << n << std::endl;
    inc_ref();
    std::cout << "调用 inc_ref() 后" << std::endl;
    std::cout << "n = " << n << std::endl;

    std::cout << "\n--- const 引用 ---" << std::endl << std::endl;

    std::string label = "值";
    int value = 42;

    auto print = std::bind(printValue, std::cref(label), _1);

    std::cout << "string label = \"值\";" << std::endl;
    std::cout << "auto print = bind(printValue, std::cref(label), _1);" << std::endl;
    print(value);

    label = "新值";
    std::cout << "\nlabel = \"新值\";" << std::endl;
    print(value);

    std::cout << "\nstd::ref 和 std::cref 创建引用包装器" << std::endl;
}

// ============ 嵌套绑定 ============

int add(int a, int b) {
    return a + b;
}

int multiply(int a, int b) {
    return a * b;
}

void demonstrateNestedBind() {
    printSeparator("嵌套绑定");

    using namespace std::placeholders;

    std::cout << "bind 的结果可以作为另一个 bind 的参数" << std::endl << std::endl;

    std::cout << "--- 简单嵌套 ---" << std::endl << std::endl;

    std::cout << "int add(int a, int b);" << std::endl;
    std::cout << "int multiply(int a, int b);" << std::endl << std::endl;

    // (x + 5) * 2
    auto add5 = std::bind(add, _1, 5);
    auto add5_then_mul2 = std::bind(multiply, std::bind(add, _1, 5), 2);

    std::cout << "计算 (x + 5) * 2:" << std::endl;
    std::cout << "add5_then_mul2 = bind(multiply, bind(add, _1, 5), 2)" << std::endl;
    std::cout << "add5_then_mul2(3) = " << add5_then_mul2(3) << "  // (3 + 5) * 2" << std::endl;
    std::cout << "add5_then_mul2(10) = " << add5_then_mul2(10) << "  // (10 + 5) * 2" << std::endl;

    std::cout << "\n注意：嵌套 bind 容易降低可读性" << std::endl;
    std::cout << "lambda 通常更清晰" << std::endl;
}

// ============ 与标准库算法配合 ============

bool greaterThan(int value, int threshold) {
    return value > threshold;
}

void demonstrateWithAlgorithms() {
    printSeparator("与标准库算法配合");

    using namespace std::placeholders;

    std::cout << "bind 常用于配置标准库算法" << std::endl << std::endl;

    std::vector<int> numbers = {1, 5, 3, 8, 2, 9, 4, 7, 6};

    std::cout << "原始: ";
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n--- count_if ---" << std::endl << std::endl;

    auto greater_than_5 = std::bind(greaterThan, _1, 5);
    int count = std::count_if(numbers.begin(), numbers.end(), greater_than_5);

    std::cout << "bool greaterThan(int value, int threshold);" << std::endl;
    std::cout << "auto greater_than_5 = bind(greaterThan, _1, 5);" << std::endl;
    std::cout << "大于 5 的数量: " << count << std::endl;

    std::cout << "\n--- find_if ---" << std::endl << std::endl;

    auto it = std::find_if(numbers.begin(), numbers.end(), greater_than_5);
    if (it != numbers.end()) {
        std::cout << "第一个大于 5 的数: " << *it << std::endl;
    }

    std::cout << "\n--- remove_if ---" << std::endl << std::endl;

    std::vector<int> filtered = numbers;
    auto new_end = std::remove_if(
        filtered.begin(), filtered.end(),
        std::bind(greaterThan, _1, 5)
    );
    filtered.erase(new_end, filtered.end());

    std::cout << "移除大于 5 的数后: ";
    for (int n : filtered) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n--- sort with bind ---" << std::endl << std::endl;

    std::vector<int> sorted = numbers;
    std::sort(sorted.begin(), sorted.end(), std::greater<int>());

    std::cout << "降序排序: ";
    for (int n : sorted) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\nbind 让算法更加灵活" << std::endl;
}

// ============ bind vs lambda ============

void demonstrateVsLambda() {
    printSeparator("bind vs lambda");

    using namespace std::placeholders;

    std::cout << "大多数情况下 lambda 比 bind 更清晰" << std::endl << std::endl;

    std::cout << "--- 简单绑定 ---" << std::endl << std::endl;

    // bind 版本
    auto bind_add5 = std::bind(add, _1, 5);

    // lambda 版本
    auto lambda_add5 = [](int x) { return add(x, 5); };

    std::cout << "bind:   bind(add, _1, 5)" << std::endl;
    std::cout << "lambda: [](int x) { return add(x, 5); }" << std::endl;
    std::cout << "\nlambda 更直观" << std::endl;

    std::cout << "\n--- 复杂逻辑 ---" << std::endl << std::endl;

    int threshold = 10;

    // bind 版本（困难）
    auto bind_complex = std::bind(
        std::logical_and<bool>(),
        std::bind(greaterThan, _1, 5),
        std::bind(greaterThan, _1, threshold)
    );

    // lambda 版本（清晰）
    auto lambda_complex = [threshold](int x) {
        return x > 5 && x > threshold;
    };

    std::cout << "bind:   复杂且难读" << std::endl;
    std::cout << "lambda: [threshold](int x) { return x > 5 && x > threshold; }" << std::endl;
    std::cout << "\nlambda 大幅胜出" << std::endl;

    std::cout << "\n--- bind 的优势 ---" << std::endl << std::endl;

    std::cout << "1. 成员函数指针语法简洁" << std::endl;
    std::cout << "   bind(&Class::method, &obj, _1)" << std::endl;
    std::cout << "   vs" << std::endl;
    std::cout << "   [&obj](auto x) { return obj.method(x); }" << std::endl;

    std::cout << "\n2. 配合函数指针" << std::endl;
    std::cout << "   当已有函数指针时" << std::endl;

    std::cout << "\n--- 推荐 ---" << std::endl << std::endl;

    std::cout << "• 优先使用 lambda（C++11 及以后）" << std::endl;
    std::cout << "• lambda 更现代、更清晰" << std::endl;
    std::cout << "• bind 主要用于兼容旧代码" << std::endl;
    std::cout << "• 成员函数绑定可以考虑 bind" << std::endl;

    std::cout << "\nlambda 是更好的选择" << std::endl;
}

// ============ 实际应用 ============

class EventSystem {
public:
    using Callback = std::function<void(int)>;

    void on(const std::string& event, Callback callback) {
        callbacks_[event] = callback;
    }

    void trigger(const std::string& event, int value) {
        auto it = callbacks_.find(event);
        if (it != callbacks_.end()) {
            it->second(value);
        }
    }

private:
    std::map<std::string, Callback> callbacks_;
};

class MessageHandler {
public:
    void handleError(int code) {
        std::cout << "  → 错误处理: 错误码 " << code << std::endl;
    }

    void handleWarning(int code) {
        std::cout << "  → 警告处理: 警告码 " << code << std::endl;
    }

    void handleInfo(const std::string& prefix, int code) {
        std::cout << "  → " << prefix << ": 代码 " << code << std::endl;
    }
};

void demonstratePracticalUsage() {
    printSeparator("实际应用");

    using namespace std::placeholders;

    std::cout << "使用 bind 绑定成员函数到回调系统" << std::endl << std::endl;

    EventSystem events;
    MessageHandler handler;

    std::cout << "--- 注册事件处理器 ---" << std::endl << std::endl;

    events.on("error", std::bind(&MessageHandler::handleError, &handler, _1));
    events.on("warning", std::bind(&MessageHandler::handleWarning, &handler, _1));
    events.on("info", std::bind(&MessageHandler::handleInfo, &handler, "信息", _1));

    std::cout << "已注册 error, warning, info 处理器" << std::endl;

    std::cout << "\n--- 触发事件 ---" << std::endl << std::endl;

    std::cout << "trigger(\"error\", 404):" << std::endl;
    events.trigger("error", 404);

    std::cout << "\ntrigger(\"warning\", 201):" << std::endl;
    events.trigger("warning", 201);

    std::cout << "\ntrigger(\"info\", 100):" << std::endl;
    events.trigger("info", 100);

    std::cout << "\nbind 简化成员函数到回调的绑定" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 优先使用 lambda" << std::endl;
    std::cout << "   更现代、更清晰" << std::endl;

    std::cout << "\n2. 成员函数可用 bind" << std::endl;
    std::cout << "   bind(&Class::func, &obj, _1)" << std::endl;

    std::cout << "\n3. 使用 std::ref 传递引用" << std::endl;
    std::cout << "   避免不必要的拷贝" << std::endl;

    std::cout << "\n4. 避免嵌套 bind" << std::endl;
    std::cout << "   可读性差" << std::endl;

    std::cout << "\n5. 配合 std::function 使用" << std::endl;
    std::cout << "   实现灵活回调" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 默认按值复制参数" << std::endl;
    std::cout << "   需要引用时用 std::ref" << std::endl;

    std::cout << "\n2. 生命周期问题" << std::endl;
    std::cout << "   绑定的对象必须有效" << std::endl;

    std::cout << "\n3. 占位符顺序" << std::endl;
    std::cout << "   _1, _2, _3 不要搞混" << std::endl;

    std::cout << "\n4. 性能开销" << std::endl;
    std::cout << "   比直接调用慢" << std::endl;

    std::cout << "\n5. 可读性" << std::endl;
    std::cout << "   lambda 通常更好" << std::endl;

    std::cout << "\n\n💡 何时使用 bind:" << std::endl;
    std::cout << "  • 绑定成员函数" << std::endl;
    std::cout << "  • 参数重排" << std::endl;
    std::cout << "  • 部分应用" << std::endl;
    std::cout << "  • 兼容旧代码" << std::endl;

    std::cout << "\n\n💡 何时使用 lambda:" << std::endl;
    std::cout << "  • 几乎所有其他情况" << std::endl;
    std::cout << "  • 复杂逻辑" << std::endl;
    std::cout << "  • 需要多条语句" << std::endl;
    std::cout << "  • 现代 C++ 风格" << std::endl;

    std::cout << "\nbind：历史悠久，lambda 更现代！" << std::endl;
}

int main() {
    std::cout << "=== C++11: bind 绑定器 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicBind();
    demonstratePlaceholders();
    demonstrateBindMember();
    demonstrateRefBind();
    demonstrateNestedBind();
    demonstrateWithAlgorithms();
    demonstrateVsLambda();
    demonstratePracticalUsage();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. std::bind 绑定参数到函数" << std::endl;
    std::cout << "2. 占位符 _1, _2 表示参数位置" << std::endl;
    std::cout << "3. 可以重排参数顺序" << std::endl;
    std::cout << "4. std::ref/cref 绑定引用" << std::endl;
    std::cout << "5. 适合绑定成员函数" << std::endl;
    std::cout << "6. 默认按值复制" << std::endl;
    std::cout << "7. lambda 通常更好" << std::endl;
    std::cout << "8. 配合 function 实现回调" << std::endl;
    std::cout << "\nbind：函数适配器，lambda 时代的遗产！" << std::endl;

    return 0;
}
