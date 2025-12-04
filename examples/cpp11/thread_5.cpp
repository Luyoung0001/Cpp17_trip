/**
 * 示例: cpp11_thread_5.cpp
 * 主题: 线程支持库 - future 和 promise
 *
 * 知识点:
 * - std::future 获取异步结果
 * - std::promise 设置异步结果
 * - get() 获取值
 * - wait() 等待完成
 * - wait_for() 超时等待
 * - shared_future 多次获取
 * - future 状态
 * - 异常传递
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_thread_5
 */

#include <iostream>
#include <thread>
#include <future>
#include <string>
#include <vector>
#include <chrono>
#include <stdexcept>
#include <sstream>
#include <mutex>

std::mutex cout_mtx;
void safePrint(const std::string& msg) {
    std::lock_guard<std::mutex> lock(cout_mtx);
    std::cout << msg << std::endl;
}

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("future 和 promise 基础");

    std::cout << "future 和 promise:" << std::endl;
    std::cout << "• 线程间传递单个值" << std::endl;
    std::cout << "• promise 设置值" << std::endl;
    std::cout << "• future 获取值" << std::endl;
    std::cout << "• <future> 头文件" << std::endl;

    std::cout << "\n--- 基本模型 ---" << std::endl << std::endl;

    std::cout << "std::promise<int> prom;" << std::endl;
    std::cout << "std::future<int> fut = prom.get_future();" << std::endl;
    std::cout << std::endl;
    std::cout << "// 生产者线程" << std::endl;
    std::cout << "prom.set_value(42);" << std::endl;
    std::cout << std::endl;
    std::cout << "// 消费者线程" << std::endl;
    std::cout << "int result = fut.get();  // 阻塞直到有值" << std::endl;

    std::cout << "\nfuture/promise 提供类型安全的异步通信" << std::endl;
}

// ============ 基本用法 ============

void computeValue(std::promise<int> prom) {
    safePrint("  [子线程] 开始计算...");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    int result = 42;
    safePrint("  [子线程] 计算完成，设置结果");
    prom.set_value(result);
}

void demonstrateBasicUsage() {
    printSeparator("基本用法");

    std::cout << "promise 设置值，future 获取值" << std::endl << std::endl;

    std::cout << "std::promise<int> prom;" << std::endl;
    std::cout << "std::future<int> fut = prom.get_future();" << std::endl;
    std::cout << std::endl;
    std::cout << "std::thread t(computeValue, std::move(prom));" << std::endl;
    std::cout << "int result = fut.get();" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    std::promise<int> prom;
    std::future<int> fut = prom.get_future();

    safePrint("[主线程] 创建线程");
    std::thread t(computeValue, std::move(prom));

    safePrint("[主线程] 等待结果...");
    int result = fut.get();

    std::stringstream ss;
    ss << "[主线程] 获取到结果: " << result;
    safePrint(ss.str());

    t.join();

    std::cout << "\nfuture.get() 会阻塞直到 promise.set_value()" << std::endl;
}

// ============ future 只能获取一次 ============

void demonstrateSingleGet() {
    printSeparator("future 只能获取一次");

    std::cout << "future::get() 只能调用一次" << std::endl << std::endl;

    std::promise<int> prom;
    std::future<int> fut = prom.get_future();

    prom.set_value(100);

    std::cout << "第一次 get(): " << fut.get() << std::endl;

    std::cout << "\n// int value2 = fut.get();  // ❌ 运行时错误！" << std::endl;
    std::cout << "// future 已经无效" << std::endl;

    std::cout << "\n--- valid() 检查状态 ---" << std::endl << std::endl;

    std::promise<int> prom2;
    std::future<int> fut2 = prom2.get_future();

    std::cout << "get() 前 valid(): " << std::boolalpha << fut2.valid() << std::endl;
    prom2.set_value(200);
    fut2.get();
    std::cout << "get() 后 valid(): " << fut2.valid() << std::endl;

    std::cout << "\nget() 移动值，之后 future 失效" << std::endl;
}

// ============ wait() 和 wait_for() ============

void demonstrateWait() {
    printSeparator("wait() 和 wait_for()");

    std::cout << "wait() 等待但不获取值" << std::endl;
    std::cout << "wait_for() 超时等待" << std::endl << std::endl;

    std::cout << "--- wait() ---" << std::endl << std::endl;

    std::promise<int> prom1;
    std::future<int> fut1 = prom1.get_future();

    std::thread t1([&prom1]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        prom1.set_value(42);
    });

    std::cout << "调用 wait()..." << std::endl;
    fut1.wait();
    std::cout << "wait() 返回，值已准备好" << std::endl;
    std::cout << "get(): " << fut1.get() << std::endl;

    t1.join();

    std::cout << "\n--- wait_for() ---" << std::endl << std::endl;

    std::promise<int> prom2;
    std::future<int> fut2 = prom2.get_future();

    std::thread t2([&prom2]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        prom2.set_value(100);
    });

    auto status = fut2.wait_for(std::chrono::milliseconds(50));

    if (status == std::future_status::timeout) {
        std::cout << "超时: 值还未准备好" << std::endl;
    }

    status = fut2.wait_for(std::chrono::milliseconds(200));

    if (status == std::future_status::ready) {
        std::cout << "就绪: " << fut2.get() << std::endl;
    }

    t2.join();

    std::cout << "\nwait_for 返回 future_status 枚举" << std::endl;
}

// ============ shared_future 多次获取 ============

void demonstrateSharedFuture() {
    printSeparator("shared_future 多次获取");

    std::cout << "shared_future 可以多次 get()" << std::endl << std::endl;

    std::cout << "std::promise<int> prom;" << std::endl;
    std::cout << "std::shared_future<int> fut = prom.get_future().share();" << std::endl;
    std::cout << std::endl;
    std::cout << "// 多个线程可以调用 fut.get()" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    std::promise<int> prom;
    std::shared_future<int> fut = prom.get_future().share();

    std::vector<std::thread> threads;
    for (int i = 1; i <= 3; ++i) {
        threads.emplace_back([fut, i]() {
            std::stringstream ss;
            ss << "  [线程 " << i << "] 等待结果...";
            safePrint(ss.str());

            int result = fut.get();

            ss.str("");
            ss << "  [线程 " << i << "] 获取到: " << result;
            safePrint(ss.str());
        });
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    safePrint("[主线程] 设置值");
    prom.set_value(999);

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\nshared_future 允许多个线程读取同一结果" << std::endl;
}

// ============ 传递异常 ============

void mayThrow(std::promise<int> prom, bool should_throw) {
    try {
        if (should_throw) {
            throw std::runtime_error("计算失败");
        }
        prom.set_value(42);
    } catch (...) {
        safePrint("  [子线程] 捕获异常，传递给 future");
        prom.set_exception(std::current_exception());
    }
}

void demonstrateException() {
    printSeparator("传递异常");

    std::cout << "promise 可以传递异常到 future" << std::endl << std::endl;

    std::cout << "try {" << std::endl;
    std::cout << "    throw std::runtime_error(\"error\");" << std::endl;
    std::cout << "} catch (...) {" << std::endl;
    std::cout << "    prom.set_exception(std::current_exception());" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 1: 正常值 ---" << std::endl << std::endl;

    std::promise<int> prom1;
    std::future<int> fut1 = prom1.get_future();
    std::thread t1(mayThrow, std::move(prom1), false);

    try {
        int result = fut1.get();
        std::cout << "获取到值: " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    t1.join();

    std::cout << "\n--- 测试 2: 异常 ---" << std::endl << std::endl;

    std::promise<int> prom2;
    std::future<int> fut2 = prom2.get_future();
    std::thread t2(mayThrow, std::move(prom2), true);

    try {
        int result = fut2.get();
        std::cout << "获取到值: " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    t2.join();

    std::cout << "\nfuture.get() 会重新抛出 promise 设置的异常" << std::endl;
}

// ============ promise 只能设置一次 ============

void demonstrateSingleSet() {
    printSeparator("promise 只能设置一次");

    std::cout << "promise 只能调用一次 set_value() 或 set_exception()" << std::endl << std::endl;

    std::promise<int> prom;
    std::future<int> fut = prom.get_future();

    prom.set_value(100);
    std::cout << "第一次 set_value(100) 成功" << std::endl;

    try {
        prom.set_value(200);
        std::cout << "第二次 set_value(200) 成功" << std::endl;
    } catch (const std::future_error& e) {
        std::cout << "第二次 set_value() 失败: " << e.what() << std::endl;
    }

    std::cout << "\n--- 未设置值的情况 ---" << std::endl << std::endl;

    std::cout << "如果 promise 析构时未设置值，future.get() 会抛出异常" << std::endl;

    std::future<int> fut2;
    {
        std::promise<int> prom2;
        fut2 = prom2.get_future();
        // prom2 析构，未设置值
    }

    try {
        fut2.get();
    } catch (const std::future_error& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
        std::cout << "错误代码: promise_already_satisfied 或 broken_promise" << std::endl;
    }

    std::cout << "\n确保 promise 总是设置值或异常" << std::endl;
}

// ============ 返回值包装 ============

template<typename T>
class Result {
public:
    Result(T value) : value_(std::move(value)), has_error_(false) {}
    Result(std::exception_ptr error) : error_(error), has_error_(true) {}

    T get() const {
        if (has_error_) {
            std::rethrow_exception(error_);
        }
        return value_;
    }

    bool hasError() const { return has_error_; }

private:
    T value_;
    std::exception_ptr error_;
    bool has_error_;
};

void demonstrateResultWrapper() {
    printSeparator("返回值包装");

    std::cout << "使用 Result 包装值或异常" << std::endl << std::endl;

    std::promise<Result<int>> prom;
    std::future<Result<int>> fut = prom.get_future();

    std::thread t([&prom]() {
        try {
            // 模拟计算
            throw std::runtime_error("计算错误");
            // prom.set_value(Result<int>(42));
        } catch (...) {
            prom.set_value(Result<int>(std::current_exception()));
        }
    });

    Result<int> result = fut.get();

    if (result.hasError()) {
        std::cout << "结果包含错误" << std::endl;
        try {
            result.get();
        } catch (const std::exception& e) {
            std::cout << "错误信息: " << e.what() << std::endl;
        }
    } else {
        std::cout << "结果: " << result.get() << std::endl;
    }

    t.join();

    std::cout << "\nResult 模式适合需要错误信息的场景" << std::endl;
}

// ============ 多个 promise ============

void demonstrateMultiplePromises() {
    printSeparator("多个 promise");

    std::cout << "一个函数可以操作多个 promise" << std::endl << std::endl;

    std::promise<int> prom1, prom2, prom3;
    std::future<int> fut1 = prom1.get_future();
    std::future<int> fut2 = prom2.get_future();
    std::future<int> fut3 = prom3.get_future();

    std::thread t([](std::promise<int> p1,
                     std::promise<int> p2,
                     std::promise<int> p3) {
        safePrint("  [线程] 计算三个值");

        p1.set_value(10);
        std::this_thread::sleep_for(std::chrono::milliseconds(20));

        p2.set_value(20);
        std::this_thread::sleep_for(std::chrono::milliseconds(20));

        p3.set_value(30);
    }, std::move(prom1), std::move(prom2), std::move(prom3));

    std::cout << "等待第一个值..." << std::endl;
    std::cout << "值 1: " << fut1.get() << std::endl;

    std::cout << "等待第二个值..." << std::endl;
    std::cout << "值 2: " << fut2.get() << std::endl;

    std::cout << "等待第三个值..." << std::endl;
    std::cout << "值 3: " << fut3.get() << std::endl;

    t.join();

    std::cout << "\n可以用多个 promise/future 传递多个值" << std::endl;
}

// ============ 任务链 ============

int step1() {
    safePrint("  [步骤1] 执行");
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    return 10;
}

int step2(int input) {
    std::stringstream ss;
    ss << "  [步骤2] 输入 " << input << "，执行";
    safePrint(ss.str());
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    return input * 2;
}

int step3(int input) {
    std::stringstream ss;
    ss << "  [步骤3] 输入 " << input << "，执行";
    safePrint(ss.str());
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    return input + 5;
}

void demonstrateTaskChain() {
    printSeparator("任务链");

    std::cout << "使用 promise/future 实现任务链" << std::endl << std::endl;

    std::promise<int> prom1;
    std::future<int> fut1 = prom1.get_future();

    // 步骤 1
    std::thread t1([](std::promise<int> p) {
        int result = step1();
        p.set_value(result);
    }, std::move(prom1));

    // 步骤 2
    std::promise<int> prom2;
    std::future<int> fut2 = prom2.get_future();

    std::thread t2([](std::future<int> f, std::promise<int> p) {
        int input = f.get();
        int result = step2(input);
        p.set_value(result);
    }, std::move(fut1), std::move(prom2));

    // 步骤 3
    std::promise<int> prom3;
    std::future<int> fut3 = prom3.get_future();

    std::thread t3([](std::future<int> f, std::promise<int> p) {
        int input = f.get();
        int result = step3(input);
        p.set_value(result);
    }, std::move(fut2), std::move(prom3));

    int final_result = fut3.get();
    std::cout << "\n最终结果: " << final_result << std::endl;

    t1.join();
    t2.join();
    t3.join();

    std::cout << "\nfuture/promise 可以串联异步任务" << std::endl;
}

// ============ 并发任务汇总 ============

void demonstrateConcurrentCollection() {
    printSeparator("并发任务汇总");

    std::cout << "收集多个并发任务的结果" << std::endl << std::endl;

    std::vector<std::promise<int>> promises(3);
    std::vector<std::future<int>> futures;

    for (auto& p : promises) {
        futures.push_back(p.get_future());
    }

    std::vector<std::thread> threads;
    for (size_t i = 0; i < promises.size(); ++i) {
        threads.emplace_back([](std::promise<int> p, int id) {
            std::stringstream ss;
            ss << "  [任务 " << id << "] 执行";
            safePrint(ss.str());

            std::this_thread::sleep_for(std::chrono::milliseconds(50 * id));
            p.set_value((id + 1) * 100);
        }, std::move(promises[i]), i);
    }

    std::cout << "等待所有任务完成..." << std::endl;

    int sum = 0;
    for (size_t i = 0; i < futures.size(); ++i) {
        int result = futures[i].get();
        std::cout << "任务 " << i << " 结果: " << result << std::endl;
        sum += result;
    }

    std::cout << "总和: " << sum << std::endl;

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\nfuture 适合收集并发任务的结果" << std::endl;
}

// ============ future vs condition_variable ============

void demonstrateComparison() {
    printSeparator("future vs condition_variable");

    std::cout << "┌────────────────────────┬─────────────┬─────────────────┐" << std::endl;
    std::cout << "│      特性              │   future    │ condition_var   │" << std::endl;
    std::cout << "├────────────────────────┼─────────────┼─────────────────┤" << std::endl;
    std::cout << "│ 传递单个值             │     ✅      │      ❌         │" << std::endl;
    std::cout << "│ 传递多个值             │     ❌      │      ✅         │" << std::endl;
    std::cout << "│ 类型安全               │     ✅      │      ❌         │" << std::endl;
    std::cout << "│ 只能使用一次           │     ✅      │      ❌         │" << std::endl;
    std::cout << "│ 传递异常               │     ✅      │      ❌         │" << std::endl;
    std::cout << "│ 轻量级                 │     ❌      │      ✅         │" << std::endl;
    std::cout << "│ 适合生产者-消费者      │     ❌      │      ✅         │" << std::endl;
    std::cout << "└────────────────────────┴─────────────┴─────────────────┘" << std::endl;

    std::cout << "\n选择指南:" << std::endl;
    std::cout << "• 单次传值 → future/promise" << std::endl;
    std::cout << "• 多次通知 → condition_variable" << std::endl;
    std::cout << "• 类型安全 → future/promise" << std::endl;
    std::cout << "• 队列模型 → condition_variable" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 传递 promise 用移动语义" << std::endl;
    std::cout << "   std::thread(func, std::move(prom))" << std::endl;

    std::cout << "\n2. 总是设置值或异常" << std::endl;
    std::cout << "   防止 future 析构时抛异常" << std::endl;

    std::cout << "\n3. 检查 future 有效性" << std::endl;
    std::cout << "   if (fut.valid()) { ... }" << std::endl;

    std::cout << "\n4. 多次读取用 shared_future" << std::endl;
    std::cout << "   auto sf = fut.share()" << std::endl;

    std::cout << "\n5. 优先使用 async (下一节)" << std::endl;
    std::cout << "   比手动创建 promise 更简单" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. future.get() 只能调用一次" << std::endl;
    std::cout << "   之后 future 失效" << std::endl;

    std::cout << "\n2. promise.set_value() 只能调用一次" << std::endl;
    std::cout << "   第二次调用会抛异常" << std::endl;

    std::cout << "\n3. promise 析构时未设置值" << std::endl;
    std::cout << "   future.get() 会抛 broken_promise" << std::endl;

    std::cout << "\n4. get() 会阻塞" << std::endl;
    std::cout << "   考虑使用 wait_for 超时" << std::endl;

    std::cout << "\n5. future 不可拷贝" << std::endl;
    std::cout << "   只能移动（shared_future 除外）" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 线程返回单个值" << std::endl;
    std::cout << "  • 异步任务结果" << std::endl;
    std::cout << "  • 跨线程异常传递" << std::endl;
    std::cout << "  • 任务链构建" << std::endl;

    std::cout << "\nfuture/promise：类型安全的异步通信！" << std::endl;
}

int main() {
    std::cout << "=== C++11: future 和 promise ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicUsage();
    demonstrateSingleGet();
    demonstrateWait();
    demonstrateSharedFuture();
    demonstrateException();
    demonstrateSingleSet();
    demonstrateResultWrapper();
    demonstrateMultiplePromises();
    demonstrateTaskChain();
    demonstrateConcurrentCollection();
    demonstrateComparison();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. promise 设置值，future 获取值" << std::endl;
    std::cout << "2. get() 阻塞直到值准备好" << std::endl;
    std::cout << "3. future 只能 get() 一次" << std::endl;
    std::cout << "4. promise 只能 set 一次" << std::endl;
    std::cout << "5. shared_future 可多次获取" << std::endl;
    std::cout << "6. 可以传递异常" << std::endl;
    std::cout << "7. wait_for 支持超时" << std::endl;
    std::cout << "8. 适合单次值传递" << std::endl;
    std::cout << "\nfuture/promise：简化异步编程！" << std::endl;

    return 0;
}
