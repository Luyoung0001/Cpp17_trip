/**
 * 示例: cpp11_atomic_2.cpp
 * 主题: 原子操作 - 内存顺序
 *
 * 知识点:
 * - memory_order 枚举
 * - memory_order_relaxed
 * - memory_order_acquire/release
 * - memory_order_acq_rel
 * - memory_order_seq_cst (默认)
 * - 内存屏障
 * - happens-before 关系
 * - 性能权衡
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_atomic_2
 */

#include <iostream>
#include <atomic>
#include <thread>
#include <vector>
#include <string>
#include <chrono>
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
    printSeparator("内存顺序基础");

    std::cout << "内存顺序 (Memory Order):" << std::endl;
    std::cout << "• 控制原子操作的同步语义" << std::endl;
    std::cout << "• 影响内存可见性和顺序" << std::endl;
    std::cout << "• 平衡性能和正确性" << std::endl;
    std::cout << "• 6 种内存顺序模式" << std::endl;

    std::cout << "\n--- 为什么需要内存顺序? ---" << std::endl << std::endl;

    std::cout << "编译器和 CPU 可能重排序指令:" << std::endl;
    std::cout << "x = 1;  // 1" << std::endl;
    std::cout << "y = 2;  // 2" << std::endl;
    std::cout << std::endl;
    std::cout << "可能实际执行顺序: 2 → 1" << std::endl;
    std::cout << std::endl;
    std::cout << "多线程环境需要明确顺序保证！" << std::endl;

    std::cout << "\n--- 6 种内存顺序 ---" << std::endl << std::endl;

    std::cout << "1. memory_order_relaxed - 最宽松，无同步" << std::endl;
    std::cout << "2. memory_order_consume - 依赖顺序（很少用）" << std::endl;
    std::cout << "3. memory_order_acquire - 获取语义" << std::endl;
    std::cout << "4. memory_order_release - 释放语义" << std::endl;
    std::cout << "5. memory_order_acq_rel - 获取-释放" << std::endl;
    std::cout << "6. memory_order_seq_cst - 顺序一致（默认）" << std::endl;

    std::cout << "\n内存顺序是原子操作的高级特性" << std::endl;
}

// ============ memory_order_seq_cst (默认) ============

std::atomic<int> data_seq_cst{0};
std::atomic<bool> ready_seq_cst{false};

void writer_seq_cst() {
    data_seq_cst.store(42);  // 默认 memory_order_seq_cst
    ready_seq_cst.store(true);
    safePrint("  [写线程] 数据写入完成");
}

void reader_seq_cst() {
    while (!ready_seq_cst.load()) {  // 默认 memory_order_seq_cst
        std::this_thread::yield();
    }

    std::stringstream ss;
    ss << "  [读线程] 读取数据: " << data_seq_cst.load();
    safePrint(ss.str());
}

void demonstrateSeqCst() {
    printSeparator("memory_order_seq_cst (默认)");

    std::cout << "顺序一致性 - 最强的内存顺序" << std::endl << std::endl;

    std::cout << "特点:" << std::endl;
    std::cout << "• 全局统一的执行顺序" << std::endl;
    std::cout << "• 最直观，最安全" << std::endl;
    std::cout << "• 性能开销最大" << std::endl;
    std::cout << "• 不指定时的默认值" << std::endl;

    std::cout << "\n--- 示例代码 ---" << std::endl << std::endl;

    std::cout << "atomic<int> data{0};" << std::endl;
    std::cout << "atomic<bool> ready{false};" << std::endl;
    std::cout << std::endl;
    std::cout << "// 写线程" << std::endl;
    std::cout << "data.store(42);  // 默认 seq_cst" << std::endl;
    std::cout << "ready.store(true);" << std::endl;
    std::cout << std::endl;
    std::cout << "// 读线程" << std::endl;
    std::cout << "while (!ready.load());  // 默认 seq_cst" << std::endl;
    std::cout << "int value = data.load();" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    data_seq_cst = 0;
    ready_seq_cst = false;

    std::thread t1(writer_seq_cst);
    std::thread t2(reader_seq_cst);

    t1.join();
    t2.join();

    std::cout << "\nseq_cst 保证所有线程看到相同的操作顺序" << std::endl;
}

// ============ memory_order_relaxed ============

std::atomic<int> counter_relaxed{0};

void increment_relaxed() {
    for (int i = 0; i < 100000; ++i) {
        counter_relaxed.fetch_add(1, std::memory_order_relaxed);
    }
}

std::atomic<int> x_relaxed{0}, y_relaxed{0};
std::atomic<int> r1{0}, r2{0};

void writer1_relaxed() {
    x_relaxed.store(1, std::memory_order_relaxed);
}

void writer2_relaxed() {
    y_relaxed.store(1, std::memory_order_relaxed);
}

void reader1_relaxed() {
    r1.store(y_relaxed.load(std::memory_order_relaxed), std::memory_order_relaxed);
    r2.store(x_relaxed.load(std::memory_order_relaxed), std::memory_order_relaxed);
}

void demonstrateRelaxed() {
    printSeparator("memory_order_relaxed");

    std::cout << "宽松顺序 - 最弱的内存顺序" << std::endl << std::endl;

    std::cout << "特点:" << std::endl;
    std::cout << "• 只保证原子性" << std::endl;
    std::cout << "• 不保证顺序" << std::endl;
    std::cout << "• 性能最高" << std::endl;
    std::cout << "• 适合简单计数器" << std::endl;

    std::cout << "\n--- 示例 1: 计数器 ---" << std::endl << std::endl;

    std::cout << "std::atomic<int> counter{0};" << std::endl;
    std::cout << std::endl;
    std::cout << "void increment() {" << std::endl;
    std::cout << "    counter.fetch_add(1, memory_order_relaxed);" << std::endl;
    std::cout << "}" << std::endl;

    counter_relaxed = 0;
    std::thread t1(increment_relaxed);
    std::thread t2(increment_relaxed);

    t1.join();
    t2.join();

    std::cout << "\n期望: 200000" << std::endl;
    std::cout << "结果: " << counter_relaxed.load(std::memory_order_relaxed) << std::endl;
    std::cout << "relaxed 足够保证计数正确" << std::endl;

    std::cout << "\n--- 示例 2: 顺序问题 ---" << std::endl << std::endl;

    std::cout << "可能出现令人惊讶的结果:" << std::endl;
    std::cout << std::endl;
    std::cout << "// 线程 1" << std::endl;
    std::cout << "x.store(1, relaxed);" << std::endl;
    std::cout << std::endl;
    std::cout << "// 线程 2" << std::endl;
    std::cout << "y.store(1, relaxed);" << std::endl;
    std::cout << std::endl;
    std::cout << "// 线程 3" << std::endl;
    std::cout << "r1 = y.load(relaxed);  // 可能为 1" << std::endl;
    std::cout << "r2 = x.load(relaxed);  // 但 r2 可能为 0！" << std::endl;

    std::cout << "\nrelaxed 不保证跨线程的可见性顺序" << std::endl;
    std::cout << "只适合独立的原子操作" << std::endl;
}

// ============ memory_order_acquire/release ============

std::atomic<int> data_acq_rel{0};
std::atomic<bool> ready_acq_rel{false};

void writer_acq_rel() {
    data_acq_rel.store(42, std::memory_order_relaxed);
    ready_acq_rel.store(true, std::memory_order_release);  // 释放
    safePrint("  [写线程] release: 数据写入完成");
}

void reader_acq_rel() {
    while (!ready_acq_rel.load(std::memory_order_acquire)) {  // 获取
        std::this_thread::yield();
    }

    std::stringstream ss;
    ss << "  [读线程] acquire: 读取数据 = " << data_acq_rel.load(std::memory_order_relaxed);
    safePrint(ss.str());
}

void demonstrateAcquireRelease() {
    printSeparator("memory_order_acquire/release");

    std::cout << "获取-释放语义 - 常用的同步模式" << std::endl << std::endl;

    std::cout << "--- Release 语义 ---" << std::endl << std::endl;

    std::cout << "store(value, memory_order_release)" << std::endl;
    std::cout << "• 之前的所有写操作不能被重排到此 store 之后" << std::endl;
    std::cout << "• 对其他线程的 acquire 操作可见" << std::endl;

    std::cout << "\n--- Acquire 语义 ---" << std::endl << std::endl;

    std::cout << "load(memory_order_acquire)" << std::endl;
    std::cout << "• 之后的所有读操作不能被重排到此 load 之前" << std::endl;
    std::cout << "• 能看到配对的 release 操作之前的所有写入" << std::endl;

    std::cout << "\n--- 典型模式 ---" << std::endl << std::endl;

    std::cout << "// 生产者" << std::endl;
    std::cout << "data.store(42, memory_order_relaxed);" << std::endl;
    std::cout << "ready.store(true, memory_order_release);  // 发布" << std::endl;
    std::cout << std::endl;
    std::cout << "// 消费者" << std::endl;
    std::cout << "while (!ready.load(memory_order_acquire));  // 获取" << std::endl;
    std::cout << "int value = data.load(memory_order_relaxed);" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    data_acq_rel = 0;
    ready_acq_rel = false;

    std::thread t1(writer_acq_rel);
    std::thread t2(reader_acq_rel);

    t1.join();
    t2.join();

    std::cout << "\nacquire-release 建立线程间的同步关系" << std::endl;
    std::cout << "保证 release 之前的写入对 acquire 之后可见" << std::endl;
}

// ============ memory_order_acq_rel ============

std::atomic<int> shared_value{0};

void modify_acq_rel(int id) {
    int expected = shared_value.load(std::memory_order_relaxed);
    int desired;

    do {
        desired = expected + 1;
    } while (!shared_value.compare_exchange_weak(
        expected,
        desired,
        std::memory_order_acq_rel,  // 成功：acquire + release
        std::memory_order_relaxed   // 失败：relaxed
    ));

    std::stringstream ss;
    ss << "  [线程 " << id << "] 修改: " << expected << " → " << desired;
    safePrint(ss.str());
}

void demonstrateAcqRel() {
    printSeparator("memory_order_acq_rel");

    std::cout << "获取-释放组合 - 读-改-写操作" << std::endl << std::endl;

    std::cout << "用于 compare_exchange, exchange 等" << std::endl;
    std::cout << "• 既有 acquire 语义（读）" << std::endl;
    std::cout << "• 又有 release 语义（写）" << std::endl;

    std::cout << "\n--- 典型用法 ---" << std::endl << std::endl;

    std::cout << "value.compare_exchange_weak(" << std::endl;
    std::cout << "    expected," << std::endl;
    std::cout << "    desired," << std::endl;
    std::cout << "    memory_order_acq_rel,  // 成功时" << std::endl;
    std::cout << "    memory_order_relaxed   // 失败时" << std::endl;
    std::cout << ");" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    shared_value = 0;

    std::vector<std::thread> threads;
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back(modify_acq_rel, i);
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n最终值: " << shared_value.load() << std::endl;
    std::cout << "\nacq_rel 用于需要同时读写的原子操作" << std::endl;
}

// ============ happens-before 关系 ============

void demonstrateHappensBefore() {
    printSeparator("happens-before 关系");

    std::cout << "理解内存顺序的关键概念" << std::endl << std::endl;

    std::cout << "--- 定义 ---" << std::endl << std::endl;

    std::cout << "如果操作 A happens-before 操作 B:" << std::endl;
    std::cout << "• A 的效果对 B 可见" << std::endl;
    std::cout << "• A 在 B 之前执行（逻辑上）" << std::endl;

    std::cout << "\n--- 建立 happens-before 的方式 ---" << std::endl << std::endl;

    std::cout << "1. 同一线程内的顺序" << std::endl;
    std::cout << "   a = 1;" << std::endl;
    std::cout << "   b = 2;  // happens-after a = 1" << std::endl;

    std::cout << "\n2. 锁的获取和释放" << std::endl;
    std::cout << "   mutex.unlock() happens-before mutex.lock()" << std::endl;

    std::cout << "\n3. 原子操作的 release-acquire" << std::endl;
    std::cout << "   store(release) happens-before load(acquire)" << std::endl;

    std::cout << "\n4. 线程的创建和 join" << std::endl;
    std::cout << "   thread.start() happens-before 线程执行" << std::endl;
    std::cout << "   线程结束 happens-before thread.join()" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    std::cout << "// 线程 1" << std::endl;
    std::cout << "x = 1;  // (1)" << std::endl;
    std::cout << "ready.store(true, release);  // (2)" << std::endl;
    std::cout << std::endl;
    std::cout << "// 线程 2" << std::endl;
    std::cout << "while (!ready.load(acquire));  // (3)" << std::endl;
    std::cout << "int r = x;  // (4)" << std::endl;
    std::cout << std::endl;
    std::cout << "关系链:" << std::endl;
    std::cout << "(1) happens-before (2) (同一线程)" << std::endl;
    std::cout << "(2) happens-before (3) (release-acquire)" << std::endl;
    std::cout << "(3) happens-before (4) (同一线程)" << std::endl;
    std::cout << "因此 (1) happens-before (4)" << std::endl;
    std::cout << "保证 r == 1" << std::endl;

    std::cout << "\nhappens-before 是正确性的保证" << std::endl;
}

// ============ 性能对比 ============

void demonstratePerformance() {
    printSeparator("性能对比");

    std::cout << "不同内存顺序的性能差异" << std::endl << std::endl;

    std::cout << "┌────────────────────────┬──────────────┐" << std::endl;
    std::cout << "│    内存顺序            │   相对性能   │" << std::endl;
    std::cout << "├────────────────────────┼──────────────┤" << std::endl;
    std::cout << "│ relaxed                │    最快      │" << std::endl;
    std::cout << "│ acquire/release        │    较快      │" << std::endl;
    std::cout << "│ acq_rel                │    中等      │" << std::endl;
    std::cout << "│ seq_cst                │    最慢      │" << std::endl;
    std::cout << "└────────────────────────┴──────────────┘" << std::endl;

    const int iterations = 1000000;

    // seq_cst
    std::atomic<int> counter_seq{0};
    auto start = std::chrono::high_resolution_clock::now();

    std::thread t1_seq([&counter_seq, iterations]() {
        for (int i = 0; i < iterations; ++i) {
            counter_seq.fetch_add(1, std::memory_order_seq_cst);
        }
    });

    t1_seq.join();

    auto end = std::chrono::high_resolution_clock::now();
    auto seq_duration = std::chrono::duration_cast<std::chrono::microseconds>(
        end - start);

    std::cout << "\nseq_cst: " << seq_duration.count() << " μs" << std::endl;

    // relaxed
    std::atomic<int> counter_relax{0};
    start = std::chrono::high_resolution_clock::now();

    std::thread t1_relax([&counter_relax, iterations]() {
        for (int i = 0; i < iterations; ++i) {
            counter_relax.fetch_add(1, std::memory_order_relaxed);
        }
    });

    t1_relax.join();

    end = std::chrono::high_resolution_clock::now();
    auto relax_duration = std::chrono::duration_cast<std::chrono::microseconds>(
        end - start);

    std::cout << "relaxed: " << relax_duration.count() << " μs" << std::endl;

    std::cout << "\n加速比: " << (double)seq_duration.count() / relax_duration.count()
              << "x" << std::endl;

    std::cout << "\n性能差异取决于:" << std::endl;
    std::cout << "• CPU 架构（x86 vs ARM）" << std::endl;
    std::cout << "• 操作频率" << std::endl;
    std::cout << "• 缓存行为" << std::endl;
}

// ============ 实际应用：双检锁单例 ============

template<typename T>
class Singleton {
public:
    static T* getInstance() {
        T* tmp = instance_.load(std::memory_order_acquire);

        if (tmp == nullptr) {
            std::lock_guard<std::mutex> lock(mutex_);
            tmp = instance_.load(std::memory_order_relaxed);

            if (tmp == nullptr) {
                tmp = new T();
                instance_.store(tmp, std::memory_order_release);
            }
        }
        return tmp;
    }

private:
    static std::atomic<T*> instance_;
    static std::mutex mutex_;
};

template<typename T>
std::atomic<T*> Singleton<T>::instance_{nullptr};

template<typename T>
std::mutex Singleton<T>::mutex_;

class TestClass {
public:
    TestClass() {
        safePrint("  [构造] TestClass");
    }
};

void demonstrateSingletonDCLP() {
    printSeparator("实际应用：双检锁单例");

    std::cout << "使用 acquire-release 实现 DCLP" << std::endl << std::endl;

    std::cout << "T* getInstance() {" << std::endl;
    std::cout << "    T* tmp = instance.load(memory_order_acquire);" << std::endl;
    std::cout << "    if (tmp == nullptr) {" << std::endl;
    std::cout << "        lock_guard lock(mutex);" << std::endl;
    std::cout << "        tmp = instance.load(memory_order_relaxed);" << std::endl;
    std::cout << "        if (tmp == nullptr) {" << std::endl;
    std::cout << "            tmp = new T();" << std::endl;
    std::cout << "            instance.store(tmp, memory_order_release);" << std::endl;
    std::cout << "        }" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "    return tmp;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::vector<std::thread> threads;
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([i]() {
            auto* instance = Singleton<TestClass>::getInstance();
            std::stringstream ss;
            ss << "  [线程 " << i << "] 获取实例: " << instance;
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\nacquire-release 保证 DCLP 正确性" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 默认使用 seq_cst" << std::endl;
    std::cout << "   除非有性能问题" << std::endl;

    std::cout << "\n2. 独立计数器用 relaxed" << std::endl;
    std::cout << "   counter.fetch_add(1, relaxed)" << std::endl;

    std::cout << "\n3. 同步用 acquire-release" << std::endl;
    std::cout << "   store(release) 配对 load(acquire)" << std::endl;

    std::cout << "\n4. 读-改-写用 acq_rel" << std::endl;
    std::cout << "   compare_exchange(acq_rel, relaxed)" << std::endl;

    std::cout << "\n5. 理解 happens-before" << std::endl;
    std::cout << "   确保正确的同步" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. relaxed 不保证顺序" << std::endl;
    std::cout << "   只适合独立操作" << std::endl;

    std::cout << "\n2. acquire-release 需要配对" << std::endl;
    std::cout << "   release 写，acquire 读" << std::endl;

    std::cout << "\n3. seq_cst 性能开销大" << std::endl;
    std::cout << "   但最安全" << std::endl;

    std::cout << "\n4. 不同架构行为不同" << std::endl;
    std::cout << "   x86 对 relaxed 更宽容" << std::endl;

    std::cout << "\n\n💡 选择指南:" << std::endl;
    std::cout << "  • 不确定 → seq_cst（默认）" << std::endl;
    std::cout << "  • 独立计数 → relaxed" << std::endl;
    std::cout << "  • 生产者-消费者 → acquire-release" << std::endl;
    std::cout << "  • CAS 操作 → acq_rel" << std::endl;

    std::cout << "\n内存顺序：性能与正确性的平衡！" << std::endl;
}

void demonstrateSummary() {
    printSeparator("内存顺序总结");

    std::cout << "┌────────────────────────┬──────────────┬──────────────────┐" << std::endl;
    std::cout << "│    内存顺序            │   保证       │   适用场景       │" << std::endl;
    std::cout << "├────────────────────────┼──────────────┼──────────────────┤" << std::endl;
    std::cout << "│ relaxed                │  只原子性    │  独立计数器      │" << std::endl;
    std::cout << "│ acquire                │  读同步      │  消费者          │" << std::endl;
    std::cout << "│ release                │  写同步      │  生产者          │" << std::endl;
    std::cout << "│ acq_rel                │  读写同步    │  CAS 操作        │" << std::endl;
    std::cout << "│ seq_cst                │  全局顺序    │  默认/不确定     │" << std::endl;
    std::cout << "└────────────────────────┴──────────────┴──────────────────┘" << std::endl;

    std::cout << "\n记住: 从强到弱" << std::endl;
    std::cout << "seq_cst > acq_rel > acquire/release > relaxed" << std::endl;
}

int main() {
    std::cout << "=== C++11: 原子操作 - 内存顺序 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateSeqCst();
    demonstrateRelaxed();
    demonstrateAcquireRelease();
    demonstrateAcqRel();
    demonstrateHappensBefore();
    demonstratePerformance();
    demonstrateSingletonDCLP();
    demonstrateSummary();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 6 种内存顺序模式" << std::endl;
    std::cout << "2. seq_cst 默认，最强保证" << std::endl;
    std::cout << "3. relaxed 最弱，只保证原子性" << std::endl;
    std::cout << "4. acquire-release 常用同步" << std::endl;
    std::cout << "5. acq_rel 用于读-改-写" << std::endl;
    std::cout << "6. happens-before 关系" << std::endl;
    std::cout << "7. 性能与正确性权衡" << std::endl;
    std::cout << "8. 默认使用 seq_cst" << std::endl;
    std::cout << "\n内存顺序：原子操作的精髓！" << std::endl;

    return 0;
}
