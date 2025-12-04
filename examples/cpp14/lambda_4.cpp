/**
 * 示例: cpp14_lambda_4.cpp
 * 主题: 完美转发 Lambda
 *
 * 知识点:
 * - auto&& 参数
 * - 转发引用
 * - std::forward 使用
 * - 左值右值处理
 * - 完美转发原理
 * - 与泛型 lambda 结合
 * - 实现通用包装器
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_lambda_4
 */

#include <iostream>
#include <string>
#include <utility>
#include <vector>
#include <memory>
#include <functional>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("完美转发 Lambda 基础");

    std::cout << "完美转发 Lambda:" << std::endl;
    std::cout << "• 使用 auto&& 参数" << std::endl;
    std::cout << "• 保持值类别（左值/右值）" << std::endl;
    std::cout << "• 配合 std::forward 转发" << std::endl;
    std::cout << "• 实现通用包装器" << std::endl;

    std::cout << "\n--- auto&& 是转发引用 ---" << std::endl << std::endl;

    std::cout << "左值 → auto&& 推导为左值引用" << std::endl;
    std::cout << "右值 → auto&& 推导为右值引用" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "[](auto&& x) {" << std::endl;
    std::cout << "    // x 是转发引用" << std::endl;
    std::cout << "    process(std::forward<decltype(x)>(x));" << std::endl;
    std::cout << "}" << std::endl;
}

// ============ 值类别保持 ============

void acceptLvalue(std::string& s) {
    std::cout << "  接受左值: " << s << std::endl;
}

void acceptRvalue(std::string&& s) {
    std::cout << "  接受右值: " << s << std::endl;
}

void acceptConst(const std::string& s) {
    std::cout << "  接受 const: " << s << std::endl;
}

void demonstrateValueCategory() {
    printSeparator("值类别保持");

    std::cout << "--- auto&& 接受任意值 ---" << std::endl << std::endl;

    auto forwarder = [](auto&& arg) {
        std::cout << "  lambda 接收参数" << std::endl;
    };

    std::cout << "auto forwarder = [](auto&& arg) { ... };" << std::endl << std::endl;

    std::string lvalue = "left";
    std::cout << "传递左值:" << std::endl;
    forwarder(lvalue);

    std::cout << "\n传递右值:" << std::endl;
    forwarder(std::string("right"));

    std::cout << "\n传递 const:" << std::endl;
    const std::string const_val = "const";
    forwarder(const_val);

    std::cout << "\n--- 完美转发 ---" << std::endl << std::endl;

    auto perfect = [](auto&& arg) {
        using T = decltype(arg);
        std::cout << "  转发到特定重载..." << std::endl;

        // 这里简化演示，实际会根据类型选择
        if (std::is_lvalue_reference<T>::value) {
            std::cout << "  (检测到左值引用)" << std::endl;
        } else {
            std::cout << "  (检测到右值引用)" << std::endl;
        }
    };

    std::string s = "test";
    perfect(s);  // 左值
    perfect(std::string("temp"));  // 右值

    std::cout << "\nauto&& 保持原始值类别" << std::endl;
}

// ============ std::forward 使用 ============

template<typename T>
void process(T&& value) {
    std::cout << "  process: ";
    if (std::is_lvalue_reference<T>::value) {
        std::cout << "左值 " << value << std::endl;
    } else {
        std::cout << "右值 " << value << std::endl;
    }
}

void demonstrateForward() {
    printSeparator("std::forward 使用");

    std::cout << "--- 不使用 forward ---" << std::endl << std::endl;

    auto without_forward = [](auto&& arg) {
        std::cout << "  直接传递 (丢失右值特性):" << std::endl;
        // arg 作为命名对象，总是左值
        process(arg);
    };

    std::cout << "传递右值:" << std::endl;
    without_forward(std::string("temp"));  // 但 process 收到左值

    std::cout << "\n--- 使用 forward ---" << std::endl << std::endl;

    auto with_forward = [](auto&& arg) {
        std::cout << "  使用 forward 转发:" << std::endl;
        process(std::forward<decltype(arg)>(arg));
    };

    std::cout << "传递左值:" << std::endl;
    std::string lval = "left";
    with_forward(lval);

    std::cout << "\n传递右值:" << std::endl;
    with_forward(std::string("right"));

    std::cout << "\nstd::forward 保持值类别" << std::endl;
}

// ============ 多参数转发 ============

template<typename... Args>
void multiProcess(Args&&... args) {
    std::cout << "  处理 " << sizeof...(args) << " 个参数" << std::endl;
}

void demonstrateMultiParam() {
    printSeparator("多参数转发");

    std::cout << "--- 可变参数转发 ---" << std::endl << std::endl;

    auto forwarder = [](auto&&... args) {
        std::cout << "  转发 " << sizeof...(args) << " 个参数..." << std::endl;
        multiProcess(std::forward<decltype(args)>(args)...);
    };

    std::cout << "forwarder(1, 2, 3):" << std::endl;
    forwarder(1, 2, 3);

    std::cout << "\nforwarder(\"hello\", 42, 3.14):" << std::endl;
    forwarder("hello", 42, 3.14);

    std::cout << "\n--- 混合左右值 ---" << std::endl << std::endl;

    int x = 10;
    std::string s = "test";

    std::cout << "forwarder(x, std::move(s), 42):" << std::endl;
    forwarder(x, std::move(s), 42);

    std::cout << "\n可变参数 + 完美转发" << std::endl;
}

// ============ 实现通用包装器 ============

class Logger {
public:
    void log(const std::string& msg) {
        std::cout << "  [LOG] " << msg << std::endl;
    }
};

template<typename Func, typename... Args>
auto makeLoggingWrapper(Func func, Args&&... bound_args) {
    return [func, ... args = std::forward<Args>(bound_args)]
           (auto&&... call_args) mutable {
        std::cout << "  包装器：执行前" << std::endl;
        auto result = func(std::forward<decltype(args)>(args)...,
                          std::forward<decltype(call_args)>(call_args)...);
        std::cout << "  包装器：执行后" << std::endl;
        return result;
    };
}

void demonstrateWrapper() {
    printSeparator("通用包装器");

    std::cout << "--- 函数包装 ---" << std::endl << std::endl;

    auto add = [](int a, int b) {
        std::cout << "    计算 " << a << " + " << b << std::endl;
        return a + b;
    };

    auto wrapped = makeLoggingWrapper(add, 10);

    std::cout << "wrapped(5) =>" << std::endl;
    int result = wrapped(5);
    std::cout << "  结果: " << result << std::endl;

    std::cout << "\n--- 延迟调用 ---" << std::endl << std::endl;

    auto delayed = [](auto&& func, auto&&... args) {
        std::cout << "  (准备延迟调用)" << std::endl;
        return [f = std::forward<decltype(func)>(func),
                ... captured = std::forward<decltype(args)>(args)]() mutable {
            std::cout << "  执行延迟调用..." << std::endl;
            return f(std::forward<decltype(captured)>(captured)...);
        };
    };

    auto deferred = delayed([](int x, int y) {
        std::cout << "    实际计算 " << x << " * " << y << std::endl;
        return x * y;
    }, 3, 4);

    std::cout << "创建延迟调用" << std::endl;
    std::cout << "\n执行:" << std::endl;
    std::cout << "结果: " << deferred() << std::endl;

    std::cout << "\n完美转发实现通用包装" << std::endl;
}

// ============ unique_ptr 转发 ============

void takeOwnership(std::unique_ptr<int> ptr) {
    std::cout << "  获得所有权: " << *ptr << std::endl;
}

void borrowReference(const std::unique_ptr<int>& ptr) {
    std::cout << "  借用引用: " << *ptr << std::endl;
}

void demonstrateUniquePtr() {
    printSeparator("unique_ptr 转发");

    std::cout << "--- 完美转发 unique_ptr ---" << std::endl << std::endl;

    // 转移所有权的 lambda
    auto transfer = [](auto&& ptr) {
        std::cout << "  lambda 转发 unique_ptr" << std::endl;
        takeOwnership(std::forward<decltype(ptr)>(ptr));
    };

    std::cout << "创建 unique_ptr 并转移所有权:" << std::endl;
    auto ptr1 = std::make_unique<int>(42);
    transfer(std::move(ptr1));
    std::cout << "ptr1 已移动: " << (ptr1 ? "否" : "是") << std::endl;

    std::cout << "\n--- 借用引用 ---" << std::endl << std::endl;

    // 借用引用的 lambda
    auto borrow = [](const auto& ptr) {
        std::cout << "  lambda 借用 unique_ptr" << std::endl;
        borrowReference(ptr);
    };

    auto ptr2 = std::make_unique<int>(100);
    borrow(ptr2);
    std::cout << "ptr2 仍有效: " << (ptr2 ? "是" : "否") << std::endl;

    std::cout << "\n完美转发保持值类别" << std::endl;
}

// ============ 性能优化 ============

class BigObject {
public:
    BigObject() {
        std::cout << "    BigObject 默认构造" << std::endl;
    }

    BigObject(const BigObject&) {
        std::cout << "    BigObject 拷贝构造" << std::endl;
    }

    BigObject(BigObject&&) {
        std::cout << "    BigObject 移动构造" << std::endl;
    }
};

template<typename T>
void sink(T&& obj) {
    BigObject local = std::forward<T>(obj);
    std::cout << "    存储完毕" << std::endl;
}

void demonstratePerformance() {
    printSeparator("性能优化");

    std::cout << "--- 避免不必要拷贝 ---" << std::endl << std::endl;

    auto forwarder = [](auto&& obj) {
        std::cout << "  lambda 转发..." << std::endl;
        sink(std::forward<decltype(obj)>(obj));
    };

    std::cout << "传递左值:" << std::endl;
    BigObject lval;
    forwarder(lval);  // 拷贝

    std::cout << "\n传递右值:" << std::endl;
    forwarder(BigObject{});  // 移动

    std::cout << "\n完美转发选择最优操作" << std::endl;

    std::cout << "\n--- 不使用转发的开销 ---" << std::endl << std::endl;

    auto bad_forwarder = [](auto obj) {  // 按值传递
        std::cout << "  (总是拷贝)" << std::endl;
        sink(std::move(obj));
    };

    std::cout << "传递右值 (但仍拷贝):" << std::endl;
    bad_forwarder(BigObject{});

    std::cout << "\n按值传递总是拷贝" << std::endl;
}

// ============ 实际应用 ============

template<typename Func>
auto measureTime(Func&& func) {
    return [f = std::forward<Func>(func)](auto&&... args) mutable {
        std::cout << "  [计时开始]" << std::endl;
        auto result = f(std::forward<decltype(args)>(args)...);
        std::cout << "  [计时结束]" << std::endl;
        return result;
    };
}

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- 性能测量包装器 ---" << std::endl << std::endl;

    auto compute = [](int x, int y) {
        int result = x * y;
        std::cout << "    计算: " << x << " * " << y << " = " << result << std::endl;
        return result;
    };

    auto timed = measureTime(compute);

    std::cout << "执行 timed(3, 4):" << std::endl;
    int result = timed(3, 4);
    std::cout << "结果: " << result << std::endl;

    std::cout << "\n--- 参数验证包装器 ---" << std::endl << std::endl;

    auto validator = [](auto&& func) {
        return [f = std::forward<decltype(func)>(func)](auto&&... args) mutable {
            std::cout << "  验证参数..." << std::endl;
            return f(std::forward<decltype(args)>(args)...);
        };
    };

    auto validated_add = validator([](int a, int b) {
        return a + b;
    });

    std::cout << "validated_add(10, 20) = " << validated_add(10, 20) << std::endl;

    std::cout << "\n完美转发实现通用工具" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 使用 auto&& 接受任意类型" << std::endl;
    std::cout << "   左值、右值都可以" << std::endl;

    std::cout << "\n2. 配合 std::forward 转发" << std::endl;
    std::cout << "   std::forward<decltype(x)>(x)" << std::endl;

    std::cout << "\n3. 可变参数用 auto&&..." << std::endl;
    std::cout << "   [](auto&&... args)" << std::endl;

    std::cout << "\n4. 实现通用包装器" << std::endl;
    std::cout << "   保持原始值类别" << std::endl;

    std::cout << "\n5. 避免不必要的拷贝" << std::endl;
    std::cout << "   利用移动语义" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 不要忘记 std::forward" << std::endl;
    std::cout << "   否则总是左值" << std::endl;

    std::cout << "\n2. forward 的类型参数" << std::endl;
    std::cout << "   必须是 decltype(x)" << std::endl;

    std::cout << "\n3. 命名的右值引用是左值" << std::endl;
    std::cout << "   需要 forward 恢复右值特性" << std::endl;

    std::cout << "\n4. 只转发一次" << std::endl;
    std::cout << "   多次转发会出错" << std::endl;

    std::cout << "\n5. auto&& 不是 const" << std::endl;
    std::cout << "   可以修改左值" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 通用包装器" << std::endl;
    std::cout << "  • 完美转发参数" << std::endl;
    std::cout << "  • 性能敏感代码" << std::endl;
    std::cout << "  • 泛型工具函数" << std::endl;
    std::cout << "  • 避免拷贝" << std::endl;

    std::cout << "\n完美转发 Lambda：零开销抽象！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 完美转发 Lambda ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateValueCategory();
    demonstrateForward();
    demonstrateMultiParam();
    demonstrateWrapper();
    demonstrateUniquePtr();
    demonstratePerformance();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. auto&& 是转发引用" << std::endl;
    std::cout << "2. 保持左值/右值特性" << std::endl;
    std::cout << "3. std::forward 完美转发" << std::endl;
    std::cout << "4. decltype(x) 获取类型" << std::endl;
    std::cout << "5. 支持可变参数" << std::endl;
    std::cout << "6. 避免不必要拷贝" << std::endl;
    std::cout << "7. 实现通用包装器" << std::endl;
    std::cout << "8. 保证性能优化" << std::endl;
    std::cout << "\n完美转发：高效泛型编程！" << std::endl;

    return 0;
}
