/**
 * 示例: cpp11_variadic_4.cpp
 * 主题: 完美转发与参数包
 *
 * 知识点:
 * - 参数包的完美转发
 * - Args&&... 万能引用
 * - std::forward<Args>(args)... 展开
 * - emplace 系列的实现原理
 * - make_shared/make_unique 的实现
 * - 包装器函数
 * - 性能优化
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_variadic_4
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("完美转发与参数包");

    std::cout << "完美转发 (Perfect Forwarding):" << std::endl;
    std::cout << "• 保持参数的值类别（左值/右值）" << std::endl;
    std::cout << "• 保持参数的 const/volatile 属性" << std::endl;
    std::cout << "• 零开销抽象" << std::endl;
    std::cout << "• 可变参数模板的最佳伴侣" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void wrapper(Args&&... args) {  // 万能引用参数包" << std::endl;
    std::cout << "    func(std::forward<Args>(args)...);  // 完美转发" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n关键点:" << std::endl;
    std::cout << "• Args&&... args    每个参数都是万能引用" << std::endl;
    std::cout << "• std::forward<Args>(args)...  展开并转发每个参数" << std::endl;
    std::cout << "• 保持原始参数的所有属性" << std::endl;
}

// ============ 资源类 ============

class Resource {
public:
    Resource(int id, std::string name)
        : id_(id), name_(std::move(name)) {
        std::cout << "  [Resource] 构造: id=" << id_
                  << ", name=" << name_ << std::endl;
    }

    Resource(const Resource& other)
        : id_(other.id_), name_(other.name_) {
        std::cout << "  [Resource] 拷贝构造: " << name_ << std::endl;
    }

    Resource(Resource&& other) noexcept
        : id_(other.id_), name_(std::move(other.name_)) {
        std::cout << "  [Resource] 移动构造: " << name_ << std::endl;
    }

    ~Resource() {
        std::cout << "  [Resource] 析构: " << name_ << std::endl;
    }

    void display() const {
        std::cout << "  Resource[" << id_ << "]: " << name_ << std::endl;
    }

private:
    int id_;
    std::string name_;
};

// ============ 基本完美转发 ============

// 目标函数：重载版本
void process(int& x) {
    std::cout << "  process(int&): " << x << " (左值)" << std::endl;
}

void process(const int& x) {
    std::cout << "  process(const int&): " << x << " (const左值)" << std::endl;
}

void process(int&& x) {
    std::cout << "  process(int&&): " << x << " (右值)" << std::endl;
}

// 不完美转发（错误示例）
template<typename T>
void badWrapper(T arg) {
    std::cout << "badWrapper 调用:" << std::endl;
    process(arg);  // 总是左值
}

// 完美转发（正确示例）
template<typename T>
void goodWrapper(T&& arg) {
    std::cout << "goodWrapper 调用:" << std::endl;
    process(std::forward<T>(arg));  // 保持值类别
}

void demonstratePerfectForwarding() {
    printSeparator("单参数完美转发");

    std::cout << "--- 不完美转发的问题 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void badWrapper(T arg) {" << std::endl;
    std::cout << "    process(arg);  // arg 总是左值！" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n测试:" << std::endl;
    int x = 42;
    badWrapper(x);         // 传入左值
    badWrapper(100);       // 传入右值，但被当作左值处理

    std::cout << "\n--- 完美转发的解决方案 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void goodWrapper(T&& arg) {  // 万能引用" << std::endl;
    std::cout << "    process(std::forward<T>(arg));  // 完美转发" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n测试:" << std::endl;
    goodWrapper(x);        // 保持左值
    goodWrapper(100);      // 保持右值

    std::cout << "\n完美转发保持了参数的值类别" << std::endl;
}

// ============ 多参数完美转发 ============

// 多重载目标函数
void multiProcess(int a, double b) {
    std::cout << "  multiProcess(int, double): " << a << ", " << b << std::endl;
}

void multiProcess(int&& a, std::string&& b) {
    std::cout << "  multiProcess(int&&, string&&): " << a << ", " << b << std::endl;
}

void multiProcess(const int& a, const std::string& b) {
    std::cout << "  multiProcess(const int&, const string&): " << a << ", " << b << std::endl;
}

// 完美转发包装器
template<typename... Args>
void forwardAll(Args&&... args) {
    std::cout << "forwardAll 转发 " << sizeof...(Args) << " 个参数:" << std::endl;
    multiProcess(std::forward<Args>(args)...);
}

void demonstrateVariadicForwarding() {
    printSeparator("可变参数完美转发");

    std::cout << "扩展到可变数量的参数：" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void forwardAll(Args&&... args) {" << std::endl;
    std::cout << "    func(std::forward<Args>(args)...);  // 展开并转发" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 测试 ---" << std::endl << std::endl;

    std::cout << "forwardAll(42, 3.14):" << std::endl;
    forwardAll(42, 3.14);

    std::cout << "\nforwardAll(100, std::string(\"temp\")):" << std::endl;
    forwardAll(100, std::string("temp"));

    int a = 10;
    std::string b = "hello";
    std::cout << "\nforwardAll(a, b):" << std::endl;
    forwardAll(a, b);

    std::cout << "\n每个参数的值类别都被正确保持" << std::endl;
}

// ============ make_unique 实现 ============

namespace my {

template<typename T, typename... Args>
std::unique_ptr<T> make_unique(Args&&... args) {
    return std::unique_ptr<T>(
        new T(std::forward<Args>(args)...)
    );
}

}  // namespace my

void demonstrateMakeUnique() {
    printSeparator("make_unique 实现");

    std::cout << "make_unique 使用完美转发创建 unique_ptr" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "std::unique_ptr<T> make_unique(Args&&... args) {" << std::endl;
    std::cout << "    return std::unique_ptr<T>(" << std::endl;
    std::cout << "        new T(std::forward<Args>(args)...)" << std::endl;
    std::cout << "    );" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "auto ptr1 = my::make_unique<Resource>(1, \"First\"):" << std::endl;
    auto ptr1 = my::make_unique<Resource>(1, "First");
    ptr1->display();

    std::string name = "Second";
    std::cout << "\nauto ptr2 = my::make_unique<Resource>(2, name):" << std::endl;
    auto ptr2 = my::make_unique<Resource>(2, name);
    ptr2->display();

    std::cout << "\nauto ptr3 = my::make_unique<Resource>(3, std::move(name)):" << std::endl;
    auto ptr3 = my::make_unique<Resource>(3, std::move(name));
    ptr3->display();

    std::cout << "\n完美转发避免了不必要的拷贝" << std::endl;
}

// ============ make_shared 实现 ============

namespace my {

template<typename T, typename... Args>
std::shared_ptr<T> make_shared(Args&&... args) {
    return std::shared_ptr<T>(
        new T(std::forward<Args>(args)...)
    );
}

}  // namespace my

void demonstrateMakeShared() {
    printSeparator("make_shared 实现");

    std::cout << "make_shared 也使用完美转发" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "std::shared_ptr<T> make_shared(Args&&... args) {" << std::endl;
    std::cout << "    return std::shared_ptr<T>(" << std::endl;
    std::cout << "        new T(std::forward<Args>(args)...)" << std::endl;
    std::cout << "    );" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "auto ptr1 = my::make_shared<Resource>(10, \"Shared1\"):" << std::endl;
    auto ptr1 = my::make_shared<Resource>(10, "Shared1");

    std::cout << "\nauto ptr2 = ptr1:" << std::endl;
    auto ptr2 = ptr1;
    std::cout << "引用计数: " << ptr1.use_count() << std::endl;

    std::cout << "\n实际的 std::make_shared 更高效（单次分配）" << std::endl;
}

// ============ emplace_back 实现 ============

template<typename T>
class SimpleVector {
public:
    SimpleVector() : data_(nullptr), size_(0), capacity_(0) {}

    ~SimpleVector() {
        clear();
        ::operator delete(data_);
    }

    // 完美转发的 emplace_back
    template<typename... Args>
    void emplace_back(Args&&... args) {
        if (size_ == capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        // 原地构造，完美转发参数
        new (data_ + size_) T(std::forward<Args>(args)...);
        ++size_;
    }

    // 普通的 push_back（对比用）
    void push_back(const T& value) {
        emplace_back(value);
    }

    void push_back(T&& value) {
        emplace_back(std::move(value));
    }

    T& operator[](size_t index) { return data_[index]; }
    const T& operator[](size_t index) const { return data_[index]; }
    size_t size() const { return size_; }

    void clear() {
        for (size_t i = 0; i < size_; ++i) {
            data_[i].~T();
        }
        size_ = 0;
    }

private:
    void reserve(size_t newCapacity) {
        T* newData = static_cast<T*>(::operator new(newCapacity * sizeof(T)));
        for (size_t i = 0; i < size_; ++i) {
            new (newData + i) T(std::move(data_[i]));
            data_[i].~T();
        }
        ::operator delete(data_);
        data_ = newData;
        capacity_ = newCapacity;
    }

    T* data_;
    size_t size_;
    size_t capacity_;
};

void demonstrateEmplace() {
    printSeparator("emplace_back 实现");

    std::cout << "emplace 系列使用完美转发在容器中原地构造" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void emplace_back(Args&&... args) {" << std::endl;
    std::cout << "    // 在预分配的内存中原地构造" << std::endl;
    std::cout << "    new (data_ + size_) T(std::forward<Args>(args)...);" << std::endl;
    std::cout << "    ++size_;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 对比 push_back ---" << std::endl << std::endl;

    SimpleVector<Resource> vec;

    std::cout << "push_back(Resource(1, \"Temp\")):" << std::endl;
    vec.push_back(Resource(1, "Temp"));
    std::cout << "  构造临时对象 -> 移动构造到容器 -> 析构临时对象" << std::endl;

    std::cout << "\nemplace_back(2, \"Direct\"):" << std::endl;
    vec.emplace_back(2, "Direct");
    std::cout << "  直接在容器中构造，零额外开销！" << std::endl;

    std::cout << "\n完美转发让 emplace 避免了临时对象" << std::endl;
}

// ============ 通用工厂函数 ============

template<typename T, typename... Args>
T* createObject(Args&&... args) {
    std::cout << "createObject<" << typeid(T).name() << "> 参数个数: "
              << sizeof...(Args) << std::endl;
    return new T(std::forward<Args>(args)...);
}

void demonstrateFactory() {
    printSeparator("通用工厂函数");

    std::cout << "完美转发让工厂函数支持任意构造参数" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "T* createObject(Args&&... args) {" << std::endl;
    std::cout << "    return new T(std::forward<Args>(args)...);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "createObject<Resource>(100, \"Factory1\"):" << std::endl;
    auto* res1 = createObject<Resource>(100, "Factory1");
    res1->display();
    delete res1;

    std::string name = "Factory2";
    std::cout << "\ncreateObject<Resource>(200, name):" << std::endl;
    auto* res2 = createObject<Resource>(200, name);
    res2->display();
    delete res2;

    std::cout << "\n一个工厂函数适用于所有构造方式" << std::endl;
}

// ============ 函数包装器 ============

template<typename Func, typename... Args>
class CallWrapper {
public:
    CallWrapper(Func func, Args&&... args)
        : func_(func), args_(std::forward<Args>(args)...) {}

    auto operator()() {
        return std::apply(func_, args_);
    }

private:
    Func func_;
    std::tuple<Args...> args_;
};

template<typename Func, typename... Args>
auto makeWrapper(Func func, Args&&... args) {
    return CallWrapper<Func, Args...>(func, std::forward<Args>(args)...);
}

void demoFunction(int a, std::string b, double c) {
    std::cout << "  demoFunction(" << a << ", " << b << ", " << c << ")" << std::endl;
}

void demonstrateWrapper() {
    printSeparator("函数包装器");

    std::cout << "完美转发可以实现参数绑定和延迟调用" << std::endl << std::endl;

    std::cout << "--- 实现概念 ---" << std::endl << std::endl;

    std::cout << "template<typename Func, typename... Args>" << std::endl;
    std::cout << "class CallWrapper {" << std::endl;
    std::cout << "    std::tuple<Args...> args_;  // 存储参数" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    CallWrapper(Func func, Args&&... args)" << std::endl;
    std::cout << "        : args_(std::forward<Args>(args)...) {}" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "auto wrapper = makeWrapper(demoFunction, 42, \"hello\", 3.14);" << std::endl;
    auto wrapper = makeWrapper(demoFunction, 42, "hello", 3.14);

    std::cout << "wrapper():  // 延迟调用" << std::endl;
    wrapper();

    std::cout << "\n类似 std::bind 的功能" << std::endl;
}

// ============ 性能测试 ============

struct Heavy {
    int data[1000];
    Heavy() { std::cout << "  [Heavy] 默认构造" << std::endl; }
    Heavy(int x) { std::cout << "  [Heavy] 构造(int)" << std::endl; data[0] = x; }
    Heavy(const Heavy&) { std::cout << "  [Heavy] 拷贝构造" << std::endl; }
    Heavy(Heavy&&) noexcept { std::cout << "  [Heavy] 移动构造" << std::endl; }
};

// 不使用完美转发
template<typename T>
T* badCreate(T arg) {
    return new T(arg);  // 参数拷贝
}

// 使用完美转发
template<typename T, typename... Args>
T* goodCreate(Args&&... args) {
    return new T(std::forward<Args>(args)...);
}

void demonstratePerformance() {
    printSeparator("性能对比");

    std::cout << "完美转发可以避免不必要的拷贝和移动" << std::endl << std::endl;

    std::cout << "--- 不使用完美转发 ---" << std::endl << std::endl;
    std::cout << "badCreate(Heavy(42)):" << std::endl;
    auto* h1 = badCreate(Heavy(42));
    delete h1;
    std::cout << "  构造临时对象 -> 移动到参数 -> 拷贝到目标" << std::endl;

    std::cout << "\n--- 使用完美转发 ---" << std::endl << std::endl;
    std::cout << "goodCreate<Heavy>(42):" << std::endl;
    auto* h2 = goodCreate<Heavy>(42);
    delete h2;
    std::cout << "  直接构造，零额外开销！" << std::endl;

    std::cout << "\n完美转发是现代C++高性能代码的基础" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 包装器函数总是使用完美转发" << std::endl;
    std::cout << "   template<typename... Args>" << std::endl;
    std::cout << "   void wrapper(Args&&... args) {" << std::endl;
    std::cout << "       func(std::forward<Args>(args)...);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n2. 工厂函数使用完美转发" << std::endl;
    std::cout << "   template<typename T, typename... Args>" << std::endl;
    std::cout << "   T* create(Args&&... args) {" << std::endl;
    std::cout << "       return new T(std::forward<Args>(args)...);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n3. 容器的 emplace 系列" << std::endl;
    std::cout << "   vec.emplace_back(args...);  // 优于 push_back" << std::endl;
    std::cout << "   map.emplace(key, value);    // 优于 insert" << std::endl;

    std::cout << "\n4. 智能指针工厂函数" << std::endl;
    std::cout << "   auto ptr = make_unique<T>(args...);" << std::endl;
    std::cout << "   auto ptr = make_shared<T>(args...);" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 万能引用 (Universal Reference)" << std::endl;
    std::cout << "   • T&& 在模板参数推导中是万能引用" << std::endl;
    std::cout << "   • 可以绑定左值或右值" << std::endl;

    std::cout << "\n2. 必须配合 std::forward" << std::endl;
    std::cout << "   • 仅 Args&&... args 不够" << std::endl;
    std::cout << "   • 必须 std::forward<Args>(args)..." << std::endl;

    std::cout << "\n3. 展开语法" << std::endl;
    std::cout << "   • std::forward<Args>(args)... 展开整个表达式" << std::endl;
    std::cout << "   • 不是 std::forward<Args...>(args...)" << std::endl;

    std::cout << "\n4. 避免多次转发" << std::endl;
    std::cout << "   • forward 只能调用一次" << std::endl;
    std::cout << "   • 第二次调用时对象已被移动" << std::endl;

    std::cout << "\n5. 返回值优化 (RVO)" << std::endl;
    std::cout << "   • 返回局部对象不要 forward" << std::endl;
    std::cout << "   • return obj; 而不是 return std::forward<T>(obj);" << std::endl;

    std::cout << "\n\n💡 应用场景:" << std::endl;
    std::cout << "  • 工厂函数和工厂类" << std::endl;
    std::cout << "  • 包装器函数" << std::endl;
    std::cout << "  • 容器的 emplace 系列" << std::endl;
    std::cout << "  • make_unique/make_shared" << std::endl;
    std::cout << "  • 线程和异步任务" << std::endl;
    std::cout << "  • 任何需要转发参数的场景" << std::endl;

    std::cout << "\n完美转发是现代C++的核心技术！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 完美转发与参数包 ===" << std::endl;

    demonstrateBasicConcept();
    demonstratePerfectForwarding();
    demonstrateVariadicForwarding();
    demonstrateMakeUnique();
    demonstrateMakeShared();
    demonstrateEmplace();
    demonstrateFactory();
    demonstrateWrapper();
    demonstratePerformance();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. Args&&... args 是万能引用参数包" << std::endl;
    std::cout << "2. std::forward<Args>(args)... 完美转发展开" << std::endl;
    std::cout << "3. 保持参数的值类别（左值/右值）" << std::endl;
    std::cout << "4. 保持参数的 const/volatile 属性" << std::endl;
    std::cout << "5. make_unique/make_shared 使用完美转发" << std::endl;
    std::cout << "6. emplace 系列避免临时对象" << std::endl;
    std::cout << "7. 工厂函数的标准实现方式" << std::endl;
    std::cout << "8. 零开销抽象的典范" << std::endl;
    std::cout << "\n完美转发：高性能C++的基石！" << std::endl;

    return 0;
}
