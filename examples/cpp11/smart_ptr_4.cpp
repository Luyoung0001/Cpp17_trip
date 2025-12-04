/**
 * 示例: cpp11_smart_ptr_4.cpp
 * 主题: make_unique 和 make_shared
 *
 * 知识点:
 * - make_unique 的实现和用法
 * - make_shared 的实现和优势
 * - 为什么优先使用 make 函数
 * - 单次分配 vs 两次分配
 * - 异常安全性
 * - 性能优化
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_smart_ptr_4
 */

#include <iostream>
#include <string>
#include <memory>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// ============ 资源类 ============

class Resource {
public:
    Resource() {
        std::cout << "  [Resource] 默认构造" << std::endl;
    }

    Resource(int id) : id_(id) {
        std::cout << "  [Resource] 构造 id=" << id << std::endl;
    }

    Resource(int id, std::string name)
        : id_(id), name_(std::move(name)) {
        std::cout << "  [Resource] 构造 id=" << id
                  << ", name=" << name_ << std::endl;
    }

    ~Resource() {
        std::cout << "  [Resource] 析构 id=" << id_
                  << ", name=" << name_ << std::endl;
    }

    void display() const {
        std::cout << "  Resource[" << id_ << "]: " << name_ << std::endl;
    }

private:
    int id_ = 0;
    std::string name_ = "unnamed";
};

// ============ make_unique 实现 ============

namespace my {

// C++14 才引入，这里提前实现
template<typename T, typename... Args>
std::unique_ptr<T> make_unique(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

}  // namespace my

void demonstrateMakeUnique() {
    printSeparator("make_unique 基础");

    std::cout << "make_unique: C++14 引入的工厂函数" << std::endl;
    std::cout << "• 创建 unique_ptr" << std::endl;
    std::cout << "• 自动类型推导" << std::endl;
    std::cout << "• 更安全" << std::endl;
    std::cout << "• C++11 可自行实现" << std::endl;

    std::cout << "\n--- 实现 ---" << std::endl << std::endl;

    std::cout << "template<typename T, typename... Args>" << std::endl;
    std::cout << "std::unique_ptr<T> make_unique(Args&&... args) {" << std::endl;
    std::cout << "    return std::unique_ptr<T>(" << std::endl;
    std::cout << "        new T(std::forward<Args>(args)...)" << std::endl;
    std::cout << "    );" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "传统方式:" << std::endl;
    std::unique_ptr<Resource> ptr1(new Resource(1, "Traditional"));
    ptr1->display();

    std::cout << "\nmake_unique 方式:" << std::endl;
    auto ptr2 = my::make_unique<Resource>(2, "Better");
    ptr2->display();

    std::cout << "\n更简洁，类型自动推导" << std::endl;
}

void demonstrateMakeUniqueAdvantages() {
    printSeparator("make_unique 的优势");

    std::cout << "--- 1. 异常安全 ---" << std::endl << std::endl;

    std::cout << "❌ 不安全的代码:" << std::endl;
    std::cout << "void process(std::unique_ptr<Resource> res, int value);" << std::endl;
    std::cout << "process(std::unique_ptr<Resource>(new Resource()), getData());" << std::endl;
    std::cout << "\n问题:" << std::endl;
    std::cout << "• new Resource() 可能先执行" << std::endl;
    std::cout << "• getData() 可能后执行并抛异常" << std::endl;
    std::cout << "• 导致 Resource 泄漏！" << std::endl;

    std::cout << "\n✅ 安全的代码:" << std::endl;
    std::cout << "process(my::make_unique<Resource>(), getData());" << std::endl;
    std::cout << "\n优势:" << std::endl;
    std::cout << "• make_unique 是单个表达式" << std::endl;
    std::cout << "• 要么完全成功，要么完全失败" << std::endl;
    std::cout << "• 不会泄漏资源" << std::endl;

    std::cout << "\n--- 2. 避免重复类型 ---" << std::endl << std::endl;

    std::cout << "传统方式（重复）:" << std::endl;
    std::cout << "std::unique_ptr<Resource> ptr(new Resource(1, \"name\"));" << std::endl;
    std::cout << "               ^^^^^^^          ^^^^^^^^" << std::endl;
    std::cout << "               重复写了两次类型！" << std::endl;

    std::cout << "\nmake_unique（DRY）:" << std::endl;
    std::cout << "auto ptr = my::make_unique<Resource>(1, \"name\");" << std::endl;
    std::cout << "                           ^^^^^^^^" << std::endl;
    std::cout << "                           只写一次！" << std::endl;

    std::cout << "\n--- 3. 完美转发参数 ---" << std::endl << std::endl;

    std::string name = "Forwarded";
    auto ptr = my::make_unique<Resource>(10, name);  // 左值
    auto ptr2 = my::make_unique<Resource>(20, std::move(name));  // 右值

    std::cout << "make_unique 使用完美转发，避免不必要的拷贝" << std::endl;
}

// ============ make_shared 实现原理 ============

void demonstrateMakeShared() {
    printSeparator("make_shared 基础");

    std::cout << "make_shared: 创建 shared_ptr 的推荐方式" << std::endl;
    std::cout << "• C++11 标准库提供" << std::endl;
    std::cout << "• 性能优于直接构造" << std::endl;
    std::cout << "• 单次内存分配" << std::endl;
    std::cout << "• 异常安全" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "传统方式:" << std::endl;
    std::shared_ptr<Resource> ptr1(new Resource(1, "Traditional"));
    ptr1->display();
    std::cout << "引用计数: " << ptr1.use_count() << std::endl;

    std::cout << "\nmake_shared 方式:" << std::endl;
    auto ptr2 = std::make_shared<Resource>(2, "Better");
    ptr2->display();
    std::cout << "引用计数: " << ptr2.use_count() << std::endl;

    std::cout << "\n语法简洁，性能更好" << std::endl;
}

void demonstrateMakeSharedPerformance() {
    printSeparator("make_shared 性能优势");

    std::cout << "--- 内存分配对比 ---" << std::endl << std::endl;

    std::cout << "传统方式 (两次分配):" << std::endl;
    std::cout << "std::shared_ptr<Resource> ptr(new Resource());" << std::endl;
    std::cout << "\n内存布局:" << std::endl;
    std::cout << "┌──────────────┐" << std::endl;
    std::cout << "│   Resource   │  ← 第一次分配 (new)" << std::endl;
    std::cout << "└──────────────┘" << std::endl;
    std::cout << "┌──────────────┐" << std::endl;
    std::cout << "│ 控制块       │  ← 第二次分配 (shared_ptr 构造)" << std::endl;
    std::cout << "│ - 引用计数   │" << std::endl;
    std::cout << "│ - 弱引用计数 │" << std::endl;
    std::cout << "│ - 删除器     │" << std::endl;
    std::cout << "└──────────────┘" << std::endl;

    std::cout << "\nmake_shared (一次分配):" << std::endl;
    std::cout << "auto ptr = std::make_shared<Resource>();" << std::endl;
    std::cout << "\n内存布局:" << std::endl;
    std::cout << "┌──────────────────────┐" << std::endl;
    std::cout << "│ 控制块               │  ← 单次分配" << std::endl;
    std::cout << "│ - 引用计数           │" << std::endl;
    std::cout << "│ - 弱引用计数         │" << std::endl;
    std::cout << "├──────────────────────┤" << std::endl;
    std::cout << "│   Resource           │  ← 同一块内存" << std::endl;
    std::cout << "└──────────────────────┘" << std::endl;

    std::cout << "\n优势:" << std::endl;
    std::cout << "• 单次分配更快" << std::endl;
    std::cout << "• 内存更紧凑（缓存友好）" << std::endl;
    std::cout << "• 减少内存碎片" << std::endl;
}

void demonstrateMakeSharedCaveat() {
    printSeparator("make_shared 的注意事项");

    std::cout << "--- 内存释放时机 ---" << std::endl << std::endl;

    std::cout << "传统方式:" << std::endl;
    std::cout << "std::shared_ptr<Resource> sptr(new Resource());" << std::endl;
    std::cout << "std::weak_ptr<Resource> wptr = sptr;" << std::endl;
    std::cout << "sptr.reset();  // Resource 立即释放" << std::endl;
    std::cout << "               // 控制块保留（weak_ptr 还在）" << std::endl;

    std::cout << "\nmake_shared 方式:" << std::endl;
    std::cout << "auto sptr = std::make_shared<Resource>();" << std::endl;
    std::cout << "std::weak_ptr<Resource> wptr = sptr;" << std::endl;
    std::cout << "sptr.reset();  // Resource *不会*立即释放！" << std::endl;
    std::cout << "               // 因为控制块和 Resource 在同一块内存" << std::endl;
    std::cout << "               // 必须等 weak_ptr 也销毁" << std::endl;

    std::cout << "\n潜在问题:" << std::endl;
    std::cout << "• 如果 Resource 很大" << std::endl;
    std::cout << "• 而且 weak_ptr 生命周期很长" << std::endl;
    std::cout << "• 会导致内存无法及时释放" << std::endl;

    std::cout << "\n解决方案:" << std::endl;
    std::cout << "• 大多数情况下不是问题" << std::endl;
    std::cout << "• 如果是问题，使用传统方式" << std::endl;
}

// ============ 数组支持 ============

void demonstrateMakeUniqueArray() {
    printSeparator("make_unique 数组支持");

    std::cout << "make_unique 支持数组版本（C++14）" << std::endl << std::endl;

    std::cout << "--- 动态数组 ---" << std::endl << std::endl;

    std::cout << "auto arr = my::make_unique<int[]>(5);  // 数组版本" << std::endl;
    std::cout << "注意: []  表示数组" << std::endl;

    std::cout << "\n--- 替代 std::vector? ---" << std::endl << std::endl;

    std::cout << "std::unique_ptr<int[]> vs std::vector<int>" << std::endl << std::endl;

    std::cout << "unique_ptr<int[]>:" << std::endl;
    std::cout << "• 固定大小" << std::endl;
    std::cout << "• 更轻量" << std::endl;
    std::cout << "• 无法 resize" << std::endl;

    std::cout << "\nstd::vector<int>:" << std::endl;
    std::cout << "• 动态大小" << std::endl;
    std::cout << "• 更多功能" << std::endl;
    std::cout << "• 推荐使用" << std::endl;

    std::cout << "\n结论: 优先使用 std::vector" << std::endl;
}

void demonstrateMakeSharedArray() {
    printSeparator("make_shared 数组支持");

    std::cout << "make_shared 数组支持（C++20 才加入）" << std::endl << std::endl;

    std::cout << "C++11/14/17:" << std::endl;
    std::cout << "❌ auto arr = std::make_shared<int[]>(5);  // 不支持！" << std::endl;

    std::cout << "\nC++20:" << std::endl;
    std::cout << "✅ auto arr = std::make_shared<int[]>(5);  // 支持！" << std::endl;

    std::cout << "\nC++11/14/17 替代方案:" << std::endl;
    std::cout << "std::shared_ptr<int> arr(new int[5], std::default_delete<int[]>());" << std::endl;
    std::cout << "或者:" << std::endl;
    std::cout << "std::shared_ptr<int> arr(new int[5], [](int* p){ delete[] p; });" << std::endl;

    std::cout << "\n推荐: 使用 std::vector 而不是原始数组" << std::endl;
}

// ============ 使用场景 ============

class Widget {
public:
    Widget(int id) : id_(id) {
        std::cout << "  [Widget] 构造 id=" << id << std::endl;
    }

    ~Widget() {
        std::cout << "  [Widget] 析构 id=" << id_ << std::endl;
    }

    void process() {
        std::cout << "  [Widget] 处理 id=" << id_ << std::endl;
    }

private:
    int id_;
};

void demonstrateUseCases() {
    printSeparator("实际使用场景");

    std::cout << "--- 容器中使用 ---" << std::endl << std::endl;

    std::vector<std::shared_ptr<Widget>> widgets;

    std::cout << "使用 make_shared 创建元素:" << std::endl;
    for (int i = 0; i < 3; ++i) {
        widgets.push_back(std::make_shared<Widget>(i));
    }

    std::cout << "\n处理所有 Widget:" << std::endl;
    for (const auto& w : widgets) {
        w->process();
    }

    std::cout << "\n--- 工厂函数 ---" << std::endl << std::endl;

    auto createWidget = [](int id) {
        return std::make_shared<Widget>(id);
    };

    std::cout << "工厂函数返回 shared_ptr:" << std::endl;
    auto widget = createWidget(100);
    widget->process();

    std::cout << "\n--- 异步任务 ---" << std::endl << std::endl;

    std::cout << "传递给线程:" << std::endl;
    std::cout << "auto data = std::make_shared<Data>();" << std::endl;
    std::cout << "std::thread t([data] { data->process(); });" << std::endl;
    std::cout << "共享所有权，线程安全" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 优先使用 make 函数" << std::endl;
    std::cout << "   auto ptr = std::make_unique<T>(args);  // C++14" << std::endl;
    std::cout << "   auto ptr = std::make_shared<T>(args);  // C++11" << std::endl;

    std::cout << "\n2. 避免直接使用 new" << std::endl;
    std::cout << "   ❌ std::unique_ptr<T> ptr(new T());" << std::endl;
    std::cout << "   ✅ auto ptr = std::make_unique<T>();" << std::endl;

    std::cout << "\n3. 使用 auto 简化代码" << std::endl;
    std::cout << "   auto ptr = std::make_shared<Resource>();" << std::endl;
    std::cout << "   而不是: std::shared_ptr<Resource> ptr = ..." << std::endl;

    std::cout << "\n4. emplace_back + make_shared" << std::endl;
    std::cout << "   vec.emplace_back(std::make_shared<T>(args));" << std::endl;

    std::cout << "\n\n⚠️  何时不能使用 make 函数:" << std::endl << std::endl;

    std::cout << "1. 需要自定义删除器" << std::endl;
    std::cout << "   std::unique_ptr<FILE, decltype(&fclose)>" << std::endl;
    std::cout << "       ptr(fopen(...), &fclose);  // 必须用构造函数" << std::endl;

    std::cout << "\n2. 使用初始化列表" << std::endl;
    std::cout << "   auto vec = std::make_unique<std::vector<int>>({1,2,3});" << std::endl;
    std::cout << "   需要显式指定类型" << std::endl;

    std::cout << "\n3. 需要在异常中访问原始指针" << std::endl;
    std::cout << "   极少见的情况" << std::endl;

    std::cout << "\n\n💡 性能对比:" << std::endl;
    std::cout << "  make_unique:" << std::endl;
    std::cout << "    • 代码更简洁" << std::endl;
    std::cout << "    • 异常安全" << std::endl;
    std::cout << "    • 性能与直接构造相同" << std::endl;

    std::cout << "\n  make_shared:" << std::endl;
    std::cout << "    • 单次分配，性能更好" << std::endl;
    std::cout << "    • 缓存友好" << std::endl;
    std::cout << "    • 可能延迟内存释放（罕见）" << std::endl;

    std::cout << "\nmake 函数是智能指针的最佳伴侣！" << std::endl;
}

void demonstrateComparison() {
    printSeparator("完整对比");

    std::cout << "┌─────────────────────┬─────────────┬─────────────┐" << std::endl;
    std::cout << "│        特性         │   make      │   直接构造  │" << std::endl;
    std::cout << "├─────────────────────┼─────────────┼─────────────┤" << std::endl;
    std::cout << "│ 异常安全            │    ✅       │    ❌       │" << std::endl;
    std::cout << "│ 避免重复类型        │    ✅       │    ❌       │" << std::endl;
    std::cout << "│ 代码简洁            │    ✅       │    ❌       │" << std::endl;
    std::cout << "│ make_shared 性能    │    更好     │    一般     │" << std::endl;
    std::cout << "│ 自定义删除器        │    ❌       │    ✅       │" << std::endl;
    std::cout << "│ 控制内存分配        │    ❌       │    ✅       │" << std::endl;
    std::cout << "│ 初始化列表支持      │    一般     │    ✅       │" << std::endl;
    std::cout << "└─────────────────────┴─────────────┴─────────────┘" << std::endl;

    std::cout << "\n推荐: 除非有特殊需求，否则总是使用 make 函数" << std::endl;
}

int main() {
    std::cout << "=== C++11: make_unique 和 make_shared ===" << std::endl;

    demonstrateMakeUnique();
    demonstrateMakeUniqueAdvantages();
    demonstrateMakeShared();
    demonstrateMakeSharedPerformance();
    demonstrateMakeSharedCaveat();
    demonstrateMakeUniqueArray();
    demonstrateMakeSharedArray();
    demonstrateUseCases();
    demonstrateComparison();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. make_unique (C++14) 和 make_shared (C++11)" << std::endl;
    std::cout << "2. make 函数更安全、更简洁" << std::endl;
    std::cout << "3. make_shared 单次分配，性能更好" << std::endl;
    std::cout << "4. 避免异常导致的内存泄漏" << std::endl;
    std::cout << "5. 避免重复写类型名" << std::endl;
    std::cout << "6. 自定义删除器不能使用 make 函数" << std::endl;
    std::cout << "7. make_shared 可能延迟内存释放（weak_ptr）" << std::endl;
    std::cout << "8. 优先使用 make 函数创建智能指针" << std::endl;
    std::cout << "\nmake 函数：智能指针的首选创建方式！" << std::endl;

    return 0;
}
