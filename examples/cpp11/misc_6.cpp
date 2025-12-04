/**
 * 示例: cpp11_misc_6.cpp
 * 主题: 其他特性 - function 函数包装器
 *
 * 知识点:
 * - std::function 基本用法
 * - 包装不同类型的可调用对象
 * - 函数指针 vs std::function
 * - 类型擦除
 * - 回调机制
 * - 成员函数包装
 * - 与 lambda 配合
 * - 性能考虑
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_misc_6
 */

#include <iostream>
#include <functional>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("function 函数包装器基础");

    std::cout << "std::function:��� << std::endl;
    std::cout << "• 通用多态函数包装器" << std::endl;
    std::cout << "• 可存储任何可调用对象" << std::endl;
    std::cout << "• 类型擦除机制" << std::endl;
    std::cout << "• <functional> 头文件" << std::endl;

    std::cout << "\n--- 可调用对象类型 ---" << std::endl << std::endl;

    std::cout << "• 普通函数" << std::endl;
    std::cout << "• lambda 表达式" << std::endl;
    std::cout << "• 函数对象（仿函数）" << std::endl;
    std::cout << "• 成员函数" << std::endl;
    std::cout << "• 函数指针" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "std::function<返回类型(参数类型...)> func;" << std::endl;
    std::cout << std::endl;
    std::cout << "std::function<int(int, int)> f;  // 接受两个 int，返回 int" << std::endl;
    std::cout << "std::function<void()> callback;   // 无参数无返回值" << std::endl;
}

// ============ 包装普通函数 ============

int add(int a, int b) {
    return a + b;
}

int multiply(int a, int b) {
    return a * b;
}

void demonstrateWrapFunction() {
    printSeparator("包装普通函数");

    std::cout << "--- 包装普通函数 ---" << std::endl << std::endl;

    std::function<int(int, int)> func;

    func = add;
    std::cout << "func = add" << std::endl;
    std::cout << "func(3, 4) = " << func(3, 4) << std::endl;

    func = multiply;
    std::cout << "\nfunc = multiply" << std::endl;
    std::cout << "func(3, 4) = " << func(3, 4) << std::endl;

    std::cout << "\n--- 函数指针对比 ---" << std::endl << std::endl;

    // C 风格函数指针
    int (*fp)(int, int) = add;
    std::cout << "函数指针: fp(3, 4) = " << fp(3, 4) << std::endl;

    // std::function
    std::function<int(int, int)> sf = add;
    std::cout << "std::function: sf(3, 4) = " << sf(3, 4) << std::endl;

    std::cout << "\nstd::function 更灵活，可存储更多类型" << std::endl;
}

// ============ 包装 lambda ============

void demonstrateWrapLambda() {
    printSeparator("包装 lambda 表达式");

    std::cout << "--- 存储 lambda ---" << std::endl << std::endl;

    std::function<int(int, int)> lambda_add = [](int a, int b) {
        return a + b;
    };

    std::cout << "lambda_add(5, 3) = " << lambda_add(5, 3) << std::endl;

    std::cout << "\n--- 带捕获的 lambda ---" << std::endl << std::endl;

    int multiplier = 10;
    std::function<int(int)> scale = [multiplier](int x) {
        return x * multiplier;
    };

    std::cout << "multiplier = " << multiplier << std::endl;
    std::cout << "scale(5) = " << scale(5) << std::endl;

    std::cout << "\n--- 修改 multiplier ---" << std::endl << std::endl;

    multiplier = 20;
    std::cout << "multiplier = " << multiplier << std::endl;
    std::cout << "scale(5) = " << scale(5) << " (捕获时的值)" << std::endl;

    std::cout << "\n--- 引用捕获 ---" << std::endl << std::endl;

    int factor = 10;
    std::function<int(int)> scale_ref = [&factor](int x) {
        return x * factor;
    };

    std::cout << "factor = " << factor << std::endl;
    std::cout << "scale_ref(5) = " << scale_ref(5) << std::endl;

    factor = 20;
    std::cout << "\nfactor = " << factor << std::endl;
    std::cout << "scale_ref(5) = " << scale_ref(5) << " (跟随变化)" << std::endl;

    std::cout << "\nlambda 是 std::function 最常见的来源" << std::endl;
}

// ============ 包装函数对象 ============

class Adder {
public:
    Adder(int base) : base_(base) {}

    int operator()(int x) const {
        return x + base_;
    }

private:
    int base_;
};

struct Comparator {
    bool operator()(int a, int b) const {
        return a > b;  // 降序
    }
};

void demonstrateWrapFunctor() {
    printSeparator("包装函数对象（仿函数）");

    std::cout << "--- 仿函数 ---" << std::endl << std::endl;

    std::cout << "class Adder {" << std::endl;
    std::cout << "    int base_;" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    int operator()(int x) { return x + base_; }" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    Adder add10(10);
    std::function<int(int)> func = add10;

    std::cout << "Adder add10(10);" << std::endl;
    std::cout << "func = add10;" << std::endl;
    std::cout << "func(5) = " << func(5) << std::endl;

    std::cout << "\n--- 与标准库配合 ---" << std::endl << std::endl;

    std::vector<int> nums = {5, 2, 8, 1, 9, 3};

    std::cout << "原始: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << std::endl;

    std::sort(nums.begin(), nums.end(), Comparator());

    std::cout << "降序: ";
    for (int n : nums) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n仿函数可以携带状态" << std::endl;
}

// ============ 包装成员函数 ============

class Calculator {
public:
    int add(int a, int b) const {
        return a + b;
    }

    int addToBase(int x) const {
        return base_ + x;
    }

    void setBase(int b) {
        base_ = b;
    }

    int getBase() const {
        return base_;
    }

private:
    int base_ = 0;
};

void demonstrateWrapMemberFunction() {
    printSeparator("包装成员函数");

    std::cout << "成员函数需要对象实例" << std::endl << std::endl;

    Calculator calc;
    calc.setBase(100);

    std::cout << "--- 使用 std::bind ---" << std::endl << std::endl;

    // 绑定对象
    std::function<int(int)> func1 = std::bind(&Calculator::addToBase, &calc, std::placeholders::_1);

    std::cout << "calc.setBase(100);" << std::endl;
    std::cout << "func1 = bind(&Calculator::addToBase, &calc, _1)" << std::endl;
    std::cout << "func1(5) = " << func1(5) << std::endl;

    std::cout << "\n--- 使用 lambda 包装 ---" << std::endl << std::endl;

    std::function<int(int)> func2 = [&calc](int x) {
        return calc.addToBase(x);
    };

    std::cout << "func2 = [&calc](int x) { return calc.addToBase(x); }" << std::endl;
    std::cout << "func2(5) = " << func2(5) << std::endl;

    std::cout << "\n--- 传递对象指针 ---" << std::endl << std::endl;

    std::function<int(const Calculator*, int)> func3 = &Calculator::addToBase;

    std::cout << "func3 = &Calculator::addToBase" << std::endl;
    std::cout << "func3(&calc, 5) = " << func3(&calc, 5) << std::endl;

    std::cout << "\nlambda 包装成员函数最简洁" << std::endl;
}

// ============ 回调机制 ============

class Button {
public:
    using ClickCallback = std::function<void()>;

    void setOnClick(ClickCallback callback) {
        onClick_ = callback;
    }

    void click() {
        std::cout << "按钮被点击" << std::endl;
        if (onClick_) {
            onClick_();
        }
    }

private:
    ClickCallback onClick_;
};

class EventHandler {
public:
    using EventCallback = std::function<void(const std::string&)>;

    void registerEvent(const std::string& event, EventCallback callback) {
        callbacks_[event] = callback;
    }

    void trigger(const std::string& event) {
        auto it = callbacks_.find(event);
        if (it != callbacks_.end()) {
            it->second(event);
        } else {
            std::cout << "事件 \"" << event << "\" 未注册" << std::endl;
        }
    }

private:
    std::map<std::string, EventCallback> callbacks_;
};

void demonstrateCallback() {
    printSeparator("回调机制");

    std::cout << "--- 简单回调 ---" << std::endl << std::endl;

    Button btn;

    btn.setOnClick([]() {
        std::cout << "  → 回调: 处理点击事件" << std::endl;
    });

    btn.click();

    std::cout << "\n--- 事件系统 ---" << std::endl << std::endl;

    EventHandler handler;

    handler.registerEvent("open", [](const std::string& event) {
        std::cout << "  → 处理事件: " << event << " - 打开文件" << std::endl;
    });

    handler.registerEvent("save", [](const std::string& event) {
        std::cout << "  → 处理事件: " << event << " - 保存文件" << std::endl;
    });

    std::cout << "触发 \"open\":" << std::endl;
    handler.trigger("open");

    std::cout << "\n触发 \"save\":" << std::endl;
    handler.trigger("save");

    std::cout << "\n触发 \"close\":" << std::endl;
    handler.trigger("close");

    std::cout << "\nstd::function 是实现回调的理想工具" << std::endl;
}

// ============ 策略模式 ============

class Sorter {
public:
    using CompareFunc = std::function<bool(int, int)>;

    void setStrategy(CompareFunc comp) {
        compare_ = comp;
    }

    void sort(std::vector<int>& data) {
        if (!compare_) {
            std::cout << "未设置比较策略" << std::endl;
            return;
        }

        // 简单冒泡排序
        for (size_t i = 0; i < data.size(); ++i) {
            for (size_t j = i + 1; j < data.size(); ++j) {
                if (compare_(data[j], data[i])) {
                    std::swap(data[i], data[j]);
                }
            }
        }
    }

private:
    CompareFunc compare_;
};

void demonstrateStrategy() {
    printSeparator("策略模式");

    std::cout << "使用 std::function 实现策略模式" << std::endl << std::endl;

    std::vector<int> data = {5, 2, 8, 1, 9, 3};

    std::cout << "原始数据: ";
    for (int n : data) std::cout << n << " ";
    std::cout << std::endl;

    Sorter sorter;

    std::cout << "\n--- 升序策略 ---" << std::endl << std::endl;

    sorter.setStrategy([](int a, int b) { return a < b; });
    std::vector<int> data1 = data;
    sorter.sort(data1);

    std::cout << "升序结果: ";
    for (int n : data1) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n--- 降序策略 ---" << std::endl << std::endl;

    sorter.setStrategy([](int a, int b) { return a > b; });
    std::vector<int> data2 = data;
    sorter.sort(data2);

    std::cout << "降序结果: ";
    for (int n : data2) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n--- 绝对值升序策略 ---" << std::endl << std::endl;

    std::vector<int> data3 = {-5, 2, -8, 1, -3};

    std::cout << "原始: ";
    for (int n : data3) std::cout << n << " ";
    std::cout << std::endl;

    sorter.setStrategy([](int a, int b) {
        return std::abs(a) < std::abs(b);
    });
    sorter.sort(data3);

    std::cout << "按绝对值: ";
    for (int n : data3) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n灵活切换不同策略" << std::endl;
}

// ============ 类型擦除 ============

void demonstrateTypeErasure() {
    printSeparator("类型擦除");

    std::cout << "std::function 实现了类型擦除" << std::endl << std::endl;

    std::cout << "--- 存储不同类型 ---" << std::endl << std::endl;

    // 普通函数
    auto normalFunc = [](int x) { return x * 2; };

    // 仿函数
    Adder adder(10);

    // lambda
    int base = 5;
    auto lambda = [base](int x) { return x + base; };

    std::cout << "三种不同类型的可调用对象" << std::endl;
    std::cout << "但都可以存储在 std::function<int(int)> 中" << std::endl << std::endl;

    std::vector<std::function<int(int)>> funcs;
    funcs.push_back(normalFunc);
    funcs.push_back(adder);
    funcs.push_back(lambda);

    std::cout << "存储在同一容器中:" << std::endl;
    for (size_t i = 0; i < funcs.size(); ++i) {
        std::cout << "  funcs[" << i << "](10) = " << funcs[i](10) << std::endl;
    }

    std::cout << "\n--- 类型安全 ---" << std::endl << std::endl;

    std::cout << "虽然擦除了具体类型，但签名仍然类型安全" << std::endl;

    std::function<int(int)> f1 = [](int x) { return x; };
    // std::function<int(int)> f2 = [](double x) { return x; };  // 编译错误

    std::cout << "不匹配的签名会导致编译错误" << std::endl;

    std::cout << "\n类型擦除 + 类型安全" << std::endl;
}

// ============ 空函数检查 ============

void demonstrateEmptyCheck() {
    printSeparator("空函数检查");

    std::cout << "std::function 可能为空" << std::endl << std::endl;

    std::function<void()> func;

    std::cout << "--- 检查是否为空 ---" << std::endl << std::endl;

    std::cout << "std::function<void()> func;  // 默认为空" << std::endl;

    if (!func) {
        std::cout << "func 为空" << std::endl;
    }

    if (func == nullptr) {
        std::cout << "func == nullptr" << std::endl;
    }

    std::cout << "\n--- 调用空函数 ---" << std::endl << std::endl;

    std::cout << "尝试调用空函数会抛出 std::bad_function_call" << std::endl;

    try {
        func();
    } catch (const std::bad_function_call& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    std::cout << "\n--- 赋值后 ---" << std::endl << std::endl;

    func = []() { std::cout << "  执行函数" << std::endl; };

    if (func) {
        std::cout << "func 不为空，可以调用:" << std::endl;
        func();
    }

    std::cout << "\n始终检查 std::function 是否为空" << std::endl;
}

// ============ 性能考虑 ============

void demonstratePerformance() {
    printSeparator("性能考虑");

    std::cout << "std::function 有一定性能开销" << std::endl << std::endl;

    std::cout << "--- 开销来源 ---" << std::endl << std::endl;

    std::cout << "1. 类型擦除需要虚函数调用" << std::endl;
    std::cout << "2. 小对象优化 (SBO)" << std::endl;
    std::cout << "3. 可能的堆分配" << std::endl;

    std::cout << "\n--- 小对象优化 ---" << std::endl << std::endl;

    std::cout << "小 lambda 通常存储在栈上（SBO）" << std::endl;
    std::function<int(int)> small = [](int x) { return x * 2; };

    std::cout << "\n大捕获可能触发堆分配" << std::endl;
    std::array<int, 100> big_data{};
    std::function<int(int)> big = [big_data](int x) { return x; };

    std::cout << "\n--- 性能建议 ---" << std::endl << std::endl;

    std::cout << "• 性能关键路径避免使用" << std::endl;
    std::cout << "• 使用 lambda 或模板参数代替" << std::endl;
    std::cout << "• 回调、策略模式等场景值得使用" << std::endl;
    std::cout << "• 避免频繁创建销毁" << std::endl;

    std::cout << "\n--- 对比 ---" << std::endl << std::endl;

    std::cout << "函数指针:     最快，但功能有限" << std::endl;
    std::cout << "模板:         快速，但编译时确定" << std::endl;
    std::cout << "std::function: 灵活，有小开销" << std::endl;

    std::cout << "\n根据需求权衡性能和灵活性" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 用于回调和事件系统" << std::endl;
    std::cout << "   最适合的使用场景" << std::endl;

    std::cout << "\n2. 实现策略模式" << std::endl;
    std::cout << "   运行时切换算法" << std::endl;

    std::cout << "\n3. 检查是否为空" << std::endl;
    std::cout << "   if (func) func();" << std::endl;

    std::cout << "\n4. 使用 auto 简化" << std::endl;
    std::cout << "   auto cb = std::function<void()>{...};" << std::endl;

    std::cout << "\n5. lambda 是最常见来源" << std::endl;
    std::cout << "   简洁且功能强大" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 有性能开销" << std::endl;
    std::cout << "   虚函数调用 + 可能的堆分配" << std::endl;

    std::cout << "\n2. 可能为空" << std::endl;
    std::cout << "   调用前检查" << std::endl;

    std::cout << "\n3. 不能比较" << std::endl;
    std::cout << "   func1 == func2 会编译错误" << std::endl;

    std::cout << "\n4. 捕获的生命周期" << std::endl;
    std::cout << "   引用捕获注意悬空" << std::endl;

    std::cout << "\n5. 考虑使用模板" << std::endl;
    std::cout << "   性能关键代码" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 回调函数" << std::endl;
    std::cout << "  • 事件处理" << std::endl;
    std::cout << "  • 策略模式" << std::endl;
    std::cout << "  • 命令模式" << std::endl;
    std::cout << "  • 延迟执行" << std::endl;

    std::cout << "\n\n💡 不适合场景:" << std::endl;
    std::cout << "  • 性能关键的循环" << std::endl;
    std::cout << "  • 简单函数指针足够" << std::endl;
    std::cout << "  • 模板能满足需求" << std::endl;

    std::cout << "\nstd::function：灵活的函数包装器！" << std::endl;
}

int main() {
    std::cout << "=== C++11: function 函数包装器 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateWrapFunction();
    demonstrateWrapLambda();
    demonstrateWrapFunctor();
    demonstrateWrapMemberFunction();
    demonstrateCallback();
    demonstrateStrategy();
    demonstrateTypeErasure();
    demonstrateEmptyCheck();
    demonstratePerformance();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. std::function 通用函数包装器" << std::endl;
    std::cout << "2. 可存储任何可调用对象" << std::endl;
    std::cout << "3. 类型擦除 + 类型安全" << std::endl;
    std::cout << "4. 适合回调和策略模式" << std::endl;
    std::cout << "5. 检查是否为空" << std::endl;
    std::cout << "6. 有一定性能开销" << std::endl;
    std::cout << "7. lambda 是最佳搭档" << std::endl;
    std::cout << "8. 灵活性和性能的权衡" << std::endl;
    std::cout << "\nstd::function：现代 C++ 的函数抽象！" << std::endl;

    return 0;
}
