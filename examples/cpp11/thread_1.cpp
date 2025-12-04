/**
 * 示例: cpp11_thread_1.cpp
 * 主题: 线程支持库 - 创建和管理线程
 *
 * 知识点:
 * - std::thread 创建线程
 * - join() 等待线程结束
 * - detach() 分离线程
 * - 传递参数给线程
 * - 线程 ID
 * - hardware_concurrency
 * - 线程移动语义
 * - 异常安全
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_thread_1
 * 编译选项: -std=c++11 -pthread
 */

#include <iostream>
#include <thread>
#include <string>
#include <vector>
#include <chrono>
#include <sstream>
#include <mutex>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// 线程安全的输出
std::mutex cout_mutex;
void safePrint(const std::string& msg) {
    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cout << msg << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("线程基础概念");

    std::cout << "C++11 线程库:" << std::endl;
    std::cout << "• <thread> 头文件" << std::endl;
    std::cout << "• std::thread 类" << std::endl;
    std::cout << "• 跨平台线程支持" << std::endl;
    std::cout << "• RAII 线程管理" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "#include <thread>" << std::endl;
    std::cout << std::endl;
    std::cout << "void threadFunction() { ... }" << std::endl;
    std::cout << std::endl;
    std::cout << "std::thread t(threadFunction);" << std::endl;
    std::cout << "t.join();  // 等待线程结束" << std::endl;

    std::cout << "\n编译时需要链接 pthread: -pthread" << std::endl;
}

// ============ 简单线程创建 ============

void simpleFunction() {
    std::cout << "  [子线程] 开始执行" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "  [子线程] 结束执行" << std::endl;
}

void demonstrateSimpleThread() {
    printSeparator("简单线程创建");

    std::cout << "创建和执行线程" << std::endl << std::endl;

    std::cout << "void simpleFunction() {" << std::endl;
    std::cout << "    std::cout << \"子线程执行\" << std::endl;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\nstd::thread t(simpleFunction);" << std::endl;
    std::cout << "t.join();" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    std::cout << "[主线程] 创建线程" << std::endl;
    std::thread t(simpleFunction);

    std::cout << "[主线程] 等待子线程" << std::endl;
    t.join();

    std::cout << "[主线程] 子线程已结束" << std::endl;

    std::cout << "\njoin() 会阻塞直到线程结束" << std::endl;
}

// ============ join vs detach ============

void workerFunction(int id) {
    std::stringstream ss;
    ss << "  [线程 " << id << "] 开始工作";
    safePrint(ss.str());

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    ss.str("");
    ss << "  [线程 " << id << "] 结束工作";
    safePrint(ss.str());
}

void demonstrateJoinDetach() {
    printSeparator("join vs detach");

    std::cout << "join() 和 detach() 的区别:" << std::endl << std::endl;

    std::cout << "join():" << std::endl;
    std::cout << "• 等待线程结束" << std::endl;
    std::cout << "• 阻塞调用线程" << std::endl;
    std::cout << "• 确保线程完成" << std::endl;

    std::cout << "\ndetach():" << std::endl;
    std::cout << "• 分离线程" << std::endl;
    std::cout << "• 线程在后台运行" << std::endl;
    std::cout << "• 无法再 join" << std::endl;

    std::cout << "\n--- 使用 join() ---" << std::endl << std::endl;

    std::cout << "创建线程并 join:" << std::endl;
    {
        std::thread t(workerFunction, 1);
        t.join();
    }

    std::cout << "\n--- 使用 detach() ---" << std::endl << std::endl;

    std::cout << "创建线程并 detach:" << std::endl;
    {
        std::thread t(workerFunction, 2);
        t.detach();
        std::cout << "主线程继续执行（不等待）" << std::endl;
        // 注意: detach 后线程可能还在运行
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    std::cout << "\n线程必须 join 或 detach，否则析构时会 terminate" << std::endl;
}

// ============ 传递参数 ============

void printNumbers(int start, int count, const std::string& prefix) {
    for (int i = 0; i < count; ++i) {
        std::stringstream ss;
        ss << "  " << prefix << ": " << (start + i);
        safePrint(ss.str());
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

void demonstratePassingArguments() {
    printSeparator("传递参数给线程");

    std::cout << "线程函数可以接收参数" << std::endl << std::endl;

    std::cout << "void printNumbers(int start, int count, const std::string& prefix);" << std::endl;

    std::cout << "\nstd::thread t(printNumbers, 1, 5, \"Thread\");" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    std::thread t1(printNumbers, 1, 5, "线程A");
    std::thread t2(printNumbers, 100, 5, "线程B");

    t1.join();
    t2.join();

    std::cout << "\n参数按值传递，引用需要使用 std::ref" << std::endl;
}

// ============ 引用参数 ============

void increment(int& value) {
    for (int i = 0; i < 5; ++i) {
        ++value;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}

void demonstrateReferenceArguments() {
    printSeparator("引用参数");

    std::cout << "传递引用参数需要使用 std::ref" << std::endl << std::endl;

    std::cout << "void increment(int& value) { ++value; }" << std::endl;

    std::cout << "\nint counter = 0;" << std::endl;
    std::cout << "// std::thread t(increment, counter);  // 错误！" << std::endl;
    std::cout << "std::thread t(increment, std::ref(counter));  // 正确" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    int counter = 0;
    std::cout << "初始值: " << counter << std::endl;

    std::thread t(increment, std::ref(counter));
    t.join();

    std::cout << "最终值: " << counter << std::endl;

    std::cout << "\nstd::ref 包装引用以便传递" << std::endl;
}

// ============ Lambda 线程 ============

void demonstrateLambdaThread() {
    printSeparator("Lambda 作为线程函数");

    std::cout << "可以使用 lambda 表达式" << std::endl << std::endl;

    std::cout << "std::thread t([](int n) {" << std::endl;
    std::cout << "    for (int i = 0; i < n; ++i)" << std::endl;
    std::cout << "        std::cout << i << std::endl;" << std::endl;
    std::cout << "}, 5);" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    std::thread t([](int n) {
        for (int i = 0; i < n; ++i) {
            std::stringstream ss;
            ss << "  Lambda: " << i;
            safePrint(ss.str());
            std::this_thread::sleep_for(std::chrono::milliseconds(20));
        }
    }, 5);

    t.join();

    std::cout << "\nLambda 是创建线程的便捷方式" << std::endl;
}

// ============ 成员函数作为线程 ============

class Worker {
public:
    void doWork(int id) {
        std::stringstream ss;
        ss << "  [Worker] 任务 " << id << " 开始";
        safePrint(ss.str());

        std::this_thread::sleep_for(std::chrono::milliseconds(50));

        ss.str("");
        ss << "  [Worker] 任务 " << id << " 完成";
        safePrint(ss.str());
    }
};

void demonstrateMemberFunction() {
    printSeparator("成员函数作为线程");

    std::cout << "可以使用类的成员函数" << std::endl << std::endl;

    std::cout << "class Worker {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    void doWork(int id);" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\nWorker w;" << std::endl;
    std::cout << "std::thread t(&Worker::doWork, &w, 1);" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    Worker w;
    std::thread t(&Worker::doWork, &w, 1);

    t.join();

    std::cout << "\n第一个参数是成员函数指针，第二个是对象指针" << std::endl;
}

// ============ 线程 ID ============

void printThreadId(const std::string& name) {
    std::stringstream ss;
    ss << "  [" << name << "] 线程ID: "
       << std::this_thread::get_id();
    safePrint(ss.str());
}

void demonstrateThreadId() {
    printSeparator("线程 ID");

    std::cout << "每个线程有唯一的 ID" << std::endl << std::endl;

    std::cout << "std::thread::id tid = std::this_thread::get_id();" << std::endl;
    std::cout << "std::thread::id tid = t.get_id();" << std::endl;

    std::cout << "\n--- 主线程 ID ---" << std::endl << std::endl;

    std::cout << "主线程 ID: " << std::this_thread::get_id() << std::endl;

    std::cout << "\n--- 子线程 ID ---" << std::endl << std::endl;

    std::thread t1(printThreadId, "线程1");
    std::thread t2(printThreadId, "线程2");

    std::cout << "从外部获取 t1 ID: " << t1.get_id() << std::endl;
    std::cout << "从外部获取 t2 ID: " << t2.get_id() << std::endl;

    t1.join();
    t2.join();

    std::cout << "\nID 可用于识别和管理线程" << std::endl;
}

// ============ hardware_concurrency ============

void demonstrateHardwareConcurrency() {
    printSeparator("硬件并发");

    std::cout << "获取硬件支持的并发线程数" << std::endl << std::endl;

    std::cout << "unsigned int n = std::thread::hardware_concurrency();" << std::endl;

    std::cout << "\n--- 当前系统 ---" << std::endl << std::endl;

    unsigned int n = std::thread::hardware_concurrency();
    std::cout << "硬件并发数: " << n << std::endl;

    if (n > 0) {
        std::cout << "建议最多创建 " << n << " 个计算密集型线程" << std::endl;
    } else {
        std::cout << "无法获取硬件并发信息（返回 0）" << std::endl;
    }

    std::cout << "\n用于优化线程池大小" << std::endl;
}

// ============ 线程移动 ============

void demonstrateThreadMove() {
    printSeparator("线程移动语义");

    std::cout << "std::thread 支持移动，不支持拷贝" << std::endl << std::endl;

    std::cout << "std::thread t1(function);" << std::endl;
    std::cout << "std::thread t2 = std::move(t1);  // ✅ 移动" << std::endl;
    std::cout << "// std::thread t3 = t1;  // ❌ 拷贝，编译错误" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::thread t1([]() {
        safePrint("  [t1] 执行");
    });

    std::cout << "t1 有效: " << std::boolalpha << t1.joinable() << std::endl;

    std::thread t2 = std::move(t1);
    std::cout << "移动后 t1 有效: " << t1.joinable() << std::endl;
    std::cout << "移动后 t2 有效: " << t2.joinable() << std::endl;

    t2.join();

    std::cout << "\n移动后原对象不再拥有线程" << std::endl;
}

// ============ 线程容器 ============

void taskFunction(int id) {
    std::stringstream ss;
    ss << "  任务 " << id << " 完成";
    std::this_thread::sleep_for(std::chrono::milliseconds(20));
    safePrint(ss.str());
}

void demonstrateThreadVector() {
    printSeparator("线程容器");

    std::cout << "使用容器管理多个线程" << std::endl << std::endl;

    std::cout << "std::vector<std::thread> threads;" << std::endl;
    std::cout << "for (int i = 0; i < n; ++i)" << std::endl;
    std::cout << "    threads.emplace_back(taskFunction, i);" << std::endl;
    std::cout << "for (auto& t : threads)" << std::endl;
    std::cout << "    t.join();" << std::endl;

    std::cout << "\n--- 创建 5 个线程 ---" << std::endl << std::endl;

    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back(taskFunction, i);
    }

    std::cout << "等待所有线程完成..." << std::endl;
    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n所有线程已完成" << std::endl;
    std::cout << "\nvector 方便管理大量线程" << std::endl;
}

// ============ RAII 线程管理 ============

class ThreadGuard {
public:
    explicit ThreadGuard(std::thread t) : t_(std::move(t)) {
        if (!t_.joinable()) {
            throw std::logic_error("线程不可 join");
        }
    }

    ~ThreadGuard() {
        if (t_.joinable()) {
            t_.join();
        }
    }

    ThreadGuard(const ThreadGuard&) = delete;
    ThreadGuard& operator=(const ThreadGuard&) = delete;

private:
    std::thread t_;
};

void demonstrateThreadGuard() {
    printSeparator("RAII 线程管理");

    std::cout << "使用 RAII 确保线程安全" << std::endl << std::endl;

    std::cout << "class ThreadGuard {" << std::endl;
    std::cout << "    std::thread t_;" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    ThreadGuard(std::thread t) : t_(std::move(t)) {}" << std::endl;
    std::cout << "    ~ThreadGuard() { if (t_.joinable()) t_.join(); }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    {
        ThreadGuard guard(std::thread([]() {
            safePrint("  [RAII] 线程执行");
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
            safePrint("  [RAII] 线程完成");
        }));

        std::cout << "作用域内，线程在后台运行" << std::endl;
        // guard 析构时自动 join
    }

    std::cout << "作用域外，线程已自动 join" << std::endl;

    std::cout << "\nRAII 防止忘记 join/detach" << std::endl;
}

// ============ 异常安全 ============

void demonstrateExceptionSafety() {
    printSeparator("异常安全");

    std::cout << "线程析构时必须 joinable() == false" << std::endl << std::endl;

    std::cout << "问题代码:" << std::endl;
    std::cout << "std::thread t(function);" << std::endl;
    std::cout << "doSomethingThatMightThrow();  // 抛异常！" << std::endl;
    std::cout << "t.join();  // 不会执行！" << std::endl;

    std::cout << "\n解决方案 1: try-catch" << std::endl;
    std::cout << "std::thread t(function);" << std::endl;
    std::cout << "try {" << std::endl;
    std::cout << "    doSomething();" << std::endl;
    std::cout << "} catch (...) {" << std::endl;
    std::cout << "    t.join();" << std::endl;
    std::cout << "    throw;" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << "t.join();" << std::endl;

    std::cout << "\n解决方案 2: RAII (推荐)" << std::endl;
    std::cout << "ThreadGuard guard(std::thread(function));" << std::endl;
    std::cout << "// 异常时自动 join" << std::endl;

    std::cout << "\n推荐使用 RAII 管理线程生命周期" << std::endl;
}

// ============ 实际应用：并行计算 ============

void calculateSum(const std::vector<int>& data,
                  std::size_t start,
                  std::size_t end,
                  long long& result) {
    result = 0;
    for (std::size_t i = start; i < end; ++i) {
        result += data[i];
    }
}

void demonstrateParallelComputation() {
    printSeparator("实际应用：并行计算");

    std::cout << "使用多线程加速计算" << std::endl << std::endl;

    // 准备数据
    std::vector<int> data(1000);
    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = static_cast<int>(i + 1);
    }

    std::cout << "数据大小: " << data.size() << std::endl;

    // 单线程计算
    auto start = std::chrono::high_resolution_clock::now();
    long long sum1 = 0;
    calculateSum(data, 0, data.size(), sum1);
    auto end = std::chrono::high_resolution_clock::now();
    auto duration1 = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    std::cout << "单线程结果: " << sum1
              << " (" << duration1.count() << " 微秒)" << std::endl;

    // 多线程计算
    unsigned int num_threads = std::thread::hardware_concurrency();
    if (num_threads == 0) num_threads = 2;

    std::cout << "\n使用 " << num_threads << " 个线程" << std::endl;

    start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> threads;
    std::vector<long long> results(num_threads);
    std::size_t chunk_size = data.size() / num_threads;

    for (unsigned int i = 0; i < num_threads; ++i) {
        std::size_t chunk_start = i * chunk_size;
        std::size_t chunk_end = (i == num_threads - 1) ? data.size() : (i + 1) * chunk_size;
        threads.emplace_back(calculateSum, std::ref(data),
                            chunk_start, chunk_end, std::ref(results[i]));
    }

    for (auto& t : threads) {
        t.join();
    }

    long long sum2 = 0;
    for (auto r : results) {
        sum2 += r;
    }

    end = std::chrono::high_resolution_clock::now();
    auto duration2 = std::chrono::duration_cast<std::chrono::microseconds>(end - start);

    std::cout << "多线程结果: " << sum2
              << " (" << duration2.count() << " 微秒)" << std::endl;

    std::cout << "\n多线程可以加速计算密集型任务" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 总是 join 或 detach 线程" << std::endl;
    std::cout << "   否则析构时会 terminate" << std::endl;

    std::cout << "\n2. 使用 RAII 管理线程" << std::endl;
    std::cout << "   确保异常安全" << std::endl;

    std::cout << "\n3. 传递引用用 std::ref" << std::endl;
    std::cout << "   std::thread(func, std::ref(arg))" << std::endl;

    std::cout << "\n4. 线程数不要超过硬件并发" << std::endl;
    std::cout << "   使用 hardware_concurrency()" << std::endl;

    std::cout << "\n5. 使用容器管理多个线程" << std::endl;
    std::cout << "   std::vector<std::thread>" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 线程不可拷贝，只能移动" << std::endl;
    std::cout << "   std::thread t2 = std::move(t1)" << std::endl;

    std::cout << "\n2. 参数默认按值传递" << std::endl;
    std::cout << "   即使函数签名是引用" << std::endl;

    std::cout << "\n3. join() 只能调用一次" << std::endl;
    std::cout << "   使用 joinable() 检查" << std::endl;

    std::cout << "\n4. detach 后无法再控制线程" << std::endl;
    std::cout << "   谨慎使用" << std::endl;

    std::cout << "\n5. 线程创建有开销" << std::endl;
    std::cout << "   考虑使用线程池" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 并行计算（数据并行）" << std::endl;
    std::cout << "  • 异步 I/O 操作" << std::endl;
    std::cout << "  • 后台任务" << std::endl;
    std::cout << "  • 响应式 UI" << std::endl;

    std::cout << "\nstd::thread：C++ 多线程编程的基石！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 线程支持库 - 创建和管理 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateSimpleThread();
    demonstrateJoinDetach();
    demonstratePassingArguments();
    demonstrateReferenceArguments();
    demonstrateLambdaThread();
    demonstrateMemberFunction();
    demonstrateThreadId();
    demonstrateHardwareConcurrency();
    demonstrateThreadMove();
    demonstrateThreadVector();
    demonstrateThreadGuard();
    demonstrateExceptionSafety();
    demonstrateParallelComputation();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. std::thread 创建线程" << std::endl;
    std::cout << "2. join() 等待，detach() 分离" << std::endl;
    std::cout << "3. 参数传递（值、引用、Lambda）" << std::endl;
    std::cout << "4. 线程 ID 和硬件并发" << std::endl;
    std::cout << "5. 移动语义（不可拷贝）" << std::endl;
    std::cout << "6. RAII 管理线程生命周期" << std::endl;
    std::cout << "7. 异常安全处理" << std::endl;
    std::cout << "8. 并行计算应用" << std::endl;
    std::cout << "\nstd::thread：现代 C++ 多线程的起点！" << std::endl;

    return 0;
}
