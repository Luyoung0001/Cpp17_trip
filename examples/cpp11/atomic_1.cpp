/**
 * 示例: cpp11_atomic_1.cpp
 * 主题: 原子操作 - 原子类型基础
 *
 * 知识点:
 * - std::atomic 基本用法
 * - 原子操作的必要性
 * - 常用原子类型
 * - load() 和 store()
 * - exchange()
 * - compare_exchange
 * - fetch_add, fetch_sub 等
 * - 原子 vs 互斥量
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_atomic_1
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
    printSeparator("原子操作基础概念");

    std::cout << "原子操作 (Atomic Operations):" << std::endl;
    std::cout << "• 不可分割的操作" << std::endl;
    std::cout << "• 无需锁的线程安全" << std::endl;
    std::cout << "• 硬件级别的支持" << std::endl;
    std::cout << "• <atomic> 头文件" << std::endl;

    std::cout << "\n--- 为什么需要原子操作? ---" << std::endl << std::endl;

    std::cout << "普通变量的问题:" << std::endl;
    std::cout << "int counter = 0;" << std::endl;
    std::cout << "++counter;  // 不是原子的！" << std::endl;
    std::cout << std::endl;
    std::cout << "实际上分为三步:" << std::endl;
    std::cout << "1. 读取 counter 的值" << std::endl;
    std::cout << "2. 增加 1" << std::endl;
    std::cout << "3. 写回 counter" << std::endl;
    std::cout << std::endl;
    std::cout << "多线程同时执行会导致数据竞争！" << std::endl;

    std::cout << "\n--- 原子类型的解决方案 ---" << std::endl << std::endl;

    std::cout << "std::atomic<int> counter{0};" << std::endl;
    std::cout << "++counter;  // ✅ 原子操作" << std::endl;

    std::cout << "\n原子操作保证线程安全，且通常比锁更快" << std::endl;
}

// ============ 普通变量的问题 ============

int unsafe_counter = 0;

void unsafeIncrement() {
    for (int i = 0; i < 100000; ++i) {
        ++unsafe_counter;  // 数据竞争！
    }
}

void demonstrateUnsafeCounter() {
    printSeparator("普通变量的问题");

    std::cout << "多线程同时修改普通变量" << std::endl << std::endl;

    unsafe_counter = 0;
    std::thread t1(unsafeIncrement);
    std::thread t2(unsafeIncrement);

    t1.join();
    t2.join();

    std::cout << "期望: 200000" << std::endl;
    std::cout << "实际: " << unsafe_counter << std::endl;

    if (unsafe_counter != 200000) {
        std::cout << "\n❌ 结果错误！发生数据竞争" << std::endl;
    } else {
        std::cout << "\n可能碰巧正确，但不保证" << std::endl;
    }

    std::cout << "\n普通变量在多线程环境不安全" << std::endl;
}

// ============ 原子变量解决方案 ============

std::atomic<int> safe_counter{0};

void safeIncrement() {
    for (int i = 0; i < 100000; ++i) {
        ++safe_counter;  // 原子操作
    }
}

void demonstrateAtomicCounter() {
    printSeparator("原子变量解决方案");

    std::cout << "使用 std::atomic 保证线程安全" << std::endl << std::endl;

    std::cout << "std::atomic<int> counter{0};" << std::endl;
    std::cout << std::endl;
    std::cout << "void increment() {" << std::endl;
    std::cout << "    for (int i = 0; i < 100000; ++i)" << std::endl;
    std::cout << "        ++counter;  // ✅ 原子操作" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 执行 ---" << std::endl << std::endl;

    safe_counter = 0;
    std::thread t1(safeIncrement);
    std::thread t2(safeIncrement);

    t1.join();
    t2.join();

    std::cout << "期望: 200000" << std::endl;
    std::cout << "实际: " << safe_counter << std::endl;

    if (safe_counter == 200000) {
        std::cout << "\n✅ 结果正确！原子操作保证线程安全" << std::endl;
    }

    std::cout << "\natomic 自动处理同步，无需手动加锁" << std::endl;
}

// ============ load 和 store ============

void demonstrateLoadStore() {
    printSeparator("load 和 store");

    std::cout << "原子读写操作" << std::endl << std::endl;

    std::cout << "std::atomic<int> value{0};" << std::endl;
    std::cout << std::endl;
    std::cout << "// 原子读取" << std::endl;
    std::cout << "int x = value.load();" << std::endl;
    std::cout << std::endl;
    std::cout << "// 原子写入" << std::endl;
    std::cout << "value.store(42);" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::atomic<int> value{0};

    std::thread writer([&value]() {
        for (int i = 1; i <= 5; ++i) {
            value.store(i);
            std::stringstream ss;
            ss << "  [写线程] store(" << i << ")";
            safePrint(ss.str());
            std::this_thread::sleep_for(std::chrono::milliseconds(50));
        }
    });

    std::thread reader([&value]() {
        for (int i = 0; i < 5; ++i) {
            int v = value.load();
            std::stringstream ss;
            ss << "  [读线程] load() = " << v;
            safePrint(ss.str());
            std::this_thread::sleep_for(std::chrono::milliseconds(60));
        }
    });

    writer.join();
    reader.join();

    std::cout << "\nload/store 是最基本的原子操作" << std::endl;
}

// ============ exchange ============

void demonstrateExchange() {
    printSeparator("exchange 原子交换");

    std::cout << "exchange 原子地替换值并返回旧值" << std::endl << std::endl;

    std::cout << "std::atomic<int> value{10};" << std::endl;
    std::cout << "int old = value.exchange(20);" << std::endl;
    std::cout << "// old = 10, value = 20" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::atomic<int> value{100};

    std::cout << "初始值: " << value.load() << std::endl;

    int old1 = value.exchange(200);
    std::cout << "exchange(200), 旧值: " << old1 << ", 新值: " << value.load() << std::endl;

    int old2 = value.exchange(300);
    std::cout << "exchange(300), 旧值: " << old2 << ", 新值: " << value.load() << std::endl;

    std::cout << "\n--- 多线程示例 ---" << std::endl << std::endl;

    std::atomic<int> shared{0};
    std::vector<int> old_values(3);

    std::vector<std::thread> threads;
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([&shared, &old_values, i]() {
            old_values[i] = shared.exchange((i + 1) * 10);

            std::stringstream ss;
            ss << "  [线程 " << i << "] exchange(" << (i+1)*10
               << "), 旧值: " << old_values[i];
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\nexchange 是读取-修改-写入的原子操作" << std::endl;
}

// ============ compare_exchange ============

void demonstrateCompareExchange() {
    printSeparator("compare_exchange 比较并交换");

    std::cout << "CAS (Compare-And-Swap) 操作" << std::endl << std::endl;

    std::cout << "bool compare_exchange_weak(" << std::endl;
    std::cout << "    T& expected," << std::endl;
    std::cout << "    T desired" << std::endl;
    std::cout << ");" << std::endl;
    std::cout << std::endl;
    std::cout << "如果 value == expected:" << std::endl;
    std::cout << "    value = desired; 返回 true" << std::endl;
    std::cout << "否则:" << std::endl;
    std::cout << "    expected = value; 返回 false" << std::endl;

    std::cout << "\n--- 基本测试 ---" << std::endl << std::endl;

    std::atomic<int> value{100};

    int expected = 100;
    bool success = value.compare_exchange_weak(expected, 200);

    std::cout << "初始: value = 100, expected = 100" << std::endl;
    std::cout << "compare_exchange_weak(expected, 200)" << std::endl;
    std::cout << "结果: " << std::boolalpha << success << std::endl;
    std::cout << "value = " << value.load() << ", expected = " << expected << std::endl;

    std::cout << "\n--- 失败的情况 ---" << std::endl << std::endl;

    expected = 100;  // 重新设置
    success = value.compare_exchange_weak(expected, 300);

    std::cout << "当前: value = 200, expected = 100" << std::endl;
    std::cout << "compare_exchange_weak(expected, 300)" << std::endl;
    std::cout << "结果: " << success << std::endl;
    std::cout << "value = " << value.load() << ", expected = " << expected << std::endl;

    std::cout << "\n--- 典型用法: 循环直到成功 ---" << std::endl << std::endl;

    std::cout << "int expected = value.load();" << std::endl;
    std::cout << "while (!value.compare_exchange_weak(expected, desired)) {" << std::endl;
    std::cout << "    // expected 已更新为当前值" << std::endl;
    std::cout << "    // 可以修改 desired" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\nCAS 是无锁编程的基础" << std::endl;
}

// ============ fetch_add 和 fetch_sub ============

void demonstrateFetchOps() {
    printSeparator("fetch_add 和 fetch_sub");

    std::cout << "原子算术操作" << std::endl << std::endl;

    std::cout << "std::atomic<int> value{0};" << std::endl;
    std::cout << std::endl;
    std::cout << "int old = value.fetch_add(10);  // old = 0, value = 10" << std::endl;
    std::cout << "old = value.fetch_sub(3);       // old = 10, value = 7" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::atomic<int> value{0};

    std::cout << "初始值: " << value.load() << std::endl;

    int old1 = value.fetch_add(10);
    std::cout << "fetch_add(10), 旧值: " << old1 << ", 新值: " << value.load() << std::endl;

    int old2 = value.fetch_add(5);
    std::cout << "fetch_add(5), 旧值: " << old2 << ", 新值: " << value.load() << std::endl;

    int old3 = value.fetch_sub(7);
    std::cout << "fetch_sub(7), 旧值: " << old3 << ", 新值: " << value.load() << std::endl;

    std::cout << "\n--- ++和-- 运算符 ---" << std::endl << std::endl;

    value = 100;
    std::cout << "初始: " << value << std::endl;

    std::cout << "++value: " << ++value << " (返回新值)" << std::endl;
    std::cout << "value++: " << value++ << " (返回旧值)" << std::endl;
    std::cout << "最终: " << value << std::endl;

    std::cout << "\n--- 其他 fetch 操作 ---" << std::endl << std::endl;

    value = 0xFF;
    std::cout << "初始 (二进制): " << std::hex << value << std::dec << std::endl;

    value.fetch_and(0x0F);
    std::cout << "fetch_and(0x0F): " << std::hex << value << std::dec << std::endl;

    value.fetch_or(0xF0);
    std::cout << "fetch_or(0xF0): " << std::hex << value << std::dec << std::endl;

    value.fetch_xor(0xFF);
    std::cout << "fetch_xor(0xFF): " << std::hex << value << std::dec << std::endl;

    std::cout << "\nfetch_* 操作返回旧值，是原子的" << std::endl;
}

// ============ 常用原子类型 ============

void demonstrateAtomicTypes() {
    printSeparator("常用原子类型");

    std::cout << "C++11 提供的原子类型" << std::endl << std::endl;

    std::cout << "--- 整数类型 ---" << std::endl << std::endl;

    std::atomic<int> atomic_int{0};
    std::atomic<long> atomic_long{0};
    std::atomic<unsigned> atomic_unsigned{0};
    std::atomic<size_t> atomic_size_t{0};

    std::cout << "std::atomic<int>" << std::endl;
    std::cout << "std::atomic<long>" << std::endl;
    std::cout << "std::atomic<unsigned>" << std::endl;
    std::cout << "std::atomic<size_t>" << std::endl;

    std::cout << "\n--- 布尔类型 ---" << std::endl << std::endl;

    std::atomic<bool> atomic_bool{false};
    std::cout << "std::atomic<bool>" << std::endl;
    std::cout << "初始: " << std::boolalpha << atomic_bool.load() << std::endl;
    atomic_bool.store(true);
    std::cout << "store(true) 后: " << atomic_bool.load() << std::endl;

    std::cout << "\n--- 指针类型 ---" << std::endl << std::endl;

    int data[] = {1, 2, 3, 4, 5};
    std::atomic<int*> atomic_ptr{data};

    std::cout << "std::atomic<int*>" << std::endl;
    std::cout << "初始指向: " << *atomic_ptr.load() << std::endl;

    int* old_ptr = atomic_ptr.fetch_add(1);  // 指针算术
    std::cout << "fetch_add(1) 后指向: " << *atomic_ptr.load() << std::endl;

    std::cout << "\n--- 类型别名 ---" << std::endl << std::endl;

    std::cout << "atomic_int (atomic<int>)" << std::endl;
    std::cout << "atomic_bool (atomic<bool>)" << std::endl;
    std::cout << "atomic_long (atomic<long>)" << std::endl;
    std::cout << "atomic_size_t (atomic<size_t>)" << std::endl;

    std::cout << "\n大多数基本类型都有对应的原子版本" << std::endl;
}

// ============ is_lock_free ============

void demonstrateLockFree() {
    printSeparator("is_lock_free 检测");

    std::cout << "检测原子类型是否真正无锁" << std::endl << std::endl;

    std::cout << "std::atomic<int> a;" << std::endl;
    std::cout << "if (a.is_lock_free()) {" << std::endl;
    std::cout << "    // 使用硬件原子指令" << std::endl;
    std::cout << "} else {" << std::endl;
    std::cout << "    // 内部使用锁" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 常见类型检测 ---" << std::endl << std::endl;

    std::atomic<bool> atomic_bool;
    std::atomic<int> atomic_int;
    std::atomic<long> atomic_long;
    std::atomic<double> atomic_double;
    std::atomic<void*> atomic_ptr;

    std::cout << "atomic<bool>: " << std::boolalpha
              << atomic_bool.is_lock_free() << std::endl;
    std::cout << "atomic<int>: "
              << atomic_int.is_lock_free() << std::endl;
    std::cout << "atomic<long>: "
              << atomic_long.is_lock_free() << std::endl;
    std::cout << "atomic<double>: "
              << atomic_double.is_lock_free() << std::endl;
    std::cout << "atomic<void*>: "
              << atomic_ptr.is_lock_free() << std::endl;

    std::cout << "\n大多数基本类型在现代平台上都是无锁的" << std::endl;
}

// ============ 原子 vs 互斥量 ============

void demonstrateAtomicVsMutex() {
    printSeparator("原子 vs 互斥量");

    std::cout << "┌────────────────────────┬─────────────┬─────────────┐" << std::endl;
    std::cout << "│      特性              │   atomic    │    mutex    │" << std::endl;
    std::cout << "├────────────────────────┼─────────────┼─────────────┤" << std::endl;
    std::cout << "│ 性能                   │     高      │     低      │" << std::endl;
    std::cout << "│ 适用范围               │  简单操作   │  复杂操作   │" << std::endl;
    std::cout << "│ 编程难度               │    较难     │    较易     │" << std::endl;
    std::cout << "│ 保护多个变量           │     ❌      │     ✅      │" << std::endl;
    std::cout << "│ 无锁                   │    通常     │     ❌      │" << std::endl;
    std::cout << "│ 可等待                 │     ❌      │     ✅      │" << std::endl;
    std::cout << "└────────────────────────┴─────────────┴─────────────┘" << std::endl;

    std::cout << "\n--- 性能对比示例 ---" << std::endl << std::endl;

    const int iterations = 1000000;

    // atomic 版本
    std::atomic<int> atomic_counter{0};
    auto start = std::chrono::high_resolution_clock::now();

    std::thread t1([&atomic_counter, iterations]() {
        for (int i = 0; i < iterations; ++i) {
            ++atomic_counter;
        }
    });

    std::thread t2([&atomic_counter, iterations]() {
        for (int i = 0; i < iterations; ++i) {
            ++atomic_counter;
        }
    });

    t1.join();
    t2.join();

    auto end = std::chrono::high_resolution_clock::now();
    auto atomic_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end - start);

    std::cout << "atomic 计数: " << atomic_counter << std::endl;
    std::cout << "耗时: " << atomic_duration.count() << " ms" << std::endl;

    // mutex 版本
    int mutex_counter = 0;
    std::mutex mtx;
    start = std::chrono::high_resolution_clock::now();

    std::thread t3([&mutex_counter, &mtx, iterations]() {
        for (int i = 0; i < iterations; ++i) {
            std::lock_guard<std::mutex> lock(mtx);
            ++mutex_counter;
        }
    });

    std::thread t4([&mutex_counter, &mtx, iterations]() {
        for (int i = 0; i < iterations; ++i) {
            std::lock_guard<std::mutex> lock(mtx);
            ++mutex_counter;
        }
    });

    t3.join();
    t4.join();

    end = std::chrono::high_resolution_clock::now();
    auto mutex_duration = std::chrono::duration_cast<std::chrono::milliseconds>(
        end - start);

    std::cout << "\nmutex 计数: " << mutex_counter << std::endl;
    std::cout << "耗时: " << mutex_duration.count() << " ms" << std::endl;

    std::cout << "\n选择指南:" << std::endl;
    std::cout << "• 单个简单变量 → atomic" << std::endl;
    std::cout << "• 多个相关变量 → mutex" << std::endl;
    std::cout << "• 简单计数器 → atomic" << std::endl;
    std::cout << "• 复杂数据结构 → mutex" << std::endl;
}

// ============ 实际应用：无锁栈 ============

template<typename T>
class LockFreeStack {
public:
    void push(T value) {
        Node* new_node = new Node{value};
        new_node->next = head_.load();

        while (!head_.compare_exchange_weak(new_node->next, new_node)) {
            // CAS 失败，new_node->next 已更新为当前 head
            // 继续尝试
        }

        safePrint("  [push] 入栈成功");
    }

    bool pop(T& result) {
        Node* old_head = head_.load();

        while (old_head && !head_.compare_exchange_weak(old_head, old_head->next)) {
            // CAS 失败，old_head 已更新为当前 head
            // 继续尝试
        }

        if (old_head) {
            result = old_head->data;
            delete old_head;
            safePrint("  [pop] 出栈成功");
            return true;
        }
        return false;
    }

private:
    struct Node {
        T data;
        Node* next;
    };

    std::atomic<Node*> head_{nullptr};
};

void demonstrateLockFreeStack() {
    printSeparator("实际应用：无锁栈");

    std::cout << "使用 compare_exchange 实现无锁数据结构" << std::endl << std::endl;

    LockFreeStack<int> stack;

    std::vector<std::thread> threads;

    // 生产者
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([&stack, i]() {
            for (int j = 0; j < 3; ++j) {
                stack.push(i * 10 + j);
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
            }
        });
    }

    // 消费者
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([&stack]() {
            int value;
            for (int j = 0; j < 3; ++j) {
                while (!stack.pop(value)) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(5));
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(15));
            }
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n无锁数据结构性能高但实现复杂" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 简单计数器用 atomic" << std::endl;
    std::cout << "   std::atomic<int> counter{0};" << std::endl;

    std::cout << "\n2. 检查 is_lock_free()" << std::endl;
    std::cout << "   确保真正无锁" << std::endl;

    std::cout << "\n3. CAS 循环模式" << std::endl;
    std::cout << "   while (!atomic.compare_exchange_weak(expected, desired));" << std::endl;

    std::cout << "\n4. 使用 fetch_* 而非读-改-写" << std::endl;
    std::cout << "   counter.fetch_add(1) 而非 counter = counter + 1" << std::endl;

    std::cout << "\n5. 复杂操作用 mutex" << std::endl;
    std::cout << "   不要过度使用 atomic" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. atomic 不能拷贝" << std::endl;
    std::cout << "   只能 load/store" << std::endl;

    std::cout << "\n2. compare_exchange_weak 可能虚假失败" << std::endl;
    std::cout << "   需要循环使用" << std::endl;

    std::cout << "\n3. 不是所有类型都 lock-free" << std::endl;
    std::cout << "   大对象可能用锁实现" << std::endl;

    std::cout << "\n4. 内存顺序很重要" << std::endl;
    std::cout << "   下一节详细讲解" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 计数器、标志位" << std::endl;
    std::cout << "  • 无锁数据结构" << std::endl;
    std::cout << "  • 高性能统计" << std::endl;
    std::cout << "  • 线程安全单例" << std::endl;

    std::cout << "\natomic：无锁编程的基础！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 原子类型基础 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateUnsafeCounter();
    demonstrateAtomicCounter();
    demonstrateLoadStore();
    demonstrateExchange();
    demonstrateCompareExchange();
    demonstrateFetchOps();
    demonstrateAtomicTypes();
    demonstrateLockFree();
    demonstrateAtomicVsMutex();
    demonstrateLockFreeStack();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. atomic 提供无锁的线程安全" << std::endl;
    std::cout << "2. load/store 原子读写" << std::endl;
    std::cout << "3. exchange 原子交换" << std::endl;
    std::cout << "4. compare_exchange CAS 操作" << std::endl;
    std::cout << "5. fetch_add/sub 等算术操作" << std::endl;
    std::cout << "6. is_lock_free 检测是否无锁" << std::endl;
    std::cout << "7. 性能优于 mutex" << std::endl;
    std::cout << "8. 适合简单变量保护" << std::endl;
    std::cout << "\natomic：高性能线程同步！" << std::endl;

    return 0;
}
