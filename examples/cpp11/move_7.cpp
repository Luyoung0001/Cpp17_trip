/**
 * 示例: cpp11_move_7.cpp
 * 主题: 移动语义实战应用
 *
 * 知识点:
 * - 移动语义在实际项目中的应用
 * - 设计支持移动的类
 * - 移动语义与资源管理
 * - Pimpl 惯用法与移动
 * - 移动语义性能优化案例
 * - 移动语义最佳实践总结
 * - 常见问题与解决方案
 *
 * 编译运行:
 * make cpp11_move_7
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <algorithm>
#include <chrono>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// 示例 1: 资源句柄类
class FileHandle {
public:
    explicit FileHandle(const std::string& filename)
        : filename_(filename), handle_(openFile(filename)) {
        std::cout << "  [打开文件] " << filename_ << std::endl;
    }

    ~FileHandle() {
        if (handle_ != nullptr) {
            std::cout << "  [关闭文件] " << filename_ << std::endl;
            closeFile(handle_);
        }
    }

    // 禁用拷贝
    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;

    // 启用移动
    FileHandle(FileHandle&& other) noexcept
        : filename_(std::move(other.filename_))
        , handle_(other.handle_) {
        other.handle_ = nullptr;
        std::cout << "  [移动文件句柄] " << filename_ << std::endl;
    }

    FileHandle& operator=(FileHandle&& other) noexcept {
        if (this != &other) {
            // 先关闭当前文件
            if (handle_ != nullptr) {
                closeFile(handle_);
            }
            // 转移资源
            filename_ = std::move(other.filename_);
            handle_ = other.handle_;
            other.handle_ = nullptr;
        }
        return *this;
    }

    bool isValid() const { return handle_ != nullptr; }
    const std::string& filename() const { return filename_; }

private:
    static void* openFile(const std::string&) {
        return reinterpret_cast<void*>(0x1234);  // 模拟
    }

    static void closeFile(void*) {
        // 模拟关闭
    }

    std::string filename_;
    void* handle_;
};

void demonstrateResourceHandle() {
    printSeparator("资源句柄类设计");

    std::cout << "场景：管理独占资源（文件、网络连接等）" << std::endl << std::endl;

    std::cout << "--- 设计要点 ---" << std::endl << std::endl;

    std::cout << "1. 禁用拷贝（资源独占）" << std::endl;
    std::cout << "2. 提供移动（转移所有权）" << std::endl;
    std::cout << "3. 移动后源对象无效" << std::endl;
    std::cout << "4. 移动操作 noexcept" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    std::cout << "创建文件句柄：" << std::endl;
    FileHandle file1("data.txt");
    std::cout << "file1.isValid() = " << std::boolalpha << file1.isValid() << std::endl;

    std::cout << "\n移动到 file2：" << std::endl;
    FileHandle file2 = std::move(file1);
    std::cout << "file1.isValid() = " << file1.isValid() << std::endl;
    std::cout << "file2.isValid() = " << file2.isValid() << std::endl;

    std::cout << "\n存储到容器：" << std::endl;
    std::vector<FileHandle> files;
    files.push_back(std::move(file2));
    files.emplace_back("another.txt");
    std::cout << "容器中有 " << files.size() << " 个文件句柄" << std::endl;

    std::cout << "\n⭐ 移动语义让独占资源也能高效管理" << std::endl;

    std::cout << "\n清理：" << std::endl;
}

// 示例 2: Pimpl 惯用法
class WidgetImpl {
public:
    WidgetImpl() : data_(100, 0) {
        std::cout << "  [构造] WidgetImpl" << std::endl;
    }

    ~WidgetImpl() {
        std::cout << "  [析构] WidgetImpl" << std::endl;
    }

    void doWork() {
        std::cout << "  Working with " << data_.size() << " elements" << std::endl;
    }

private:
    std::vector<int> data_;
    // 更多私有成员...
};

class Widget {
public:
    Widget() : pImpl_(std::make_unique<WidgetImpl>()) {
        std::cout << "  [构造] Widget" << std::endl;
    }

    ~Widget() {
        std::cout << "  [析构] Widget" << std::endl;
    }

    // 必须在 .cpp 中定义（WidgetImpl 完整类型可见）
    // 这里为了示例，使用 default
    Widget(Widget&&) noexcept = default;
    Widget& operator=(Widget&&) noexcept = default;

    // 禁用拷贝（除非实现深拷贝）
    Widget(const Widget&) = delete;
    Widget& operator=(const Widget&) = delete;

    void doWork() { pImpl_->doWork(); }

private:
    std::unique_ptr<WidgetImpl> pImpl_;
};

void demonstratePimpl() {
    printSeparator("Pimpl 惯用法与移动");

    std::cout << "Pimpl (Pointer to Implementation) 模式：" << std::endl << std::endl;

    std::cout << "优点：" << std::endl;
    std::cout << "  • 隐藏实现细节" << std::endl;
    std::cout << "  • 减少编译依赖" << std::endl;
    std::cout << "  • 加快编译速度" << std::endl;
    std::cout << "  • 二进制兼容性" << std::endl;

    std::cout << "\n--- 与移动语义结合 ---" << std::endl << std::endl;

    std::cout << "class Widget {" << std::endl;
    std::cout << "    unique_ptr<WidgetImpl> pImpl_;" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    Widget(Widget&&) noexcept = default;  // 自动移动 unique_ptr" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    std::cout << "创建 Widget：" << std::endl;
    Widget w1;
    w1.doWork();

    std::cout << "\n移动 Widget：" << std::endl;
    Widget w2 = std::move(w1);
    w2.doWork();

    std::cout << "\n⭐ unique_ptr + 移动语义 = 完美的 Pimpl" << std::endl;

    std::cout << "\n清理：" << std::endl;
}

// 示例 3: 构建器模式
class ConfigBuilder {
public:
    ConfigBuilder() = default;

    // 返回 *this，支持链式调用
    ConfigBuilder& setHost(std::string host) {
        host_ = std::move(host);
        return *this;
    }

    ConfigBuilder& setPort(int port) {
        port_ = port;
        return *this;
    }

    ConfigBuilder& setTimeout(int timeout) {
        timeout_ = timeout;
        return *this;
    }

    // 移动构造，允许返回构建器
    ConfigBuilder(ConfigBuilder&&) noexcept = default;
    ConfigBuilder& operator=(ConfigBuilder&&) noexcept = default;

    std::string host_;
    int port_ = 8080;
    int timeout_ = 30;
};

void demonstrateBuilder() {
    printSeparator("构建器模式与移动");

    std::cout << "构建器模式 (Builder Pattern)：" << std::endl << std::endl;

    std::cout << "--- 传统方式 ---" << std::endl << std::endl;

    std::cout << "ConfigBuilder builder;" << std::endl;
    std::cout << "builder.setHost(\"localhost\");" << std::endl;
    std::cout << "builder.setPort(8080);" << std::endl;
    std::cout << "Config config = builder.build();" << std::endl;

    std::cout << "\n--- 移动优化方式 ---" << std::endl << std::endl;

    auto createBuilder = []() -> ConfigBuilder {
        ConfigBuilder builder;
        builder.setHost("example.com")
               .setPort(443)
               .setTimeout(60);
        return builder;  // 自动移动
    };

    std::cout << "auto builder = createBuilder();  // 函数返回，自动移动" << std::endl;
    ConfigBuilder builder = createBuilder();

    std::cout << "\n配置：" << std::endl;
    std::cout << "  host: " << builder.host_ << std::endl;
    std::cout << "  port: " << builder.port_ << std::endl;
    std::cout << "  timeout: " << builder.timeout_ << std::endl;

    std::cout << "\n⭐ 移动语义让工厂函数返回大对象变得高效" << std::endl;
}

// 示例 4: 缓存优化
class LargeObject {
public:
    explicit LargeObject(size_t size) : data_(size) {
        std::cout << "  [创建 LargeObject] 大小: " << size << std::endl;
    }

    LargeObject(const LargeObject& other) : data_(other.data_) {
        std::cout << "  [拷贝 LargeObject] 大小: " << data_.size() << std::endl;
    }

    LargeObject(LargeObject&& other) noexcept : data_(std::move(other.data_)) {
        std::cout << "  [移动 LargeObject] 大小: " << data_.size() << std::endl;
    }

    size_t size() const { return data_.size(); }

private:
    std::vector<int> data_;
};

class Cache {
public:
    void store(std::string key, LargeObject obj) {
        std::cout << "  存储到缓存: " << key << std::endl;
        cache_[std::move(key)] = std::move(obj);
    }

    LargeObject retrieve(const std::string& key) {
        std::cout << "  从缓存取出: " << key << std::endl;
        auto it = cache_.find(key);
        if (it != cache_.end()) {
            return std::move(it->second);  // 移动返回
        }
        return LargeObject(0);
    }

private:
    std::map<std::string, LargeObject> cache_;
};

void demonstrateCache() {
    printSeparator("缓存系统优化");

    std::cout << "场景：缓存大对象，避免不必要的拷贝" << std::endl << std::endl;

    std::cout << "--- 使用移动语义 ---" << std::endl << std::endl;

    Cache cache;

    std::cout << "1. 创建大对象：" << std::endl;
    LargeObject obj(1000000);

    std::cout << "\n2. 移动存储到缓存（避免拷贝）：" << std::endl;
    cache.store("data1", std::move(obj));

    std::cout << "\n3. 直接构造并存储：" << std::endl;
    cache.store("data2", LargeObject(500000));

    std::cout << "\n4. 从缓存取出（移动返回）：" << std::endl;
    LargeObject retrieved = cache.retrieve("data1");
    std::cout << "取出的对象大小: " << retrieved.size() << std::endl;

    std::cout << "\n⭐ 性能提升：" << std::endl;
    std::cout << "  • 避免大对象拷贝" << std::endl;
    std::cout << "  • 减少内存分配" << std::endl;
    std::cout << "  • 提高缓存效率" << std::endl;
}

// 示例 5: 任务队列
class Task {
public:
    explicit Task(std::string name) : name_(std::move(name)) {
        std::cout << "  [创建任务] " << name_ << std::endl;
    }

    Task(Task&& other) noexcept : name_(std::move(other.name_)) {
        std::cout << "  [移动任务] " << name_ << std::endl;
    }

    void execute() const {
        std::cout << "  [执行任务] " << name_ << std::endl;
    }

    const std::string& name() const { return name_; }

private:
    std::string name_;
    // 可能包含更多资源：函数对象、数据等
};

class TaskQueue {
public:
    void enqueue(Task task) {
        tasks_.push_back(std::move(task));
        std::cout << "    任务入队" << std::endl;
    }

    Task dequeue() {
        if (!tasks_.empty()) {
            Task task = std::move(tasks_.back());
            tasks_.pop_back();
            std::cout << "    任务出队" << std::endl;
            return task;
        }
        return Task("empty");
    }

    size_t size() const { return tasks_.size(); }

private:
    std::vector<Task> tasks_;
};

void demonstrateTaskQueue() {
    printSeparator("任务队列系统");

    std::cout << "场景：高性能任务调度系统" << std::endl << std::endl;

    std::cout << "--- 使用移动语义 ---" << std::endl << std::endl;

    TaskQueue queue;

    std::cout << "1. 添加任务到队列：" << std::endl;
    queue.enqueue(Task("Download"));
    queue.enqueue(Task("Process"));
    queue.enqueue(Task("Upload"));

    std::cout << "\n队列大小: " << queue.size() << std::endl;

    std::cout << "\n2. 处理任务：" << std::endl;
    while (queue.size() > 0) {
        Task task = queue.dequeue();
        task.execute();
    }

    std::cout << "\n⭐ 优势：" << std::endl;
    std::cout << "  • 任务对象高效转移" << std::endl;
    std::cout << "  • 避免拷贝开销" << std::endl;
    std::cout << "  • 适合高并发场景" << std::endl;
}

// 示例 6: 性能对比
void demonstratePerformance() {
    printSeparator("性能对比测试");

    std::cout << "测试：vector<string> 的拷贝 vs 移动" << std::endl << std::endl;

    const size_t SIZE = 100000;

    // 准备数据
    std::vector<std::string> source;
    for (size_t i = 0; i < SIZE; ++i) {
        source.push_back("String_" + std::to_string(i));
    }

    std::cout << "源数据：" << SIZE << " 个字符串" << std::endl;

    // 测试拷贝
    {
        auto start = std::chrono::high_resolution_clock::now();
        std::vector<std::string> dest = source;  // 拷贝
        auto end = std::chrono::high_resolution_clock::now();

        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        std::cout << "\n拷贝耗时: " << duration.count() << " 微秒" << std::endl;
    }

    // 测试移动
    {
        std::vector<std::string> temp = source;  // 先拷贝一份用于移动
        auto start = std::chrono::high_resolution_clock::now();
        std::vector<std::string> dest = std::move(temp);  // 移动
        auto end = std::chrono::high_resolution_clock::now();

        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        std::cout << "移动耗时: " << duration.count() << " 微秒" << std::endl;
    }

    std::cout << "\n⭐ 移动通常比拷贝快几个数量级！" << std::endl;
}

void demonstrateCommonMistakes() {
    printSeparator("常见错误与解决方案");

    std::cout << "--- 错误 1: 移动后继续使用 ---" << std::endl << std::endl;

    std::cout << "❌ 错误代码：" << std::endl;
    std::cout << "string s1 = \"Hello\";" << std::endl;
    std::cout << "string s2 = std::move(s1);" << std::endl;
    std::cout << "cout << s1;  // 危险！s1 状态未定义" << std::endl;

    std::cout << "\n✅ 正确做法：" << std::endl;
    std::cout << "移动后不要使用原对象，或者重新赋值" << std::endl;

    std::cout << "\n--- 错误 2: 对 const 对象使用 move ---" << std::endl << std::endl;

    std::cout << "❌ 错误代码：" << std::endl;
    std::cout << "const string s1 = \"Hello\";" << std::endl;
    std::cout << "string s2 = std::move(s1);  // 实际调用拷贝构造！" << std::endl;

    std::cout << "\n✅ 正确做法：" << std::endl;
    std::cout << "const 对象不能移动，只能拷贝" << std::endl;

    std::cout << "\n--- 错误 3: 返回局部变量时使用 move ---" << std::endl << std::endl;

    std::cout << "❌ 错误代码：" << std::endl;
    std::cout << "Widget create() {" << std::endl;
    std::cout << "    Widget w;" << std::endl;
    std::cout << "    return std::move(w);  // 阻止 RVO！" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n✅ 正确做法：" << std::endl;
    std::cout << "Widget create() {" << std::endl;
    std::cout << "    Widget w;" << std::endl;
    std::cout << "    return w;  // 编译器自动优化" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 错误 4: 万能引用当右值引用 ---" << std::endl << std::endl;

    std::cout << "❌ 混淆代码：" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void func(T&& param) {" << std::endl;
    std::cout << "    other(param);  // param 是左值！" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n✅ 正确做法：" << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void func(T&& param) {" << std::endl;
    std::cout << "    other(std::forward<T>(param));  // 完美转发" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 错误 5: 忘记 noexcept ---" << std::endl << std::endl;

    std::cout << "❌ 低效代码：" << std::endl;
    std::cout << "class MyClass {" << std::endl;
    std::cout << "    MyClass(MyClass&&);  // 没有 noexcept" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << "// vector 扩容时会拷贝而非移动！" << std::endl;

    std::cout << "\n✅ 高效代码：" << std::endl;
    std::cout << "class MyClass {" << std::endl;
    std::cout << "    MyClass(MyClass&&) noexcept;  // 标记 noexcept" << std::endl;
    std::cout << "};" << std::endl;
}

void demonstrateBestPracticesSummary() {
    printSeparator("最佳实践总结");

    std::cout << "⭐ 移动语义设计原则：" << std::endl << std::endl;

    std::cout << "1. 资源管理类" << std::endl;
    std::cout << "   • 禁用拷贝" << std::endl;
    std::cout << "   • 提供 noexcept 移动" << std::endl;
    std::cout << "   • 使用 = delete 和 = default" << std::endl;

    std::cout << "\n2. 值语义类" << std::endl;
    std::cout << "   • 同时提供拷贝和移动" << std::endl;
    std::cout << "   • 移动应比拷贝高效" << std::endl;
    std::cout << "   • 移动操作 noexcept" << std::endl;

    std::cout << "\n3. 函数参数" << std::endl;
    std::cout << "   • 传入：按值或 const 引用" << std::endl;
    std::cout << "   • 如果会存储：按值 + std::move" << std::endl;
    std::cout << "   • 转发：万能引用 + std::forward" << std::endl;

    std::cout << "\n4. 函数返回" << std::endl;
    std::cout << "   • 按值返回局部对象" << std::endl;
    std::cout << "   • 不要对局部变量 std::move" << std::endl;
    std::cout << "   • 信任编译器优化（RVO/NRVO）" << std::endl;

    std::cout << "\n5. 容器操作" << std::endl;
    std::cout << "   • push_back(std::move(obj)) 转移所有权" << std::endl;
    std::cout << "   • emplace_back(args...) 就地构造" << std::endl;
    std::cout << "   • 优先使用 emplace 系列函数" << std::endl;

    std::cout << "\n6. 性能优化" << std::endl;
    std::cout << "   • 避免不必要的拷贝" << std::endl;
    std::cout << "   • 使用移动代替交换" << std::endl;
    std::cout << "   • 利用 std::move_if_noexcept" << std::endl;

    std::cout << "\n7. 异常安全" << std::endl;
    std::cout << "   • 移动操作必须 noexcept" << std::endl;
    std::cout << "   • 移动失败应 terminate" << std::endl;
    std::cout << "   • 不在移动中分配资源" << std::endl;

    std::cout << "\n\n⭐ 记忆清单：" << std::endl;
    std::cout << "  ✅ 移动操作标记 noexcept" << std::endl;
    std::cout << "  ✅ 返回局部变量不用 std::move" << std::endl;
    std::cout << "  ✅ 转移资源时用 std::move" << std::endl;
    std::cout << "  ✅ 完美转发用 std::forward" << std::endl;
    std::cout << "  ✅ 移动后不使用原对象" << std::endl;
    std::cout << "  ✅ const 对象不能移动" << std::endl;
    std::cout << "  ✅ 信任编译器优化" << std::endl;
    std::cout << "  ✅ 理解左值/右值区别" << std::endl;

    std::cout << "\n\n⭐ 何时使用移动语义？" << std::endl;
    std::cout << "  • 管理独占资源（文件、连接）" << std::endl;
    std::cout << "  • 转移大对象（容器、字符串）" << std::endl;
    std::cout << "  • 实现高性能系统（缓存、队列）" << std::endl;
    std::cout << "  • 工厂函数返回对象" << std::endl;
    std::cout << "  • 容器重新分配" << std::endl;
    std::cout << "  • 任何想避免拷贝的场景" << std::endl;

    std::cout << "\n\n⭐ 移动语义的价值：" << std::endl;
    std::cout << "  • 性能：避免不必要的拷贝" << std::endl;
    std::cout << "  • 安全：明确资源所有权" << std::endl;
    std::cout << "  • 表达：代码意图清晰" << std::endl;
    std::cout << "  • 现代：C++11 最重要特性之一" << std::endl;
}

int main() {
    std::cout << "=== C++11: 移动语义实战应用 ===" << std::endl;

    demonstrateResourceHandle();
    demonstratePimpl();
    demonstrateBuilder();
    demonstrateCache();
    demonstrateTaskQueue();
    demonstratePerformance();
    demonstrateCommonMistakes();
    demonstrateBestPracticesSummary();

    std::cout << "\n\n=== 移动语义完整总结 ===" << std::endl;
    std::cout << "1. 移动语义让资源管理更高效、更安全" << std::endl;
    std::cout << "2. 左值/右值是理解移动的基础" << std::endl;
    std::cout << "3. std::move 只是类型转换，不做实际移动" << std::endl;
    std::cout << "4. 移动操作应该是 noexcept" << std::endl;
    std::cout << "5. 容器和算法自动利用移动优化" << std::endl;
    std::cout << "6. 返回值优化（RVO/NRVO）优于移动" << std::endl;
    std::cout << "7. 万能引用和完美转发是高级话题" << std::endl;
    std::cout << "8. 移动语义是现代 C++ 的核心特性" << std::endl;
    std::cout << "\n恭喜！你已经掌握了 C++11 移动语义的全部内容！" << std::endl;

    return 0;
}
