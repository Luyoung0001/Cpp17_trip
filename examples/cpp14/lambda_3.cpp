/**
 * 示例: cpp14_lambda_3.cpp
 * 主题: 广义捕获（初始化捕获）
 *
 * 知识点:
 * - 初始化捕获语法 [x = expr]
 * - 移动捕获
 * - 表达式捕获
 * - 重命名捕获
 * - unique_ptr 捕获
 * - 解决 C++11 捕获限制
 * - 捕获 *this
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_lambda_3
 */

#include <iostream>
#include <string>
#include <memory>
#include <vector>
#include <functional>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("广义捕获基础");

    std::cout << "C++14 初始化捕获:" << std::endl;
    std::cout << "• [x = expr] 语法" << std::endl;
    std::cout << "• 在捕获列表中初始化变量" << std::endl;
    std::cout << "• 支持移动语义" << std::endl;
    std::cout << "• 解决 C++11 捕获限制" << std::endl;

    std::cout << "\n--- C++11 vs C++14 ---" << std::endl << std::endl;

    std::cout << "C++11 限制:" << std::endl;
    std::cout << "• 只能按值 [x] 或按引用 [&x] 捕获" << std::endl;
    std::cout << "• 无法移动捕获" << std::endl;
    std::cout << "• 无法重命名捕获的变量" << std::endl;

    std::cout << "\nC++14 广义捕获:" << std::endl;
    std::cout << "[x = std::move(ptr)]  // 移动捕获" << std::endl;
    std::cout << "[y = x * 2]           // 表达式捕获" << std::endl;
    std::cout << "[alias = original]    // 重命名捕获" << std::endl;
}

// ============ 基本初始化捕获 ============

void demonstrateBasicCapture() {
    printSeparator("基本初始化捕获");

    std::cout << "--- 表达式捕获 ---" << std::endl << std::endl;

    int x = 10;

    auto lambda = [y = x * 2]() {
        std::cout << "  y = " << y << std::endl;
    };

    std::cout << "int x = 10;" << std::endl;
    std::cout << "[y = x * 2] 捕获 y 为 20:" << std::endl;
    lambda();

    std::cout << "\n--- 重命名捕获 ---" << std::endl << std::endl;

    std::string longVariableName = "Hello";

    auto short_name = [s = longVariableName]() {
        std::cout << "  s = " << s << std::endl;
    };

    std::cout << "[s = longVariableName] 重命名捕获:" << std::endl;
    short_name();

    std::cout << "\n--- 常量表达式 ---" << std::endl << std::endl;

    auto with_const = [pi = 3.14159, e = 2.71828]() {
        std::cout << "  pi = " << pi << ", e = " << e << std::endl;
    };

    std::cout << "[pi = 3.14159, e = 2.71828] 捕获常量:" << std::endl;
    with_const();

    std::cout << "\n初始化捕获在创建时计算" << std::endl;
}

// ============ 移动捕获 ============

void demonstrateMoveCapture() {
    printSeparator("移动捕获");

    std::cout << "--- unique_ptr 移动捕获 ---" << std::endl << std::endl;

    auto ptr = std::make_unique<int>(42);

    std::cout << "auto ptr = make_unique<int>(42);" << std::endl;
    std::cout << "ptr 移动前: " << (ptr ? "有效" : "空") << std::endl;

    // C++14: 移动捕获
    auto lambda = [p = std::move(ptr)]() {
        std::cout << "  lambda 内 *p = " << *p << std::endl;
    };

    std::cout << "ptr 移动后: " << (ptr ? "有效" : "空") << std::endl;
    std::cout << "\n执行 lambda:" << std::endl;
    lambda();

    std::cout << "\n--- 移动字符串 ---" << std::endl << std::endl;

    std::string heavy_string(1000, 'x');
    std::cout << "heavy_string 长度: " << heavy_string.size() << std::endl;

    auto move_lambda = [s = std::move(heavy_string)]() {
        std::cout << "  lambda 内 s 长度: " << s.size() << std::endl;
    };

    std::cout << "heavy_string 移动后长度: " << heavy_string.size() << std::endl;
    std::cout << "执行 lambda:" << std::endl;
    move_lambda();

    std::cout << "\n移动捕获避免拷贝开销" << std::endl;
}

// ============ 与 C++11 对比 ============

void demonstrateVsCpp11() {
    printSeparator("与 C++11 对比");

    std::cout << "--- C++11 无法直接移动捕获 ---" << std::endl << std::endl;

    std::cout << "C++11 workaround (丑陋):" << std::endl;
    std::cout << "auto ptr = make_unique<int>(42);" << std::endl;
    std::cout << "auto wrapper = std::make_shared<std::unique_ptr<int>>(std::move(ptr));" << std::endl;
    std::cout << "auto lambda = [wrapper]() { **wrapper; };" << std::endl;

    std::cout << "\nC++14 简洁:" << std::endl;
    std::cout << "auto ptr = make_unique<int>(42);" << std::endl;
    std::cout << "auto lambda = [p = std::move(ptr)]() { *p; };" << std::endl;

    std::cout << "\n--- C++11 无法重命名 ---" << std::endl << std::endl;

    int some_very_long_variable_name = 100;

    std::cout << "C++11: [&some_very_long_variable_name] 必须用原名" << std::endl;
    std::cout << "C++14: [x = some_very_long_variable_name] 可重命名" << std::endl;

    auto short_lambda = [x = some_very_long_variable_name]() {
        return x * 2;
    };

    std::cout << "\nshort_lambda() = " << short_lambda() << std::endl;

    std::cout << "\n--- C++11 无法捕获表达式 ---" << std::endl << std::endl;

    int a = 10, b = 20;

    std::cout << "C++11: 必须先计算，再捕获" << std::endl;
    std::cout << "int sum = a + b;" << std::endl;
    std::cout << "[sum]() { return sum; }" << std::endl;

    std::cout << "\nC++14: 直接在捕获中计算" << std::endl;
    std::cout << "[sum = a + b]() { return sum; }" << std::endl;

    auto direct = [sum = a + b]() {
        return sum;
    };

    std::cout << "direct() = " << direct() << std::endl;

    std::cout << "\nC++14 广义捕获更简洁、更强大" << std::endl;
}

// ============ 容器和集合捕获 ============

void demonstrateCollectionCapture() {
    printSeparator("容器和集合捕获");

    std::cout << "--- 移动 vector ---" << std::endl << std::endl;

    std::vector<int> data = {1, 2, 3, 4, 5};

    std::cout << "data 元素: ";
    for (int x : data) std::cout << x << " ";
    std::cout << std::endl;

    auto lambda = [v = std::move(data)]() {
        std::cout << "  lambda 内元素: ";
        for (int x : v) std::cout << x << " ";
        std::cout << std::endl;
    };

    std::cout << "data 移动后大小: " << data.size() << std::endl;
    std::cout << "执行 lambda:" << std::endl;
    lambda();

    std::cout << "\n--- 复制修改 ---" << std::endl << std::endl;

    std::vector<int> original = {10, 20, 30};

    auto modifier = [copy = original]() mutable {
        copy.push_back(40);
        std::cout << "  修改后: ";
        for (int x : copy) std::cout << x << " ";
        std::cout << std::endl;
    };

    std::cout << "原始 vector: ";
    for (int x : original) std::cout << x << " ";
    std::cout << std::endl;

    std::cout << "执行 modifier:" << std::endl;
    modifier();

    std::cout << "原始 vector (未变): ";
    for (int x : original) std::cout << x << " ";
    std::cout << std::endl;

    std::cout << "\n初始化捕获创建独立副本" << std::endl;
}

// ============ 回调中使用 ============

std::vector<std::function<void()>> callbacks;

void registerCallback(std::function<void()> callback) {
    callbacks.push_back(std::move(callback));
}

void runCallbacks() {
    for (auto& cb : callbacks) {
        cb();
    }
    callbacks.clear();
}

void demonstrateCallbacks() {
    printSeparator("回调中使用");

    std::cout << "--- 延迟执行 ---" << std::endl << std::endl;

    auto ptr = std::make_shared<int>(100);

    std::cout << "注册回调 (捕获 shared_ptr):" << std::endl;

    registerCallback([p = ptr]() {
        std::cout << "  回调执行: *p = " << *p << std::endl;
    });

    std::cout << "ptr 引用计数: " << ptr.use_count() << std::endl;

    std::cout << "\n执行所有回调:" << std::endl;
    runCallbacks();

    std::cout << "\n--- 带状态的回调 ---" << std::endl << std::endl;

    int counter = 0;

    for (int i = 0; i < 3; ++i) {
        registerCallback([id = ++counter]() {
            std::cout << "  回调 " << id << " 执行" << std::endl;
        });
    }

    std::cout << "注册了 3 个回调" << std::endl;
    std::cout << "执行:" << std::endl;
    runCallbacks();

    std::cout << "\n移动捕获让回调管理所有权" << std::endl;
}

// ============ 类成员捕获 ============

class Widget {
public:
    Widget(int id) : id_(id), data_(std::make_unique<int>(id * 10)) {
        std::cout << "  Widget " << id_ << " 创建" << std::endl;
    }

    std::function<void()> makeCallback() {
        // 捕获成员的副本
        return [id = id_, value = *data_]() {
            std::cout << "  Widget " << id << " 回调, value = " << value << std::endl;
        };
    }

    std::function<void()> makeCallbackWithThis() {
        // 捕获 this 指针
        return [this]() {
            std::cout << "  Widget " << id_ << " (this) 回调" << std::endl;
        };
    }

private:
    int id_;
    std::unique_ptr<int> data_;
};

void demonstrateClassCapture() {
    printSeparator("类成员捕获");

    std::cout << "--- 捕获成员副本 ---" << std::endl << std::endl;

    std::function<void()> callback;

    {
        Widget w(42);
        callback = w.makeCallback();
        std::cout << "Widget 即将销毁..." << std::endl;
    }

    std::cout << "Widget 已销毁，执行回调:" << std::endl;
    callback();  // 安全：捕获了副本

    std::cout << "\n--- 捕获 this 的风险 ---" << std::endl << std::endl;

    std::cout << "[this] 捕获需要对象存活" << std::endl;
    std::cout << "对象销毁后调用回调会导致 UB" << std::endl;

    std::cout << "\n推荐：捕获需要的成员副本，而非 this" << std::endl;

    std::cout << "\n初始化捕获提供更安全的方式" << std::endl;
}

// ============ 实际应用 ============

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- 异步任务 ---" << std::endl << std::endl;

    auto ptr = std::make_unique<std::string>("重要数据");

    auto task = [data = std::move(ptr)]() {
        std::cout << "  处理: " << *data << std::endl;
        return data->size();
    };

    std::cout << "任务创建 (数据已移动)" << std::endl;
    std::cout << "执行任务，结果: " << task() << std::endl;

    std::cout << "\n--- 延迟计算 ---" << std::endl << std::endl;

    int expensive_value = 42;  // 假设这是昂贵计算的结果

    auto lazy_eval = [cached = expensive_value]() {
        std::cout << "  使用缓存值: " << cached << std::endl;
        return cached * 2;
    };

    expensive_value = 0;  // 原值改变
    std::cout << "原值已改变为: " << expensive_value << std::endl;
    std::cout << "lazy_eval 仍使用缓存: " << lazy_eval() << std::endl;

    std::cout << "\n--- 状态封装 ---" << std::endl << std::endl;

    auto counter = [count = 0]() mutable {
        return ++count;
    };

    std::cout << "自增计数器:" << std::endl;
    std::cout << "  counter() = " << counter() << std::endl;
    std::cout << "  counter() = " << counter() << std::endl;
    std::cout << "  counter() = " << counter() << std::endl;

    std::cout << "\n初始化捕获封装状态" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 移动不可拷贝对象" << std::endl;
    std::cout << "   [p = std::move(unique_ptr)]" << std::endl;

    std::cout << "\n2. 避免长名称" << std::endl;
    std::cout << "   [x = longVariableName]" << std::endl;

    std::cout << "\n3. 捕获计算结果" << std::endl;
    std::cout << "   [sum = a + b]" << std::endl;

    std::cout << "\n4. 捕获成员副本而非 this" << std::endl;
    std::cout << "   更安全的生命周期" << std::endl;

    std::cout << "\n5. mutable + 初始化捕获" << std::endl;
    std::cout << "   实现有状态 lambda" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 移动后原对象无效" << std::endl;
    std::cout << "   不要再使用" << std::endl;

    std::cout << "\n2. 初始化在创建时执行" << std::endl;
    std::cout << "   不是调用时" << std::endl;

    std::cout << "\n3. 捕获的是副本或移动的对象" << std::endl;
    std::cout << "   不是引用（除非用 &）" << std::endl;

    std::cout << "\n4. 需要修改捕获的值时用 mutable" << std::endl;
    std::cout << "   默认 lambda 是 const" << std::endl;

    std::cout << "\n5. 注意捕获的生命周期" << std::endl;
    std::cout << "   特别是引用捕获" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 移动 unique_ptr 等" << std::endl;
    std::cout << "  • 简化变量名" << std::endl;
    std::cout << "  • 延迟计算" << std::endl;
    std::cout << "  • 状态封装" << std::endl;
    std::cout << "  • 安全回调" << std::endl;

    std::cout << "\n广义捕获：Lambda 的重要增强！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 广义捕获（初始化捕获） ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicCapture();
    demonstrateMoveCapture();
    demonstrateVsCpp11();
    demonstrateCollectionCapture();
    demonstrateCallbacks();
    demonstrateClassCapture();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. [x = expr] 初始化捕获语法" << std::endl;
    std::cout << "2. 支持移动捕获" << std::endl;
    std::cout << "3. 可捕获表达式结果" << std::endl;
    std::cout << "4. 可重命名捕获变量" << std::endl;
    std::cout << "5. 解决 C++11 限制" << std::endl;
    std::cout << "6. 适合 unique_ptr 场景" << std::endl;
    std::cout << "7. mutable 配合修改状态" << std::endl;
    std::cout << "8. 注意生命周期" << std::endl;
    std::cout << "\n广义捕获：让 Lambda 更强大！" << std::endl;

    return 0;
}
