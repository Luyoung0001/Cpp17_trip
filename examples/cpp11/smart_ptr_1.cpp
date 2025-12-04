/**
 * 示例: cpp11_smart_ptr_1.cpp
 * 主题: unique_ptr 独占所有权智能指针
 *
 * 知识点:
 * - unique_ptr 的基本用法与原理
 * - 独占所有权语义
 * - 移动语义与所有权转移
 * - release() 与 reset() 操作
 * - 数组管理
 * - 自定义删除器
 * - 与容器配合使用
 * - 性能与零开销抽象
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_smart_ptr_1
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

class Resource {
public:
    explicit Resource(int id) : id_(id) {
        std::cout << "  [构造] Resource " << id_ << std::endl;
    }

    ~Resource() {
        std::cout << "  [析构] Resource " << id_ << std::endl;
    }

    void use() const {
        std::cout << "  使用 Resource " << id_ << std::endl;
    }

    int getId() const { return id_; }

private:
    int id_;
};

void demonstrateBasics() {
    printSeparator("unique_ptr 基础");

    std::cout << "unique_ptr: 独占所有权的智能指针" << std::endl;
    std::cout << "• 自动管理动态内存" << std::endl;
    std::cout << "• 离开作用域自动释放" << std::endl;
    std::cout << "• 零开销抽象" << std::endl;

    std::cout << "\n--- 基本用法 ---" << std::endl << std::endl;

    {
        // 创建 unique_ptr
        std::unique_ptr<Resource> ptr1(new Resource(1));

        // 使用指针
        ptr1->use();
        std::cout << "  ID: " << (*ptr1).getId() << std::endl;

        // 检查是否为空
        if (ptr1) {
            std::cout << "  ptr1 不为空" << std::endl;
        }

        // 获取原始指针（通常不推荐直接使用）
        Resource* raw = ptr1.get();
        std::cout << "  原始指针: " << raw << std::endl;

        std::cout << "\n离开作用域，自动释放:" << std::endl;
    }  // Resource 1 在此处自动析构

    std::cout << "\n--- 空指针 ---" << std::endl << std::endl;

    std::unique_ptr<Resource> emptyPtr;
    if (!emptyPtr) {
        std::cout << "空 unique_ptr" << std::endl;
    }

    std::cout << "\n--- 与原始指针的对比 ---" << std::endl << std::endl;

    std::cout << "❌ 原始指针:" << std::endl;
    std::cout << "Resource* p = new Resource(2);" << std::endl;
    std::cout << "// ... 使用 p" << std::endl;
    std::cout << "delete p;  // 容易忘记！" << std::endl;

    std::cout << "\n✅ unique_ptr:" << std::endl;
    std::cout << "std::unique_ptr<Resource> p(new Resource(2));" << std::endl;
    std::cout << "// ... 使用 p" << std::endl;
    std::cout << "// 自动释放，不会泄漏！" << std::endl;
}

void demonstrateExclusiveOwnership() {
    printSeparator("独占所有权");

    std::cout << "unique_ptr 独占所有权特性：" << std::endl;
    std::cout << "• 同一时刻只有一个 unique_ptr 拥有资源" << std::endl;
    std::cout << "• 禁止拷贝构造和拷贝赋值" << std::endl;
    std::cout << "• 支持移动语义" << std::endl;

    std::cout << "\n--- 禁止拷贝 ---" << std::endl << std::endl;

    std::unique_ptr<Resource> ptr1(new Resource(10));

    std::cout << "std::unique_ptr<Resource> ptr1(new Resource(10));" << std::endl;
    std::cout << std::endl;

    std::cout << "❌ 不能拷贝:" << std::endl;
    std::cout << "// std::unique_ptr<Resource> ptr2 = ptr1;     // 编译错误！" << std::endl;
    std::cout << "// std::unique_ptr<Resource> ptr3(ptr1);      // 编译错误！" << std::endl;

    // 实际上是禁用的
    // std::unique_ptr<Resource> ptr2 = ptr1;  // Error!
    // std::unique_ptr<Resource> ptr3(ptr1);   // Error!

    std::cout << "\n--- 移动所有权 ---" << std::endl << std::endl;

    std::cout << "✅ 可以移动:" << std::endl;
    std::cout << "auto ptr2 = std::move(ptr1);" << std::endl << std::endl;

    auto ptr2 = std::move(ptr1);

    std::cout << "移动后:" << std::endl;
    std::cout << "  ptr1.get() == nullptr: " << std::boolalpha << (ptr1.get() == nullptr) << std::endl;
    std::cout << "  ptr2.get() != nullptr: " << (ptr2.get() != nullptr) << std::endl;

    if (ptr2) {
        ptr2->use();
    }

    std::cout << "\n--- 移动赋值 ---" << std::endl << std::endl;

    std::unique_ptr<Resource> ptr3(new Resource(11));
    std::unique_ptr<Resource> ptr4(new Resource(12));

    std::cout << "ptr3 拥有 Resource 11, ptr4 拥有 Resource 12" << std::endl;
    std::cout << "执行: ptr3 = std::move(ptr4);" << std::endl << std::endl;

    ptr3 = std::move(ptr4);  // Resource 11 被删除，ptr3 接管 Resource 12

    std::cout << "\n移动赋值后:" << std::endl;
    std::cout << "  ptr3 拥有 Resource 12" << std::endl;
    std::cout << "  ptr4 为空" << std::endl;

    std::cout << "\n离开作用域:" << std::endl;
}

std::unique_ptr<Resource> createResource(int id) {
    std::cout << "  工厂函数创建资源" << std::endl;
    return std::unique_ptr<Resource>(new Resource(id));
    // 返回值优化（RVO），不需要显式 std::move
}

void acceptByValue(std::unique_ptr<Resource> ptr) {
    std::cout << "  函数接收所有权" << std::endl;
    if (ptr) {
        ptr->use();
    }
    std::cout << "  函数结束，释放资源:" << std::endl;
}

void acceptByReference(std::unique_ptr<Resource>& ptr) {
    std::cout << "  函数借用资源（引用）" << std::endl;
    if (ptr) {
        ptr->use();
    }
    std::cout << "  函数结束，资源仍属于调用者" << std::endl;
}

void demonstrateFunctionUsage() {
    printSeparator("函数中使用 unique_ptr");

    std::cout << "--- 从函数返回 ---" << std::endl << std::endl;

    auto ptr1 = createResource(20);
    std::cout << "\n返回的 unique_ptr 可以直接使用" << std::endl;
    ptr1->use();

    std::cout << "\n⭐ 这是工厂函数的推荐模式" << std::endl;

    std::cout << "\n--- 传值：转移所有权 ---" << std::endl << std::endl;

    std::unique_ptr<Resource> ptr2(new Resource(21));
    std::cout << "调用 acceptByValue(std::move(ptr2)):" << std::endl;
    acceptByValue(std::move(ptr2));

    std::cout << "\n调用后 ptr2 为空: " << std::boolalpha << (ptr2 == nullptr) << std::endl;

    std::cout << "\n--- 传引用：借用资源 ---" << std::endl << std::endl;

    std::unique_ptr<Resource> ptr3(new Resource(22));
    std::cout << "调用 acceptByReference(ptr3):" << std::endl;
    acceptByReference(ptr3);

    std::cout << "\n调用后 ptr3 仍然有效:" << std::endl;
    ptr3->use();

    std::cout << "\n--- 参数传递最佳实践 ---" << std::endl << std::endl;

    std::cout << "1. 转移所有权：void func(std::unique_ptr<T> ptr);" << std::endl;
    std::cout << "   调用: func(std::move(ptr));" << std::endl;

    std::cout << "\n2. 借用访问：void func(T& obj) 或 void func(const T& obj);" << std::endl;
    std::cout << "   调用: func(*ptr);" << std::endl;

    std::cout << "\n3. 可选借用：void func(T* ptr);" << std::endl;
    std::cout << "   调用: func(ptr.get());" << std::endl;

    std::cout << "\n离开作用域:" << std::endl;
}

void demonstrateReleaseAndReset() {
    printSeparator("release() 和 reset()");

    std::cout << "--- release(): 放弃所有权 ---" << std::endl << std::endl;

    std::unique_ptr<Resource> ptr1(new Resource(30));

    std::cout << "调用 release():" << std::endl;
    Resource* raw = ptr1.release();

    std::cout << "\nrelease() 后:" << std::endl;
    std::cout << "  ptr1.get() == nullptr: " << std::boolalpha << (ptr1.get() == nullptr) << std::endl;
    std::cout << "  原始指针仍然有效" << std::endl;

    raw->use();

    std::cout << "\n⚠️  现在必须手动管理内存:" << std::endl;
    delete raw;

    std::cout << "\n--- reset(): 重置指针 ---" << std::endl << std::endl;

    std::unique_ptr<Resource> ptr2(new Resource(31));
    std::cout << "ptr2 拥有 Resource 31" << std::endl;

    std::cout << "\n调用 ptr2.reset(new Resource(32)):" << std::endl;
    ptr2.reset(new Resource(32));  // 先删除 31，再接管 32

    std::cout << "\nreset() 后 ptr2 拥有 Resource 32" << std::endl;
    ptr2->use();

    std::cout << "\n调用 ptr2.reset() (无参数):" << std::endl;
    ptr2.reset();  // 删除当前资源，ptr2 变为空

    std::cout << "ptr2 现在为空: " << std::boolalpha << (ptr2 == nullptr) << std::endl;

    std::cout << "\n--- 使用场景 ---" << std::endl << std::endl;

    std::cout << "release(): 需要将所有权转给非智能指针管理时" << std::endl;
    std::cout << "  • 与旧 API 交互" << std::endl;
    std::cout << "  • 转移到其他管理机制" << std::endl;

    std::cout << "\nreset(): 提前释放或重新分配资源" << std::endl;
    std::cout << "  • 不等作用域结束就释放" << std::endl;
    std::cout << "  • 替换当前管理的对象" << std::endl;
}

void demonstrateArrays() {
    printSeparator("管理数组");

    std::cout << "unique_ptr 可以管理数组：" << std::endl;
    std::cout << "• 使用 std::unique_ptr<T[]> 特化" << std::endl;
    std::cout << "• 自动调用 delete[] 而不是 delete" << std::endl;
    std::cout << "• 支持下标运算符" << std::endl;

    std::cout << "\n--- 基本用法 ---" << std::endl << std::endl;

    std::unique_ptr<int[]> arr(new int[5]{1, 2, 3, 4, 5});

    std::cout << "数组元素: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;

    arr[2] = 100;
    std::cout << "修改 arr[2] = 100" << std::endl;
    std::cout << "arr[2] = " << arr[2] << std::endl;

    std::cout << "\n--- 动态大小数组 ---" << std::endl << std::endl;

    int size = 10;
    std::unique_ptr<double[]> dynArr(new double[size]);

    for (int i = 0; i < size; ++i) {
        dynArr[i] = i * 1.5;
    }

    std::cout << "动态数组前 5 个元素: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << dynArr[i] << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- 最佳实践 ---" << std::endl << std::endl;

    std::cout << "✅ 推荐使用 std::vector 而不是 unique_ptr<T[]>:" << std::endl;
    std::cout << "std::vector<int> vec{1, 2, 3, 4, 5};  // 更安全、更灵活" << std::endl;

    std::cout << "\nunique_ptr<T[]> 的使用场景:" << std::endl;
    std::cout << "• 与 C API 交互" << std::endl;
    std::cout << "• 性能关键且不需要 vector 功能" << std::endl;

    std::cout << "\n离开作用域，自动 delete[]:" << std::endl;
}

struct FileDeleter {
    void operator()(FILE* fp) const {
        if (fp) {
            std::cout << "  [自定义删除器] 关闭文件" << std::endl;
            fclose(fp);
        }
    }
};

void demonstrateCustomDeleters() {
    printSeparator("自定义删除器");

    std::cout << "unique_ptr 支持自定义删除器：" << std::endl;
    std::cout << "• 管理非内存资源（文件、锁、连接等）" << std::endl;
    std::cout << "• 使用特定的清理逻辑" << std::endl;

    std::cout << "\n--- 函数对象删除器 ---" << std::endl << std::endl;

    {
        std::cout << "打开文件 /tmp/test.txt" << std::endl;
        std::unique_ptr<FILE, FileDeleter> filePtr(
            fopen("/tmp/test.txt", "w")
        );

        if (filePtr) {
            fprintf(filePtr.get(), "Hello from unique_ptr!\n");
            std::cout << "写入文件成功" << std::endl;
        }

        std::cout << "离开作用域:" << std::endl;
    }  // 自动关闭文件

    std::cout << "\n--- Lambda 删除器 ---" << std::endl << std::endl;

    {
        auto deleter = [](Resource* p) {
            std::cout << "  [Lambda 删除器] 删除资源" << std::endl;
            delete p;
        };

        std::unique_ptr<Resource, decltype(deleter)> ptr(
            new Resource(40), deleter
        );

        ptr->use();

        std::cout << "离开作用域:" << std::endl;
    }

    std::cout << "\n--- 自定义清理逻辑 ---" << std::endl << std::endl;

    struct Connection {
        int id_;
        Connection(int id) : id_(id) {
            std::cout << "  打开连接 " << id_ << std::endl;
        }
    };

    auto closeConnection = [](Connection* conn) {
        if (conn) {
            std::cout << "  关闭连接 " << conn->id_ << std::endl;
            delete conn;
        }
    };

    {
        std::unique_ptr<Connection, decltype(closeConnection)> conn(
            new Connection(100), closeConnection
        );

        std::cout << "使用连接..." << std::endl;
        std::cout << "离开作用域:" << std::endl;
    }

    std::cout << "\n⭐ 自定义删除器让 unique_ptr 管理任何资源" << std::endl;
}

void demonstrateContainers() {
    printSeparator("与容器配合");

    std::cout << "unique_ptr 可以存储在容器中：" << std::endl;
    std::cout << "• 容器拥有资源的所有权" << std::endl;
    std::cout << "• 必须使用移动语义" << std::endl;
    std::cout << "• 清空容器会自动释放所有资源" << std::endl;

    std::cout << "\n--- vector<unique_ptr> ---" << std::endl << std::endl;

    std::vector<std::unique_ptr<Resource>> resources;

    std::cout << "添加元素（必须移动）:" << std::endl;
    resources.push_back(std::unique_ptr<Resource>(new Resource(50)));
    resources.push_back(std::unique_ptr<Resource>(new Resource(51)));
    resources.push_back(std::unique_ptr<Resource>(new Resource(52)));

    std::cout << "\n遍历 vector:" << std::endl;
    for (const auto& ptr : resources) {
        ptr->use();
    }

    std::cout << "\n使用算法:" << std::endl;
    auto it = std::find_if(resources.begin(), resources.end(),
                           [](const std::unique_ptr<Resource>& ptr) {
                               return ptr->getId() == 51;
                           });

    if (it != resources.end()) {
        std::cout << "找到 Resource 51" << std::endl;
    }

    std::cout << "\n清空 vector:" << std::endl;
    resources.clear();  // 所有 Resource 被自动删除

    std::cout << "\n--- 多态容器 ---" << std::endl << std::endl;

    class Base {
    public:
        virtual ~Base() { std::cout << "  [析构] Base" << std::endl; }
        virtual void action() const = 0;
    };

    class Derived1 : public Base {
    public:
        ~Derived1() override { std::cout << "  [析构] Derived1" << std::endl; }
        void action() const override {
            std::cout << "  Derived1 action" << std::endl;
        }
    };

    class Derived2 : public Base {
    public:
        ~Derived2() override { std::cout << "  [析构] Derived2" << std::endl; }
        void action() const override {
            std::cout << "  Derived2 action" << std::endl;
        }
    };

    std::vector<std::unique_ptr<Base>> polymorphic;
    polymorphic.push_back(std::unique_ptr<Base>(new Derived1()));
    polymorphic.push_back(std::unique_ptr<Base>(new Derived2()));

    std::cout << "多态调用:" << std::endl;
    for (const auto& ptr : polymorphic) {
        ptr->action();
    }

    std::cout << "\n清空多态容器:" << std::endl;
    polymorphic.clear();
}

// C++14 make_unique 的 C++11 实现
template<typename T, typename... Args>
std::unique_ptr<T> make_unique_impl(Args&&... args) {
    return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

void demonstrateMakeUnique() {
    printSeparator("make_unique (C++14)");

    std::cout << "C++14 引入 std::make_unique：" << std::endl;
    std::cout << "• 异常安全" << std::endl;
    std::cout << "• 避免重复类型名" << std::endl;
    std::cout << "• 更简洁" << std::endl;

    std::cout << "\n--- 基本用法 ---" << std::endl << std::endl;

    std::cout << "// C++11 方式" << std::endl;
    std::cout << "std::unique_ptr<Resource> p1(new Resource(60));" << std::endl << std::endl;

    std::cout << "// C++14 方式（推荐）" << std::endl;
    std::cout << "auto p2 = std::make_unique<Resource>(60);" << std::endl;

    auto ptr = make_unique_impl<Resource>(60);
    ptr->use();

    std::cout << "\n--- 异常安全性 ---" << std::endl << std::endl;

    std::cout << "❌ 潜在问题:" << std::endl;
    std::cout << "func(std::unique_ptr<T>(new T()), riskyOperation());" << std::endl;
    std::cout << "• 如果 riskyOperation() 抛异常" << std::endl;
    std::cout << "• new T() 可能已执行但 unique_ptr 未构造" << std::endl;
    std::cout << "• 导致内存泄漏！" << std::endl;

    std::cout << "\n✅ 使用 make_unique:" << std::endl;
    std::cout << "func(std::make_unique<T>(), riskyOperation());" << std::endl;
    std::cout << "• make_unique 是单个表达式" << std::endl;
    std::cout << "• 要么完全成功，要么完全失败" << std::endl;
    std::cout << "• 异常安全！" << std::endl;

    std::cout << "\n⭐ C++14 及以后应该总是使用 make_unique" << std::endl;

    std::cout << "\n离开作用域:" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践与技巧");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 默认使用 unique_ptr" << std::endl;
    std::cout << "   • 应该是动态内存的首选" << std::endl;
    std::cout << "   • 明确所有权" << std::endl;
    std::cout << "   • 零开销" << std::endl;

    std::cout << "\n2. 使用 make_unique (C++14)" << std::endl;
    std::cout << "   auto ptr = std::make_unique<T>(args...);" << std::endl;

    std::cout << "\n3. 工厂函数返回 unique_ptr" << std::endl;
    std::cout << "   std::unique_ptr<Widget> createWidget() {" << std::endl;
    std::cout << "       return std::make_unique<Widget>();" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n4. 转移所有权时显式 std::move" << std::endl;
    std::cout << "   void takeOwnership(std::unique_ptr<T> ptr);" << std::endl;
    std::cout << "   takeOwnership(std::move(myPtr));" << std::endl;

    std::cout << "\n5. 借用时传递引用或原始指针" << std::endl;
    std::cout << "   void borrow(const T& obj);  // 推荐" << std::endl;
    std::cout << "   void borrow(T* ptr);        // 可选" << std::endl;
    std::cout << "   borrow(*myPtr);  或  borrow(myPtr.get());" << std::endl;

    std::cout << "\n\n⚠️  避免的做法：" << std::endl << std::endl;

    std::cout << "1. 不要在 unique_ptr 上调用 delete" << std::endl;
    std::cout << "   // delete myPtr.get();  // ❌ 灾难！" << std::endl;

    std::cout << "\n2. 不要保存 get() 返回的原始指针" << std::endl;
    std::cout << "   // T* raw = ptr.get();" << std::endl;
    std::cout << "   // ptr.reset();  // raw 变成悬空指针！" << std::endl;

    std::cout << "\n3. 不要从 unique_ptr 创建多个智能指针" << std::endl;
    std::cout << "   // std::unique_ptr<T> p2(p1.get());  // ❌ 双重释放！" << std::endl;

    std::cout << "\n4. 不要忘记 std::move" << std::endl;
    std::cout << "   // vec.push_back(ptr);  // ❌ 编译错误" << std::endl;
    std::cout << "   // vec.push_back(std::move(ptr));  // ✅" << std::endl;

    std::cout << "\n\n⭐ 性能特性：" << std::endl;
    std::cout << "  • sizeof(unique_ptr<T>) == sizeof(T*)" << std::endl;
    std::cout << "  • 无运行时开销（相比原始指针）" << std::endl;
    std::cout << "  • 编译器可以完全内联" << std::endl;
    std::cout << "  • 零开销抽象的典范" << std::endl;

    std::cout << "\n\n⭐ 何时使用 unique_ptr：" << std::endl;
    std::cout << "  • 明确的独占所有权" << std::endl;
    std::cout << "  • 需要动态分配" << std::endl;
    std::cout << "  • 工厂函数返回值" << std::endl;
    std::cout << "  • 多态对象管理" << std::endl;
    std::cout << "  • PIMPL 惯用法" << std::endl;
}

int main() {
    std::cout << "=== C++11: unique_ptr 详解 ===" << std::endl;

    demonstrateBasics();
    demonstrateExclusiveOwnership();
    demonstrateFunctionUsage();
    demonstrateReleaseAndReset();
    demonstrateArrays();
    demonstrateCustomDeleters();
    demonstrateContainers();
    demonstrateMakeUnique();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. unique_ptr 独占所有权，不能拷贝只能移动" << std::endl;
    std::cout << "2. 自动管理内存，零开销抽象" << std::endl;
    std::cout << "3. std::move 转移所有权" << std::endl;
    std::cout << "4. release() 放弃所有权，reset() 重置资源" << std::endl;
    std::cout << "5. unique_ptr<T[]> 管理数组" << std::endl;
    std::cout << "6. 支持自定义删除器管理任意资源" << std::endl;
    std::cout << "7. 可存储在容器中" << std::endl;
    std::cout << "8. make_unique (C++14) 是推荐的创建方式" << std::endl;
    std::cout << "\nunique_ptr 应该是动态内存管理的默认选择！" << std::endl;

    return 0;
}
