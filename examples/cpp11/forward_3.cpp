/**
 * 示例: cpp11_forward_3.cpp
 * 主题: 工厂函数与完美转发
 *
 * 知识点:
 * - make_unique/make_shared 的实现原理
 * - 工厂函数设计模式
 * - 对象池与完美转发
 * - 延迟初始化
 * - 智能指针工厂
 * - 实际应用案例
 *
 * 编译运行:
 * make cpp11_forward_3
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <map>
#include <functional>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateMakeUnique() {
    printSeparator("make_unique 实现");

    std::cout << "标准库 make_unique (C++14) 的实现：" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "unique_ptr<T> make_unique(Args&&... args) {" << std::endl;
    std::cout << "    return unique_ptr<T>(new T(std::forward<Args>(args)...));" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 实现原理 ---" << std::endl << std::endl;

    std::cout << "1. 接受任意数量的参数：typename... Args" << std::endl;
    std::cout << "2. 万能引用：Args&&... args" << std::endl;
    std::cout << "3. 完美转发：std::forward<Args>(args)..." << std::endl;
    std::cout << "4. 在堆上构造对象：new T(...)" << std::endl;
    std::cout << "5. 返回 unique_ptr" << std::endl;

    std::cout << "\n--- 优势 ---" << std::endl << std::endl;

    std::cout << "相比 unique_ptr<T>(new T(...))：" << std::endl;
    std::cout << "  • 更简洁：make_unique<T>(args...)" << std::endl;
    std::cout << "  • 异常安全：避免内存泄漏" << std::endl;
    std::cout << "  • 避免重复类型：不用写两次 T" << std::endl;
}

// 自定义 make_unique (C++11 没有)
template<typename T, typename... Args>
std::unique_ptr<T> my_make_unique(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

// 示例类
class Widget {
public:
    Widget() {
        std::cout << "  [构造] Widget()" << std::endl;
    }

    explicit Widget(std::string name) : name_(std::move(name)) {
        std::cout << "  [构造] Widget(\"" << name_ << "\")" << std::endl;
    }

    Widget(std::string name, int value)
        : name_(std::move(name)), value_(value) {
        std::cout << "  [构造] Widget(\"" << name_ << "\", " << value_ << ")" << std::endl;
    }

    Widget(const Widget& other)
        : name_(other.name_), value_(other.value_) {
        std::cout << "  [拷贝构造] Widget" << std::endl;
    }

    Widget(Widget&& other) noexcept
        : name_(std::move(other.name_)), value_(other.value_) {
        std::cout << "  [移动构造] Widget" << std::endl;
    }

    ~Widget() {
        std::cout << "  [析构] Widget: " << name_ << std::endl;
    }

    const std::string& name() const { return name_; }
    int value() const { return value_; }

private:
    std::string name_;
    int value_ = 0;
};

void demonstrateMakeUniqueUsage() {
    printSeparator("make_unique 使用示例");

    std::cout << "--- 各种构造方式 ---" << std::endl << std::endl;

    std::cout << "1. 默认构造：" << std::endl;
    auto p1 = my_make_unique<Widget>();
    std::cout << std::endl;

    std::cout << "2. 单参数构造：" << std::endl;
    auto p2 = my_make_unique<Widget>("Single");
    std::cout << std::endl;

    std::cout << "3. 多参数构造：" << std::endl;
    auto p3 = my_make_unique<Widget>("Multi", 42);
    std::cout << std::endl;

    std::cout << "4. 转发左值：" << std::endl;
    std::string name = "Lvalue";
    auto p4 = my_make_unique<Widget>(name);  // 拷贝
    std::cout << "name 仍然有效: \"" << name << "\"" << std::endl;
    std::cout << std::endl;

    std::cout << "5. 转发右值：" << std::endl;
    auto p5 = my_make_unique<Widget>(std::move(name));  // 移动
    std::cout << "name 被移走: \"" << name << "\"" << std::endl;

    std::cout << "\n析构：" << std::endl;
}

void demonstrateMakeShared() {
    printSeparator("make_shared 实现");

    std::cout << "make_shared 更复杂，但原理相似：" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "shared_ptr<T> make_shared(Args&&... args) {" << std::endl;
    std::cout << "    // 分配一块内存：对象 + 控制块" << std::endl;
    std::cout << "    // 就地构造对象：T(std::forward<Args>(args)...)" << std::endl;
    std::cout << "    // 返回 shared_ptr" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 额外优势 ---" << std::endl << std::endl;

    std::cout << "相比 shared_ptr<T>(new T(...))：" << std::endl;
    std::cout << "  • 一次分配：对象和控制块在一起" << std::endl;
    std::cout << "  • 更高效：减少内存分配次数" << std::endl;
    std::cout << "  • 更好的缓存局部性" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    std::cout << "auto sp1 = make_shared<Widget>();" << std::endl;
    auto sp1 = std::make_shared<Widget>();

    std::cout << "\nauto sp2 = make_shared<Widget>(\"Shared\", 100);" << std::endl;
    auto sp2 = std::make_shared<Widget>("Shared", 100);

    std::cout << "\nsp1.use_count() = " << sp1.use_count() << std::endl;
    std::cout << "sp2.use_count() = " << sp2.use_count() << std::endl;

    std::cout << "\n析构：" << std::endl;
}

// 通用工厂函数
template<typename T, typename... Args>
T* create_raw(Args&&... args) {
    return new T(std::forward<Args>(args)...);
}

template<typename T, typename... Args>
std::unique_ptr<T> create_unique(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

template<typename T, typename... Args>
std::shared_ptr<T> create_shared(Args&&... args) {
    return std::make_shared<T>(std::forward<Args>(args)...);
}

void demonstrateGenericFactory() {
    printSeparator("通用工厂函数");

    std::cout << "设计通用的对象创建接口：" << std::endl << std::endl;

    std::cout << "--- 三种工厂 ---" << std::endl << std::endl;

    std::cout << "1. 原始指针工厂：" << std::endl;
    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "T* create_raw(Args&&... args) {" << std::endl;
    std::cout << "    return new T(std::forward<Args>(args)...);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n2. unique_ptr 工厂：" << std::endl;
    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "unique_ptr<T> create_unique(Args&&... args);" << std::endl;

    std::cout << "\n3. shared_ptr 工厂：" << std::endl;
    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "shared_ptr<T> create_shared(Args&&... args);" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    std::cout << "创建 unique_ptr<Widget>：" << std::endl;
    auto up = create_unique<Widget>("UniqueWidget", 10);

    std::cout << "\n创建 shared_ptr<Widget>：" << std::endl;
    auto sp = create_shared<Widget>("SharedWidget", 20);

    std::cout << "\n⭐ 工厂函数统一对象创建接口" << std::endl;

    std::cout << "\n析构：" << std::endl;
}

// 对象池
template<typename T>
class ObjectPool {
public:
    template<typename... Args>
    std::shared_ptr<T> acquire(Args&&... args) {
        if (!pool_.empty()) {
            std::cout << "  [对象池] 复用对象" << std::endl;
            auto ptr = pool_.back();
            pool_.pop_back();
            return ptr;
        }

        std::cout << "  [对象池] 创建新对象" << std::endl;
        return std::make_shared<T>(std::forward<Args>(args)...);
    }

    void release(std::shared_ptr<T> ptr) {
        std::cout << "  [对象池] 归还对象" << std::endl;
        pool_.push_back(std::move(ptr));
    }

    size_t size() const { return pool_.size(); }

private:
    std::vector<std::shared_ptr<T>> pool_;
};

void demonstrateObjectPool() {
    printSeparator("对象池与完美转发");

    std::cout << "场景：频繁创建/销毁对象，使用对象池优化" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "class ObjectPool {" << std::endl;
    std::cout << "    template<typename... Args>" << std::endl;
    std::cout << "    shared_ptr<T> acquire(Args&&... args) {" << std::endl;
    std::cout << "        if (!pool_.empty()) {" << std::endl;
    std::cout << "            return pool_.pop();" << std::endl;
    std::cout << "        }" << std::endl;
    std::cout << "        return make_shared<T>(std::forward<Args>(args)...);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    ObjectPool<Widget> pool;

    std::cout << "1. 第一次获取（创建新对象）：" << std::endl;
    auto w1 = pool.acquire("Widget1", 100);

    std::cout << "\n2. 归还到池：" << std::endl;
    pool.release(w1);
    std::cout << "池大小: " << pool.size() << std::endl;

    std::cout << "\n3. 再次获取（复用）：" << std::endl;
    auto w2 = pool.acquire("Widget2", 200);

    std::cout << "\n⭐ 对象池减少了内存分配开销" << std::endl;
}

// 延迟初始化
template<typename T>
class LazyInit {
public:
    template<typename... Args>
    T& get(Args&&... args) {
        if (!ptr_) {
            std::cout << "  [LazyInit] 首次访问，创建对象" << std::endl;
            ptr_ = std::make_unique<T>(std::forward<Args>(args)...);
        } else {
            std::cout << "  [LazyInit] 返回已存在的对象" << std::endl;
        }
        return *ptr_;
    }

    bool isInitialized() const { return ptr_ != nullptr; }

private:
    std::unique_ptr<T> ptr_;
};

void demonstrateLazyInit() {
    printSeparator("延迟初始化");

    std::cout << "场景：对象创建开销大，延迟到首次使用" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "class LazyInit {" << std::endl;
    std::cout << "    template<typename... Args>" << std::endl;
    std::cout << "    T& get(Args&&... args) {" << std::endl;
    std::cout << "        if (!ptr_) {" << std::endl;
    std::cout << "            ptr_ = make_unique<T>(std::forward<Args>(args)...);" << std::endl;
    std::cout << "        }" << std::endl;
    std::cout << "        return *ptr_;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    LazyInit<Widget> lazy;

    std::cout << "创建 LazyInit 对象" << std::endl;
    std::cout << "isInitialized() = " << std::boolalpha << lazy.isInitialized() << std::endl;

    std::cout << "\n第一次访问：" << std::endl;
    Widget& w1 = lazy.get("LazyWidget", 300);
    std::cout << "Widget name: " << w1.name() << std::endl;

    std::cout << "\n第二次访问：" << std::endl;
    Widget& w2 = lazy.get("AnotherName", 400);  // 参数被忽略
    std::cout << "Widget name: " << w2.name() << " (没有重新创建)" << std::endl;

    std::cout << "\n⭐ 延迟初始化延后了开销" << std::endl;
}

// 工厂注册表
class WidgetFactory {
public:
    using Creator = std::function<std::unique_ptr<Widget>()>;

    static void registerCreator(const std::string& type, Creator creator) {
        std::cout << "  [工厂] 注册类型: " << type << std::endl;
        creators_[type] = std::move(creator);
    }

    template<typename... Args>
    static std::unique_ptr<Widget> create(const std::string& type, Args&&... args) {
        auto it = creators_.find(type);
        if (it != creators_.end()) {
            std::cout << "  [工厂] 创建类型: " << type << std::endl;
            // 简化版：不转发参数
            return it->second();
        }
        std::cout << "  [工厂] 未知类型: " << type << std::endl;
        return nullptr;
    }

private:
    static std::map<std::string, Creator> creators_;
};

std::map<std::string, WidgetFactory::Creator> WidgetFactory::creators_;

void demonstrateFactoryRegistry() {
    printSeparator("工厂注册表");

    std::cout << "场景：根据类型字符串动态创建对象" << std::endl << std::endl;

    std::cout << "--- 注册工厂 ---" << std::endl << std::endl;

    WidgetFactory::registerCreator("default", []() {
        return std::make_unique<Widget>();
    });

    WidgetFactory::registerCreator("named", []() {
        return std::make_unique<Widget>("NamedWidget");
    });

    std::cout << "\n--- 使用工厂 ---" << std::endl << std::endl;

    std::cout << "创建 default 类型：" << std::endl;
    auto w1 = WidgetFactory::create("default");

    std::cout << "\n创建 named 类型：" << std::endl;
    auto w2 = WidgetFactory::create("named");

    std::cout << "\n创建未知类型：" << std::endl;
    auto w3 = WidgetFactory::create("unknown");
    std::cout << "结果: " << (w3 ? "成功" : "失败") << std::endl;

    std::cout << "\n⭐ 工厂注册表实现插件式扩展" << std::endl;

    std::cout << "\n析构：" << std::endl;
}

void demonstratePracticalExample() {
    printSeparator("实际应用：HTTP 客户端工厂");

    std::cout << "场景：根据配置创建不同类型的 HTTP 客户端" << std::endl << std::endl;

    std::cout << "--- 设计 ---" << std::endl << std::endl;

    std::cout << "class HttpClient {" << std::endl;
    std::cout << "    virtual void request(const string& url) = 0;" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;
    std::cout << "class SimpleHttpClient : public HttpClient { ... };" << std::endl;
    std::cout << "class SecureHttpClient : public HttpClient { ... };" << std::endl;

    std::cout << "\n--- 工厂函数 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "unique_ptr<HttpClient> createHttpClient(Args&&... args) {" << std::endl;
    std::cout << "    return make_unique<T>(std::forward<Args>(args)...);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "// 创建简单客户端" << std::endl;
    std::cout << "auto simple = createHttpClient<SimpleHttpClient>();" << std::endl;

    std::cout << "\n// 创建安全客户端，传递证书路径" << std::endl;
    std::cout << "auto secure = createHttpClient<SecureHttpClient>(\"/path/to/cert.pem\");" << std::endl;

    std::cout << "\n⭐ 完美转发让工厂函数通用且高效" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("工厂函数最佳实践");

    std::cout << "✅ 使用工厂函数：" << std::endl << std::endl;

    std::cout << "1. 优先使用 make_unique/make_shared" << std::endl;
    std::cout << "   auto p = make_unique<T>(args...);  // 而不是 new" << std::endl;

    std::cout << "\n2. 封装复杂的创建逻辑" << std::endl;
    std::cout << "   template<typename T, typename... Args>" << std::endl;
    std::cout << "   unique_ptr<T> createWithLogging(Args&&... args) {" << std::endl;
    std::cout << "       log(\"Creating object\");" << std::endl;
    std::cout << "       return make_unique<T>(std::forward<Args>(args)...);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n3. 返回智能指针，明确所有权" << std::endl;
    std::cout << "   • unique_ptr: 独占所有权" << std::endl;
    std::cout << "   • shared_ptr: 共享所有权" << std::endl;

    std::cout << "\n4. 使用工厂注册表实现扩展" << std::endl;
    std::cout << "   • 插件系统" << std::endl;
    std::cout << "   • 反序列化" << std::endl;
    std::cout << "   • 策略模式" << std::endl;

    std::cout << "\n5. 结合对象池优化性能" << std::endl;
    std::cout << "   • 频繁创建/销毁的对象" << std::endl;
    std::cout << "   • 减少内存分配" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. make_shared 的限制" << std::endl;
    std::cout << "   • 不能使用自定义删除器" << std::endl;
    std::cout << "   • weak_ptr 会延长控制块生命周期" << std::endl;

    std::cout << "\n2. 异常安全" << std::endl;
    std::cout << "   • 工厂函数应该提供强异常保证" << std::endl;
    std::cout << "   • make_xxx 比 new 更安全" << std::endl;

    std::cout << "\n3. 性能考虑" << std::endl;
    std::cout << "   • make_shared 比 shared_ptr(new T) 快" << std::endl;
    std::cout << "   • 一次分配 vs 两次分配" << std::endl;

    std::cout << "\n\n⭐ 记住：" << std::endl;
    std::cout << "  • 工厂函数 + 完美转发 = 灵活且高效" << std::endl;
    std::cout << "  • 优先使用智能指针工厂" << std::endl;
    std::cout << "  • 封装创建逻辑，隐藏实现细节" << std::endl;
    std::cout << "  • 工厂模式是现代 C++ 的核心模式" << std::endl;
}

int main() {
    std::cout << "=== C++11: 工厂函数与完美转发 ===" << std::endl;

    demonstrateMakeUnique();
    demonstrateMakeUniqueUsage();
    demonstrateMakeShared();
    demonstrateGenericFactory();
    demonstrateObjectPool();
    demonstrateLazyInit();
    demonstrateFactoryRegistry();
    demonstratePracticalExample();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. make_unique/make_shared 使用完美转发创建对象" << std::endl;
    std::cout << "2. 工厂函数封装对象创建逻辑" << std::endl;
    std::cout << "3. 完美转发让工厂函数通用且高效" << std::endl;
    std::cout << "4. 对象池配合工厂优化性能" << std::endl;
    std::cout << "5. 延迟初始化延后对象创建开销" << std::endl;
    std::cout << "6. 工厂注册表实现动态对象创建" << std::endl;
    std::cout << "7. make_shared 比 shared_ptr(new T) 更高效" << std::endl;
    std::cout << "8. 工厂模式 + 完美转发是现代 C++ 最佳实践" << std::endl;

    return 0;
}
