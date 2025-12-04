/**
 * 示例: cpp11_thread_3.cpp
 * 主题: 线程支持库 - lock_guard 和 unique_lock
 *
 * 知识点:
 * - RAII 锁管理
 * - std::lock_guard 基本用法
 * - std::unique_lock 灵活锁
 * - std::lock 同时锁多个互斥量
 * - adopt_lock 和 defer_lock
 * - 作用域锁
 * - 异常安全
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_thread_3
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <string>
#include <chrono>

std::mutex cout_mtx;
void safePrint(const std::string& msg) {
    std::lock_guard<std::mutex> lock(cout_mtx);
    std::cout << msg << std::endl;
}

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("RAII 锁管理基础");

    std::cout << "为什么需要 RAII 锁管理:" << std::endl;
    std::cout << "• 手动 lock/unlock 容易出错" << std::endl;
    std::cout << "• 异常可能跳过 unlock" << std::endl;
    std::cout << "• 多个返回路径难以管理" << std::endl;
    std::cout << "• RAII 自动管理锁的生命周期" << std::endl;

    std::cout << "\n--- 问题代码 ---" << std::endl << std::endl;

    std::cout << "mtx.lock();" << std::endl;
    std::cout << "if (error) return;  // ❌ 忘记解锁！" << std::endl;
    std::cout << "process();          // 可能抛异常！" << std::endl;
    std::cout << "mtx.unlock();" << std::endl;

    std::cout << "\n--- RAII 解决方案 ---" << std::endl << std::endl;

    std::cout << "{" << std::endl;
    std::cout << "    std::lock_guard<std::mutex> lock(mtx);" << std::endl;
    std::cout << "    if (error) return;  // ✅ 自动解锁" << std::endl;
    std::cout << "    process();          // ✅ 异常时也解锁" << std::endl;
    std::cout << "}  // ✅ 作用域结束自动解锁" << std::endl;
}

// ============ lock_guard ============

std::mutex guard_mtx;
int shared_counter = 0;

void incrementWithGuard() {
    for (int i = 0; i < 100000; ++i) {
        std::lock_guard<std::mutex> lock(guard_mtx);
        ++shared_counter;
        // 自动解锁，无需手动 unlock
    }
}

void demonstrateLockGuard() {
    printSeparator("lock_guard 基本用法");

    std::cout << "std::lock_guard - 最简单的 RAII 锁" << std::endl << std::endl;

    std::cout << "std::mutex mtx;" << std::endl;
    std::cout << "{" << std::endl;
    std::cout << "    std::lock_guard<std::mutex> lock(mtx);" << std::endl;
    std::cout << "    // 临界区" << std::endl;
    std::cout << "}  // 析构时自动解锁" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    shared_counter = 0;
    std::thread t1(incrementWithGuard);
    std::thread t2(incrementWithGuard);

    t1.join();
    t2.join();

    std::cout << "期望: 200000" << std::endl;
    std::cout << "结果: " << shared_counter << std::endl;

    std::cout << "\nlock_guard 特点:" << std::endl;
    std::cout << "• 构造时加锁" << std::endl;
    std::cout << "• 析构时解锁" << std::endl;
    std::cout << "• 不可移动、不可拷贝" << std::endl;
    std::cout << "• 不能中途解锁" << std::endl;
}

// ============ unique_lock 基础 ============

std::mutex unique_mtx;

void demonstrateUniqueLock() {
    printSeparator("unique_lock 基本用法");

    std::cout << "std::unique_lock - 更灵活的 RAII 锁" << std::endl << std::endl;

    std::cout << "基本用法（与 lock_guard 相同）:" << std::endl;
    std::cout << "std::unique_lock<std::mutex> lock(mtx);" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    {
        std::unique_lock<std::mutex> lock(unique_mtx);
        std::cout << "持有锁中..." << std::endl;
        std::cout << "owns_lock(): " << std::boolalpha << lock.owns_lock() << std::endl;
    }

    std::cout << "作用域外，锁已释放" << std::endl;

    std::cout << "\nunique_lock 比 lock_guard 更灵活" << std::endl;
}

// ============ unique_lock 延迟加锁 ============

void demonstrateDeferLock() {
    printSeparator("unique_lock 延迟加锁");

    std::cout << "defer_lock - 创建时不加锁" << std::endl << std::endl;

    std::cout << "std::unique_lock<std::mutex> lock(mtx, std::defer_lock);" << std::endl;
    std::cout << "// 此时未加锁" << std::endl;
    std::cout << "lock.lock();  // 稍后手动加锁" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::mutex mtx;
    std::unique_lock<std::mutex> lock(mtx, std::defer_lock);

    std::cout << "创建后 owns_lock(): " << std::boolalpha << lock.owns_lock() << std::endl;

    lock.lock();
    std::cout << "lock() 后 owns_lock(): " << lock.owns_lock() << std::endl;

    lock.unlock();
    std::cout << "unlock() 后 owns_lock(): " << lock.owns_lock() << std::endl;

    std::cout << "\ndefer_lock 用于需要延迟加锁的场景" << std::endl;
}

// ============ unique_lock 尝试加锁 ============

void demonstrateTryLock() {
    printSeparator("unique_lock 尝试加锁");

    std::cout << "try_to_lock - 尝试加锁，不阻塞" << std::endl << std::endl;

    std::mutex mtx;

    std::cout << "std::unique_lock<std::mutex> lock(mtx, std::try_to_lock);" << std::endl;
    std::cout << "if (lock.owns_lock()) {" << std::endl;
    std::cout << "    // 成功获取锁" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    // 先锁定
    mtx.lock();

    std::thread t([&mtx]() {
        std::unique_lock<std::mutex> lock(mtx, std::try_to_lock);
        if (lock.owns_lock()) {
            std::cout << "  [子线程] 成功获取锁" << std::endl;
        } else {
            std::cout << "  [子线程] 锁已被占用" << std::endl;
        }
    });

    t.join();
    mtx.unlock();

    std::cout << "\ntry_to_lock 适合非阻塞场景" << std::endl;
}

// ============ adopt_lock ============

void demonstrateAdoptLock() {
    printSeparator("adopt_lock 接管已有锁");

    std::cout << "adopt_lock - 接管已经加锁的互斥量" << std::endl << std::endl;

    std::cout << "mtx.lock();  // 已经手动加锁" << std::endl;
    std::cout << "std::unique_lock<std::mutex> lock(mtx, std::adopt_lock);" << std::endl;
    std::cout << "// 接管锁的所有权，析构时会解锁" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::mutex mtx;
    mtx.lock();
    std::cout << "手动加锁后" << std::endl;

    {
        std::unique_lock<std::mutex> lock(mtx, std::adopt_lock);
        std::cout << "unique_lock 接管锁" << std::endl;
        std::cout << "owns_lock(): " << std::boolalpha << lock.owns_lock() << std::endl;
    }

    std::cout << "作用域结束，锁已自动释放" << std::endl;

    std::cout << "\nadopt_lock 常与 std::lock 配合使用" << std::endl;
}

// ============ std::lock 同时锁多个 ============

std::mutex mtx1, mtx2;

void safeTransfer1() {
    // 使用 std::lock 同时锁定多个互斥量
    std::lock(mtx1, mtx2);

    // adopt_lock 接管已获取的锁
    std::lock_guard<std::mutex> lock1(mtx1, std::adopt_lock);
    std::lock_guard<std::mutex> lock2(mtx2, std::adopt_lock);

    std::cout << "  [方法1] 安全地持有两个锁" << std::endl;
}

void safeTransfer2() {
    // 更现代的方式
    std::unique_lock<std::mutex> lock1(mtx1, std::defer_lock);
    std::unique_lock<std::mutex> lock2(mtx2, std::defer_lock);

    std::lock(lock1, lock2);

    std::cout << "  [方法2] 安全地持有两个锁" << std::endl;
}

void demonstrateStdLock() {
    printSeparator("std::lock 同时锁多个");

    std::cout << "std::lock 避免死锁地锁定多个互斥量" << std::endl << std::endl;

    std::cout << "方法1: std::lock + adopt_lock" << std::endl;
    std::cout << "std::lock(mtx1, mtx2);" << std::endl;
    std::cout << "std::lock_guard<std::mutex> lock1(mtx1, std::adopt_lock);" << std::endl;
    std::cout << "std::lock_guard<std::mutex> lock2(mtx2, std::adopt_lock);" << std::endl;

    std::cout << "\n方法2: defer_lock + std::lock" << std::endl;
    std::cout << "std::unique_lock<std::mutex> lock1(mtx1, std::defer_lock);" << std::endl;
    std::cout << "std::unique_lock<std::mutex> lock2(mtx2, std::defer_lock);" << std::endl;
    std::cout << "std::lock(lock1, lock2);" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::thread t1(safeTransfer1);
    std::thread t2(safeTransfer2);

    t1.join();
    t2.join();

    std::cout << "\nstd::lock 内部处理加锁顺序，避免死锁" << std::endl;
}

// ============ unique_lock 移动 ============

std::unique_lock<std::mutex> getLock() {
    static std::mutex mtx;
    std::unique_lock<std::mutex> lock(mtx);
    return lock;  // 移动语义
}

void demonstrateMoveLock() {
    printSeparator("unique_lock 移动语义");

    std::cout << "unique_lock 支持移动（lock_guard 不支持）" << std::endl << std::endl;

    std::cout << "std::unique_lock<std::mutex> lock1(mtx);" << std::endl;
    std::cout << "std::unique_lock<std::mutex> lock2 = std::move(lock1);" << std::endl;
    std::cout << "// lock1 不再拥有锁" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::mutex mtx;
    std::unique_lock<std::mutex> lock1(mtx);

    std::cout << "移动前 lock1 owns_lock(): " << std::boolalpha << lock1.owns_lock() << std::endl;

    std::unique_lock<std::mutex> lock2 = std::move(lock1);

    std::cout << "移动后 lock1 owns_lock(): " << lock1.owns_lock() << std::endl;
    std::cout << "移动后 lock2 owns_lock(): " << lock2.owns_lock() << std::endl;

    std::cout << "\n可以从函数返回锁:" << std::endl;
    auto lock3 = getLock();
    std::cout << "从函数获取锁 owns_lock(): " << lock3.owns_lock() << std::endl;

    std::cout << "\nunique_lock 可以在函数间传递" << std::endl;
}

// ============ 实际应用：线程安全队列 ============

#include <queue>

template<typename T>
class ThreadSafeQueue {
public:
    void push(T value) {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(std::move(value));
        std::cout << "  [入队] 队列大小: " << queue_.size() << std::endl;
    }

    bool tryPop(T& value) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (queue_.empty()) {
            return false;
        }
        value = std::move(queue_.front());
        queue_.pop();
        std::cout << "  [出队] 队列大小: " << queue_.size() << std::endl;
        return true;
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(mutex_);
        return queue_.empty();
    }

private:
    mutable std::mutex mutex_;
    std::queue<T> queue_;
};

void demonstrateThreadSafeQueue() {
    printSeparator("实际应用：线程安全队列");

    std::cout << "使用 lock_guard 保护队列操作" << std::endl << std::endl;

    ThreadSafeQueue<int> queue;

    std::cout << "--- 生产者线程 ---" << std::endl << std::endl;

    std::thread producer([&queue]() {
        for (int i = 1; i <= 5; ++i) {
            queue.push(i);
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    });

    std::cout << "\n--- 消费者线程 ---" << std::endl << std::endl;

    std::thread consumer([&queue]() {
        int value;
        int count = 0;
        while (count < 5) {
            if (queue.tryPop(value)) {
                ++count;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(15));
        }
    });

    producer.join();
    consumer.join();

    std::cout << "\nlock_guard 简化了线程安全容器的实现" << std::endl;
}

// ============ lock_guard vs unique_lock ============

void demonstrateComparison() {
    printSeparator("lock_guard vs unique_lock");

    std::cout << "┌────────────────────┬─────────────┬─────────────┐" << std::endl;
    std::cout << "│      特性          │ lock_guard  │ unique_lock │" << std::endl;
    std::cout << "├────────────────────┼─────────────┼─────────────┤" << std::endl;
    std::cout << "│ 构造时加锁         │     ✅      │     ✅      │" << std::endl;
    std::cout << "│ 延迟加锁           │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 手动解锁           │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 可移动             │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 配合条件变量       │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 性能               │   略高      │   略低      │" << std::endl;
    std::cout << "│ 复杂度             │   简单      │   灵活      │" << std::endl;
    std::cout << "└────────────────────┴─────────────┴─────────────┘" << std::endl;

    std::cout << "\n选择指南:" << std::endl;
    std::cout << "• 简单场景 → lock_guard" << std::endl;
    std::cout << "• 需要灵活控制 → unique_lock" << std::endl;
    std::cout << "• 条件变量 → unique_lock（必须）" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 优先使用 lock_guard" << std::endl;
    std::cout << "   简单安全，开销小" << std::endl;

    std::cout << "\n2. 需要灵活控制时用 unique_lock" << std::endl;
    std::cout << "   条件变量、延迟加锁等" << std::endl;

    std::cout << "\n3. 多个锁用 std::lock" << std::endl;
    std::cout << "   避免死锁" << std::endl;

    std::cout << "\n4. 缩小临界区范围" << std::endl;
    std::cout << "   使用额外的作用域" << std::endl;

    std::cout << "\n5. C++17 用 scoped_lock" << std::endl;
    std::cout << "   更简洁的多锁方案" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 不要在持有锁时调用用户代码" << std::endl;

    std::cout << "\n2. lock_guard 作用域不能太大" << std::endl;

    std::cout << "\n3. unique_lock 比 lock_guard 开销大" << std::endl;

    std::cout << "\n4. adopt_lock 前必须已加锁" << std::endl;

    std::cout << "\n5. defer_lock 后必须手动加锁" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • lock_guard: 简单的临界区保护" << std::endl;
    std::cout << "  • unique_lock: 条件变量、灵活控制" << std::endl;
    std::cout << "  • std::lock: 多个互斥量" << std::endl;

    std::cout << "\nRAII 锁管理：安全高效的同步方式！" << std::endl;
}

int main() {
    std::cout << "=== C++11: lock_guard 和 unique_lock ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateLockGuard();
    demonstrateUniqueLock();
    demonstrateDeferLock();
    demonstrateTryLock();
    demonstrateAdoptLock();
    demonstrateStdLock();
    demonstrateMoveLock();
    demonstrateThreadSafeQueue();
    demonstrateComparison();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. lock_guard 简单的 RAII 锁" << std::endl;
    std::cout << "2. unique_lock 灵活的 RAII 锁" << std::endl;
    std::cout << "3. defer_lock 延迟加锁" << std::endl;
    std::cout << "4. try_to_lock 尝试加锁" << std::endl;
    std::cout << "5. adopt_lock 接管已有锁" << std::endl;
    std::cout << "6. std::lock 同时锁多个" << std::endl;
    std::cout << "7. unique_lock 支持移动" << std::endl;
    std::cout << "8. 优先使用 lock_guard" << std::endl;
    std::cout << "\nRAII 锁管理：让多线程更安全！" << std::endl;

    return 0;
}
