/**
 * 示例: cpp14_std_1.cpp
 * 主题: std::make_unique - 工厂函数
 *
 * 知识点:
 * - std::make_unique 基础
 * - 为什么需要 make_unique
 * - 与 new 对比
 * - 异常安全
 * - 数组支持
 * - 完美转发
 * - 与 make_shared 对比
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_std_1
 */

#include <iostream>
#include <memory>
#include <string>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// ============ 测试类 ============

class Widget {
private:
    std::string name_;
    int value_;

public:
    Widget() : name_("default"), value_(0) {
        std::cout << "  Widget() 默认构造: " << name_ << std::endl;
    }

    Widget(const std::string& name) : name_(name), value_(0) {
        std::cout << "  Widget(string) 构造: " << name_ << std::endl;
    }

    Widget(const std::string& name, int value) : name_(name), value_(value) {
        std::cout << "  Widget(string, int) 构造: " << name_ << ", " << value_ << std::endl;
    }

    ~Widget() {
        std::cout << "  ~Widget() 析构: " << name_ << std::endl;
    }

    void show() const {
        std::cout << "  Widget: " << name_ << " = " << value_ << std::endl;
    }

    std::string getName() const { return name_; }
    int getValue() const { return value_; }
};

// ============ 基础概念 ============

void demonstrateBasicConcept() {
    printSeparator("make_unique 基础");

    std::cout << "C++14 std::make_unique:" << std::endl;
    std::cout << "• 创建 unique_ptr 的工厂函数" << std::endl;
    std::cout << "• 补全了 C++11 的缺失" << std::endl;
    std::cout << "• 类似 make_shared" << std::endl;
    std::cout << "• 异常安全" << std::endl;

    std::cout << "\n--- C++11 vs C++14 ---" << std::endl << std::endl;

    std::cout << "C++11 (必须用 new):" << std::endl;
    std::cout << "std::unique_ptr<Widget> p1(new Widget(\"old\"));" << std::endl;

    std::cout << "\nC++14 (make_unique):" << std::endl;
    std::cout << "auto p2 = std::make_unique<Widget>(\"new\");" << std::endl;

    std::cout << "\n--- 为什么需要 ---" << std::endl << std::endl;

    std::cout << "1. 异常安全性" << std::endl;
    std::cout << "2. 避免重复类型" << std::endl;
    std::cout << "3. 统一风格 (与 make_shared)" << std::endl;
    std::cout << "4. 无法被误用" << std::endl;
}

// ============ 基本用法 ============

void demonstrateBasicUsage() {
    printSeparator("基本用法");

    std::cout << "--- 默认构造 ---" << std::endl << std::endl;

    auto p1 = std::make_unique<Widget>();
    p1->show();

    std::cout << "\n--- 带参数构造 ---" << std::endl << std::endl;

    auto p2 = std::make_unique<Widget>("p2");
    p2->show();

    std::cout << "\n--- 多个参数 ---" << std::endl << std::endl;

    auto p3 = std::make_unique<Widget>("p3", 42);
    p3->show();

    std::cout << "\n--- 内置类型 ---" << std::endl << std::endl;

    auto int_ptr = std::make_unique<int>(123);
    std::cout << "  *int_ptr = " << *int_ptr << std::endl;

    auto str_ptr = std::make_unique<std::string>("Hello");
    std::cout << "  *str_ptr = " << *str_ptr << std::endl;

    std::cout << "\nmake_unique 支持任意类型" << std::endl;
}

// ============ 与 new 对比 ============

void demonstrateVsNew() {
    printSeparator("与 new 对比");

    std::cout << "--- 传统 new 方式 ---" << std::endl << std::endl;

    std::cout << "std::unique_ptr<Widget> p1(new Widget(\"old\"));" << std::endl;
    std::unique_ptr<Widget> p1(new Widget("old"));

    std::cout << "\n缺点:" << std::endl;
    std::cout << "• 重复类型名" << std::endl;
    std::cout << "• 可能异常不安全" << std::endl;
    std::cout << "• 显式使用 new" << std::endl;

    std::cout << "\n--- make_unique 方式 ---" << std::endl << std::endl;

    std::cout << "auto p2 = std::make_unique<Widget>(\"new\");" << std::endl;
    auto p2 = std::make_unique<Widget>("new");

    std::cout << "\n优点:" << std::endl;
    std::cout << "• 类型只写一次" << std::endl;
    std::cout << "• 异常安全" << std::endl;
    std::cout << "• 不直接使用 new" << std::endl;
    std::cout << "• 与 make_shared 风格统一" << std::endl;

    std::cout << "\n推荐使用 make_unique" << std::endl;
}

// ============ 异常安全性 ============

void processWidget(std::unique_ptr<Widget> w1, std::unique_ptr<Widget> w2) {
    std::cout << "  processWidget 调用" << std::endl;
    w1->show();
    w2->show();
}

int mightThrow() {
    std::cout << "  mightThrow() 可能抛出异常" << std::endl;
    // throw std::runtime_error("error");  // 假设这里抛出
    return 42;
}

void demonstrateExceptionSafety() {
    printSeparator("异常安全性");

    std::cout << "--- 潜在问题 (C++11) ---" << std::endl << std::endl;

    std::cout << "processWidget(" << std::endl;
    std::cout << "    std::unique_ptr<Widget>(new Widget(\"w1\"))," << std::endl;
    std::cout << "    std::unique_ptr<Widget>(new Widget(\"w2\"))" << std::endl;
    std::cout << ");" << std::endl << std::endl;

    std::cout << "问题：函数参数求值顺序未定义" << std::endl;
    std::cout << "可能顺序：" << std::endl;
    std::cout << "1. new Widget(\"w1\")" << std::endl;
    std::cout << "2. new Widget(\"w2\")" << std::endl;
    std::cout << "3. unique_ptr 构造" << std::endl;
    std::cout << "4. unique_ptr 构造" << std::endl;

    std::cout << "\n如果步骤 2 抛出异常，步骤 1 的内存泄漏！" << std::endl;

    std::cout << "\n--- 安全方式 (C++14) ---" << std::endl << std::endl;

    std::cout << "processWidget(" << std::endl;
    std::cout << "    std::make_unique<Widget>(\"w1\")," << std::endl;
    std::cout << "    std::make_unique<Widget>(\"w2\")" << std::endl;
    std::cout << ");" << std::endl << std::endl;

    processWidget(
        std::make_unique<Widget>("w1"),
        std::make_unique<Widget>("w2")
    );

    std::cout << "\nmake_unique 保证异常安全" << std::endl;
    std::cout << "对象创建和智能指针构造是原子的" << std::endl;
}

// ============ 数组支持 ============

void demonstrateArraySupport() {
    printSeparator("数组支持");

    std::cout << "--- 动态数组 ---" << std::endl << std::endl;

    auto arr = std::make_unique<int[]>(5);

    std::cout << "auto arr = std::make_unique<int[]>(5);" << std::endl << std::endl;

    for (int i = 0; i < 5; ++i) {
        arr[i] = i * 10;
    }

    std::cout << "数组内容: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- 对象数组 ---" << std::endl << std::endl;

    std::cout << "创建 Widget 数组:" << std::endl;
    auto widget_arr = std::make_unique<Widget[]>(3);

    std::cout << "\n析构顺序:" << std::endl;
    std::cout << "(widget_arr 离开作用域时自动析构)" << std::endl;

    std::cout << "\n--- 注意 ---" << std::endl << std::endl;

    std::cout << "• unique_ptr<T[]> 特化版本" << std::endl;
    std::cout << "• 支持数组下标操作" << std::endl;
    std::cout << "• 自动使用 delete[]" << std::endl;
    std::cout << "• 通常用 std::vector 更好" << std::endl;
}

// ============ 完美转发 ============

class ComplexWidget {
private:
    std::string str_;
    std::vector<int> vec_;

public:
    ComplexWidget(std::string s, std::vector<int> v)
        : str_(std::move(s)), vec_(std::move(v)) {
        std::cout << "  ComplexWidget 构造: " << str_
                  << ", vec.size=" << vec_.size() << std::endl;
    }

    ~ComplexWidget() {
        std::cout << "  ~ComplexWidget 析构: " << str_ << std::endl;
    }

    void show() const {
        std::cout << "  ComplexWidget: " << str_ << ", vec = [";
        for (size_t i = 0; i < vec_.size(); ++i) {
            std::cout << vec_[i];
            if (i < vec_.size() - 1) std::cout << ", ";
        }
        std::cout << "]" << std::endl;
    }
};

void demonstratePerfectForwarding() {
    printSeparator("完美转发");

    std::cout << "--- 移动参数 ---" << std::endl << std::endl;

    std::string str = "data";
    std::vector<int> vec = {1, 2, 3, 4, 5};

    std::cout << "创建前: str.size=" << str.size() << ", vec.size=" << vec.size() << std::endl << std::endl;

    auto p = std::make_unique<ComplexWidget>(std::move(str), std::move(vec));

    std::cout << "\n创建后: str.size=" << str.size() << ", vec.size=" << vec.size() << std::endl;
    std::cout << "(参数被移动，原变量为空)" << std::endl;

    p->show();

    std::cout << "\n--- 临时对象 ---" << std::endl << std::endl;

    auto p2 = std::make_unique<ComplexWidget>(
        "temporary",
        std::vector<int>{10, 20, 30}
    );

    p2->show();

    std::cout << "\nmake_unique 完美转发参数" << std::endl;
}

// ============ 与 make_shared 对比 ============

void demonstrateVsMakeShared() {
    printSeparator("与 make_shared 对比");

    std::cout << "--- make_unique ---" << std::endl << std::endl;

    auto u_ptr = std::make_unique<Widget>("unique");
    std::cout << "独占所有权" << std::endl;
    std::cout << "不能拷贝，只能移动" << std::endl;
    std::cout << "内存：对象单独分配" << std::endl;

    std::cout << "\n--- make_shared ---" << std::endl << std::endl;

    auto s_ptr = std::make_shared<Widget>("shared");
    std::cout << "共享所有权" << std::endl;
    std::cout << "可以拷贝" << std::endl;
    std::cout << "内存：对象和控制块一起分配（优化）" << std::endl;

    std::cout << "\n--- 相似之处 ---" << std::endl << std::endl;

    std::cout << "• 都是工厂函数" << std::endl;
    std::cout << "• 都避免显式 new" << std::endl;
    std::cout << "• 都支持完美转发" << std::endl;
    std::cout << "• 都更简洁" << std::endl;

    std::cout << "\n--- 差异 ---" << std::endl << std::endl;

    std::cout << "make_unique:" << std::endl;
    std::cout << "• 独占所有权" << std::endl;
    std::cout << "• 零开销" << std::endl;
    std::cout << "• 可自定义删除器（通过 unique_ptr 构造）" << std::endl;

    std::cout << "\nmake_shared:" << std::endl;
    std::cout << "• 共享所有权" << std::endl;
    std::cout << "• 引用计数开销" << std::endl;
    std::cout << "• 内存分配优化" << std::endl;
    std::cout << "• 不能自定义删除器（通过 make_shared）" << std::endl;
}

// ============ 实际应用 ============

class Resource {
private:
    std::string name_;

public:
    explicit Resource(const std::string& name) : name_(name) {
        std::cout << "  Resource 获取: " << name_ << std::endl;
    }

    ~Resource() {
        std::cout << "  Resource 释放: " << name_ << std::endl;
    }

    void use() {
        std::cout << "  使用资源: " << name_ << std::endl;
    }
};

std::unique_ptr<Resource> createResource(const std::string& name) {
    return std::make_unique<Resource>(name);
}

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- 工厂函数 ---" << std::endl << std::endl;

    auto res = createResource("Database");
    res->use();

    std::cout << "\n--- 容器中存储 ---" << std::endl << std::endl;

    std::vector<std::unique_ptr<Widget>> widgets;

    widgets.push_back(std::make_unique<Widget>("w1", 10));
    widgets.push_back(std::make_unique<Widget>("w2", 20));
    widgets.push_back(std::make_unique<Widget>("w3", 30));

    std::cout << "容器中的 Widget:" << std::endl;
    for (const auto& w : widgets) {
        w->show();
    }

    std::cout << "\n--- RAII 模式 ---" << std::endl << std::endl;

    {
        auto file_handle = std::make_unique<Resource>("File");
        file_handle->use();
        std::cout << "  作用域结束，自动释放..." << std::endl;
    }

    std::cout << "\n--- 所有权转移 ---" << std::endl << std::endl;

    auto original = std::make_unique<Widget>("original", 100);
    std::cout << "original 地址: " << original.get() << std::endl;

    auto transferred = std::move(original);
    std::cout << "transferred 地址: " << transferred.get() << std::endl;
    std::cout << "original 地址: " << original.get() << " (nullptr)" << std::endl;

    std::cout << "\nmake_unique 简化资源管理" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 总是使用 make_unique" << std::endl;
    std::cout << "   而不是 new" << std::endl;

    std::cout << "\n2. 返回 unique_ptr" << std::endl;
    std::cout << "   工厂函数" << std::endl;

    std::cout << "\n3. 与 auto 配合" << std::endl;
    std::cout << "   auto p = make_unique<T>()" << std::endl;

    std::cout << "\n4. 容器存储" << std::endl;
    std::cout << "   vector<unique_ptr<T>>" << std::endl;

    std::cout << "\n5. RAII 资源管理" << std::endl;
    std::cout << "   自动释放" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 无法自定义删除器" << std::endl;
    std::cout << "   需要时用 unique_ptr 构造" << std::endl;

    std::cout << "\n2. 数组形式少用" << std::endl;
    std::cout << "   优先 std::vector" << std::endl;

    std::cout << "\n3. 移动而非拷贝" << std::endl;
    std::cout << "   unique_ptr 不可拷贝" << std::endl;

    std::cout << "\n4. 不要保存裸指针" << std::endl;
    std::cout << "   使用 get() 仅用于传参" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 独占所有权" << std::endl;
    std::cout << "  • 工厂函数返回值" << std::endl;
    std::cout << "  • RAII 资源管理" << std::endl;
    std::cout << "  • 容器元素" << std::endl;
    std::cout << "  • 替代裸指针" << std::endl;

    std::cout << "\n\n💡 何时不用:" << std::endl;
    std::cout << "  • 需要共享所有权 (用 shared_ptr)" << std::endl;
    std::cout << "  • 需要自定义删除器 (用 unique_ptr 构造)" << std::endl;
    std::cout << "  • 栈上对象就够了" << std::endl;

    std::cout << "\nmake_unique：现代 C++ 的标配！" << std::endl;
}

int main() {
    std::cout << "=== C++14: std::make_unique 工厂函数 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicUsage();
    demonstrateVsNew();
    demonstrateExceptionSafety();
    demonstrateArraySupport();
    demonstratePerfectForwarding();
    demonstrateVsMakeShared();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. C++14 补充的工厂函数" << std::endl;
    std::cout << "2. 创建 unique_ptr" << std::endl;
    std::cout << "3. 异常安全" << std::endl;
    std::cout << "4. 避免重复类型" << std::endl;
    std::cout << "5. 完美转发参数" << std::endl;
    std::cout << "6. 支持数组" << std::endl;
    std::cout << "7. 与 make_shared 统一风格" << std::endl;
    std::cout << "8. 现代 C++ 最佳实践" << std::endl;
    std::cout << "\nmake_unique：让 C++11 更完整！" << std::endl;

    return 0;
}
