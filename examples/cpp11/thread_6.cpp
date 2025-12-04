/**
 * 示例: cpp11_thread_6.cpp
 * 主题: 线程支持库 - async 异步任务
 *
 * 知识点:
 * - std::async 创建异步任务
 * - launch::async 强制异步
 * - launch::deferred 延迟执行
 * - 自动管理线程
 * - 返回 future
 * - 与 thread 的区别
 * - 异常处理
 * - 性能考虑
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_thread_6
 */

#include <iostream>
#include <future>
#include <thread>
#include <string>
#include <vector>
#include <chrono>
#include <stdexcept>
#include <sstream>
#include <mutex>
#include <numeric>

std::mutex cout_mtx;
void safePrint(const std::string& msg) {
    std::lock_guard<std::mutex> lock(cout_mtx);
    std::cout << msg << std::endl;
}

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("async 基础概念");

    std::cout << "std::async:" << std::endl;
    std::cout << "• 简化异步任务创建" << std::endl;
    std::cout << "• 自动管理线程生命周期" << std::endl;
    std::cout << "• 返回 std::future" << std::endl;
    std::cout << "• 支持延迟执行" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "#include <future>" << std::endl;
    std::cout << std::endl;
    std::cout << "// 创建异步任务" << std::endl;
    std::cout << "std::future<int> fut = std::async(computeValue);" << std::endl;
    std::cout << std::endl;
    std::cout << "// 获取结果" << std::endl;
    std::cout << "int result = fut.get();" << std::endl;

    std::cout << "\n比手动创建 thread + promise 更简单" << std::endl;
}

// ============ 基本用法 ============

int computeValue() {
    safePrint("  [异步任务] 开始计算");
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    safePrint("  [异步任务] 计算完成");
    return 42;
}

void demonstrateBasicUsage() {
    printSeparator("基本用法");

    std::cout << "使用 async 创建异步任务" << std::endl << std::endl;

    std::cout << "int computeValue() {" << std::endl;
    std::cout << "    // 耗时计算" << std::endl;
    std::cout << "    return 42;" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "std::future<int> fut = std::async(computeValue);" << std::endl;
    std::cout << "int result = fut.get();" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    std::cout << "[主线程] 启动异步任务" << std::endl;
    std::future<int> fut = std::async(computeValue);

    std::cout << "[主线程] 做其他事情..." << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    std::cout << "[主线程] 获取结果: " << fut.get() << std::endl;

    std::cout << "\nasync 自动管理线程，无需 join" << std::endl;
}

// ============ 带参数的 async ============

int multiply(int a, int b) {
    std::stringstream ss;
    ss << "  [异步] 计算 " << a << " * " << b;
    safePrint(ss.str());

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    return a * b;
}

void processString(const std::string& str, int& result) {
    std::stringstream ss;
    ss << "  [异步] 处理字符串: " << str;
    safePrint(ss.str());

    result = static_cast<int>(str.length());
}

void demonstrateWithArguments() {
    printSeparator("带参数的 async");

    std::cout << "async 可以传递参数" << std::endl << std::endl;

    std::cout << "// 传值" << std::endl;
    std::cout << "auto fut = std::async(multiply, 6, 7);" << std::endl;

    std::cout << "\n--- 测试 1: 传值 ---" << std::endl << std::endl;

    auto fut1 = std::async(multiply, 6, 7);
    std::cout << "结果: " << fut1.get() << std::endl;

    std::cout << "\n--- 测试 2: 传引用 ---" << std::endl << std::endl;

    std::cout << "// 传引用用 std::ref" << std::endl;
    int result = 0;
    auto fut2 = std::async(processString, "Hello", std::ref(result));
    fut2.get();
    std::cout << "字符串长度: " << result << std::endl;

    std::cout << "\n参数传递规则与 std::thread 相同" << std::endl;
}

// ============ Lambda 表达式 ============

void demonstrateLambda() {
    printSeparator("Lambda 表达式");

    std::cout << "async 常与 lambda 配合使用" << std::endl << std::endl;

    std::cout << "auto fut = std::async([](int x) {" << std::endl;
    std::cout << "    return x * x;" << std::endl;
    std::cout << "}, 10);" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    auto fut1 = std::async([](int x) {
        std::stringstream ss;
        ss << "  [Lambda] 计算 " << x << " 的平方";
        safePrint(ss.str());
        return x * x;
    }, 10);

    std::cout << "10 的平方: " << fut1.get() << std::endl;

    std::cout << "\n--- 捕获变量 ---" << std::endl << std::endl;

    int base = 100;
    auto fut2 = std::async([base](int x) {
        safePrint("  [Lambda] 使用捕获的 base");
        return base + x;
    }, 23);

    std::cout << "100 + 23 = " << fut2.get() << std::endl;

    std::cout << "\nLambda 使 async 更灵活" << std::endl;
}

// ============ launch::async vs launch::deferred ============

void task(const std::string& name) {
    std::stringstream ss;
    ss << "  [" << name << "] 线程ID: " << std::this_thread::get_id();
    safePrint(ss.str());
}

void demonstrateLaunchPolicy() {
    printSeparator("启动策略: async vs deferred");

    std::cout << "launch 策略控制执行时机" << std::endl << std::endl;

    std::cout << "--- launch::async (强制异步) ---" << std::endl << std::endl;

    std::cout << "std::launch::async 立即在新线程执行" << std::endl;

    std::future<void> fut1 = std::async(std::launch::async, task, "async");
    std::cout << "主线程ID: " << std::this_thread::get_id() << std::endl;
    fut1.get();

    std::cout << "\n--- launch::deferred (延迟执行) ---" << std::endl << std::endl;

    std::cout << "std::launch::deferred 调用 get() 时才执行" << std::endl;

    std::future<void> fut2 = std::async(std::launch::deferred, task, "deferred");
    std::cout << "创建后，任务未执行" << std::endl;
    std::cout << "主线程ID: " << std::this_thread::get_id() << std::endl;

    std::cout << "调用 get()..." << std::endl;
    fut2.get();
    std::cout << "任务在主线程执行" << std::endl;

    std::cout << "\n--- 默认策略 ---" << std::endl << std::endl;

    std::cout << "不指定策略时，实现可以选择" << std::endl;
    std::cout << "通常是 async | deferred" << std::endl;

    auto fut3 = std::async([]() {
        safePrint("  [默认] 执行");
    });
    fut3.get();

    std::cout << "\n推荐明确指定策略" << std::endl;
}

// ============ async vs thread ============

void demonstrateAsyncVsThread() {
    printSeparator("async vs thread");

    std::cout << "┌────────────────────────┬─────────────┬─────────────┐" << std::endl;
    std::cout << "│      特性              │    async    │   thread    │" << std::endl;
    std::cout << "├────────────────────────┼─────────────┼─────────────┤" << std::endl;
    std::cout << "│ 返回值                 │     ✅      │     ❌      │" << std::endl;
    std::cout << "│ 异常传递               │     ✅      │     ❌      │" << std::endl;
    std::cout << "│ 自动 join              │     ✅      │     ❌      │" << std::endl;
    std::cout << "│ 支持延迟执行           │     ✅      │     ❌      │" << std::endl;
    std::cout << "│ 更细粒度控制           │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 简单易用               │     ✅      │     ❌      │" << std::endl;
    std::cout << "└────────────────────────┴─────────────┴─────────────┘" << std::endl;

    std::cout << "\n--- 对比示例 ---" << std::endl << std::endl;

    std::cout << "// 使用 thread" << std::endl;
    std::cout << "std::promise<int> prom;" << std::endl;
    std::cout << "std::future<int> fut = prom.get_future();" << std::endl;
    std::cout << "std::thread t([&prom]() {" << std::endl;
    std::cout << "    prom.set_value(42);" << std::endl;
    std::cout << "});" << std::endl;
    std::cout << "int result = fut.get();" << std::endl;
    std::cout << "t.join();" << std::endl;

    std::cout << "\n// 使用 async" << std::endl;
    std::cout << "auto fut = std::async([]() {" << std::endl;
    std::cout << "    return 42;" << std::endl;
    std::cout << "});" << std::endl;
    std::cout << "int result = fut.get();" << std::endl;

    std::cout << "\n选择指南:" << std::endl;
    std::cout << "• 需要返回值 → async" << std::endl;
    std::cout << "• 简单异步任务 → async" << std::endl;
    std::cout << "• 需要精细控制 → thread" << std::endl;
    std::cout << "• 长期运行的后台线程 → thread" << std::endl;
}

// ============ 异常处理 ============

int mayThrow(bool should_throw) {
    if (should_throw) {
        safePrint("  [异步] 抛出异常");
        throw std::runtime_error("任务失败");
    }
    safePrint("  [异步] 正常返回");
    return 100;
}

void demonstrateExceptionHandling() {
    printSeparator("异常处理");

    std::cout << "async 自动传递异常到 future" << std::endl << std::endl;

    std::cout << "--- 测试 1: 正常返回 ---" << std::endl << std::endl;

    auto fut1 = std::async(mayThrow, false);
    try {
        int result = fut1.get();
        std::cout << "结果: " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    std::cout << "\n--- 测试 2: 抛出异常 ---" << std::endl << std::endl;

    auto fut2 = std::async(mayThrow, true);
    try {
        int result = fut2.get();
        std::cout << "结果: " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    std::cout << "\nfuture.get() 重新抛出异常" << std::endl;
}

// ============ 多个异步任务 ============

void demonstrateMultipleTasks() {
    printSeparator("多个异步任务");

    std::cout << "并发执行多个异步任务" << std::endl << std::endl;

    std::vector<std::future<int>> futures;

    std::cout << "启动 5 个异步任务..." << std::endl;
    for (int i = 0; i < 5; ++i) {
        futures.push_back(std::async(std::launch::async, [i]() {
            std::stringstream ss;
            ss << "  [任务 " << i << "] 执行";
            safePrint(ss.str());

            std::this_thread::sleep_for(std::chrono::milliseconds(50 * (i + 1)));
            return (i + 1) * 10;
        }));
    }

    std::cout << "等待所有任务完成..." << std::endl;

    int sum = 0;
    for (size_t i = 0; i < futures.size(); ++i) {
        int result = futures[i].get();
        std::cout << "任务 " << i << " 结果: " << result << std::endl;
        sum += result;
    }

    std::cout << "总和: " << sum << std::endl;

    std::cout << "\nasync 简化了多任务管理" << std::endl;
}

// ============ 并行计算示例 ============

long long sumRange(long long start, long long end) {
    long long sum = 0;
    for (long long i = start; i < end; ++i) {
        sum += i;
    }
    return sum;
}

void demonstrateParallelComputation() {
    printSeparator("并行计算示例");

    std::cout << "使用 async 加速计算" << std::endl << std::endl;

    const long long N = 100000000;
    const int num_tasks = 4;
    const long long chunk_size = N / num_tasks;

    std::cout << "计算 1 到 " << N << " 的和" << std::endl;
    std::cout << "使用 " << num_tasks << " 个异步任务" << std::endl << std::endl;

    auto start_time = std::chrono::high_resolution_clock::now();

    std::vector<std::future<long long>> futures;
    for (int i = 0; i < num_tasks; ++i) {
        long long chunk_start = i * chunk_size;
        long long chunk_end = (i == num_tasks - 1) ? N : (i + 1) * chunk_size;

        futures.push_back(std::async(std::launch::async,
                                     sumRange,
                                     chunk_start,
                                     chunk_end));
    }

    long long total = 0;
    for (auto& fut : futures) {
        total += fut.get();
    }

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end_time - start_time);

    std::cout << "结果: " << total << std::endl;
    std::cout << "耗时: " << duration.count() << " ms" << std::endl;

    std::cout << "\nasync 适合计算密集型任务并行化" << std::endl;
}

// ============ 超时检查 ============

void demonstrateTimeout() {
    printSeparator("超时检查");

    std::cout << "使用 wait_for 检查任务状态" << std::endl << std::endl;

    auto fut = std::async(std::launch::async, []() {
        safePrint("  [任务] 模拟长时间运行");
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        return 42;
    });

    std::cout << "等待 50ms..." << std::endl;
    auto status = fut.wait_for(std::chrono::milliseconds(50));

    if (status == std::future_status::timeout) {
        std::cout << "任务还在执行中" << std::endl;
    }

    std::cout << "等待 200ms..." << std::endl;
    status = fut.wait_for(std::chrono::milliseconds(200));

    if (status == std::future_status::ready) {
        std::cout << "任务完成，结果: " << fut.get() << std::endl;
    }

    std::cout << "\nwait_for 避免无限等待" << std::endl;
}

// ============ 任务取消 ============

class CancellationToken {
public:
    void cancel() {
        std::lock_guard<std::mutex> lock(mtx_);
        cancelled_ = true;
    }

    bool isCancelled() const {
        std::lock_guard<std::mutex> lock(mtx_);
        return cancelled_;
    }

private:
    mutable std::mutex mtx_;
    bool cancelled_ = false;
};

int cancellableTask(std::shared_ptr<CancellationToken> token) {
    for (int i = 0; i < 10; ++i) {
        if (token->isCancelled()) {
            safePrint("  [任务] 检测到取消信号");
            throw std::runtime_error("任务被取消");
        }

        std::stringstream ss;
        ss << "  [任务] 步骤 " << i;
        safePrint(ss.str());

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    return 100;
}

void demonstrateCancellation() {
    printSeparator("任务取消");

    std::cout << "使用取消令牌中止任务" << std::endl << std::endl;

    auto token = std::make_shared<CancellationToken>();

    auto fut = std::async(std::launch::async, cancellableTask, token);

    std::this_thread::sleep_for(std::chrono::milliseconds(150));

    std::cout << "[主线程] 发送取消信号" << std::endl;
    token->cancel();

    try {
        int result = fut.get();
        std::cout << "结果: " << result << std::endl;
    } catch (const std::exception& e) {
        std::cout << "捕获异常: " << e.what() << std::endl;
    }

    std::cout << "\nasync 任务可以通过共享状态取消" << std::endl;
}

// ============ 性能考虑 ============

void demonstratePerformance() {
    printSeparator("性能考虑");

    std::cout << "async 的性能影响" << std::endl << std::endl;

    std::cout << "--- 优点 ---" << std::endl << std::endl;

    std::cout << "• 线程池可能被实现使用" << std::endl;
    std::cout << "• 自动管理线程生命周期" << std::endl;
    std::cout << "• 避免手动同步错误" << std::endl;

    std::cout << "\n--- 注意 ---" << std::endl << std::endl;

    std::cout << "• launch::async 每次创建新线程" << std::endl;
    std::cout << "• 线程创建有开销" << std::endl;
    std::cout << "• 大量短任务可能不适合" << std::endl;

    std::cout << "\n--- 建议 ---" << std::endl << std::endl;

    std::cout << "1. 计算密集型任务用 async" << std::endl;
    std::cout << "2. I/O 密集型考虑其他方案" << std::endl;
    std::cout << "3. 短任务考虑批处理" << std::endl;
    std::cout << "4. 长期任务用 thread 或线程池" << std::endl;

    std::cout << "\n根据任务特点选择合适的并发模型" << std::endl;
}

// ============ 常见错误 ============

void demonstrateCommonMistakes() {
    printSeparator("常见错误");

    std::cout << "--- 错误 1: 不保存 future ---" << std::endl << std::endl;

    std::cout << "std::async(computeValue);  // ❌ future 立即析构" << std::endl;
    std::cout << "// 任务会阻塞到完成" << std::endl;

    std::cout << "\n应该:" << std::endl;
    std::cout << "auto fut = std::async(computeValue);  // ✅" << std::endl;

    std::cout << "\n--- 错误 2: 多次 get() ---" << std::endl << std::endl;

    std::cout << "auto fut = std::async(computeValue);" << std::endl;
    std::cout << "int a = fut.get();" << std::endl;
    std::cout << "int b = fut.get();  // ❌ 运行时错误" << std::endl;

    std::cout << "\n应该:" << std::endl;
    std::cout << "int result = fut.get();" << std::endl;
    std::cout << "// 需要多次使用就存储结果" << std::endl;

    std::cout << "\n--- 错误 3: 忘记检查异常 ---" << std::endl << std::endl;

    std::cout << "auto fut = std::async(mayThrow);" << std::endl;
    std::cout << "int result = fut.get();  // ⚠️  可能抛异常" << std::endl;

    std::cout << "\n应该:" << std::endl;
    std::cout << "try {" << std::endl;
    std::cout << "    int result = fut.get();" << std::endl;
    std::cout << "} catch (...) { ... }" << std::endl;

    std::cout << "\n小心使用 async，避免常见陷阱" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 明确指定启动策略" << std::endl;
    std::cout << "   std::async(std::launch::async, task)" << std::endl;

    std::cout << "\n2. 保存返回的 future" << std::endl;
    std::cout << "   否则会同步阻塞" << std::endl;

    std::cout << "\n3. 用于有返回值的任务" << std::endl;
    std::cout << "   充分利用 async 的优势" << std::endl;

    std::cout << "\n4. 捕获异常" << std::endl;
    std::cout << "   try { fut.get(); } catch ..." << std::endl;

    std::cout << "\n5. 考虑超时" << std::endl;
    std::cout << "   使用 wait_for 避免无限等待" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 不保存 future 会阻塞" << std::endl;
    std::cout << "   临时对象立即析构" << std::endl;

    std::cout << "\n2. 默认策略不保证异步" << std::endl;
    std::cout << "   可能在 get() 时才执行" << std::endl;

    std::cout << "\n3. 线程创建有开销" << std::endl;
    std::cout << "   大量短任务考虑线程池" << std::endl;

    std::cout << "\n4. 不要用于长期线程" << std::endl;
    std::cout << "   async 适合短期任务" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 需要返回值的异步任务" << std::endl;
    std::cout << "  • 并行计算" << std::endl;
    std::cout << "  • 异步 I/O 操作" << std::endl;
    std::cout << "  • 简化的线程管理" << std::endl;

    std::cout << "\nstd::async：最简单的异步编程方式！" << std::endl;
}

int main() {
    std::cout << "=== C++11: async 异步任务 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicUsage();
    demonstrateWithArguments();
    demonstrateLambda();
    demonstrateLaunchPolicy();
    demonstrateAsyncVsThread();
    demonstrateExceptionHandling();
    demonstrateMultipleTasks();
    demonstrateParallelComputation();
    demonstrateTimeout();
    demonstrateCancellation();
    demonstratePerformance();
    demonstrateCommonMistakes();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. async 创建异步任务" << std::endl;
    std::cout << "2. 返回 future 获取结果" << std::endl;
    std::cout << "3. 自动管理线程生命周期" << std::endl;
    std::cout << "4. launch::async 强制异步" << std::endl;
    std::cout << "5. launch::deferred 延迟执行" << std::endl;
    std::cout << "6. 自动传递异常" << std::endl;
    std::cout << "7. 比 thread + promise 更简单" << std::endl;
    std::cout << "8. 适合有返回值的短期任务" << std::endl;
    std::cout << "\nstd::async：异步编程首选！" << std::endl;

    return 0;
}
