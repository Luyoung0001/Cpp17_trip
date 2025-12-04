/**
 * 示例: cpp11_thread_2.cpp
 * 主题: 线程支持库 - mutex 互斥量
 *
 * 知识点:
 * - std::mutex 基本用法
 * - lock() 和 unlock()
 * - try_lock() 尝试加锁
 * - 竞态条件问题
 * - 死锁问题
 * - std::recursive_mutex
 * - std::timed_mutex
 * - 互斥量的性能考虑
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_thread_2
 * 编译选项: -std=c++11 -pthread
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <string>
#include <chrono>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("互斥量基础概念");

    std::cout << "互斥量 (Mutex - Mutual Exclusion):" << std::endl;
    std::cout << "• 保护共享资源" << std::endl;
    std::cout << "• 防止数据竞争" << std::endl;
    std::cout << "• 确保线程安全" << std::endl;
    std::cout << "• <mutex> 头文件" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "#include <mutex>" << std::endl;
    std::cout << std::endl;
    std::cout << "std::mutex mtx;" << std::endl;
    std::cout << "mtx.lock();    // 加锁" << std::endl;
    std::cout << "// 访问共享资源" << std::endl;
    std::cout << "mtx.unlock();  // 解锁" << std::endl;

    std::cout << "\n互斥量确保同一时刻只有一个线程访问资源" << std::endl;
}

// ============ 竞态条件问题 ============

int counter_unsafe = 0;

void incrementUnsafe() {
    for (int i = 0; i < 100000; ++i) {
        ++counter_unsafe;  // 不安全！
    }
}

void demonstrateRaceCondition() {
    printSeparator("竞态条件问题");

    std::cout << "没有互斥量保护的共享变量" << std::endl << std::endl;

    std::cout << "int counter = 0;" << std::endl;
    std::cout << std::endl;
    std::cout << "void increment() {" << std::endl;
    std::cout << "    for (int i = 0; i < 100000; ++i)" << std::endl;
    std::cout << "        ++counter;  // 数据竞争！" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 多线程执行 ---" << std::endl << std::endl;

    counter_unsafe = 0;
    std::thread t1(incrementUnsafe);
    std::thread t2(incrementUnsafe);

    t1.join();
    t2.join();

    std::cout << "期望结果: 200000" << std::endl;
    std::cout << "实际结果: " << counter_unsafe << std::endl;

    if (counter_unsafe != 200000) {
        std::cout << "\n❌ 发生数据竞争！结果不正确" << std::endl;
    }

    std::cout << "\n多个线程同时修改共享变量会导致竞态条件" << std::endl;
}

// ============ 使用 mutex 解决 ============

int counter_safe = 0;
std::mutex counter_mutex;

void incrementSafe() {
    for (int i = 0; i < 100000; ++i) {
        counter_mutex.lock();
        ++counter_safe;  // 受保护
        counter_mutex.unlock();
    }
}

void demonstrateMutexProtection() {
    printSeparator("使用 mutex 保护");

    std::cout << "使用互斥量保护共享变量" << std::endl << std::endl;

    std::cout << "std::mutex mtx;" << std::endl;
    std::cout << "int counter = 0;" << std::endl;
    std::cout << std::endl;
    std::cout << "void increment() {" << std::endl;
    std::cout << "    for (int i = 0; i < 100000; ++i) {" << std::endl;
    std::cout << "        mtx.lock();" << std::endl;
    std::cout << "        ++counter;  // 安全" << std::endl;
    std::cout << "        mtx.unlock();" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 多线程执行 ---" << std::endl << std::endl;

    counter_safe = 0;
    std::thread t1(incrementSafe);
    std::thread t2(incrementSafe);

    t1.join();
    t2.join();

    std::cout << "期望结果: 200000" << std::endl;
    std::cout << "实际结果: " << counter_safe << std::endl;

    if (counter_safe == 200000) {
        std::cout << "\n✅ 结果正确！互斥量保护有效" << std::endl;
    }

    std::cout << "\nmutex 确保临界区代码不会被多个线程同时执行" << std::endl;
}

// ============ try_lock ============

std::mutex resource_mutex;

void tryAccessResource(int id) {
    std::cout << "  [线程 " << id << "] 尝试获取锁..." << std::endl;

    if (resource_mutex.try_lock()) {
        std::cout << "  [线程 " << id << "] 成功获取锁" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        std::cout << "  [线程 " << id << "] 释放锁" << std::endl;
        resource_mutex.unlock();
    } else {
        std::cout << "  [线程 " << id << "] 锁已被占用，继续其他工作" << std::endl;
    }
}

void demonstrateTryLock() {
    printSeparator("try_lock 尝试加锁");

    std::cout << "try_lock() 不会阻塞" << std::endl << std::endl;

    std::cout << "if (mtx.try_lock()) {" << std::endl;
    std::cout << "    // 成功获取锁" << std::endl;
    std::cout << "    // ..." << std::endl;
    std::cout << "    mtx.unlock();" << std::endl;
    std::cout << "} else {" << std::endl;
    std::cout << "    // 锁已被占用，做其他事" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::thread t1(tryAccessResource, 1);
    std::thread t2(tryAccessResource, 2);
    std::thread t3(tryAccessResource, 3);

    t1.join();
    t2.join();
    t3.join();

    std::cout << "\ntry_lock 适合不希望阻塞的场景" << std::endl;
}

// ============ 死锁问题 ============

std::mutex mutex1, mutex2;

void deadlockFunc1() {
    mutex1.lock();
    std::cout << "  [线程1] 获得 mutex1" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    std::cout << "  [线程1] 等待 mutex2..." << std::endl;
    mutex2.lock();  // 可能死锁！
    std::cout << "  [线程1] 获得 mutex2" << std::endl;

    mutex2.unlock();
    mutex1.unlock();
}

void deadlockFunc2() {
    mutex2.lock();
    std::cout << "  [线程2] 获得 mutex2" << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    std::cout << "  [线程2] 等待 mutex1..." << std::endl;
    mutex1.lock();  // 可能死锁！
    std::cout << "  [线程2] 获得 mutex1" << std::endl;

    mutex1.unlock();
    mutex2.unlock();
}

void demonstrateDeadlock() {
    printSeparator("死锁问题");

    std::cout << "死锁 (Deadlock):" << std::endl;
    std::cout << "• 两个线程互相等待对方持有的锁" << std::endl;
    std::cout << "• 程序永久阻塞" << std::endl;
    std::cout << "• 必须避免" << std::endl;

    std::cout << "\n--- 死锁场景 ---" << std::endl << std::endl;

    std::cout << "线程1: 持有 mutex1，等待 mutex2" << std::endl;
    std::cout << "线程2: 持有 mutex2，等待 mutex1" << std::endl;
    std::cout << "→ 死锁！" << std::endl;

    std::cout << "\n注意: 本演示不实际执行死锁代码" << std::endl;
    std::cout << "（会导致程序挂起）" << std::endl;

    // 不实际运行以避免挂起
    // std::thread t1(deadlockFunc1);
    // std::thread t2(deadlockFunc2);
    // t1.join();
    // t2.join();

    std::cout << "\n--- 避免死锁的方法 ---" << std::endl << std::endl;

    std::cout << "1. 按固定顺序获取锁" << std::endl;
    std::cout << "   总是先 mutex1，再 mutex2" << std::endl;

    std::cout << "\n2. 使用 std::lock 同时锁定" << std::endl;
    std::cout << "   std::lock(mutex1, mutex2);" << std::endl;

    std::cout << "\n3. 使用 try_lock 并释放已持有的锁" << std::endl;

    std::cout << "\n4. 使用超时锁 (timed_mutex)" << std::endl;
}

// ============ recursive_mutex ============

std::recursive_mutex rec_mtx;

void recursiveFunction(int depth) {
    rec_mtx.lock();
    std::cout << "  深度 " << depth << std::endl;

    if (depth > 0) {
        recursiveFunction(depth - 1);  // 递归调用，再次获取同一锁
    }

    rec_mtx.unlock();
}

void demonstrateRecursiveMutex() {
    printSeparator("recursive_mutex 递归互斥量");

    std::cout << "recursive_mutex 允许同一线程多次加锁" << std::endl << std::endl;

    std::cout << "std::recursive_mutex rec_mtx;" << std::endl;
    std::cout << std::endl;
    std::cout << "void recursive(int n) {" << std::endl;
    std::cout << "    rec_mtx.lock();" << std::endl;
    std::cout << "    if (n > 0)" << std::endl;
    std::cout << "        recursive(n - 1);  // 可以再次加锁" << std::endl;
    std::cout << "    rec_mtx.unlock();" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::thread t(recursiveFunction, 3);
    t.join();

    std::cout << "\n普通 mutex 不能递归加锁（会死锁）" << std::endl;
    std::cout << "recursive_mutex 记录加锁次数，解锁相同次数后释放" << std::endl;
}

// ============ timed_mutex ============

std::timed_mutex timed_mtx;

void tryLockFor(int id, int milliseconds) {
    std::cout << "  [线程 " << id << "] 尝试获取锁（超时 "
              << milliseconds << "ms）..." << std::endl;

    if (timed_mtx.try_lock_for(std::chrono::milliseconds(milliseconds))) {
        std::cout << "  [线程 " << id << "] 成功获取锁" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        timed_mtx.unlock();
    } else {
        std::cout << "  [线程 " << id << "] 超时，未获取锁" << std::endl;
    }
}

void demonstrateTimedMutex() {
    printSeparator("timed_mutex 超时互斥量");

    std::cout << "timed_mutex 支持超时的加锁操作" << std::endl << std::endl;

    std::cout << "std::timed_mutex timed_mtx;" << std::endl;
    std::cout << std::endl;
    std::cout << "// 尝试加锁，最多等待 100ms" << std::endl;
    std::cout << "if (timed_mtx.try_lock_for(chrono::milliseconds(100))) {" << std::endl;
    std::cout << "    // 成功" << std::endl;
    std::cout << "} else {" << std::endl;
    std::cout << "    // 超时" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    // 线程1持有锁较长时间
    std::thread t1([]() {
        timed_mtx.lock();
        std::cout << "  [线程1] 持有锁 200ms" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        timed_mtx.unlock();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // 线程2尝试获取，超时时间短
    std::thread t2(tryLockFor, 2, 50);

    // 线程3尝试获取，超时时间长
    std::thread t3(tryLockFor, 3, 300);

    t1.join();
    t2.join();
    t3.join();

    std::cout << "\ntimed_mutex 避免无限等待" << std::endl;
}

// ============ 共享数据保护示例 ============

class BankAccount {
public:
    explicit BankAccount(int balance) : balance_(balance) {}

    void deposit(int amount) {
        mutex_.lock();
        balance_ += amount;
        std::cout << "  存入 " << amount << "，余额: " << balance_ << std::endl;
        mutex_.unlock();
    }

    void withdraw(int amount) {
        mutex_.lock();
        if (balance_ >= amount) {
            balance_ -= amount;
            std::cout << "  取出 " << amount << "，余额: " << balance_ << std::endl;
        } else {
            std::cout << "  余额不足，无法取出 " << amount << std::endl;
        }
        mutex_.unlock();
    }

    int getBalance() {
        mutex_.lock();
        int balance = balance_;
        mutex_.unlock();
        return balance;
    }

private:
    int balance_;
    std::mutex mutex_;
};

void demonstrateBankAccount() {
    printSeparator("实际应用：银行账户");

    std::cout << "使用 mutex 保护银行账户操作" << std::endl << std::endl;

    BankAccount account(1000);
    std::cout << "初始余额: " << account.getBalance() << std::endl;

    std::cout << "\n--- 多线程操作 ---" << std::endl << std::endl;

    std::vector<std::thread> threads;

    // 3个存款线程
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([&account, i]() {
            account.deposit(100 + i * 50);
        });
    }

    // 2个取款线程
    for (int i = 0; i < 2; ++i) {
        threads.emplace_back([&account, i]() {
            account.withdraw(150 + i * 50);
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n最终余额: " << account.getBalance() << std::endl;
    std::cout << "\nmutex 确保账户操作的原子性" << std::endl;
}

// ============ 性能考虑 ============

void demonstratePerformance() {
    printSeparator("性能考虑");

    std::cout << "互斥量的性能影响:" << std::endl << std::endl;

    std::cout << "--- 锁的开销 ---" << std::endl << std::endl;

    std::cout << "• 加锁/解锁有系统调用开销" << std::endl;
    std::cout << "• 锁竞争会导致线程阻塞" << std::endl;
    std::cout << "• 上下文切换消耗时间" << std::endl;

    std::cout << "\n--- 优化策略 ---" << std::endl << std::endl;

    std::cout << "1. 减小临界区" << std::endl;
    std::cout << "   只保护必要的代码" << std::endl;

    std::cout << "\n2. 使用原子操作" << std::endl;
    std::cout << "   std::atomic 更高效" << std::endl;

    std::cout << "\n3. 读写锁" << std::endl;
    std::cout << "   shared_mutex (C++17)" << std::endl;

    std::cout << "\n4. 避免锁粒度过细" << std::endl;
    std::cout << "   频繁加锁解锁也有开销" << std::endl;

    std::cout << "\n5. 考虑无锁数据结构" << std::endl;
    std::cout << "   lock-free 算法" << std::endl;

    std::cout << "\n根据场景选择合适的同步机制" << std::endl;
}

// ============ 常见错误 ============

void demonstrateCommonMistakes() {
    printSeparator("常见错误");

    std::cout << "--- 错误 1: 忘记解锁 ---" << std::endl << std::endl;

    std::cout << "std::mutex mtx;" << std::endl;
    std::cout << "mtx.lock();" << std::endl;
    std::cout << "// 做一些事情" << std::endl;
    std::cout << "if (error) return;  // ❌ 忘记解锁！" << std::endl;
    std::cout << "mtx.unlock();" << std::endl;

    std::cout << "\n解决: 使用 lock_guard（下一节）" << std::endl;

    std::cout << "\n--- 错误 2: 重复解锁 ---" << std::endl << std::endl;

    std::cout << "mtx.lock();" << std::endl;
    std::cout << "// ..." << std::endl;
    std::cout << "mtx.unlock();" << std::endl;
    std::cout << "mtx.unlock();  // ❌ 重复解锁，未定义行为！" << std::endl;

    std::cout << "\n--- 错误 3: 跨线程解锁 ---" << std::endl << std::endl;

    std::cout << "// 线程1" << std::endl;
    std::cout << "mtx.lock();" << std::endl;
    std::cout << std::endl;
    std::cout << "// 线程2" << std::endl;
    std::cout << "mtx.unlock();  // ❌ 错误！只能在加锁的线程解锁" << std::endl;

    std::cout << "\n--- 错误 4: 在持有锁时调用外部函数 ---" << std::endl << std::endl;

    std::cout << "mtx.lock();" << std::endl;
    std::cout << "externalFunction();  // ⚠️  可能内部也加锁，导致死锁" << std::endl;
    std::cout << "mtx.unlock();" << std::endl;

    std::cout << "\n谨慎持有锁时调用不受控制的代码" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 使用 RAII 锁管理" << std::endl;
    std::cout << "   lock_guard, unique_lock" << std::endl;
    std::cout << "   避免忘记解锁" << std::endl;

    std::cout << "\n2. 最小化临界区" << std::endl;
    std::cout << "   只在必要时持有锁" << std::endl;

    std::cout << "\n3. 避免嵌套锁" << std::endl;
    std::cout << "   或使用固定顺序" << std::endl;

    std::cout << "\n4. 使用 try_lock 避免阻塞" << std::endl;
    std::cout << "   在适当场景下" << std::endl;

    std::cout << "\n5. 文档化锁的保护对象" << std::endl;
    std::cout << "   清楚每个锁保护什么" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. mutex 不可拷贝、不可移动" << std::endl;

    std::cout << "\n2. lock() 会阻塞" << std::endl;
    std::cout << "   确保能获取到锁" << std::endl;

    std::cout << "\n3. 必须配对使用 lock/unlock" << std::endl;
    std::cout << "   推荐使用 RAII" << std::endl;

    std::cout << "\n4. 注意异常安全" << std::endl;
    std::cout << "   异常可能跳过 unlock" << std::endl;

    std::cout << "\n5. 递归加锁用 recursive_mutex" << std::endl;
    std::cout << "   但尽量避免递归加锁" << std::endl;

    std::cout << "\n\n💡 互斥量类型选择:" << std::endl;
    std::cout << "  • std::mutex - 标准互斥量" << std::endl;
    std::cout << "  • std::recursive_mutex - 递归锁" << std::endl;
    std::cout << "  • std::timed_mutex - 超时锁" << std::endl;
    std::cout << "  • std::recursive_timed_mutex - 递归超时锁" << std::endl;

    std::cout << "\nmutex：线程同步的基础工具！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 线程支持库 - mutex 互斥量 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateRaceCondition();
    demonstrateMutexProtection();
    demonstrateTryLock();
    demonstrateDeadlock();
    demonstrateRecursiveMutex();
    demonstrateTimedMutex();
    demonstrateBankAccount();
    demonstratePerformance();
    demonstrateCommonMistakes();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. mutex 保护共享资源" << std::endl;
    std::cout << "2. lock/unlock 成对使用" << std::endl;
    std::cout << "3. try_lock 非阻塞尝试" << std::endl;
    std::cout << "4. 避免死锁（固定顺序）" << std::endl;
    std::cout << "5. recursive_mutex 支持递归" << std::endl;
    std::cout << "6. timed_mutex 支持超时" << std::endl;
    std::cout << "7. 最小化临界区提高性能" << std::endl;
    std::cout << "8. 使用 RAII 管理锁（下一节）" << std::endl;
    std::cout << "\nmutex：防止数据竞争的利器！" << std::endl;

    return 0;
}
