/**
 * 示例: cpp11_variadic_2.cpp
 * 主题: 可变参数模板高级应用
 *
 * 知识点:
 * - 完美转发与可变参数
 * - emplace 系列函数
 * - make_shared/make_unique 实现
 * - 参数转发包装器
 * - 可变参数构造函数
 * - 包展开技巧
 * - 实际应用场景
 *
 * 编译运行:
 * make cpp11_variadic_2
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstratePerfectForwarding() {
    printSeparator("完美转发与可变参数");

    std::cout << "可变参数模板 + 完美转发 = 强大组合" << std::endl;
    std::cout << "• 保持参数的值类别（左值/右值）" << std::endl;
    std::cout << "• 保持参数的 const 属性" << std::endl;
    std::cout << "• 零开销转发" << std::endl;

    std::cout << "\n--- 语法 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void wrapper(Args&&... args) {  // 万能引用" << std::endl;
    std::cout << "    // 展开并转发每个参数" << std::endl;
    std::cout << "    func(std::forward<Args>(args)...);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n关键点:" << std::endl;
    std::cout << "• Args&&... args  每个参数都是万能引用" << std::endl;
    std::cout << "• std::forward<Args>(args)...  展开时转发每个参数" << std::endl;
    std::cout << "• 保持原始参数的值类别" << std::endl;

    std::cout << "\n这是现代C++库实现的基础" << std::endl;
}

// ============ 资源类示例 ============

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

// ============ make_unique 实现 ============

namespace my {

template<typename T, typename... Args>
std::unique_ptr<T> make_unique(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

}  // namespace my

void demonstrateMakeUnique() {
    printSeparator("make_unique 实现");

    std::cout << "make_unique: 创建 unique_ptr 的工厂函数" << std::endl;
    std::cout << "• 异常安全" << std::endl;
    std::cout << "• 避免显式 new" << std::endl;
    std::cout << "• 完美转发构造参数" << std::endl;

    std::cout << "\n--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "std::unique_ptr<T> make_unique(Args&&... args) {" << std::endl;
    std::cout << "    return std::unique_ptr<T>(" << std::endl;
    std::cout << "        new T(std::forward<Args>(args)...)" << std::endl;
    std::cout << "    );" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "auto ptr = my::make_unique<Resource>(1, \"Test\"):" << std::endl;
    auto ptr = my::make_unique<Resource>(1, "Test");
    ptr->display();

    std::cout << "\n传统方式对比:" << std::endl;
    std::cout << "std::unique_ptr<Resource> ptr(new Resource(1, \"Test\"));" << std::endl;
    std::cout << "  • 需要显式 new" << std::endl;
    std::cout << "  • 不够异常安全" << std::endl;

    std::cout << "\nmake_unique 方式:" << std::endl;
    std::cout << "auto ptr = make_unique<Resource>(1, \"Test\");" << std::endl;
    std::cout << "  • 简洁" << std::endl;
    std::cout << "  • 异常安全" << std::endl;
    std::cout << "  • 完美转发参数" << std::endl;

    std::cout << "\nC++14 标准库提供了 std::make_unique" << std::endl;
}

// ============ emplace_back 实现原理 ============

template<typename T>
class SimpleVector {
public:
    SimpleVector() : data_(nullptr), size_(0), capacity_(0) {}

    ~SimpleVector() {
        clear();
        ::operator delete(data_);
    }

    template<typename... Args>
    void emplace_back(Args&&... args) {
        if (size_ == capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        // 在内存中原地构造
        new (data_ + size_) T(std::forward<Args>(args)...);
        ++size_;
    }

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
    printSeparator("emplace 系列函数");

    std::cout << "emplace: 在容器中原地构造对象" << std::endl;
    std::cout << "• 避免拷贝/移动" << std::endl;
    std::cout << "• 直接在目标位置构造" << std::endl;
    std::cout << "• 使用可变参数模板和完美转发" << std::endl;

    std::cout << "\n--- emplace_back 实现原理 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void emplace_back(Args&&... args) {" << std::endl;
    std::cout << "    // 在预留的内存中原地构造" << std::endl;
    std::cout << "    new (data_ + size_) T(std::forward<Args>(args)...);" << std::endl;
    std::cout << "    ++size_;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    SimpleVector<Resource> vec;

    std::cout << "vec.emplace_back(1, \"First\"):" << std::endl;
    vec.emplace_back(1, "First");

    std::cout << "\nvec.emplace_back(2, \"Second\"):" << std::endl;
    vec.emplace_back(2, "Second");

    std::cout << "\n--- push_back vs emplace_back ---" << std::endl << std::endl;

    std::vector<Resource> stdVec;

    std::cout << "push_back(Resource(3, \"Temp\")):" << std::endl;
    stdVec.push_back(Resource(3, "Temp"));
    std::cout << "  构造临时对象 -> 移动构造 -> 析构临时对象" << std::endl;

    std::cout << "\nemplace_back(4, \"Direct\"):" << std::endl;
    stdVec.emplace_back(4, "Direct");
    std::cout << "  直接在容器中构造，无额外开销" << std::endl;

    std::cout << "\nemplace 系列避免了不必要的拷贝/移动" << std::endl;
}

// ============ 可变参数构造函数 ============

class Widget {
public:
    template<typename... Args>
    Widget(Args&&... args) {
        std::cout << "  [Widget] 构造，参数个数: " << sizeof...(args) << std::endl;
        printArgs(std::forward<Args>(args)...);
    }

private:
    void printArgs() {
        std::cout << "  (无参数)" << std::endl;
    }

    template<typename T, typename... Args>
    void printArgs(T&& first, Args&&... rest) {
        std::cout << "  参数: " << first;
        if (sizeof...(rest) > 0) {
            std::cout << ", ";
            printArgs(std::forward<Args>(rest)...);
        } else {
            std::cout << std::endl;
        }
    }
};

void demonstrateVariadicConstructor() {
    printSeparator("可变参数构造函数");

    std::cout << "可变参数模板可以用于构造函数" << std::endl;
    std::cout << "• 接受任意数量和类型的参数" << std::endl;
    std::cout << "• 灵活的对象初始化" << std::endl;

    std::cout << "\n--- 实现 ---" << std::endl << std::endl;

    std::cout << "class Widget {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    template<typename... Args>" << std::endl;
    std::cout << "    Widget(Args&&... args) {" << std::endl;
    std::cout << "        // 处理参数..." << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "Widget w1():" << std::endl;
    Widget w1;

    std::cout << "\nWidget w2(42):" << std::endl;
    Widget w2(42);

    std::cout << "\nWidget w3(1, \"hello\", 3.14):" << std::endl;
    Widget w3(1, "hello", 3.14);

    std::cout << "\n灵活但要注意与其他构造函数的重载决议" << std::endl;
}

// ============ 函数包装器 ============

template<typename Func, typename... Args>
class Binder {
public:
    Binder(Func func, Args... args)
        : func_(func), args_(std::make_tuple(args...)) {}

    // 调用绑定的函数
    auto operator()() {
        return callImpl(std::index_sequence_for<Args...>{});
    }

private:
    template<size_t... Indices>
    auto callImpl(std::index_sequence<Indices...>) {
        return func_(std::get<Indices>(args_)...);
    }

    Func func_;
    std::tuple<Args...> args_;
};

template<typename Func, typename... Args>
Binder<Func, Args...> bind(Func func, Args... args) {
    return Binder<Func, Args...>(func, args...);
}

int add(int a, int b, int c) {
    return a + b + c;
}

void demonstrateBinder() {
    printSeparator("参数绑定器");

    std::cout << "可变参数模板可以实现函数绑定" << std::endl;
    std::cout << "• 类似 std::bind" << std::endl;
    std::cout << "• 存储函数和参数" << std::endl;
    std::cout << "• 延迟调用" << std::endl;

    std::cout << "\n--- 简化实现 ---" << std::endl << std::endl;

    std::cout << "template<typename Func, typename... Args>" << std::endl;
    std::cout << "class Binder {" << std::endl;
    std::cout << "    Func func_;" << std::endl;
    std::cout << "    std::tuple<Args...> args_;  // 存储参数" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    auto operator()() {" << std::endl;
    std::cout << "        return func_(std::get<Indices>(args_)...);" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "int add(int a, int b, int c) { return a + b + c; }" << std::endl;
    std::cout << "\nauto bound = bind(add, 1, 2, 3);" << std::endl;
    auto bound = bind(add, 1, 2, 3);

    std::cout << "bound() = " << bound() << std::endl;

    std::cout << "\n参数被存储，可以稍后调用" << std::endl;
}

// ============ 打印容器 ============

// 打印单个元素
template<typename T>
void printElement(const T& elem) {
    std::cout << elem;
}

// 打印多个元素
template<typename... Args>
void printAll(const Args&... args) {
    std::cout << "{ ";
    // 使用逗号运算符展开
    int dummy[] = { (printElement(args), std::cout << " ", 0)... };
    (void)dummy;  // 避免未使用警告
    std::cout << "}" << std::endl;
}

void demonstratePrintTrick() {
    printSeparator("包展开技巧");

    std::cout << "使用逗号运算符和数组初始化展开参数包" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename... Args>" << std::endl;
    std::cout << "void printAll(const Args&... args) {" << std::endl;
    std::cout << "    // 使用逗号运算符展开" << std::endl;
    std::cout << "    int dummy[] = {" << std::endl;
    std::cout << "        (printElement(args), std::cout << \" \", 0)..." << std::endl;
    std::cout << "    };" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "printAll(1, 2, 3, 4, 5): ";
    printAll(1, 2, 3, 4, 5);

    std::cout << "printAll(\"a\", \"b\", \"c\"): ";
    printAll("a", "b", "c");

    std::cout << "printAll(1, \"hello\", 3.14): ";
    printAll(1, "hello", 3.14);

    std::cout << "\n这是 C++11 中展开包的常用技巧" << std::endl;
    std::cout << "C++17 有折叠表达式，更简洁" << std::endl;
}

// ============ 调用所有函数 ============

template<typename... Funcs>
void callAll(Funcs... funcs) {
    std::cout << "调用 " << sizeof...(funcs) << " 个函数:" << std::endl;
    // 使用逗号运算符展开
    int dummy[] = { (funcs(), 0)... };
    (void)dummy;
}

void demonstrateCallAll() {
    printSeparator("批量函数调用");

    std::cout << "可以使用可变参数模板批量调用函数" << std::endl << std::endl;

    std::cout << "--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename... Funcs>" << std::endl;
    std::cout << "void callAll(Funcs... funcs) {" << std::endl;
    std::cout << "    int dummy[] = { (funcs(), 0)... };" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    auto f1 = []() { std::cout << "  函数1执行" << std::endl; };
    auto f2 = []() { std::cout << "  函数2执行" << std::endl; };
    auto f3 = []() { std::cout << "  函数3执行" << std::endl; };

    callAll(f1, f2, f3);

    std::cout << "\n所有函数按顺序执行" << std::endl;
}

// ============ 类型安全的 printf ============

void safePrintf(const char* format) {
    std::cout << format;
}

template<typename T, typename... Args>
void safePrintf(const char* format, T value, Args... args) {
    while (*format) {
        if (*format == '%' && *(format + 1) != '%') {
            std::cout << value;
            safePrintf(format + 1, args...);
            return;
        }
        std::cout << *format++;
    }
}

void demonstrateSafePrintf() {
    printSeparator("类型安全的 printf");

    std::cout << "使用可变参数模板实现类型安全的 printf" << std::endl << std::endl;

    std::cout << "--- 实现原理 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "void safePrintf(const char* format, T value, Args... args) {" << std::endl;
    std::cout << "    // 找到 % 符号" << std::endl;
    std::cout << "    if (*format == '%') {" << std::endl;
    std::cout << "        std::cout << value;  // 输出参数" << std::endl;
    std::cout << "        safePrintf(format + 1, args...);  // 递归" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "safePrintf(\"Hello, %!\\n\", \"World\"):" << std::endl;
    std::cout << "  ";
    safePrintf("Hello, %!\n", "World");

    std::cout << "\nsafePrintf(\"% + % = %\\n\", 1, 2, 3):" << std::endl;
    std::cout << "  ";
    safePrintf("% + % = %\n", 1, 2, 3);

    std::cout << "\nsafePrintf(\"Name: %, Age: %\\n\", \"Alice\", 25):" << std::endl;
    std::cout << "  ";
    safePrintf("Name: %, Age: %\n", "Alice", 25);

    std::cout << "\n编译期检查参数类型和数量" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("高级用法最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 使用完美转发" << std::endl;
    std::cout << "   template<typename... Args>" << std::endl;
    std::cout << "   void wrapper(Args&&... args) {" << std::endl;
    std::cout << "       func(std::forward<Args>(args)...);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n2. emplace 优于 push" << std::endl;
    std::cout << "   vec.emplace_back(args...);  // 原地构造" << std::endl;
    std::cout << "   // 而不是 vec.push_back(T(args...));" << std::endl;

    std::cout << "\n3. 使用 make 函数" << std::endl;
    std::cout << "   auto ptr = make_unique<T>(args...);" << std::endl;
    std::cout << "   auto ptr = make_shared<T>(args...);" << std::endl;

    std::cout << "\n4. 参数包展开技巧" << std::endl;
    std::cout << "   int dummy[] = { (func(args), 0)... };" << std::endl;
    std::cout << "   // 利用数组初始化和逗号运算符" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 完美转发的类型推导" << std::endl;
    std::cout << "   • Args&& 是万能引用" << std::endl;
    std::cout << "   • 必须配合 std::forward" << std::endl;

    std::cout << "\n2. 参数求值顺序" << std::endl;
    std::cout << "   • C++17 前未定义" << std::endl;
    std::cout << "   • 不要依赖特定顺序" << std::endl;

    std::cout << "\n3. 编译时间" << std::endl;
    std::cout << "   • 每次实例化生成新代码" << std::endl;
    std::cout << "   • 可能增加编译时间和代码大小" << std::endl;

    std::cout << "\n4. 错误信息" << std::endl;
    std::cout << "   • 模板错误信息可能冗长" << std::endl;
    std::cout << "   • 使用 static_assert 提供友好提示" << std::endl;

    std::cout << "\n\n⭐ C++17 改进:" << std::endl;
    std::cout << "  • 折叠表达式：(args + ...)" << std::endl;
    std::cout << "  • if constexpr" << std::endl;
    std::cout << "  • 更简洁的语法" << std::endl;

    std::cout << "\n可变参数模板 + 完美转发是现代C++的基石！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 可变参数模板高级应用 ===" << std::endl;

    demonstratePerfectForwarding();
    demonstrateMakeUnique();
    demonstrateEmplace();
    demonstrateVariadicConstructor();
    demonstrateBinder();
    demonstratePrintTrick();
    demonstrateCallAll();
    demonstrateSafePrintf();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. Args&&... 是万能引用参数包" << std::endl;
    std::cout << "2. std::forward<Args>(args)... 完美转发展开" << std::endl;
    std::cout << "3. make_unique/make_shared 使用可变参数模板" << std::endl;
    std::cout << "4. emplace 系列在容器中原地构造" << std::endl;
    std::cout << "5. 可变参数构造函数提供灵活初始化" << std::endl;
    std::cout << "6. 逗号运算符技巧展开参数包" << std::endl;
    std::cout << "7. 可以实现类型安全的工具函数" << std::endl;
    std::cout << "8. 是标准库实现的基础技术" << std::endl;
    std::cout << "\n可变参数模板：现代C++的核心特性！" << std::endl;

    return 0;
}
