/**
 * 示例: cpp11_atomic_3.cpp
 * 主题: 原子操作 - 自旋锁实现
 *
 * 知识点:
 * - std::atomic_flag 基础
 * - 自旋锁原理
 * - TAS (Test-And-Set) 自旋锁
 * - TTAS (Test-Test-And-Set) 优化
 * - 带退避的自旋锁
 * - 票据锁 (Ticket Lock)
 * - 自旋锁 vs 互斥量
 * - 性能考虑
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_atomic_3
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
    printSeparator("自旋锁基础概念");

    std::cout << "自旋锁 (Spinlock):" << std::endl;
    std::cout << "• 忙等待的同步机制" << std::endl;
    std::cout << "• 不进入睡眠" << std::endl;
    std::cout << "• 适合短临界区" << std::endl;
    std::cout << "• 基于原子操作实现" << std::endl;

    std::cout << "\n--- 自旋锁 vs 互斥量 ---" << std::endl << std::endl;

    std::cout << "互斥量 (mutex):" << std::endl;
    std::cout << "• 获取失败时睡眠" << std::endl;
    std::cout << "• 有系统调用开销" << std::endl;
    std::cout << "• 适合长临界区" << std::endl;

    std::cout << "\n自旋锁 (spinlock):" << std::endl;
    std::cout << "• 获取失败时循环尝试" << std::endl;
    std::cout << "• 无系统调用" << std::endl;
    std::cout << "• 适合短临界区" << std::endl;

    std::cout << "\n自旋锁适合：高竞争、短临界区、多核场景" << std::endl;
}

// ============ atomic_flag 基础 ============

void demonstrateAtomicFlag() {
    printSeparator("atomic_flag 基础");

    std::cout << "std::atomic_flag - 最简单的原子类型" << std::endl << std::endl;

    std::cout << "特点:" << std::endl;
    std::cout << "• 只有两种操作: test_and_set(), clear()" << std::endl;
    std::cout << "• 保证无锁 (lock-free)" << std::endl;
    std::cout << "• 实现自旋锁的基础" << std::endl;

    std::cout << "\n--- 基本用法 ---" << std::endl << std::endl;

    std::cout << "std::atomic_flag flag = ATOMIC_FLAG_INIT;" << std::endl;
    std::cout << std::endl;
    std::cout << "bool was_set = flag.test_and_set();" << std::endl;
    std::cout << "// 返回之前的值，并设置为 true" << std::endl;
    std::cout << std::endl;
    std::cout << "flag.clear();" << std::endl;
    std::cout << "// 设置为 false" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::atomic_flag flag = ATOMIC_FLAG_INIT;

    std::cout << "初始状态 (false)" << std::endl;

    bool was_set1 = flag.test_and_set();
    std::cout << "test_and_set() 返回: " << std::boolalpha << was_set1 << std::endl;

    bool was_set2 = flag.test_and_set();
    std::cout << "test_and_set() 返回: " << was_set2 << std::endl;

    flag.clear();
    std::cout << "clear() 后" << std::endl;

    bool was_set3 = flag.test_and_set();
    std::cout << "test_and_set() 返回: " << was_set3 << std::endl;

    std::cout << "\natomic_flag 是实现自旋锁的最佳选择" << std::endl;
}

// ============ 简单自旋锁 (TAS) ============

class SimpleSpinLock {
public:
    void lock() {
        while (flag_.test_and_set(std::memory_order_acquire)) {
            // 自旋等待
        }
    }

    void unlock() {
        flag_.clear(std::memory_order_release);
    }

private:
    std::atomic_flag flag_ = ATOMIC_FLAG_INIT;
};

void demonstrateSimpleSpinLock() {
    printSeparator("简单自旋锁 (TAS)");

    std::cout << "Test-And-Set 自旋锁" << std::endl << std::endl;

    std::cout << "class SimpleSpinLock {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    void lock() {" << std::endl;
    std::cout << "        while (flag.test_and_set(acquire)) {" << std::endl;
    std::cout << "            // 自旋" << std::endl;
    std::cout << "        }" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << std::endl;
    std::cout << "    void unlock() {" << std::endl;
    std::cout << "        flag.clear(release);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    atomic_flag flag = ATOMIC_FLAG_INIT;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    SimpleSpinLock spinlock;
    int counter = 0;

    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&spinlock, &counter, i]() {
            for (int j = 0; j < 10000; ++j) {
                spinlock.lock();
                ++counter;
                spinlock.unlock();
            }

            std::stringstream ss;
            ss << "  [线程 " << i << "] 完成";
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n期望: 40000" << std::endl;
    std::cout << "结果: " << counter << std::endl;

    std::cout << "\nTAS 自旋锁简单但性能不是最优" << std::endl;
}

// ============ TTAS 优化自旋锁 ============

class TTASSpinLock {
public:
    void lock() {
        while (true) {
            // 第一次测试：只读，不修改
            while (locked_.load(std::memory_order_relaxed)) {
                std::this_thread::yield();  // 让出 CPU
            }

            // 第二次测试：尝试获取
            if (!locked_.exchange(true, std::memory_order_acquire)) {
                return;  // 成功获取
            }
        }
    }

    void unlock() {
        locked_.store(false, std::memory_order_release);
    }

private:
    std::atomic<bool> locked_{false};
};

void demonstrateTTASSpinLock() {
    printSeparator("TTAS 优化自旋锁");

    std::cout << "Test-Test-And-Set 优化" << std::endl << std::endl;

    std::cout << "问题: TAS 每次自旋都写缓存行" << std::endl;
    std::cout << "解决: 先只读测试，再尝试获取" << std::endl;

    std::cout << "\n--- 实现 ---" << std::endl << std::endl;

    std::cout << "void lock() {" << std::endl;
    std::cout << "    while (true) {" << std::endl;
    std::cout << "        // 1. 只读等待" << std::endl;
    std::cout << "        while (locked.load(relaxed)) {" << std::endl;
    std::cout << "            yield();" << std::endl;
    std::cout << "        }" << std::endl;
    std::cout << std::endl;
    std::cout << "        // 2. 尝试获取" << std::endl;
    std::cout << "        if (!locked.exchange(true, acquire))" << std::endl;
    std::cout << "            return;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 优势 ---" << std::endl << std::endl;

    std::cout << "• 减少缓存行争用" << std::endl;
    std::cout << "• 只读时不影响其他核心" << std::endl;
    std::cout << "• 更好的缓存性能" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    TTASSpinLock spinlock;
    int counter = 0;

    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&spinlock, &counter, i]() {
            for (int j = 0; j < 10000; ++j) {
                spinlock.lock();
                ++counter;
                spinlock.unlock();
            }

            std::stringstream ss;
            ss << "  [线程 " << i << "] 完成";
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n结果: " << counter << std::endl;
    std::cout << "\nTTAS 通常比 TAS 性能更好" << std::endl;
}

// ============ 带退避的自旋锁 ============

class BackoffSpinLock {
public:
    void lock() {
        int backoff = MIN_BACKOFF;

        while (locked_.exchange(true, std::memory_order_acquire)) {
            // 退避等待
            for (int i = 0; i < backoff; ++i) {
                std::this_thread::yield();
            }

            // 指数退避
            backoff = std::min(backoff * 2, MAX_BACKOFF);
        }
    }

    void unlock() {
        locked_.store(false, std::memory_order_release);
    }

private:
    std::atomic<bool> locked_{false};

    static constexpr int MIN_BACKOFF = 1;
    static constexpr int MAX_BACKOFF = 64;
};

void demonstrateBackoffSpinLock() {
    printSeparator("带退避的自旋锁");

    std::cout << "指数退避减少争用" << std::endl << std::endl;

    std::cout << "void lock() {" << std::endl;
    std::cout << "    int backoff = MIN_BACKOFF;" << std::endl;
    std::cout << "    while (locked.exchange(true, acquire)) {" << std::endl;
    std::cout << "        // 退避等待" << std::endl;
    std::cout << "        for (int i = 0; i < backoff; ++i)" << std::endl;
    std::cout << "            yield();" << std::endl;
    std::cout << "        " << std::endl;
    std::cout << "        // 指数退避" << std::endl;
    std::cout << "        backoff = min(backoff * 2, MAX_BACKOFF);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 优势 ---" << std::endl << std::endl;

    std::cout << "• 高竞争时减少争用" << std::endl;
    std::cout << "• 自适应等待时间" << std::endl;
    std::cout << "• 避免饥饿" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    BackoffSpinLock spinlock;
    int counter = 0;

    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&spinlock, &counter, i]() {
            for (int j = 0; j < 10000; ++j) {
                spinlock.lock();
                ++counter;
                spinlock.unlock();
            }

            std::stringstream ss;
            ss << "  [线程 " << i << "] 完成";
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n结果: " << counter << std::endl;
    std::cout << "\n退避策略在高竞争时效果显著" << std::endl;
}

// ============ 票据锁 (Ticket Lock) ============

class TicketLock {
public:
    void lock() {
        // 获取票号
        int my_ticket = next_ticket_.fetch_add(1, std::memory_order_relaxed);

        // 等待轮到自己
        while (now_serving_.load(std::memory_order_acquire) != my_ticket) {
            std::this_thread::yield();
        }
    }

    void unlock() {
        // 服务下一位
        now_serving_.fetch_add(1, std::memory_order_release);
    }

private:
    std::atomic<int> next_ticket_{0};
    std::atomic<int> now_serving_{0};
};

void demonstrateTicketLock() {
    printSeparator("票据锁 (Ticket Lock)");

    std::cout << "保证公平性的自旋锁" << std::endl << std::endl;

    std::cout << "原理: 类似银行叫号系统" << std::endl;
    std::cout << "• 每个线程取票" << std::endl;
    std::cout << "• 按票号顺序服务" << std::endl;
    std::cout << "• 先来先服务 (FIFO)" << std::endl;

    std::cout << "\n--- 实现 ---" << std::endl << std::endl;

    std::cout << "class TicketLock {" << std::endl;
    std::cout << "    atomic<int> next_ticket{0};" << std::endl;
    std::cout << "    atomic<int> now_serving{0};" << std::endl;
    std::cout << std::endl;
    std::cout << "    void lock() {" << std::endl;
    std::cout << "        int my_ticket = next_ticket.fetch_add(1);" << std::endl;
    std::cout << "        while (now_serving.load() != my_ticket);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << std::endl;
    std::cout << "    void unlock() {" << std::endl;
    std::cout << "        now_serving.fetch_add(1);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    TicketLock lock;
    std::vector<int> order;
    std::mutex order_mtx;

    std::vector<std::thread> threads;
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&lock, &order, &order_mtx, i]() {
            lock.lock();

            {
                std::lock_guard<std::mutex> guard(order_mtx);
                order.push_back(i);
            }

            std::stringstream ss;
            ss << "  [线程 " << i << "] 获得锁";
            safePrint(ss.str());

            std::this_thread::sleep_for(std::chrono::milliseconds(10));

            lock.unlock();
        });

        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n执行顺序: ";
    for (int id : order) {
        std::cout << id << " ";
    }
    std::cout << std::endl;

    std::cout << "\n票据锁保证公平性，避免饥饿" << std::endl;
}

// ============ 可重入自旋锁 ============

class ReentrantSpinLock {
public:
    void lock() {
        auto tid = std::this_thread::get_id();

        if (owner_.load(std::memory_order_relaxed) == tid) {
            ++count_;
            return;
        }

        // 获取锁
        std::thread::id expected;
        while (!owner_.compare_exchange_weak(
            expected, tid,
            std::memory_order_acquire,
            std::memory_order_relaxed
        )) {
            expected = std::thread::id{};
            std::this_thread::yield();
        }

        count_ = 1;
    }

    void unlock() {
        if (--count_ == 0) {
            owner_.store(std::thread::id{}, std::memory_order_release);
        }
    }

private:
    std::atomic<std::thread::id> owner_;
    int count_{0};
};

void demonstrateReentrantSpinLock() {
    printSeparator("可重入自旋锁");

    std::cout << "允许同一线程多次获取" << std::endl << std::endl;

    std::cout << "特点:" << std::endl;
    std::cout << "• 记录持有线程 ID" << std::endl;
    std::cout << "• 计数器跟踪嵌套深度" << std::endl;
    std::cout << "• lock/unlock 必须配对" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    ReentrantSpinLock lock;
    int value = 0;

    auto recursive_func = [&lock, &value](auto& self, int depth) {
        if (depth <= 0) return;

        lock.lock();
        ++value;

        std::stringstream ss;
        ss << "  [深度 " << depth << "] value = " << value;
        safePrint(ss.str());

        self(self, depth - 1);

        lock.unlock();
    };

    std::thread t([&recursive_func]() {
        recursive_func(recursive_func, 3);
    });

    t.join();

    std::cout << "\n最终值: " << value << std::endl;
    std::cout << "\n可重入锁支持递归调用" << std::endl;
}

// ============ 读写自旋锁 ============

class RWSpinLock {
public:
    void readLock() {
        while (true) {
            int expected = readers_.load(std::memory_order_relaxed);

            // 如果有写者，等待
            if (expected < 0) {
                std::this_thread::yield();
                continue;
            }

            // 尝试增加读者计数
            if (readers_.compare_exchange_weak(
                expected, expected + 1,
                std::memory_order_acquire,
                std::memory_order_relaxed
            )) {
                return;
            }
        }
    }

    void readUnlock() {
        readers_.fetch_sub(1, std::memory_order_release);
    }

    void writeLock() {
        // 等待所有读者和写者完成
        int expected = 0;
        while (!readers_.compare_exchange_weak(
            expected, -1,
            std::memory_order_acquire,
            std::memory_order_relaxed
        )) {
            expected = 0;
            std::this_thread::yield();
        }
    }

    void writeUnlock() {
        readers_.store(0, std::memory_order_release);
    }

private:
    // 正数: 读者数量; -1: 有写者
    std::atomic<int> readers_{0};
};

void demonstrateRWSpinLock() {
    printSeparator("读写自旋锁");

    std::cout << "允许多读单写" << std::endl << std::endl;

    std::cout << "特点:" << std::endl;
    std::cout << "• 多个读者可以并发" << std::endl;
    std::cout << "• 写者独占" << std::endl;
    std::cout << "• 适合读多写少场景" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    RWSpinLock lock;
    int shared_data = 0;

    std::vector<std::thread> threads;

    // 4 个读者
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&lock, &shared_data, i]() {
            for (int j = 0; j < 3; ++j) {
                lock.readLock();

                std::stringstream ss;
                ss << "  [读者 " << i << "] 读取: " << shared_data;
                safePrint(ss.str());

                std::this_thread::sleep_for(std::chrono::milliseconds(10));
                lock.readUnlock();
            }
        });
    }

    // 2 个写者
    for (int i = 0; i < 2; ++i) {
        threads.emplace_back([&lock, &shared_data, i]() {
            for (int j = 0; j < 2; ++j) {
                lock.writeLock();

                ++shared_data;

                std::stringstream ss;
                ss << "  [写者 " << i << "] 写入: " << shared_data;
                safePrint(ss.str());

                std::this_thread::sleep_for(std::chrono::milliseconds(20));
                lock.writeUnlock();
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n最终值: " << shared_data << std::endl;
    std::cout << "\n读写锁提高并发读性能" << std::endl;
}

// ============ 性能对比 ============

void demonstratePerformance() {
    printSeparator("性能对比");

    std::cout << "自旋锁 vs 互斥量性能" << std::endl << std::endl;

    const int iterations = 100000;
    const int threads_count = 4;

    // 自旋锁测试
    SimpleSpinLock spinlock;
    int spin_counter = 0;

    auto spin_start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> spin_threads;
    for (int i = 0; i < threads_count; ++i) {
        spin_threads.emplace_back([&spinlock, &spin_counter, iterations]() {
            for (int j = 0; j < iterations; ++j) {
                spinlock.lock();
                ++spin_counter;
                spinlock.unlock();
            }
        });
    }

    for (auto& t : spin_threads) {
        t.join();
    }

    auto spin_end = std::chrono::high_resolution_clock::now();
    auto spin_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        spin_end - spin_start);

    // 互斥量测试
    std::mutex mtx;
    int mutex_counter = 0;

    auto mutex_start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> mutex_threads;
    for (int i = 0; i < threads_count; ++i) {
        mutex_threads.emplace_back([&mtx, &mutex_counter, iterations]() {
            for (int j = 0; j < iterations; ++j) {
                std::lock_guard<std::mutex> lock(mtx);
                ++mutex_counter;
            }
        });
    }

    for (auto& t : mutex_threads) {
        t.join();
    }

    auto mutex_end = std::chrono::high_resolution_clock::now();
    auto mutex_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        mutex_end - mutex_start);

    std::cout << "自旋锁: " << spin_duration.count() << " ms" << std::endl;
    std::cout << "互斥量: " << mutex_duration.count() << " ms" << std::endl;

    std::cout << "\n选择建议:" << std::endl;
    std::cout << "• 短临界区 → 自旋锁" << std::endl;
    std::cout << "• 长临界区 → 互斥量" << std::endl;
    std::cout << "• 单核 → 互斥量" << std::endl;
    std::cout << "• 多核 → 根据情况选择" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 短临界区用自旋锁" << std::endl;
    std::cout << "   几十到几百个时钟周期" << std::endl;

    std::cout << "\n2. 使用 TTAS 或退避" << std::endl;
    std::cout << "   减少缓存争用" << std::endl;

    std::cout << "\n3. 需要公平性用票据锁" << std::endl;
    std::cout << "   避免饥饿" << std::endl;

    std::cout << "\n4. 读多写少用读写锁" << std::endl;
    std::cout << "   提高并发性" << std::endl;

    std::cout << "\n5. 添加 yield() 或 pause" << std::endl;
    std::cout << "   减少 CPU 消耗" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 单核环境避免自旋锁" << std::endl;
    std::cout << "   会浪费 CPU" << std::endl;

    std::cout << "\n2. 长临界区用互斥量" << std::endl;
    std::cout << "   自旋浪费资源" << std::endl;

    std::cout << "\n3. 注意优先级反转" << std::endl;
    std::cout << "   低优先级持有锁时" << std::endl;

    std::cout << "\n4. 正确使用内存顺序" << std::endl;
    std::cout << "   acquire-release 配对" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 内核/驱动代码" << std::endl;
    std::cout << "  • 高频短临界区" << std::endl;
    std::cout << "  • 实时系统" << std::endl;
    std::cout << "  • 无锁数据结构辅助" << std::endl;

    std::cout << "\n自旋锁：特定场景的高性能选择！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 自旋锁实现 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateAtomicFlag();
    demonstrateSimpleSpinLock();
    demonstrateTTASSpinLock();
    demonstrateBackoffSpinLock();
    demonstrateTicketLock();
    demonstrateReentrantSpinLock();
    demonstrateRWSpinLock();
    demonstratePerformance();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. atomic_flag 是实现基础" << std::endl;
    std::cout << "2. TAS 最简单的自旋锁" << std::endl;
    std::cout << "3. TTAS 优化缓存性能" << std::endl;
    std::cout << "4. 退避策略减少争用" << std::endl;
    std::cout << "5. 票据锁保证公平" << std::endl;
    std::cout << "6. 读写锁提高并发" << std::endl;
    std::cout << "7. 短临界区适合自旋" << std::endl;
    std::cout << "8. 多核环境效果好" << std::endl;
    std::cout << "\n自旋锁：底层同步利器！" << std::endl;

    return 0;
}
