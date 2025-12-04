/**
 * 示例: cpp14_std_2.cpp
 * 主题: std::shared_timed_mutex - 共享定时互斥量
 *
 * 知识点:
 * - shared_timed_mutex 基础
 * - 共享锁 vs 独占锁
 * - 读写锁模式
 * - shared_lock 用法
 * - unique_lock 用法
 * - 超时操作
 * - 性能优化
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_std_2
 */

#include <iostream>
#include <shared_mutex>
#include <mutex>
#include <thread>
#include <vector>
#include <chrono>
#include <string>
#include <map>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// ============ 基础概念 ============

void demonstrateBasicConcept() {
    printSeparator("shared_timed_mutex 基础");

    std::cout << "C++14 std::shared_timed_mutex:" << std::endl;
    std::cout << "• 读写锁（共享-独占锁）" << std::endl;
    std::cout << "• 多个读者可同时访问" << std::endl;
    std::cout << "• 写者独占访问" << std::endl;
    std::cout << "• 支持超时操作" << std::endl;

    std::cout << "\n--- 两种锁模式 ---" << std::endl << std::endl;

    std::cout << "共享模式（读锁）:" << std::endl;
    std::cout << "• 多个线程可同时持有" << std::endl;
    std::cout << "• 用于只读操作" << std::endl;
    std::cout << "• std::shared_lock" << std::endl;

    std::cout << "\n独占模式（写锁）:" << std::endl;
    std::cout << "• 只有一个线程可持有" << std::endl;
    std::cout << "• 用于写操作" << std::endl;
    std::cout << "• std::unique_lock / std::lock_guard" << std::endl;

    std::cout << "\n--- 使用场景 ---" << std::endl << std::endl;

    std::cout << "• 读多写少" << std::endl;
    std::cout << "• 共享数据结构" << std::endl;
    std::cout << "• 缓存系统" << std::endl;
    std::cout << "• 配置管理" << std::endl;
}

// ============ 共享数据类 ============

class SharedData {
private:
    mutable std::shared_timed_mutex mutex_;
    std::string data_;
    mutable int read_count_ = 0;
    mutable int write_count_ = 0;

public:
    SharedData(const std::string& data) : data_(data) {}

    // 读操作（共享锁）
    std::string read() const {
        std::shared_lock<std::shared_timed_mutex> lock(mutex_);
        ++read_count_;
        std::cout << "  [读] 线程 " << std::this_thread::get_id()
                  << " 读取: " << data_ << " (读计数: " << read_count_ << ")" << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        return data_;
    }

    // 写操作（独占锁）
    void write(const std::string& new_data) {
        std::unique_lock<std::shared_timed_mutex> lock(mutex_);
        ++write_count_;
        std::cout << "  [写] 线程 " << std::this_thread::get_id()
                  << " 写入: " << new_data << " (写计数: " << write_count_ << ")" << std::endl;
        data_ = new_data;
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
    }

    int getReadCount() const {
        std::shared_lock<std::shared_timed_mutex> lock(mutex_);
        return read_count_;
    }

    int getWriteCount() const {
        std::shared_lock<std::shared_timed_mutex> lock(mutex_);
        return write_count_;
    }
};

void demonstrateBasicUsage() {
    printSeparator("基本用法");

    std::cout << "--- 多读者单写者 ---" << std::endl << std::endl;

    SharedData data("initial");

    std::vector<std::thread> threads;

    // 创建 5 个读线程
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([&data]() {
            data.read();
        });
    }

    // 创建 1 个写线程
    threads.emplace_back([&data]() {
        data.write("updated");
    });

    // 再创建 3 个读线程
    for (int i = 0; i < 3; ++i) {
        threads.emplace_back([&data]() {
            data.read();
        });
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n总计: " << data.getReadCount() << " 次读, "
              << data.getWriteCount() << " 次写" << std::endl;

    std::cout << "\n多个读者可并发执行" << std::endl;
}

// ============ 超时操作 ============

class TimedResource {
private:
    std::shared_timed_mutex mutex_;
    std::string resource_;

public:
    TimedResource(const std::string& res) : resource_(res) {}

    bool try_read_for(int ms) {
        using namespace std::chrono;

        if (mutex_.try_lock_shared_for(milliseconds(ms))) {
            std::cout << "  [读] 线程 " << std::this_thread::get_id()
                      << " 获取共享锁成功" << std::endl;
            std::this_thread::sleep_for(milliseconds(10));
            mutex_.unlock_shared();
            return true;
        } else {
            std::cout << "  [读] 线程 " << std::this_thread::get_id()
                      << " 获取共享锁超时" << std::endl;
            return false;
        }
    }

    bool try_write_for(const std::string& data, int ms) {
        using namespace std::chrono;

        if (mutex_.try_lock_for(milliseconds(ms))) {
            std::cout << "  [写] 线程 " << std::this_thread::get_id()
                      << " 获取独占锁成功，写入: " << data << std::endl;
            resource_ = data;
            std::this_thread::sleep_for(milliseconds(10));
            mutex_.unlock();
            return true;
        } else {
            std::cout << "  [写] 线程 " << std::this_thread::get_id()
                      << " 获取独占锁超时" << std::endl;
            return false;
        }
    }
};

void demonstrateTimeout() {
    printSeparator("超时操作");

    TimedResource resource("data");

    std::cout << "--- try_lock_for 示例 ---" << std::endl << std::endl;

    std::thread writer([&resource]() {
        resource.try_write_for("writer_data", 50);
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(5));

    std::thread reader([&resource]() {
        resource.try_read_for(20);  // 可能超时，因为写者持有锁
    });

    writer.join();
    reader.join();

    std::cout << "\n超时机制防止死锁" << std::endl;
}

// ============ 实际应用：缓存系统 ============

template<typename Key, typename Value>
class ThreadSafeCache {
private:
    mutable std::shared_timed_mutex mutex_;
    std::map<Key, Value> cache_;
    mutable int hit_count_ = 0;
    mutable int miss_count_ = 0;

public:
    // 读操作（共享锁）
    bool get(const Key& key, Value& value) const {
        std::shared_lock<std::shared_timed_mutex> lock(mutex_);

        auto it = cache_.find(key);
        if (it != cache_.end()) {
            value = it->second;
            ++hit_count_;
            std::cout << "  [缓存命中] key=" << key << ", value=" << value << std::endl;
            return true;
        }

        ++miss_count_;
        std::cout << "  [缓存未命中] key=" << key << std::endl;
        return false;
    }

    // 写操作（独占锁）
    void put(const Key& key, const Value& value) {
        std::unique_lock<std::shared_timed_mutex> lock(mutex_);
        cache_[key] = value;
        std::cout << "  [缓存写入] key=" << key << ", value=" << value << std::endl;
    }

    // 统计信息（共享锁）
    void printStats() const {
        std::shared_lock<std::shared_timed_mutex> lock(mutex_);
        std::cout << "  缓存统计: 命中=" << hit_count_
                  << ", 未命中=" << miss_count_
                  << ", 总数=" << cache_.size() << std::endl;
    }
};

void demonstrateCache() {
    printSeparator("缓存系统应用");

    ThreadSafeCache<int, std::string> cache;

    std::cout << "--- 初始化缓存 ---" << std::endl << std::endl;

    cache.put(1, "value1");
    cache.put(2, "value2");
    cache.put(3, "value3");

    std::cout << "\n--- 并发读写 ---" << std::endl << std::endl;

    std::vector<std::thread> threads;

    // 多个读线程
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([&cache, i]() {
            std::string value;
            cache.get(i % 3 + 1, value);
        });
    }

    // 一个写线程
    threads.emplace_back([&cache]() {
        cache.put(4, "value4");
    });

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n--- 统计 ---" << std::endl << std::endl;
    cache.printStats();

    std::cout << "\n读写锁提升缓存性能" << std::endl;
}

// ============ 配置管理器 ============

class ConfigManager {
private:
    mutable std::shared_timed_mutex mutex_;
    std::map<std::string, std::string> config_;

public:
    std::string get(const std::string& key, const std::string& default_value = "") const {
        std::shared_lock<std::shared_timed_mutex> lock(mutex_);
        auto it = config_.find(key);
        return (it != config_.end()) ? it->second : default_value;
    }

    void set(const std::string& key, const std::string& value) {
        std::unique_lock<std::shared_timed_mutex> lock(mutex_);
        config_[key] = value;
        std::cout << "  [配置] 设置: " << key << " = " << value << std::endl;
    }

    void reload() {
        std::unique_lock<std::shared_timed_mutex> lock(mutex_);
        std::cout << "  [配置] 重新加载配置..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        std::cout << "  [配置] 重新加载完成" << std::endl;
    }
};

void demonstrateConfig() {
    printSeparator("配置管理器");

    ConfigManager config;

    config.set("host", "localhost");
    config.set("port", "8080");
    config.set("timeout", "30");

    std::cout << "\n--- 并发读取配置 ---" << std::endl << std::endl;

    std::vector<std::thread> threads;

    // 多个线程读取配置
    for (int i = 0; i < 4; ++i) {
        threads.emplace_back([&config]() {
            std::cout << "  [读] host=" << config.get("host")
                      << ", port=" << config.get("port") << std::endl;
        });
    }

    // 一个线程重新加载配置
    threads.emplace_back([&config]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
        config.reload();
    });

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "\n读多写少场景的典型应用" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 读多写少场景" << std::endl;
    std::cout << "   多读者并发" << std::endl;

    std::cout << "\n2. 使用 RAII 锁" << std::endl;
    std::cout << "   shared_lock / unique_lock" << std::endl;

    std::cout << "\n3. 缓存系统" << std::endl;
    std::cout << "   查询用共享锁" << std::endl;

    std::cout << "\n4. 配置管理" << std::endl;
    std::cout << "   读配置并发" << std::endl;

    std::cout << "\n5. 超时机制" << std::endl;
    std::cout << "   防止死锁" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 写者会阻塞所有读者" << std::endl;
    std::cout << "   写操作尽量快" << std::endl;

    std::cout << "\n2. 可能饿死写者" << std::endl;
    std::cout << "   读者太多时" << std::endl;

    std::cout << "\n3. 性能开销" << std::endl;
    std::cout << "   比普通 mutex 重" << std::endl;

    std::cout << "\n4. 不适合写多场景" << std::endl;
    std::cout << "   用普通 mutex" << std::endl;

    std::cout << "\n5. 升级降级问题" << std::endl;
    std::cout << "   不能直接从共享锁升级到独占锁" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 缓存系统" << std::endl;
    std::cout << "  • 配置管理" << std::endl;
    std::cout << "  • 只读数据库" << std::endl;
    std::cout << "  • 共享资源" << std::endl;
    std::cout << "  • 读多写少" << std::endl;

    std::cout << "\n\n💡 何时不用:" << std::endl;
    std::cout << "  • 写多读少" << std::endl;
    std::cout << "  • 简单互斥 (用 mutex)" << std::endl;
    std::cout << "  • 性能要求极高" << std::endl;

    std::cout << "\nshared_timed_mutex：读写锁的标准实现！" << std::endl;
}

int main() {
    std::cout << "=== C++14: std::shared_timed_mutex ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicUsage();
    demonstrateTimeout();
    demonstrateCache();
    demonstrateConfig();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 读写锁机制" << std::endl;
    std::cout << "2. 共享锁（多读者）" << std::endl;
    std::cout << "3. 独占锁（单写者）" << std::endl;
    std::cout << "4. 支持超时操作" << std::endl;
    std::cout << "5. 提升并发性能" << std::endl;
    std::cout << "6. shared_lock 用法" << std::endl;
    std::cout << "7. 读多写少场景" << std::endl;
    std::cout << "8. C++14 新增特性" << std::endl;
    std::cout << "\nshared_timed_mutex：并发编程的强大工具！" << std::endl;

    return 0;
}
