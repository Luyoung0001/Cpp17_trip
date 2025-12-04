/**
 * 示例: cpp11_move_4.cpp
 * 主题: 只移动类型与容器
 *
 * 知识点:
 * - 只移动类型（move-only types）
 * - unique_ptr 作为只移动类型的典型
 * - 容器中的移动语义
 * - std::move 与容器操作
 * - 设计只移动类型的场景
 *
 * 编译运行:
 * make cpp11_move_4
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <utility>
#include <algorithm>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateMoveOnlyTypes() {
    printSeparator("只移动类型");

    std::cout << "什么是只移动类型？" << std::endl << std::endl;

    std::cout << "定义：" << std::endl;
    std::cout << "  • 只有移动构造/赋值" << std::endl;
    std::cout << "  • 删除了拷贝构造/赋值" << std::endl;
    std::cout << "  • 无法拷贝，只能移动" << std::endl;

    std::cout << "\n为什么需要？" << std::endl;
    std::cout << "  • 独占资源：unique_ptr、thread、fstream" << std::endl;
    std::cout << "  • 避免意外拷贝" << std::endl;
    std::cout << "  • 明确所有权转移语义" << std::endl;

    std::cout << "\n常见的只移动类型：" << std::endl;
    std::cout << "  • std::unique_ptr" << std::endl;
    std::cout << "  • std::thread" << std::endl;
    std::cout << "  • std::ifstream/ofstream" << std::endl;
    std::cout << "  • std::future" << std::endl;
    std::cout << "  • std::promise" << std::endl;
}

// 自定义只移动类型
class UniqueResource {
public:
    UniqueResource(const std::string& name = "Resource")
        : name_(name), data_(new int[100]) {
        std::cout << "  [构造] " << name_ << std::endl;
    }

    // 删除拷贝操作
    UniqueResource(const UniqueResource&) = delete;
    UniqueResource& operator=(const UniqueResource&) = delete;

    // 提供移动操作
    UniqueResource(UniqueResource&& other) noexcept
        : name_(std::move(other.name_)), data_(other.data_) {
        other.data_ = nullptr;
        std::cout << "  [移动构造] " << name_ << std::endl;
    }

    UniqueResource& operator=(UniqueResource&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            name_ = std::move(other.name_);
            data_ = other.data_;
            other.data_ = nullptr;
            std::cout << "  [移动赋值] " << name_ << std::endl;
        }
        return *this;
    }

    ~UniqueResource() {
        std::cout << "  [析构] " << name_ << std::endl;
        delete[] data_;
    }

    const std::string& name() const { return name_; }

private:
    std::string name_;
    int* data_;
};

void demonstrateCustomMoveOnly() {
    printSeparator("自定义只移动类型");

    std::cout << "class UniqueResource {" << std::endl;
    std::cout << "    // 删除拷贝" << std::endl;
    std::cout << "    UniqueResource(const UniqueResource&) = delete;" << std::endl;
    std::cout << "    UniqueResource& operator=(const UniqueResource&) = delete;" << std::endl;
    std::cout << std::endl;
    std::cout << "    // 提供移动" << std::endl;
    std::cout << "    UniqueResource(UniqueResource&&) noexcept;" << std::endl;
    std::cout << "    UniqueResource& operator=(UniqueResource&&) noexcept;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    std::cout << "UniqueResource r1(\"First\");" << std::endl;
    UniqueResource r1("First");

    // UniqueResource r2 = r1;  // 错误！拷贝被删除
    std::cout << "\n// UniqueResource r2 = r1;  // 编译错误！" << std::endl;

    std::cout << "\nUniqueResource r2 = std::move(r1);  // OK，移动" << std::endl;
    UniqueResource r2 = std::move(r1);

    std::cout << "\nr1.name() = \"" << r1.name() << "\" (被移走)" << std::endl;
    std::cout << "r2.name() = \"" << r2.name() << "\"" << std::endl;

    std::cout << "\n⭐ 只移动类型强制显式转移所有权" << std::endl;

    std::cout << "\n析构：" << std::endl;
}

void demonstrateUniquePtrBasics() {
    printSeparator("unique_ptr - 标准只移动类型");

    std::cout << "unique_ptr 特点：" << std::endl;
    std::cout << "  • 独占所有权" << std::endl;
    std::cout << "  • 不能拷贝，只能移动" << std::endl;
    std::cout << "  • 自动管理内存" << std::endl;

    std::cout << "\n--- 基本使用 ---" << std::endl << std::endl;

    std::cout << "auto p1 = make_unique<int>(42);" << std::endl;
    auto p1 = std::make_unique<int>(42);
    std::cout << "*p1 = " << *p1 << std::endl;

    // auto p2 = p1;  // 错误！
    std::cout << "\n// auto p2 = p1;  // 编译错误！unique_ptr 不能拷贝" << std::endl;

    std::cout << "\nauto p2 = std::move(p1);  // OK，转移所有权" << std::endl;
    auto p2 = std::move(p1);

    std::cout << "p1.get() = " << p1.get() << " (nullptr)" << std::endl;
    std::cout << "p2.get() = " << p2.get() << std::endl;
    std::cout << "*p2 = " << *p2 << std::endl;

    std::cout << "\n--- 函数参数和返回值 ---" << std::endl << std::endl;

    auto process = [](std::unique_ptr<int> ptr) {
        std::cout << "  process: *ptr = " << *ptr << std::endl;
        // ptr 在函数结束时自动释放
    };

    auto create = []() -> std::unique_ptr<int> {
        return std::make_unique<int>(100);
    };

    std::cout << "传递 unique_ptr（转移所有权）：" << std::endl;
    auto p3 = std::make_unique<int>(99);
    process(std::move(p3));  // 转移所有权
    std::cout << "p3.get() = " << p3.get() << " (已转移)" << std::endl;

    std::cout << "\n返回 unique_ptr（自动移动）：" << std::endl;
    auto p4 = create();
    std::cout << "*p4 = " << *p4 << std::endl;
}

void demonstrateVectorWithMove() {
    printSeparator("容器中的移动语义");

    std::cout << "vector 的移动操作优化：" << std::endl << std::endl;

    std::vector<UniqueResource> vec;

    std::cout << "--- 1. push_back 左值（拷贝）---" << std::endl << std::endl;

    UniqueResource r1("Resource1");
    // vec.push_back(r1);  // 错误！UniqueResource 不能拷贝

    std::cout << "// vec.push_back(r1);  // 错误！只移动类型不能拷贝" << std::endl;

    std::cout << "\n--- 2. push_back std::move（移动）---" << std::endl << std::endl;

    std::cout << "vec.push_back(std::move(r1));" << std::endl;
    vec.push_back(std::move(r1));
    std::cout << "r1 被移走，vec 获得所有权" << std::endl;

    std::cout << "\n--- 3. push_back 临时对象（自动移动）---" << std::endl << std::endl;

    std::cout << "vec.push_back(UniqueResource(\"Resource2\"));" << std::endl;
    vec.push_back(UniqueResource("Resource2"));

    std::cout << "\n--- 4. emplace_back（就地构造）---" << std::endl << std::endl;

    std::cout << "vec.emplace_back(\"Resource3\");" << std::endl;
    vec.emplace_back("Resource3");
    std::cout << "直接在 vector 中构造，最高效" << std::endl;

    std::cout << "\nvec.size() = " << vec.size() << std::endl;

    std::cout << "\nvector 清理：" << std::endl;
}

void demonstrateVectorResize() {
    printSeparator("vector 扩容与移动");

    std::cout << "vector 扩容时的行为：" << std::endl << std::endl;

    std::cout << "C++03（拷贝）：" << std::endl;
    std::cout << "  • 扩容时拷贝所有元素" << std::endl;
    std::cout << "  • 大对象很慢" << std::endl;

    std::cout << "\nC++11（移动）：" << std::endl;
    std::cout << "  • 扩容时移动所有元素" << std::endl;
    std::cout << "  • 如果移动构造是 noexcept" << std::endl;
    std::cout << "  • 否则仍然拷贝（异常安全）" << std::endl;

    std::cout << "\n--- 演示 ---" << std::endl << std::endl;

    std::vector<UniqueResource> vec;
    vec.reserve(2);  // 预留空间，避免扩容

    std::cout << "添加元素（不扩容）：" << std::endl;
    vec.emplace_back("A");
    vec.emplace_back("B");

    std::cout << "\n添加元素（触发扩容）：" << std::endl;
    vec.emplace_back("C");
    std::cout << "元素被移动到新内存" << std::endl;

    std::cout << "\n⭐ 移动构造必须是 noexcept，vector 才会使用" << std::endl;

    std::cout << "\nvector 清理：" << std::endl;
}

void demonstrateContainerAlgorithms() {
    printSeparator("算法与移动语义");

    std::cout << "STL 算法利用移动语义：" << std::endl << std::endl;

    std::vector<std::string> vec{"apple", "banana", "cherry", "date"};

    std::cout << "原始 vector：";
    for (const auto& s : vec) std::cout << " " << s;
    std::cout << std::endl;

    std::cout << "\n--- std::move (算法版本) ---" << std::endl << std::endl;

    std::vector<std::string> vec2(vec.size());
    std::move(vec.begin(), vec.end(), vec2.begin());  // 移动算法

    std::cout << "std::move(vec.begin(), vec.end(), vec2.begin());" << std::endl;
    std::cout << "\nvec (被移走)：";
    for (const auto& s : vec) std::cout << " \"" << s << "\"";
    std::cout << std::endl;

    std::cout << "vec2 (新位置)：";
    for (const auto& s : vec2) std::cout << " " << s;
    std::cout << std::endl;

    std::cout << "\n--- std::remove_if + erase ---" << std::endl << std::endl;

    std::vector<std::string> vec3{"a", "bb", "c", "ddd", "e"};

    std::cout << "移除长度 > 1 的字符串：" << std::endl;
    auto it = std::remove_if(vec3.begin(), vec3.end(),
                             [](const std::string& s) { return s.size() > 1; });
    vec3.erase(it, vec3.end());

    std::cout << "结果：";
    for (const auto& s : vec3) std::cout << " " << s;
    std::cout << std::endl;

    std::cout << "\n⭐ 算法自动利用移动语义，提升性能" << std::endl;
}

void demonstrateUniqueResource() {
    printSeparator("unique_ptr 实际应用");

    std::cout << "场景：管理动态分配的资源" << std::endl << std::endl;

    // 工厂函数
    auto createWidget = [](int id) -> std::unique_ptr<std::string> {
        return std::make_unique<std::string>("Widget_" + std::to_string(id));
    };

    std::cout << "unique_ptr<string> createWidget(int id);" << std::endl;
    std::cout << std::endl;

    auto widget1 = createWidget(1);
    std::cout << "auto widget1 = createWidget(1);" << std::endl;
    std::cout << "*widget1 = \"" << *widget1 << "\"" << std::endl;

    // 转移所有权
    auto widget2 = std::move(widget1);
    std::cout << "\nauto widget2 = std::move(widget1);" << std::endl;
    std::cout << "widget1 = " << (widget1 ? "有效" : "nullptr") << std::endl;
    std::cout << "*widget2 = \"" << *widget2 << "\"" << std::endl;

    // 容器中的 unique_ptr
    std::cout << "\n--- 容器中的 unique_ptr ---" << std::endl << std::endl;

    std::vector<std::unique_ptr<std::string>> widgets;

    std::cout << "vector<unique_ptr<string>> widgets;" << std::endl;
    std::cout << "widgets.push_back(createWidget(1));" << std::endl;
    std::cout << "widgets.push_back(createWidget(2));" << std::endl;
    std::cout << "widgets.push_back(createWidget(3));" << std::endl;

    widgets.push_back(createWidget(1));
    widgets.push_back(createWidget(2));
    widgets.push_back(createWidget(3));

    std::cout << "\nwidgets 内容：" << std::endl;
    for (const auto& w : widgets) {
        std::cout << "  " << *w << std::endl;
    }

    std::cout << "\n⭐ unique_ptr 让资源管理既安全又高效" << std::endl;
}

void demonstrateMovableButNotCopyable() {
    printSeparator("可移动不可拷贝的设计原则");

    std::cout << "何时设计只移动类型？" << std::endl << std::endl;

    std::cout << "1. 独占资源" << std::endl;
    std::cout << "   • 文件句柄：fstream" << std::endl;
    std::cout << "   • 线程：std::thread" << std::endl;
    std::cout << "   • 互斥锁：std::mutex" << std::endl;
    std::cout << "   • 独占指针：unique_ptr" << std::endl;

    std::cout << "\n2. 昂贵的拷贝" << std::endl;
    std::cout << "   • 大型数据结构" << std::endl;
    std::cout << "   • 避免意外的昂贵拷贝" << std::endl;

    std::cout << "\n3. 明确所有权转移" << std::endl;
    std::cout << "   • 强制使用 std::move" << std::endl;
    std::cout << "   • 代码意图清晰" << std::endl;

    std::cout << "\n--- 实现模式 ---" << std::endl << std::endl;

    std::cout << "class MoveOnly {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    // 1. 删除拷贝" << std::endl;
    std::cout << "    MoveOnly(const MoveOnly&) = delete;" << std::endl;
    std::cout << "    MoveOnly& operator=(const MoveOnly&) = delete;" << std::endl;
    std::cout << std::endl;

    std::cout << "    // 2. 提供移动（标记 noexcept）" << std::endl;
    std::cout << "    MoveOnly(MoveOnly&&) noexcept = default;" << std::endl;
    std::cout << "    MoveOnly& operator=(MoveOnly&&) noexcept = default;" << std::endl;
    std::cout << "};" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 使用只移动类型：" << std::endl << std::endl;

    std::cout << "1. 优先使用 unique_ptr 而不是原始指针" << std::endl;
    std::cout << "   unique_ptr<T> p = make_unique<T>();  // ✅" << std::endl;
    std::cout << "   T* p = new T();  // ❌ 需要手动 delete" << std::endl;

    std::cout << "\n2. 容器中使用移动语义" << std::endl;
    std::cout << "   vec.push_back(std::move(obj));  // 转移所有权" << std::endl;
    std::cout << "   vec.emplace_back(args...);      // 就地构造" << std::endl;

    std::cout << "\n3. 传递 unique_ptr" << std::endl;
    std::cout << "   void sink(unique_ptr<T> p);       // 获取所有权" << std::endl;
    std::cout << "   void observe(const T& obj);       // 只观察" << std::endl;
    std::cout << "   void modify(T& obj);              // 修改但不拥有" << std::endl;

    std::cout << "\n4. 返回 unique_ptr" << std::endl;
    std::cout << "   unique_ptr<T> create() {" << std::endl;
    std::cout << "       return make_unique<T>();  // 自动移动" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n\n⚠️  常见错误：" << std::endl << std::endl;

    std::cout << "1. 忘记 std::move" << std::endl;
    std::cout << "   vec.push_back(unique_obj);  // 错误！不能拷贝" << std::endl;
    std::cout << "   vec.push_back(std::move(unique_obj));  // 正确" << std::endl;

    std::cout << "\n2. 移动后继续使用" << std::endl;
    std::cout << "   process(std::move(ptr));" << std::endl;
    std::cout << "   *ptr = 10;  // 危险！ptr 可能是 nullptr" << std::endl;

    std::cout << "\n3. 不必要的只移动" << std::endl;
    std::cout << "   • 小对象拷贝可能比移动更快" << std::endl;
    std::cout << "   • 只对真正需要的类型禁用拷贝" << std::endl;

    std::cout << "\n\n⭐ 记住：" << std::endl;
    std::cout << "  • 只移动类型明确表达独占所有权" << std::endl;
    std::cout << "  • unique_ptr 是最常用的只移动类型" << std::endl;
    std::cout << "  • 容器和算法天然支持移动语义" << std::endl;
}

int main() {
    std::cout << "=== C++11: 只移动类型与容器 ===" << std::endl;

    demonstrateMoveOnlyTypes();
    demonstrateCustomMoveOnly();
    demonstrateUniquePtrBasics();
    demonstrateVectorWithMove();
    demonstrateVectorResize();
    demonstrateContainerAlgorithms();
    demonstrateUniqueResource();
    demonstrateMovableButNotCopyable();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 只移动类型：删除拷贝，只提供移动" << std::endl;
    std::cout << "2. unique_ptr 是最常用的只移动类型" << std::endl;
    std::cout << "3. 容器可以存储只移动类型" << std::endl;
    std::cout << "4. vector 扩容时会移动元素（如果 noexcept）" << std::endl;
    std::cout << "5. STL 算法自动利用移动语义" << std::endl;
    std::cout << "6. emplace_back 比 push_back(move(...)) 更高效" << std::endl;
    std::cout << "7. 只移动类型明确表达独占所有权语义" << std::endl;
    std::cout << "8. 设计原则：独占资源、避免昂贵拷贝、明确所有权" << std::endl;

    return 0;
}
