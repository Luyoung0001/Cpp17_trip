/**
 * 示例: cpp11_forward_2.cpp
 * 主题: 完美转发实现
 *
 * 知识点:
 * - 完美转发的完整实现
 * - 万能引用 + std::forward 组合
 * - 转发构造函数
 * - 转发函数调用
 * - 完美转发的局限性
 * - 实际应用模式
 *
 * 编译运行:
 * make cpp11_forward_2
 */

#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <memory>
#include <type_traits>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstratePerfectForwardingPattern() {
    printSeparator("完美转发模式");

    std::cout << "完美转发的完整模式：" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "void wrapper(T&& param) {" << std::endl;
    std::cout << "    // 1. T&& 是万能引用" << std::endl;
    std::cout << "    // 2. 使用 std::forward<T> 转发" << std::endl;
    std::cout << "    // 3. 保持原始值类别" << std::endl;
    std::cout << "    target(std::forward<T>(param));" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 关键组件 ---" << std::endl << std::endl;

    std::cout << "1. 万能引用 (T&&)：" << std::endl;
    std::cout << "   • 可以绑定任何值类别" << std::endl;
    std::cout << "   • 左值推导为 T&" << std::endl;
    std::cout << "   • 右值推导为 T" << std::endl;

    std::cout << "\n2. std::forward<T>：" << std::endl;
    std::cout << "   • 根据 T 的类型决定转换" << std::endl;
    std::cout << "   • T 是引用 → 返回左值引用" << std::endl;
    std::cout << "   • T 非引用 → 返回右值引用" << std::endl;

    std::cout << "\n3. 引用折叠：" << std::endl;
    std::cout << "   • int& && → int&" << std::endl;
    std::cout << "   • int&& && → int&&" << std::endl;
    std::cout << "   • 有一个 & 就是 &" << std::endl;

    std::cout << "\n⭐ 这三个机制配合，实现完美转发" << std::endl;
}

// 目标类
class Resource {
public:
    Resource() {
        std::cout << "  [默认构造] Resource" << std::endl;
    }

    explicit Resource(const std::string& name) : name_(name) {
        std::cout << "  [构造] Resource: " << name_ << std::endl;
    }

    Resource(const std::string& name, int value)
        : name_(name), value_(value) {
        std::cout << "  [构造] Resource: " << name_
                  << ", value: " << value_ << std::endl;
    }

    Resource(const Resource& other)
        : name_(other.name_), value_(other.value_) {
        std::cout << "  [拷贝构造] Resource: " << name_ << std::endl;
    }

    Resource(Resource&& other) noexcept
        : name_(std::move(other.name_)), value_(other.value_) {
        std::cout << "  [移动构造] Resource: " << name_ << std::endl;
    }

    const std::string& name() const { return name_; }
    int value() const { return value_; }

private:
    std::string name_;
    int value_ = 0;
};

// 包装类 - 使用完美转发
template<typename T>
class Wrapper {
public:
    // 完美转发构造函数
    template<typename... Args>
    explicit Wrapper(Args&&... args)
        : data_(std::forward<Args>(args)...) {
        std::cout << "  [Wrapper 构造] 完美转发参数" << std::endl;
    }

    const T& get() const { return data_; }

private:
    T data_;
};

void demonstrateForwardingConstructor() {
    printSeparator("转发构造函数");

    std::cout << "场景：包装类需要转发参数给内部对象" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "class Wrapper {" << std::endl;
    std::cout << "    template<typename... Args>" << std::endl;
    std::cout << "    explicit Wrapper(Args&&... args)" << std::endl;
    std::cout << "        : data_(std::forward<Args>(args)...) {}" << std::endl;
    std::cout << "    T data_;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    std::cout << "1. 默认构造：" << std::endl;
    Wrapper<Resource> w1;
    std::cout << "Wrapper<Resource> w1;" << std::endl;

    std::cout << "\n2. 单参数构造：" << std::endl;
    std::cout << "Wrapper<Resource> w2(\"MyResource\");" << std::endl;
    Wrapper<Resource> w2("MyResource");

    std::cout << "\n3. 多参数构造：" << std::endl;
    std::cout << "Wrapper<Resource> w3(\"Complex\", 42);" << std::endl;
    Wrapper<Resource> w3("Complex", 42);

    std::cout << "\n4. 转发左值：" << std::endl;
    std::string name = "Lvalue";
    std::cout << "string name = \"Lvalue\";" << std::endl;
    std::cout << "Wrapper<Resource> w4(name);  // 拷贝 name" << std::endl;
    Wrapper<Resource> w4(name);

    std::cout << "\n5. 转发右值：" << std::endl;
    std::cout << "Wrapper<Resource> w5(std::move(name));  // 移动 name" << std::endl;
    Wrapper<Resource> w5(std::move(name));
    std::cout << "name 被移走: \"" << name << "\"" << std::endl;

    std::cout << "\n⭐ 一个构造函数模板处理所有情况！" << std::endl;
}

// 工厂函数示例
template<typename T, typename... Args>
std::unique_ptr<T> make_unique_custom(Args&&... args) {
    std::cout << "  [make_unique_custom] 创建对象" << std::endl;
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

void demonstrateForwardingFactory() {
    printSeparator("工厂函数转发");

    std::cout << "场景：工厂函数创建对象，转发构造参数" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "unique_ptr<T> make_unique_custom(Args&&... args) {" << std::endl;
    std::cout << "    return unique_ptr<T>(new T(std::forward<Args>(args)...));" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    std::cout << "1. 创建默认对象：" << std::endl;
    auto p1 = make_unique_custom<Resource>();
    std::cout << std::endl;

    std::cout << "2. 传递参数：" << std::endl;
    auto p2 = make_unique_custom<Resource>("Factory", 100);
    std::cout << std::endl;

    std::cout << "3. 传递左值：" << std::endl;
    std::string str = "LvalueFactory";
    auto p3 = make_unique_custom<Resource>(str);
    std::cout << "str 仍然有效: \"" << str << "\"" << std::endl;

    std::cout << "\n4. 传递右值：" << std::endl;
    auto p4 = make_unique_custom<Resource>(std::move(str));
    std::cout << "str 被移走: \"" << str << "\"" << std::endl;

    std::cout << "\n⭐ 标准库的 make_unique 就是这样实现的" << std::endl;
}

// 函数包装器
template<typename Func, typename... Args>
auto invoke_and_log(Func&& func, Args&&... args)
    -> decltype(std::forward<Func>(func)(std::forward<Args>(args)...)) {
    std::cout << "  [调用前] 记录日志" << std::endl;
    auto result = std::forward<Func>(func)(std::forward<Args>(args)...);
    std::cout << "  [调用后] 记录日志" << std::endl;
    return result;
}

void demonstrateForwardingWrapper() {
    printSeparator("函数包装器");

    std::cout << "场景：包装函数调用，转发所有参数" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename Func, typename... Args>" << std::endl;
    std::cout << "auto invoke_and_log(Func&& func, Args&&... args)" << std::endl;
    std::cout << "    -> decltype(std::forward<Func>(func)(std::forward<Args>(args)...)) {" << std::endl;
    std::cout << "    log(\"before\");" << std::endl;
    std::cout << "    auto result = std::forward<Func>(func)(std::forward<Args>(args)...);" << std::endl;
    std::cout << "    log(\"after\");" << std::endl;
    std::cout << "    return result;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    auto add = [](int a, int b) {
        std::cout << "    执行 add(" << a << ", " << b << ")" << std::endl;
        return a + b;
    };

    auto concat = [](const std::string& a, const std::string& b) {
        std::cout << "    执行 concat(\"" << a << "\", \"" << b << "\")" << std::endl;
        return a + b;
    };

    std::cout << "1. 调用 add(10, 20)：" << std::endl;
    int sum = invoke_and_log(add, 10, 20);
    std::cout << "结果: " << sum << std::endl;

    std::cout << "\n2. 调用 concat(\"Hello\", \" World\")：" << std::endl;
    std::string str = invoke_and_log(concat, std::string("Hello"), std::string(" World"));
    std::cout << "结果: \"" << str << "\"" << std::endl;

    std::cout << "\n⭐ 函数和参数都被完美转发" << std::endl;
}

// emplace 模拟
template<typename T>
class SimpleVector {
public:
    SimpleVector() = default;

    // 传统 push_back（拷贝）
    void push_back(const T& value) {
        std::cout << "  [push_back] 拷贝元素" << std::endl;
        data_.push_back(value);
    }

    // 传统 push_back（移动）
    void push_back(T&& value) {
        std::cout << "  [push_back] 移动元素" << std::endl;
        data_.push_back(std::move(value));
    }

    // 完美转发 emplace_back
    template<typename... Args>
    void emplace_back(Args&&... args) {
        std::cout << "  [emplace_back] 就地构造" << std::endl;
        data_.emplace_back(std::forward<Args>(args)...);
    }

    size_t size() const { return data_.size(); }

private:
    std::vector<T> data_;
};

void demonstrateEmplace() {
    printSeparator("emplace 系列函数");

    std::cout << "场景：容器就地构造，避免临时对象" << std::endl << std::endl;

    std::cout << "--- 对比 push_back 和 emplace_back ---" << std::endl << std::endl;

    SimpleVector<Resource> vec;

    std::cout << "1. push_back（右值）：" << std::endl;
    vec.push_back(Resource("Temp1"));
    std::cout << "  步骤：构造临时对象 → 移动到容器 → 销毁临时对象" << std::endl;

    std::cout << "\n2. emplace_back（完美转发）：" << std::endl;
    vec.emplace_back("Temp2");
    std::cout << "  步骤：直接在容器中构造" << std::endl;

    std::cout << "\n3. emplace_back 多参数：" << std::endl;
    vec.emplace_back("Complex", 42);
    std::cout << "  直接传递构造参数" << std::endl;

    std::cout << "\n⭐ emplace 避免了临时对象，更高效！" << std::endl;
}

void demonstrateLimitations() {
    printSeparator("完美转发的局限性");

    std::cout << "完美转发不总是 \\\"完美\\\" 的：" << std::endl << std::endl;

    std::cout << "--- 局限 1: 大括号初始化 ---" << std::endl << std::endl;

    std::cout << "void process(const vector<int>& v);" << std::endl;
    std::cout << std::endl;
    std::cout << "process({1, 2, 3});  // ✅ OK，直接调用" << std::endl;
    std::cout << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void wrapper(T&& arg) {" << std::endl;
    std::cout << "    process(std::forward<T>(arg));" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "// wrapper({1, 2, 3});  // ❌ 错误！不能推导" << std::endl;

    std::cout << "\n原因：大括号初始化不能被推导为模板参数" << std::endl;

    std::cout << "\n解决：显式创建对象" << std::endl;
    std::cout << "wrapper(vector<int>{1, 2, 3});  // ✅ OK" << std::endl;

    std::cout << "\n--- 局限 2: 0 和 NULL ---" << std::endl << std::endl;

    std::cout << "void f(int* p);" << std::endl;
    std::cout << std::endl;
    std::cout << "f(NULL);  // ✅ NULL 是整数 0，但能转换为指针" << std::endl;
    std::cout << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void wrapper(T&& arg) {" << std::endl;
    std::cout << "    f(std::forward<T>(arg));" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "// wrapper(NULL);  // ⚠️ T 推导为 int，传给 f 失败" << std::endl;

    std::cout << "\n解决：使用 nullptr" << std::endl;
    std::cout << "wrapper(nullptr);  // ✅ OK" << std::endl;

    std::cout << "\n--- 局限 3: 重载函数 ---" << std::endl << std::endl;

    std::cout << "void process(int x);" << std::endl;
    std::cout << "void process(double x);" << std::endl;
    std::cout << std::endl;
    std::cout << "process(42);  // ✅ 调用 int 版本" << std::endl;
    std::cout << std::endl;
    std::cout << "template<typename T>" << std::endl;
    std::cout << "void wrapper(T&& arg) {" << std::endl;
    std::cout << "    process(std::forward<T>(arg));" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;
    std::cout << "// wrapper(process);  // ❌ process 有歧义" << std::endl;

    std::cout << "\n解决：使用 lambda 或函数指针" << std::endl;
    std::cout << "wrapper([](int x) { process(x); });  // ✅ OK" << std::endl;

    std::cout << "\n--- 局限 4: 位域 ---" << std::endl << std::endl;

    std::cout << "struct Flags {" << std::endl;
    std::cout << "    unsigned int flag : 1;" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;
    std::cout << "// 位域不能绑定到引用" << std::endl;
    std::cout << "// wrapper(flags.flag);  // ❌ 错误" << std::endl;

    std::cout << "\n解决：拷贝位域值" << std::endl;
    std::cout << "unsigned int value = flags.flag;" << std::endl;
    std::cout << "wrapper(value);  // ✅ OK" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("完美转发最佳实践");

    std::cout << "✅ 使用完美转发的场景：" << std::endl << std::endl;

    std::cout << "1. 包装类构造函数" << std::endl;
    std::cout << "   template<typename... Args>" << std::endl;
    std::cout << "   Wrapper(Args&&... args)" << std::endl;
    std::cout << "       : data_(std::forward<Args>(args)...) {}" << std::endl;

    std::cout << "\n2. 工厂函数" << std::endl;
    std::cout << "   template<typename T, typename... Args>" << std::endl;
    std::cout << "   unique_ptr<T> make(Args&&... args) {" << std::endl;
    std::cout << "       return make_unique<T>(std::forward<Args>(args)...);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n3. 容器的 emplace 系列" << std::endl;
    std::cout << "   template<typename... Args>" << std::endl;
    std::cout << "   void emplace_back(Args&&... args) {" << std::endl;
    std::cout << "       data_.emplace_back(std::forward<Args>(args)...);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n4. 函数包装器" << std::endl;
    std::cout << "   template<typename Func, typename... Args>" << std::endl;
    std::cout << "   auto invoke(Func&& f, Args&&... args) {" << std::endl;
    std::cout << "       return std::forward<Func>(f)(std::forward<Args>(args)...);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. 只在最后一次使用时转发" << std::endl;
    std::cout << "   • 转发后参数可能被移动" << std::endl;
    std::cout << "   • 不能再次使用" << std::endl;

    std::cout << "\n2. 必须配合万能引用" << std::endl;
    std::cout << "   • T&& 其中 T 正在被推导" << std::endl;
    std::cout << "   • 否则不是完美转发" << std::endl;

    std::cout << "\n3. 注意完美转发的局限" << std::endl;
    std::cout << "   • 大括号初始化" << std::endl;
    std::cout << "   • NULL vs nullptr" << std::endl;
    std::cout << "   • 重载函数" << std::endl;
    std::cout << "   • 位域" << std::endl;

    std::cout << "\n4. 性能考虑" << std::endl;
    std::cout << "   • 完美转发避免拷贝" << std::endl;
    std::cout << "   • emplace 比 push 高效" << std::endl;
    std::cout << "   • 就地构造减少开销" << std::endl;

    std::cout << "\n\n⭐ 记住：" << std::endl;
    std::cout << "  • 完美转发 = 万能引用 + std::forward<T>" << std::endl;
    std::cout << "  • 保持参数的值类别和 const 性质" << std::endl;
    std::cout << "  • 是现代 C++ 泛型编程的核心技术" << std::endl;
}

int main() {
    std::cout << "=== C++11: 完美转发实现 ===" << std::endl;

    demonstratePerfectForwardingPattern();
    demonstrateForwardingConstructor();
    demonstrateForwardingFactory();
    demonstrateForwardingWrapper();
    demonstrateEmplace();
    demonstrateLimitations();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 完美转发 = 万能引用 (T&&) + std::forward<T>" << std::endl;
    std::cout << "2. 转发构造函数让包装类透明传递参数" << std::endl;
    std::cout << "3. 工厂函数使用完美转发创建对象" << std::endl;
    std::cout << "4. emplace 系列函数就地构造，避免拷贝" << std::endl;
    std::cout << "5. 函数包装器保持调用语义" << std::endl;
    std::cout << "6. 完美转发有局限性（大括号、NULL、重载等）" << std::endl;
    std::cout << "7. 只在参数最后一次使用时转发" << std::endl;
    std::cout << "8. 完美转发是泛型编程的基石" << std::endl;

    return 0;
}
