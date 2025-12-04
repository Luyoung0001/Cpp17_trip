/**
 * 示例: cpp11_thread_4.cpp
 * 主题: 线程支持库 - condition_variable 条件变量
 *
 * 知识点:
 * - std::condition_variable 基本用法
 * - wait() 等待条件
 * - notify_one() 和 notify_all()
 * - wait_for() 超时等待
 * - wait_until() 等待到指定时间
 * - 生产者-消费者模型
 * - 虚假唤醒问题
 * - 条件变量与互斥量配合
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_thread_4
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <vector>
#include <string>
#include <chrono>
#include <sstream>

std::mutex cout_mtx;
void safePrint(const std::string& msg) {
    std::lock_guard<std::mutex> lock(cout_mtx);
    std::cout << msg << std::endl;
}

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("条件变量基础概念");

    std::cout << "条件变量 (Condition Variable):" << std::endl;
    std::cout << "• 线程间的同步机制" << std::endl;
    std::cout << "• 允许线程等待特定条件" << std::endl;
    std::cout << "• 必须与 mutex 配合使用" << std::endl;
    std::cout << "• <condition_variable> 头文件" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "#include <condition_variable>" << std::endl;
    std::cout << std::endl;
    std::cout << "std::mutex mtx;" << std::endl;
    std::cout << "std::condition_variable cv;" << std::endl;
    std::cout << std::endl;
    std::cout << "// 等待线程" << std::endl;
    std::cout << "std::unique_lock<std::mutex> lock(mtx);" << std::endl;
    std::cout << "cv.wait(lock, []{ return ready; });" << std::endl;
    std::cout << std::endl;
    std::cout << "// 通知线程" << std::endl;
    std::cout << "cv.notify_one();  // 唤醒一个" << std::endl;
    std::cout << "cv.notify_all();  // 唤醒所有" << std::endl;

    std::cout << "\n条件变量避免忙等待，提高效率" << std::endl;
}

// ============ 基本 wait 和 notify ============

std::mutex basic_mtx;
std::condition_variable basic_cv;
bool ready = false;

void waitForSignal() {
    std::unique_lock<std::mutex> lock(basic_mtx);
    safePrint("  [等待线程] 开始等待信号...");

    basic_cv.wait(lock, []{ return ready; });

    safePrint("  [等待线程] 收到信号，继续执行");
}

void sendSignal() {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    {
        std::lock_guard<std::mutex> lock(basic_mtx);
        ready = true;
        safePrint("  [通知线程] 设置 ready = true");
    }

    basic_cv.notify_one();
    safePrint("  [通知线程] 发送 notify_one()");
}

void demonstrateBasicWaitNotify() {
    printSeparator("基本 wait 和 notify");

    std::cout << "wait() 等待条件满足" << std::endl;
    std::cout << "notify_one() 唤醒一个等待线程" << std::endl << std::endl;

    std::cout << "std::unique_lock<std::mutex> lock(mtx);" << std::endl;
    std::cout << "cv.wait(lock, []{ return ready; });" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    ready = false;
    std::thread t1(waitForSignal);
    std::thread t2(sendSignal);

    t1.join();
    t2.join();

    std::cout << "\nwait() 会自动释放锁并等待，被唤醒后重新获取锁" << std::endl;
}

// ============ notify_one vs notify_all ============

std::mutex notify_mtx;
std::condition_variable notify_cv;
bool notified = false;

void waitForNotification(int id) {
    std::unique_lock<std::mutex> lock(notify_mtx);

    std::stringstream ss;
    ss << "  [线程 " << id << "] 开始等待";
    safePrint(ss.str());

    notify_cv.wait(lock, []{ return notified; });

    ss.str("");
    ss << "  [线程 " << id << "] 被唤醒";
    safePrint(ss.str());
}

void demonstrateNotifyOneVsAll() {
    printSeparator("notify_one vs notify_all");

    std::cout << "notify_one() 唤醒一个等待线程" << std::endl;
    std::cout << "notify_all() 唤醒所有等待线程" << std::endl << std::endl;

    std::cout << "--- 测试 notify_one() ---" << std::endl << std::endl;

    notified = false;
    std::vector<std::thread> threads1;
    for (int i = 1; i <= 3; ++i) {
        threads1.emplace_back(waitForNotification, i);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    {
        std::lock_guard<std::mutex> lock(notify_mtx);
        notified = true;
    }
    notify_cv.notify_one();
    safePrint("发送 notify_one()，只有一个线程被唤醒");

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    notify_cv.notify_all();
    safePrint("发送 notify_all()，唤醒剩余线程");

    for (auto& t : threads1) {
        t.join();
    }

    std::cout << "\nnotify_one 只唤醒一个，notify_all 唤醒所有" << std::endl;
}

// ============ 虚假唤醒 ============

std::mutex spurious_mtx;
std::condition_variable spurious_cv;
bool spurious_ready = false;

void demonstrateSpuriousWakeup() {
    printSeparator("虚假唤醒问题");

    std::cout << "虚假唤醒 (Spurious Wakeup):" << std::endl;
    std::cout << "• wait() 可能在没有 notify 时唤醒" << std::endl;
    std::cout << "• 必须使用循环或谓词检查条件" << std::endl;
    std::cout << "• 这是操作系统的正常行为" << std::endl;

    std::cout << "\n--- 错误的做法 ---" << std::endl << std::endl;

    std::cout << "std::unique_lock<std::mutex> lock(mtx);" << std::endl;
    std::cout << "cv.wait(lock);  // ❌ 不检查条件！" << std::endl;
    std::cout << "// 可能虚假唤醒" << std::endl;

    std::cout << "\n--- 正确做法 1: 手动循环 ---" << std::endl << std::endl;

    std::cout << "std::unique_lock<std::mutex> lock(mtx);" << std::endl;
    std::cout << "while (!ready) {  // ✅ 循环检查" << std::endl;
    std::cout << "    cv.wait(lock);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 正确做法 2: 使用谓词 (推荐) ---" << std::endl << std::endl;

    std::cout << "std::unique_lock<std::mutex> lock(mtx);" << std::endl;
    std::cout << "cv.wait(lock, []{ return ready; });  // ✅ 自动循环" << std::endl;

    std::cout << "\n等价于:" << std::endl;
    std::cout << "while (!ready) cv.wait(lock);" << std::endl;

    std::cout << "\n总是使用谓词形式的 wait()" << std::endl;
}

// ============ wait_for 超时等待 ============

std::mutex timeout_mtx;
std::condition_variable timeout_cv;
bool timeout_ready = false;

void waitWithTimeout(int timeout_ms, bool will_notify) {
    std::unique_lock<std::mutex> lock(timeout_mtx);

    std::stringstream ss;
    ss << "  [等待线程] 等待 " << timeout_ms << "ms";
    safePrint(ss.str());

    auto result = timeout_cv.wait_for(
        lock,
        std::chrono::milliseconds(timeout_ms),
        []{ return timeout_ready; }
    );

    if (result) {
        safePrint("  [等待线程] 条件满足，正常返回");
    } else {
        safePrint("  [等待线程] 超时返回");
    }
}

void demonstrateWaitFor() {
    printSeparator("wait_for 超时等待");

    std::cout << "wait_for() 等待指定时长" << std::endl << std::endl;

    std::cout << "auto result = cv.wait_for(" << std::endl;
    std::cout << "    lock," << std::endl;
    std::cout << "    std::chrono::milliseconds(100)," << std::endl;
    std::cout << "    []{ return ready; }" << std::endl;
    std::cout << ");" << std::endl;
    std::cout << "// result 为 true 表示条件满足" << std::endl;
    std::cout << "// result 为 false 表示超时" << std::endl;

    std::cout << "\n--- 测试 1: 超时 ---" << std::endl << std::endl;

    timeout_ready = false;
    std::thread t1(waitWithTimeout, 50, false);
    t1.join();

    std::cout << "\n--- 测试 2: 条件满足 ---" << std::endl << std::endl;

    timeout_ready = false;
    std::thread t2(waitWithTimeout, 200, true);

    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    {
        std::lock_guard<std::mutex> lock(timeout_mtx);
        timeout_ready = true;
    }
    timeout_cv.notify_one();

    t2.join();

    std::cout << "\nwait_for 避免无限等待" << std::endl;
}

// ============ wait_until 等待到指定时间 ============

void demonstrateWaitUntil() {
    printSeparator("wait_until 等待到指定时间");

    std::cout << "wait_until() 等待到未来某个时间点" << std::endl << std::endl;

    std::cout << "auto deadline = chrono::steady_clock::now() +" << std::endl;
    std::cout << "                chrono::milliseconds(100);" << std::endl;
    std::cout << std::endl;
    std::cout << "auto result = cv.wait_until(" << std::endl;
    std::cout << "    lock," << std::endl;
    std::cout << "    deadline," << std::endl;
    std::cout << "    []{ return ready; }" << std::endl;
    std::cout << ");" << std::endl;

    std::cout << "\n--- 示例 ---" << std::endl << std::endl;

    std::mutex mtx;
    std::condition_variable cv;
    bool ready = false;

    std::thread t([&]() {
        std::unique_lock<std::mutex> lock(mtx);
        auto deadline = std::chrono::steady_clock::now() +
                       std::chrono::milliseconds(100);

        safePrint("  [线程] 等待到 100ms 后");
        auto result = cv.wait_until(lock, deadline, [&]{ return ready; });

        if (result) {
            safePrint("  [线程] 条件满足");
        } else {
            safePrint("  [线程] 到达截止时间");
        }
    });

    t.join();

    std::cout << "\nwait_until 适合需要在特定时间前完成的场景" << std::endl;
}

// ============ 生产者-消费者模型 ============

template<typename T>
class ThreadSafeQueue {
public:
    void push(T value) {
        std::lock_guard<std::mutex> lock(mutex_);
        queue_.push(std::move(value));

        std::stringstream ss;
        ss << "  [生产] 入队: " << value << " (队列大小: " << queue_.size() << ")";
        safePrint(ss.str());

        cv_.notify_one();
    }

    T pop() {
        std::unique_lock<std::mutex> lock(mutex_);
        cv_.wait(lock, [this]{ return !queue_.empty(); });

        T value = std::move(queue_.front());
        queue_.pop();

        std::stringstream ss;
        ss << "  [消费] 出队: " << value << " (队列大小: " << queue_.size() << ")";
        safePrint(ss.str());

        return value;
    }

    bool try_pop(T& value, int timeout_ms) {
        std::unique_lock<std::mutex> lock(mutex_);
        if (!cv_.wait_for(
            lock,
            std::chrono::milliseconds(timeout_ms),
            [this]{ return !queue_.empty(); }
        )) {
            return false;
        }

        value = std::move(queue_.front());
        queue_.pop();
        return true;
    }

private:
    std::mutex mutex_;
    std::condition_variable cv_;
    std::queue<T> queue_;
};

void demonstrateProducerConsumer() {
    printSeparator("生产者-消费者模型");

    std::cout << "使用条件变量实现线程安全队列" << std::endl << std::endl;

    std::cout << "class ThreadSafeQueue {" << std::endl;
    std::cout << "    void push(T value) {" << std::endl;
    std::cout << "        lock_guard lock(mtx);" << std::endl;
    std::cout << "        queue.push(value);" << std::endl;
    std::cout << "        cv.notify_one();" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << std::endl;
    std::cout << "    T pop() {" << std::endl;
    std::cout << "        unique_lock lock(mtx);" << std::endl;
    std::cout << "        cv.wait(lock, [this]{ return !queue.empty(); });" << std::endl;
    std::cout << "        return queue.pop();" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    ThreadSafeQueue<int> queue;

    // 生产者线程
    std::thread producer([&queue]() {
        for (int i = 1; i <= 5; ++i) {
            queue.push(i * 10);
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    });

    // 消费者线程
    std::thread consumer([&queue]() {
        for (int i = 0; i < 5; ++i) {
            int value = queue.pop();
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
        }
    });

    producer.join();
    consumer.join();

    std::cout << "\n条件变量完美解决生产者-消费者同步问题" << std::endl;
}

// ============ 多生产者多消费者 ============

void demonstrateMultiProducerConsumer() {
    printSeparator("多生产者多消费者");

    std::cout << "notify_all() 支持多个消费者" << std::endl << std::endl;

    ThreadSafeQueue<int> queue;

    std::cout << "--- 2 个生产者，3 个消费者 ---" << std::endl << std::endl;

    std::vector<std::thread> threads;

    // 2 个生产者
    for (int p = 1; p <= 2; ++p) {
        threads.emplace_back([&queue, p]() {
            for (int i = 1; i <= 3; ++i) {
                queue.push(p * 100 + i);
                std::this_thread::sleep_for(std::chrono::milliseconds(30));
            }
        });
    }

    // 3 个消费者
    for (int c = 1; c <= 3; ++c) {
        threads.emplace_back([&queue, c]() {
            for (int i = 0; i < 2; ++i) {
                int value = queue.pop();
                std::this_thread::sleep_for(std::chrono::milliseconds(40));
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n条件变量自动协调多个生产者和消费者" << std::endl;
}

// ============ 任务完成通知 ============

class TaskManager {
public:
    void startTask() {
        std::lock_guard<std::mutex> lock(mtx_);
        completed_ = false;
    }

    void completeTask() {
        std::lock_guard<std::mutex> lock(mtx_);
        completed_ = true;
        safePrint("  [工作线程] 任务完成");
        cv_.notify_one();
    }

    void waitForCompletion() {
        std::unique_lock<std::mutex> lock(mtx_);
        safePrint("  [主线程] 等待任务完成...");
        cv_.wait(lock, [this]{ return completed_; });
        safePrint("  [主线程] 任务已完成");
    }

private:
    std::mutex mtx_;
    std::condition_variable cv_;
    bool completed_ = false;
};

void demonstrateTaskCompletion() {
    printSeparator("任务完成通知");

    std::cout << "使用条件变量等待任务完成" << std::endl << std::endl;

    TaskManager manager;
    manager.startTask();

    std::thread worker([&manager]() {
        safePrint("  [工作线程] 开始工作...");
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
        manager.completeTask();
    });

    manager.waitForCompletion();
    worker.join();

    std::cout << "\n条件变量避免轮询检查任务状态" << std::endl;
}

// ============ 线程同步点 ============

class Barrier {
public:
    explicit Barrier(std::size_t count) : threshold_(count), count_(count) {}

    void wait() {
        std::unique_lock<std::mutex> lock(mtx_);

        std::stringstream ss;
        ss << "  [线程 " << std::this_thread::get_id() << "] 到达屏障";
        safePrint(ss.str());

        if (--count_ == 0) {
            count_ = threshold_;
            safePrint("  [屏障] 所有线程到达，释放！");
            cv_.notify_all();
        } else {
            cv_.wait(lock, [this]{ return count_ == threshold_; });
        }
    }

private:
    std::mutex mtx_;
    std::condition_variable cv_;
    std::size_t threshold_;
    std::size_t count_;
};

void demonstrateBarrier() {
    printSeparator("线程同步点 (Barrier)");

    std::cout << "所有线程到达同步点后一起继续" << std::endl << std::endl;

    const int num_threads = 3;
    Barrier barrier(num_threads);

    std::vector<std::thread> threads;
    for (int i = 0; i < num_threads; ++i) {
        threads.emplace_back([&barrier, i]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(i * 50));
            barrier.wait();

            std::stringstream ss;
            ss << "  [线程 " << i << "] 通过屏障，继续执行";
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\nBarrier 确保所有线程同步执行" << std::endl;
}

// ============ 条件变量与互斥量的关系 ============

void demonstrateMutexRelationship() {
    printSeparator("条件变量与互斥量的关系");

    std::cout << "条件变量必须与 unique_lock<mutex> 配合使用" << std::endl << std::endl;

    std::cout << "--- 为什么需要 mutex? ---" << std::endl << std::endl;

    std::cout << "1. 保护共享状态" << std::endl;
    std::cout << "   ready 等条件变量需要互斥访问" << std::endl;

    std::cout << "\n2. wait() 的原子操作" << std::endl;
    std::cout << "   必须原子地：检查条件 → 释放锁 → 等待" << std::endl;

    std::cout << "\n3. 唤醒后重新获取锁" << std::endl;
    std::cout << "   wait() 返回时自动获取锁" << std::endl;

    std::cout << "\n--- 为什么用 unique_lock? ---" << std::endl << std::endl;

    std::cout << "1. wait() 需要能够解锁" << std::endl;
    std::cout << "   lock_guard 不支持手动解锁" << std::endl;

    std::cout << "\n2. wait() 需要重新加锁" << std::endl;
    std::cout << "   unique_lock 支持 lock/unlock" << std::endl;

    std::cout << "\n--- 典型模式 ---" << std::endl << std::endl;

    std::cout << "// 等待方" << std::endl;
    std::cout << "{" << std::endl;
    std::cout << "    std::unique_lock<std::mutex> lock(mtx);" << std::endl;
    std::cout << "    cv.wait(lock, []{ return ready; });" << std::endl;
    std::cout << "    // 这里持有锁，ready 为 true" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n// 通知方" << std::endl;
    std::cout << "{" << std::endl;
    std::cout << "    std::lock_guard<std::mutex> lock(mtx);" << std::endl;
    std::cout << "    ready = true;" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << "cv.notify_one();  // 可以在锁外通知" << std::endl;

    std::cout << "\nmutex 保护状态，condition_variable 协调时序" << std::endl;
}

// ============ 常见错误 ============

void demonstrateCommonMistakes() {
    printSeparator("常见错误");

    std::cout << "--- 错误 1: 不使用谓词 ---" << std::endl << std::endl;

    std::cout << "std::unique_lock<std::mutex> lock(mtx);" << std::endl;
    std::cout << "cv.wait(lock);  // ❌ 可能虚假唤醒！" << std::endl;

    std::cout << "\n应该:" << std::endl;
    std::cout << "cv.wait(lock, []{ return ready; });  // ✅" << std::endl;

    std::cout << "\n--- 错误 2: 使用 lock_guard ---" << std::endl << std::endl;

    std::cout << "std::lock_guard<std::mutex> lock(mtx);" << std::endl;
    std::cout << "cv.wait(lock, []{ return ready; });  // ❌ 编译错误！" << std::endl;

    std::cout << "\n应该:" << std::endl;
    std::cout << "std::unique_lock<std::mutex> lock(mtx);  // ✅" << std::endl;

    std::cout << "\n--- 错误 3: 通知前不改变状态 ---" << std::endl << std::endl;

    std::cout << "cv.notify_one();  // ❌ ready 还是 false！" << std::endl;
    std::cout << "ready = true;" << std::endl;

    std::cout << "\n应该:" << std::endl;
    std::cout << "ready = true;" << std::endl;
    std::cout << "cv.notify_one();  // ✅" << std::endl;

    std::cout << "\n--- 错误 4: 不持有锁时修改状态 ---" << std::endl << std::endl;

    std::cout << "ready = true;  // ❌ 数据竞争！" << std::endl;
    std::cout << "cv.notify_one();" << std::endl;

    std::cout << "\n应该:" << std::endl;
    std::cout << "{" << std::endl;
    std::cout << "    std::lock_guard<std::mutex> lock(mtx);" << std::endl;
    std::cout << "    ready = true;  // ✅" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << "cv.notify_one();" << std::endl;

    std::cout << "\n小心使用条件变量，避免常见陷阱" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 总是使用谓词形式的 wait()" << std::endl;
    std::cout << "   cv.wait(lock, []{ return ready; });" << std::endl;

    std::cout << "\n2. 使用 unique_lock" << std::endl;
    std::cout << "   condition_variable 要求 unique_lock" << std::endl;

    std::cout << "\n3. 修改状态时持有锁" << std::endl;
    std::cout << "   { lock_guard lock(mtx); ready = true; }" << std::endl;

    std::cout << "\n4. 可以在锁外通知" << std::endl;
    std::cout << "   但通知前必须先改变状态" << std::endl;

    std::cout << "\n5. 优先使用 notify_one()" << std::endl;
    std::cout << "   除非需要唤醒所有线程" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 虚假唤醒是正常的" << std::endl;
    std::cout << "   必须用谓词检查条件" << std::endl;

    std::cout << "\n2. wait() 会释放锁" << std::endl;
    std::cout << "   其他线程可以获取锁" << std::endl;

    std::cout << "\n3. 通知可能丢失" << std::endl;
    std::cout << "   如果没有线程在等待" << std::endl;

    std::cout << "\n4. 避免在持有多个锁时 wait" << std::endl;
    std::cout << "   可能导致死锁" << std::endl;

    std::cout << "\n5. 考虑使用超时版本" << std::endl;
    std::cout << "   wait_for, wait_until" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 生产者-消费者队列" << std::endl;
    std::cout << "  • 任务完成通知" << std::endl;
    std::cout << "  • 线程池任务分发" << std::endl;
    std::cout << "  • 事件驱动模型" << std::endl;

    std::cout << "\ncondition_variable：线程间高效通信！" << std::endl;
}

int main() {
    std::cout << "=== C++11: condition_variable 条件变量 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicWaitNotify();
    demonstrateNotifyOneVsAll();
    demonstrateSpuriousWakeup();
    demonstrateWaitFor();
    demonstrateWaitUntil();
    demonstrateProducerConsumer();
    demonstrateMultiProducerConsumer();
    demonstrateTaskCompletion();
    demonstrateBarrier();
    demonstrateMutexRelationship();
    demonstrateCommonMistakes();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. condition_variable 线程间同步" << std::endl;
    std::cout << "2. wait() 等待条件，notify 唤醒" << std::endl;
    std::cout << "3. 必须使用谓词防止虚假唤醒" << std::endl;
    std::cout << "4. 必须与 unique_lock<mutex> 配合" << std::endl;
    std::cout << "5. notify_one() 唤醒一个" << std::endl;
    std::cout << "6. notify_all() 唤醒所有" << std::endl;
    std::cout << "7. wait_for/wait_until 支持超时" << std::endl;
    std::cout << "8. 生产者-消费者经典应用" << std::endl;
    std::cout << "\ncondition_variable：高效的线程同步机制！" << std::endl;

    return 0;
}
