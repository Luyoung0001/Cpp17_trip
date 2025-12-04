/**
 * 示例: cpp11_atomic_4.cpp
 * 主题: 原子操作 - 无锁数据结构
 *
 * 知识点:
 * - 无锁编程基础
 * - 无锁栈 (Lock-free Stack)
 * - 无锁队列基础
 * - ABA 问题
 * - 内存回收问题
 * - CAS 循环模式
 * - 进度保证
 * - 性能考虑
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_atomic_4
 */

#include <iostream>
#include <atomic>
#include <thread>
#include <vector>
#include <string>
#include <chrono>
#include <sstream>
#include <mutex>
#include <memory>

std::mutex cout_mtx;
void safePrint(const std::string& msg) {
    std::lock_guard<std::mutex> lock(cout_mtx);
    std::cout << msg << std::endl;
}

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("无锁编程基础");

    std::cout << "无锁编程 (Lock-free Programming):" << std::endl;
    std::cout << "• 不使用互斥锁的并发编程" << std::endl;
    std::cout << "• 基于原子操作实现" << std::endl;
    std::cout << "• 避免死锁和优先级反转" << std::endl;
    std::cout << "• 高性能但复杂" << std::endl;

    std::cout << "\n--- 进度保证级别 ---" << std::endl << std::endl;

    std::cout << "1. Wait-free (无等待)" << std::endl;
    std::cout << "   每个线程保证有限步完成" << std::endl;
    std::cout << "   最强保证，最难实现" << std::endl;

    std::cout << "\n2. Lock-free (无锁)" << std::endl;
    std::cout << "   至少一个线程能取得进展" << std::endl;
    std::cout << "   常见的无锁数据结构" << std::endl;

    std::cout << "\n3. Obstruction-free (无阻塞)" << std::endl;
    std::cout << "   单线程保证能完成" << std::endl;
    std::cout << "   最弱保证" << std::endl;

    std::cout << "\n--- 核心技术 ---" << std::endl << std::endl;

    std::cout << "• CAS (Compare-And-Swap)" << std::endl;
    std::cout << "• 重试循环" << std::endl;
    std::cout << "• 内存顺序控制" << std::endl;
    std::cout << "• 内存回收策略" << std::endl;

    std::cout << "\n无锁编程需要深入理解硬件和内存模型" << std::endl;
}

// ============ 简单无锁栈 ============

template<typename T>
class LockFreeStack {
public:
    void push(T value) {
        Node* new_node = new Node{std::move(value)};
        new_node->next = head_.load(std::memory_order_relaxed);

        while (!head_.compare_exchange_weak(
            new_node->next,
            new_node,
            std::memory_order_release,
            std::memory_order_relaxed
        )) {
            // CAS 失败，new_node->next 已更新为当前 head
            // 继续尝试
        }
    }

    bool pop(T& result) {
        Node* old_head = head_.load(std::memory_order_relaxed);

        while (old_head) {
            if (head_.compare_exchange_weak(
                old_head,
                old_head->next,
                std::memory_order_acquire,
                std::memory_order_relaxed
            )) {
                result = std::move(old_head->data);
                delete old_head;  // 简化版，有内存问题
                return true;
            }
            // CAS 失败，old_head 已更新
        }
        return false;
    }

    bool empty() const {
        return head_.load(std::memory_order_relaxed) == nullptr;
    }

private:
    struct Node {
        T data;
        Node* next;
    };

    std::atomic<Node*> head_{nullptr};
};

void demonstrateLockFreeStack() {
    printSeparator("无锁栈实现");

    std::cout << "基于 CAS 的无锁栈" << std::endl << std::endl;

    std::cout << "struct Node {" << std::endl;
    std::cout << "    T data;" << std::endl;
    std::cout << "    Node* next;" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "atomic<Node*> head{nullptr};" << std::endl;

    std::cout << "\n--- push 操作 ---" << std::endl << std::endl;

    std::cout << "void push(T value) {" << std::endl;
    std::cout << "    Node* new_node = new Node{value};" << std::endl;
    std::cout << "    new_node->next = head.load();" << std::endl;
    std::cout << "    while (!head.compare_exchange_weak(" << std::endl;
    std::cout << "        new_node->next, new_node" << std::endl;
    std::cout << "    ));" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- pop 操作 ---" << std::endl << std::endl;

    std::cout << "bool pop(T& result) {" << std::endl;
    std::cout << "    Node* old_head = head.load();" << std::endl;
    std::cout << "    while (old_head) {" << std::endl;
    std::cout << "        if (head.compare_exchange_weak(" << std::endl;
    std::cout << "            old_head, old_head->next" << std::endl;
    std::cout << "        )) {" << std::endl;
    std::cout << "            result = old_head->data;" << std::endl;
    std::cout << "            delete old_head;" << std::endl;
    std::cout << "            return true;" << std::endl;
    std::cout << "        }" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "    return false;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    LockFreeStack<int> stack;

    std::vector<std::thread> threads;

    // 生产者
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([&stack, i]() {
            for (int j = 0; j < 5; ++j) {
                stack.push(i * 10 + j);
                std::stringstream ss;
                ss << "  [P" << i << "] push " << (i * 10 + j);
                safePrint(ss.str());
            }
        });
    }

    // 消费者
    for (int i = 0; i < 2; ++i) {
        threads.emplace_back([&stack, i]() {
            int value;
            int count = 0;
            while (count < 7) {
                if (stack.pop(value)) {
                    std::stringstream ss;
                    ss << "  [C" << i << "] pop " << value;
                    safePrint(ss.str());
                    ++count;
                }
                std::this_thread::yield();
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n无锁栈通过 CAS 保证线程安全" << std::endl;
}

// ============ ABA 问题 ============

void demonstrateABAProblem() {
    printSeparator("ABA 问题");

    std::cout << "无锁编程的经典问题" << std::endl << std::endl;

    std::cout << "--- 问题场景 ---" << std::endl << std::endl;

    std::cout << "初始: head → A → B → C" << std::endl;
    std::cout << std::endl;
    std::cout << "线程 1: 读取 head = A, next = B" << std::endl;
    std::cout << "        准备执行 CAS(head, A, B)" << std::endl;
    std::cout << std::endl;
    std::cout << "线程 2: pop A" << std::endl;
    std::cout << "        head → B → C" << std::endl;
    std::cout << std::endl;
    std::cout << "线程 2: pop B" << std::endl;
    std::cout << "        head → C" << std::endl;
    std::cout << std::endl;
    std::cout << "线程 2: push A (重用内存)" << std::endl;
    std::cout << "        head → A → C" << std::endl;
    std::cout << std::endl;
    std::cout << "线程 1: CAS(head, A, B) 成功!" << std::endl;
    std::cout << "        但 B 已被删除，出错！" << std::endl;

    std::cout << "\n--- 问题本质 ---" << std::endl << std::endl;

    std::cout << "• 值从 A 变成 B 再变回 A" << std::endl;
    std::cout << "• CAS 无法检测中间变化" << std::endl;
    std::cout << "• 内存重用导致错误" << std::endl;

    std::cout << "\n--- 解决方案 ---" << std::endl << std::endl;

    std::cout << "1. 版本号/计数器" << std::endl;
    std::cout << "   每次修改增加版本号" << std::endl;

    std::cout << "\n2. 延迟回收" << std::endl;
    std::cout << "   Hazard Pointer、RCU" << std::endl;

    std::cout << "\n3. 不重用内存" << std::endl;
    std::cout << "   使用 shared_ptr" << std::endl;

    std::cout << "\n4. Double-CAS" << std::endl;
    std::cout << "   同时比较指针和计数" << std::endl;

    std::cout << "\nABA 问题是无锁编程必须处理的问题" << std::endl;
}

// ============ 带版本号的指针 ============

template<typename T>
struct VersionedPtr {
    T* ptr;
    unsigned int version;

    bool operator==(const VersionedPtr& other) const {
        return ptr == other.ptr && version == other.version;
    }
};

template<typename T>
class VersionedLockFreeStack {
public:
    void push(T value) {
        Node* new_node = new Node{std::move(value)};

        VersionedPtr<Node> old_head = head_.load(std::memory_order_relaxed);
        VersionedPtr<Node> new_head;
        new_head.ptr = new_node;

        do {
            new_node->next = old_head.ptr;
            new_head.version = old_head.version + 1;
        } while (!head_.compare_exchange_weak(
            old_head,
            new_head,
            std::memory_order_release,
            std::memory_order_relaxed
        ));
    }

    bool pop(T& result) {
        VersionedPtr<Node> old_head = head_.load(std::memory_order_relaxed);
        VersionedPtr<Node> new_head;

        while (old_head.ptr) {
            new_head.ptr = old_head.ptr->next;
            new_head.version = old_head.version + 1;

            if (head_.compare_exchange_weak(
                old_head,
                new_head,
                std::memory_order_acquire,
                std::memory_order_relaxed
            )) {
                result = std::move(old_head.ptr->data);
                // 注意：实际应用中需要安全回收
                delete old_head.ptr;
                return true;
            }
        }
        return false;
    }

private:
    struct Node {
        T data;
        Node* next;
    };

    std::atomic<VersionedPtr<Node>> head_{{nullptr, 0}};
};

void demonstrateVersionedPointer() {
    printSeparator("带版本号的指针");

    std::cout << "解决 ABA 问题的方案之一" << std::endl << std::endl;

    std::cout << "struct VersionedPtr {" << std::endl;
    std::cout << "    T* ptr;" << std::endl;
    std::cout << "    unsigned int version;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n每次修改增加版本号:" << std::endl;
    std::cout << "即使指针值相同，版本号也不同" << std::endl;
    std::cout << "CAS 会检测到变化" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    VersionedLockFreeStack<int> stack;

    std::vector<std::thread> threads;

    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([&stack, i]() {
            for (int j = 0; j < 3; ++j) {
                stack.push(i * 10 + j);
            }

            int value;
            for (int j = 0; j < 3; ++j) {
                if (stack.pop(value)) {
                    std::stringstream ss;
                    ss << "  [线程 " << i << "] pop " << value;
                    safePrint(ss.str());
                }
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n版本号避免 ABA 问题" << std::endl;
}

// ============ 无锁计数器 ============

class LockFreeCounter {
public:
    void increment() {
        count_.fetch_add(1, std::memory_order_relaxed);
    }

    void decrement() {
        count_.fetch_sub(1, std::memory_order_relaxed);
    }

    int get() const {
        return count_.load(std::memory_order_relaxed);
    }

    // 条件更新示例
    bool compareAndAdd(int expected, int add_value) {
        int current = count_.load(std::memory_order_relaxed);

        while (current == expected) {
            if (count_.compare_exchange_weak(
                current,
                current + add_value,
                std::memory_order_relaxed,
                std::memory_order_relaxed
            )) {
                return true;
            }
        }
        return false;
    }

private:
    std::atomic<int> count_{0};
};

void demonstrateLockFreeCounter() {
    printSeparator("无锁计数器");

    std::cout << "最简单的无锁数据结构" << std::endl << std::endl;

    LockFreeCounter counter;

    std::vector<std::thread> threads;

    // 增加线程
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&counter]() {
            for (int j = 0; j < 10000; ++j) {
                counter.increment();
            }
        });
    }

    // 减少线程
    for (int i = 0; i < 2; ++i) {
        threads.emplace_back([&counter]() {
            for (int j = 0; j < 10000; ++j) {
                counter.decrement();
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "4 个线程 +10000，2 个线程 -10000" << std::endl;
    std::cout << "期望: 20000" << std::endl;
    std::cout << "结果: " << counter.get() << std::endl;

    std::cout << "\n原子计数器是无锁编程的基础" << std::endl;
}

// ============ CAS 循环模式 ============

void demonstrateCASPattern() {
    printSeparator("CAS 循环模式");

    std::cout << "无锁编程的核心模式" << std::endl << std::endl;

    std::cout << "--- 基本模式 ---" << std::endl << std::endl;

    std::cout << "T expected = atomic.load();" << std::endl;
    std::cout << "T desired;" << std::endl;
    std::cout << "do {" << std::endl;
    std::cout << "    desired = compute_new_value(expected);" << std::endl;
    std::cout << "} while (!atomic.compare_exchange_weak(" << std::endl;
    std::cout << "    expected, desired" << std::endl;
    std::cout << "));" << std::endl;

    std::cout << "\n--- 关键点 ---" << std::endl << std::endl;

    std::cout << "1. 读取当前值" << std::endl;
    std::cout << "2. 计算新值" << std::endl;
    std::cout << "3. CAS 尝试更新" << std::endl;
    std::cout << "4. 失败则重试（expected 已更新）" << std::endl;

    std::cout << "\n--- 示例：原子最大值 ---" << std::endl << std::endl;

    std::atomic<int> max_value{0};

    auto update_max = [&max_value](int new_value) {
        int current = max_value.load(std::memory_order_relaxed);
        while (new_value > current) {
            if (max_value.compare_exchange_weak(
                current, new_value,
                std::memory_order_relaxed,
                std::memory_order_relaxed
            )) {
                return;
            }
            // current 已更新为新的当前值
        }
    };

    std::vector<std::thread> threads;
    for (int i = 0; i < 10; ++i) {
        threads.emplace_back([update_max, i]() {
            update_max(i * 10 + 5);
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "10 个线程更新不同值" << std::endl;
    std::cout << "最大值: " << max_value.load() << std::endl;

    std::cout << "\nCAS 循环是无锁算法的基本构建块" << std::endl;
}

// ============ 内存回收问题 ============

void demonstrateMemoryReclaim() {
    printSeparator("内存回收问题");

    std::cout << "无锁数据结构的难题" << std::endl << std::endl;

    std::cout << "--- 问题 ---" << std::endl << std::endl;

    std::cout << "线程 A: 读取节点指针 p" << std::endl;
    std::cout << "线程 B: 删除节点 p，释放内存" << std::endl;
    std::cout << "线程 A: 访问 p->data  // 悬垂指针！" << std::endl;

    std::cout << "\n--- 解决方案 ---" << std::endl << std::endl;

    std::cout << "1. 引用计数" << std::endl;
    std::cout << "   使用 shared_ptr" << std::endl;
    std::cout << "   简单但有开销" << std::endl;

    std::cout << "\n2. Hazard Pointer" << std::endl;
    std::cout << "   线程声明正在访问的指针" << std::endl;
    std::cout << "   延迟回收被声明的指针" << std::endl;

    std::cout << "\n3. RCU (Read-Copy-Update)" << std::endl;
    std::cout << "   Linux 内核使用" << std::endl;
    std::cout << "   读者无开销" << std::endl;

    std::cout << "\n4. Epoch-based reclamation" << std::endl;
    std::cout << "   按时代划分" << std::endl;
    std::cout << "   批量回收" << std::endl;

    std::cout << "\n--- 简化示例：引用计数 ---" << std::endl << std::endl;

    std::cout << "使用 shared_ptr:" << std::endl;
    std::cout << "std::atomic<std::shared_ptr<Node>> head;" << std::endl;
    std::cout << std::endl;
    std::cout << "// C++20 支持 atomic<shared_ptr>" << std::endl;
    std::cout << "// C++11 需要用 atomic_load/store 等函数" << std::endl;

    std::cout << "\n内存回收是无锁编程最难的部分" << std::endl;
}

// ============ 无锁 vs 有锁性能 ============

void demonstratePerformance() {
    printSeparator("性能对比");

    std::cout << "无锁 vs 有锁数据结构" << std::endl << std::endl;

    const int iterations = 100000;
    const int thread_count = 4;

    // 无锁栈
    LockFreeStack<int> lock_free_stack;
    auto lf_start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> lf_threads;
    for (int i = 0; i < thread_count; ++i) {
        lf_threads.emplace_back([&lock_free_stack, iterations]() {
            for (int j = 0; j < iterations; ++j) {
                lock_free_stack.push(j);
                int value;
                lock_free_stack.pop(value);
            }
        });
    }

    for (auto& t : lf_threads) {
        t.join();
    }

    auto lf_end = std::chrono::high_resolution_clock::now();
    auto lf_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        lf_end - lf_start);

    // 有锁栈
    std::vector<int> locked_stack;
    std::mutex stack_mutex;
    auto locked_start = std::chrono::high_resolution_clock::now();

    std::vector<std::thread> locked_threads;
    for (int i = 0; i < thread_count; ++i) {
        locked_threads.emplace_back([&locked_stack, &stack_mutex, iterations]() {
            for (int j = 0; j < iterations; ++j) {
                {
                    std::lock_guard<std::mutex> lock(stack_mutex);
                    locked_stack.push_back(j);
                }
                {
                    std::lock_guard<std::mutex> lock(stack_mutex);
                    if (!locked_stack.empty()) {
                        locked_stack.pop_back();
                    }
                }
            }
        });
    }

    for (auto& t : locked_threads) {
        t.join();
    }

    auto locked_end = std::chrono::high_resolution_clock::now();
    auto locked_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        locked_end - locked_start);

    std::cout << "无锁栈: " << lf_duration.count() << " ms" << std::endl;
    std::cout << "有锁栈: " << locked_duration.count() << " ms" << std::endl;

    std::cout << "\n性能取决于:" << std::endl;
    std::cout << "• 竞争程度" << std::endl;
    std::cout << "• 操作复杂度" << std::endl;
    std::cout << "• 硬件支持" << std::endl;
    std::cout << "• 实现质量" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 优先使用标准库" << std::endl;
    std::cout << "   如 atomic, 已验证的实现" << std::endl;

    std::cout << "\n2. 简单场景用 mutex" << std::endl;
    std::cout << "   无锁代码复杂易错" << std::endl;

    std::cout << "\n3. 使用成熟的无锁库" << std::endl;
    std::cout << "   folly, moodycamel, boost" << std::endl;

    std::cout << "\n4. 充分测试" << std::endl;
    std::cout << "   多核、高并发、长时间" << std::endl;

    std::cout << "\n5. 注意内存顺序" << std::endl;
    std::cout << "   acquire-release 配对" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. ABA 问题" << std::endl;
    std::cout << "   使用版本号或安全回收" << std::endl;

    std::cout << "\n2. 内存回收" << std::endl;
    std::cout << "   无锁数据结构最难的部分" << std::endl;

    std::cout << "\n3. 调试困难" << std::endl;
    std::cout << "   竞态条件难以重现" << std::endl;

    std::cout << "\n4. 不一定更快" << std::endl;
    std::cout << "   CAS 失败重试也有开销" << std::endl;

    std::cout << "\n\n💡 适用场景:" << std::endl;
    std::cout << "  • 高性能要求" << std::endl;
    std::cout << "  • 避免死锁需求" << std::endl;
    std::cout << "  • 实时系统" << std::endl;
    std::cout << "  • 内核/驱动开发" << std::endl;

    std::cout << "\n\n⚠️  不适合场景:" << std::endl;
    std::cout << "  • 复杂的数据结构" << std::endl;
    std::cout << "  • 低并发场景" << std::endl;
    std::cout << "  • 需要事务语义" << std::endl;

    std::cout << "\n无锁编程：慎用，用好！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 无锁数据结构 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateLockFreeStack();
    demonstrateABAProblem();
    demonstrateVersionedPointer();
    demonstrateLockFreeCounter();
    demonstrateCASPattern();
    demonstrateMemoryReclaim();
    demonstratePerformance();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 无锁编程基于原子操作" << std::endl;
    std::cout << "2. CAS 循环是核心模式" << std::endl;
    std::cout << "3. ABA 问题需要处理" << std::endl;
    std::cout << "4. 内存回收是难点" << std::endl;
    std::cout << "5. 版本号解决 ABA" << std::endl;
    std::cout << "6. 不一定比有锁快" << std::endl;
    std::cout << "7. 优先使用成熟库" << std::endl;
    std::cout << "8. 充分测试很重要" << std::endl;
    std::cout << "\n无锁编程：高级并发技术！" << std::endl;

    return 0;
}
