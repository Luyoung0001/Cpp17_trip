/**
 * 示例: cpp11_thread_7.cpp
 * 主题: 线程支持库 - 线程安全的单例模式
 *
 * 知识点:
 * - 经典单例的线程安全问题
 * - 双重检查锁定 (DCLP)
 * - call_once 和 once_flag
 * - Meyers' Singleton (C++11)
 * - 静态局部变量初始化
 * - 懒汉式 vs 饿汉式
 * - 线程安全保证
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_thread_7
 */

#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <string>
#include <atomic>
#include <chrono>
#include <sstream>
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
    printSeparator("单例模式基础");

    std::cout << "单例模式 (Singleton Pattern):" << std::endl;
    std::cout << "• 确保类只有一个实例" << std::endl;
    std::cout << "• 提供全局访问点" << std::endl;
    std::cout << "• 多线程环境需要特别注意" << std::endl;
    std::cout << "• C++11 提供了更好的解决方案" << std::endl;

    std::cout << "\n--- 经典单例的问题 ---" << std::endl << std::endl;

    std::cout << "class Singleton {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    static Singleton* getInstance() {" << std::endl;
    std::cout << "        if (!instance_) {  // ❌ 多线程不安全！" << std::endl;
    std::cout << "            instance_ = new Singleton();" << std::endl;
    std::cout << "        }" << std::endl;
    std::cout << "        return instance_;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    static Singleton* instance_;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n本节展示多种线程安全的单例实现" << std::endl;
}

// ============ 经典单例（线程不安全） ============

class UnsafeSingleton {
public:
    static UnsafeSingleton* getInstance() {
        if (!instance_) {
            // 模拟构造延迟
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            instance_ = new UnsafeSingleton();
            instance_->id_ = ++counter_;

            std::stringstream ss;
            ss << "  [创建] 实例 " << instance_->id_;
            safePrint(ss.str());
        }
        return instance_;
    }

    int getId() const { return id_; }

    static void reset() {
        delete instance_;
        instance_ = nullptr;
    }

private:
    UnsafeSingleton() = default;
    static UnsafeSingleton* instance_;
    static int counter_;
    int id_ = 0;
};

UnsafeSingleton* UnsafeSingleton::instance_ = nullptr;
int UnsafeSingleton::counter_ = 0;

void demonstrateUnsafeSingleton() {
    printSeparator("经典单例（线程不安全）");

    std::cout << "多线程同时调用 getInstance()" << std::endl << std::endl;

    UnsafeSingleton::reset();

    std::vector<std::thread> threads;
    std::vector<int> ids(5);

    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([&ids, i]() {
            auto* instance = UnsafeSingleton::getInstance();
            ids[i] = instance->getId();

            std::stringstream ss;
            ss << "  [线程 " << i << "] 获取实例 " << ids[i];
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n--- 检查结果 ---" << std::endl << std::endl;

    bool all_same = true;
    for (size_t i = 1; i < ids.size(); ++i) {
        if (ids[i] != ids[0]) {
            all_same = false;
            break;
        }
    }

    if (all_same) {
        std::cout << "所有线程获取相同实例 ✅" << std::endl;
    } else {
        std::cout << "创建了多个实例 ❌ (竞态条件)" << std::endl;
    }

    std::cout << "\n经典单例在多线程环境不安全" << std::endl;
}

// ============ 加锁单例 ============

class LockedSingleton {
public:
    static LockedSingleton* getInstance() {
        std::lock_guard<std::mutex> lock(mutex_);

        if (!instance_) {
            safePrint("  [创建] 线程安全实例");
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            instance_ = new LockedSingleton();
        }
        return instance_;
    }

    static void reset() {
        std::lock_guard<std::mutex> lock(mutex_);
        delete instance_;
        instance_ = nullptr;
    }

private:
    LockedSingleton() = default;
    static LockedSingleton* instance_;
    static std::mutex mutex_;
};

LockedSingleton* LockedSingleton::instance_ = nullptr;
std::mutex LockedSingleton::mutex_;

void demonstrateLockedSingleton() {
    printSeparator("加锁单例");

    std::cout << "每次调用都加锁" << std::endl << std::endl;

    std::cout << "static Singleton* getInstance() {" << std::endl;
    std::cout << "    std::lock_guard<std::mutex> lock(mutex_);" << std::endl;
    std::cout << "    if (!instance_)" << std::endl;
    std::cout << "        instance_ = new Singleton();" << std::endl;
    std::cout << "    return instance_;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    LockedSingleton::reset();

    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([i]() {
            auto* instance = LockedSingleton::getInstance();

            std::stringstream ss;
            ss << "  [线程 " << i << "] 获取实例: " << instance;
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n优点: 线程安全" << std::endl;
    std::cout << "缺点: 每次调用都加锁，性能开销大" << std::endl;
}

// ============ 双重检查锁定（DCLP） ============

class DCLPSingleton {
public:
    static DCLPSingleton* getInstance() {
        if (!instance_) {  // 第一次检查（无锁）
            std::lock_guard<std::mutex> lock(mutex_);
            if (!instance_) {  // 第二次检查（有锁）
                safePrint("  [创建] DCLP 实例");
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
                instance_ = new DCLPSingleton();
            }
        }
        return instance_;
    }

    static void reset() {
        std::lock_guard<std::mutex> lock(mutex_);
        delete instance_;
        instance_ = nullptr;
    }

private:
    DCLPSingleton() = default;
    static DCLPSingleton* instance_;
    static std::mutex mutex_;
};

DCLPSingleton* DCLPSingleton::instance_ = nullptr;
std::mutex DCLPSingleton::mutex_;

void demonstrateDCLP() {
    printSeparator("双重检查锁定 (DCLP)");

    std::cout << "Double-Checked Locking Pattern" << std::endl << std::endl;

    std::cout << "static Singleton* getInstance() {" << std::endl;
    std::cout << "    if (!instance_) {  // 第一次检查" << std::endl;
    std::cout << "        lock_guard lock(mutex_);" << std::endl;
    std::cout << "        if (!instance_) {  // 第二次检查" << std::endl;
    std::cout << "            instance_ = new Singleton();" << std::endl;
    std::cout << "        }" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "    return instance_;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    DCLPSingleton::reset();

    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([i]() {
            auto* instance = DCLPSingleton::getInstance();

            std::stringstream ss;
            ss << "  [线程 " << i << "] 获取实例: " << instance;
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n优点: 减少加锁次数" << std::endl;
    std::cout << "问题: C++03 中可能因内存重排序失效" << std::endl;
    std::cout << "解决: C++11 用 atomic + memory_order 修复" << std::endl;
}

// ============ 原子变量 DCLP ============

class AtomicDCLPSingleton {
public:
    static AtomicDCLPSingleton* getInstance() {
        AtomicDCLPSingleton* tmp = instance_.load(std::memory_order_acquire);

        if (tmp == nullptr) {
            std::lock_guard<std::mutex> lock(mutex_);
            tmp = instance_.load(std::memory_order_relaxed);

            if (tmp == nullptr) {
                safePrint("  [创建] Atomic DCLP 实例");
                std::this_thread::sleep_for(std::chrono::milliseconds(10));
                tmp = new AtomicDCLPSingleton();
                instance_.store(tmp, std::memory_order_release);
            }
        }
        return tmp;
    }

    static void reset() {
        std::lock_guard<std::mutex> lock(mutex_);
        delete instance_.load();
        instance_.store(nullptr);
    }

private:
    AtomicDCLPSingleton() = default;
    static std::atomic<AtomicDCLPSingleton*> instance_;
    static std::mutex mutex_;
};

std::atomic<AtomicDCLPSingleton*> AtomicDCLPSingleton::instance_{nullptr};
std::mutex AtomicDCLPSingleton::mutex_;

void demonstrateAtomicDCLP() {
    printSeparator("原子变量 DCLP");

    std::cout << "使用 atomic 保证内存顺序" << std::endl << std::endl;

    std::cout << "static std::atomic<Singleton*> instance_;" << std::endl;
    std::cout << std::endl;
    std::cout << "Singleton* tmp = instance_.load(memory_order_acquire);" << std::endl;
    std::cout << "if (tmp == nullptr) {" << std::endl;
    std::cout << "    lock_guard lock(mutex_);" << std::endl;
    std::cout << "    tmp = instance_.load(memory_order_relaxed);" << std::endl;
    std::cout << "    if (tmp == nullptr) {" << std::endl;
    std::cout << "        tmp = new Singleton();" << std::endl;
    std::cout << "        instance_.store(tmp, memory_order_release);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    AtomicDCLPSingleton::reset();

    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([i]() {
            auto* instance = AtomicDCLPSingleton::getInstance();

            std::stringstream ss;
            ss << "  [线程 " << i << "] 获取实例: " << instance;
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\natomic 确保 DCLP 正确性" << std::endl;
}

// ============ call_once 单例 ============

class CallOnceSingleton {
public:
    static CallOnceSingleton& getInstance() {
        std::call_once(initFlag_, &CallOnceSingleton::initSingleton);
        return *instance_;
    }

private:
    CallOnceSingleton() {
        safePrint("  [创建] CallOnce 实例");
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    static void initSingleton() {
        instance_.reset(new CallOnceSingleton());
    }

    static std::unique_ptr<CallOnceSingleton> instance_;
    static std::once_flag initFlag_;
};

std::unique_ptr<CallOnceSingleton> CallOnceSingleton::instance_;
std::once_flag CallOnceSingleton::initFlag_;

void demonstrateCallOnce() {
    printSeparator("call_once 单例");

    std::cout << "使用 std::call_once 保证初始化一次" << std::endl << std::endl;

    std::cout << "static std::once_flag initFlag_;" << std::endl;
    std::cout << std::endl;
    std::cout << "static Singleton& getInstance() {" << std::endl;
    std::cout << "    std::call_once(initFlag_, &Singleton::init);" << std::endl;
    std::cout << "    return *instance_;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([i]() {
            auto& instance = CallOnceSingleton::getInstance();

            std::stringstream ss;
            ss << "  [线程 " << i << "] 获取实例: " << &instance;
            safePrint(ss.str());
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\ncall_once 简洁且线程安全" << std::endl;
}

// ============ Meyers' Singleton (C++11 推荐) ============

class MeyersSingleton {
public:
    static MeyersSingleton& getInstance() {
        static MeyersSingleton instance;  // C++11 保证线程安全
        return instance;
    }

    void doSomething() {
        std::stringstream ss;
        ss << "  [实例] 执行操作 (地址: " << this << ")";
        safePrint(ss.str());
    }

    // 禁止拷贝和赋值
    MeyersSingleton(const MeyersSingleton&) = delete;
    MeyersSingleton& operator=(const MeyersSingleton&) = delete;

private:
    MeyersSingleton() {
        safePrint("  [创建] Meyers' Singleton");
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    ~MeyersSingleton() {
        safePrint("  [销毁] Meyers' Singleton");
    }
};

void demonstrateMeyersSingleton() {
    printSeparator("Meyers' Singleton (C++11 推荐)");

    std::cout << "利用静态局部变量的线程安全初始化" << std::endl << std::endl;

    std::cout << "class Singleton {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    static Singleton& getInstance() {" << std::endl;
    std::cout << "        static Singleton instance;  // ✅ C++11 线程安全" << std::endl;
    std::cout << "        return instance;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << std::endl;
    std::cout << "    Singleton(const Singleton&) = delete;" << std::endl;
    std::cout << "    Singleton& operator=(const Singleton&) = delete;" << std::endl;
    std::cout << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    Singleton() = default;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([i]() {
            std::stringstream ss;
            ss << "  [线程 " << i << "] 调用 getInstance()";
            safePrint(ss.str());

            auto& instance = MeyersSingleton::getInstance();
            instance.doSomething();
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n--- C++11 保证 ---" << std::endl << std::endl;

    std::cout << "• 静态局部变量初始化线程安全" << std::endl;
    std::cout << "• 编译器自动使用锁或其他机制" << std::endl;
    std::cout << "• 只初始化一次" << std::endl;
    std::cout << "• 自动销毁（程序结束时）" << std::endl;

    std::cout << "\nMeyers' Singleton 是 C++11 首选方案！" << std::endl;
}

// ============ 懒汉式 vs 饿汉式 ============

// 饿汉式（程序启动时初始化）
class EagerSingleton {
public:
    static EagerSingleton& getInstance() {
        return instance_;
    }

private:
    EagerSingleton() {
        safePrint("  [创建] Eager Singleton（程序启动时）");
    }

    static EagerSingleton instance_;
};

EagerSingleton EagerSingleton::instance_;

void demonstrateLazyVsEager() {
    printSeparator("懒汉式 vs 饿汉式");

    std::cout << "┌────────────────────────┬─────────────┬─────────────┐" << std::endl;
    std::cout << "│      特性              │   懒汉式    │   饿汉式    │" << std::endl;
    std::cout << "├────────────────────────┼─────────────┼─────────────┤" << std::endl;
    std::cout << "│ 初始化时机             │  首次使用   │  程序启动   │" << std::endl;
    std::cout << "│ 启动速度               │     快      │     慢      │" << std::endl;
    std::cout << "│ 内存占用               │  延迟分配   │  立即分配   │" << std::endl;
    std::cout << "│ 线程安全（C++11前）    │  需要处理   │  天然安全   │" << std::endl;
    std::cout << "│ 线程安全（C++11后）    │     ✅      │     ✅      │" << std::endl;
    std::cout << "│ 是否可能未使用         │     ✅      │     ❌      │" << std::endl;
    std::cout << "└────────────────────────┴─────────────┴─────────────┘" << std::endl;

    std::cout << "\n--- 懒汉式 (Lazy Initialization) ---" << std::endl << std::endl;

    std::cout << "static Singleton& getInstance() {" << std::endl;
    std::cout << "    static Singleton instance;  // 首次调用时创建" << std::endl;
    std::cout << "    return instance;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 饿汉式 (Eager Initialization) ---" << std::endl << std::endl;

    std::cout << "class Singleton {" << std::endl;
    std::cout << "    static Singleton instance_;  // 程序启动时创建" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    static Singleton& getInstance() {" << std::endl;
    std::cout << "        return instance_;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "Singleton Singleton::instance_;" << std::endl;

    std::cout << "\n选择指南:" << std::endl;
    std::cout << "• 大多数情况 → 懒汉式（Meyers' Singleton）" << std::endl;
    std::cout << "• 启动时必须初始化 → 饿汉式" << std::endl;
    std::cout << "• 可能不使用 → 懒汉式" << std::endl;
}

// ============ 单例实际应用：配置管理器 ============

class ConfigManager {
public:
    static ConfigManager& getInstance() {
        static ConfigManager instance;
        return instance;
    }

    void set(const std::string& key, const std::string& value) {
        std::lock_guard<std::mutex> lock(mutex_);
        config_[key] = value;

        std::stringstream ss;
        ss << "  [配置] 设置 " << key << " = " << value;
        safePrint(ss.str());
    }

    std::string get(const std::string& key) {
        std::lock_guard<std::mutex> lock(mutex_);
        return config_[key];
    }

    ConfigManager(const ConfigManager&) = delete;
    ConfigManager& operator=(const ConfigManager&) = delete;

private:
    ConfigManager() {
        safePrint("  [配置管理器] 初始化");
    }

    std::map<std::string, std::string> config_;
    std::mutex mutex_;
};

void demonstrateConfigManager() {
    printSeparator("实际应用：配置管理器");

    std::cout << "使用单例管理全局配置" << std::endl << std::endl;

    std::vector<std::thread> threads;

    // 多个线程写入配置
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([i]() {
            auto& config = ConfigManager::getInstance();
            config.set("key" + std::to_string(i), "value" + std::to_string(i));
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n--- 读取配置 ---" << std::endl << std::endl;

    auto& config = ConfigManager::getInstance();
    for (int i = 0; i < 3; ++i) {
        std::string value = config.get("key" + std::to_string(i));
        std::cout << "key" << i << " = " << value << std::endl;
    }

    std::cout << "\n单例模式适合全局资源管理" << std::endl;
}

// ============ 性能对比 ============

void demonstratePerformance() {
    printSeparator("性能对比");

    std::cout << "不同单例实现的性能差异" << std::endl << std::endl;

    const int iterations = 100000;

    std::cout << "┌─────────────────────┬──────────────┐" << std::endl;
    std::cout << "│    实现方式         │   性能       │" << std::endl;
    std::cout << "├─────────────────────┼──────────────┤" << std::endl;
    std::cout << "│ 每次加锁            │    最慢      │" << std::endl;
    std::cout << "│ DCLP               │    较快      │" << std::endl;
    std::cout << "│ call_once          │    较快      │" << std::endl;
    std::cout << "│ Meyers' Singleton  │    最快      │" << std::endl;
    std::cout << "└─────────────────────┴──────────────┘" << std::endl;

    std::cout << "\n--- 原因分析 ---" << std::endl << std::endl;

    std::cout << "• 每次加锁: 每次调用都有锁开销" << std::endl;
    std::cout << "• DCLP: 只在初始化时加锁" << std::endl;
    std::cout << "• call_once: 只在初始化时有开销" << std::endl;
    std::cout << "• Meyers': 编译器优化，几乎无开销" << std::endl;

    std::cout << "\nMeyers' Singleton 性能最优" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ C++11 单例推荐方案:" << std::endl << std::endl;

    std::cout << "class Singleton {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    // 1. 静态方法返回引用" << std::endl;
    std::cout << "    static Singleton& getInstance() {" << std::endl;
    std::cout << "        static Singleton instance;" << std::endl;
    std::cout << "        return instance;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << std::endl;
    std::cout << "    // 2. 删除拷贝构造和赋值" << std::endl;
    std::cout << "    Singleton(const Singleton&) = delete;" << std::endl;
    std::cout << "    Singleton& operator=(const Singleton&) = delete;" << std::endl;
    std::cout << std::endl;
    std::cout << "private:" << std::endl;
    std::cout << "    // 3. 私有构造函数" << std::endl;
    std::cout << "    Singleton() = default;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 返回引用而非指针" << std::endl;
    std::cout << "   避免手动内存管理" << std::endl;

    std::cout << "\n2. 禁止拷贝和赋值" << std::endl;
    std::cout << "   使用 = delete" << std::endl;

    std::cout << "\n3. 构造函数私有" << std::endl;
    std::cout << "   防止外部创建实例" << std::endl;

    std::cout << "\n4. C++11 保证静态局部变量线程安全" << std::endl;
    std::cout << "   无需手动加锁" << std::endl;

    std::cout << "\n5. 析构顺序" << std::endl;
    std::cout << "   注意单例之间的依赖关系" << std::endl;

    std::cout << "\n\n💡 其他方案:" << std::endl;
    std::cout << "  • call_once: 需要更灵活的控制时" << std::endl;
    std::cout << "  • 饿汉式: 启动时必须初始化" << std::endl;
    std::cout << "  • shared_ptr: 需要共享所有权" << std::endl;

    std::cout << "\n\n⚠️  单例模式的问题:" << std::endl;
    std::cout << "  • 全局状态，难以测试" << std::endl;
    std::cout << "  • 隐藏依赖关系" << std::endl;
    std::cout << "  • 析构顺序不确定" << std::endl;
    std::cout << "  • 考虑依赖注入等替代方案" << std::endl;

    std::cout << "\n优先 Meyers' Singleton，谨慎使用单例模式！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 线程安全的单例模式 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateUnsafeSingleton();
    demonstrateLockedSingleton();
    demonstrateDCLP();
    demonstrateAtomicDCLP();
    demonstrateCallOnce();
    demonstrateMeyersSingleton();
    demonstrateLazyVsEager();
    demonstrateConfigManager();
    demonstratePerformance();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 经典单例多线程不安全" << std::endl;
    std::cout << "2. 加锁单例性能差" << std::endl;
    std::cout << "3. DCLP 需要 atomic 修复" << std::endl;
    std::cout << "4. call_once 简洁线程安全" << std::endl;
    std::cout << "5. Meyers' Singleton 最佳方案" << std::endl;
    std::cout << "6. C++11 保证静态局部变量线程安全" << std::endl;
    std::cout << "7. 懒汉式 vs 饿汉式" << std::endl;
    std::cout << "8. 禁用拷贝和赋值" << std::endl;
    std::cout << "\nMeyers' Singleton：C++11 单例首选！" << std::endl;

    return 0;
}
