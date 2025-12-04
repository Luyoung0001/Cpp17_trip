/**
 * 示例: cpp11_smart_ptr_2.cpp
 * 主题: shared_ptr 共享所有权智能指针
 *
 * 知识点:
 * - shared_ptr 的基本用法与原理
 * - 共享所有权与引用计数
 * - make_shared 的优势
 * - 自定义删除器
 * - 指针转换 (static_pointer_cast 等)
 * - 与容器配合使用
 * - 循环引用问题预告
 * - 性能考虑
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_smart_ptr_2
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
    printSeparator("shared_ptr 基础");

    std::cout << "shared_ptr: 共享所有权的智能指针" << std::endl;
    std::cout << "• 多个 shared_ptr 可以指向同一对象" << std::endl;
    std::cout << "• 使用引用计数管理生命周期" << std::endl;
    std::cout << "• 最后一个 shared_ptr 析构时释放对象" << std::endl;

    std::cout << "\n--- 基本用法 ---" << std::endl << std::endl;

    {
        std::shared_ptr<Resource> ptr1(new Resource(1));
        std::cout << "ptr1 创建，引用计数: " << ptr1.use_count() << std::endl;

        // 使用指针
        ptr1->use();
        std::cout << "ID: " << (*ptr1).getId() << std::endl;

        // 检查是否为空
        if (ptr1) {
            std::cout << "ptr1 不为空" << std::endl;
        }

        std::cout << "\n离开作用域:" << std::endl;
    }  // 引用计数为 0，Resource 被析构

    std::cout << "\n--- 空指针 ---" << std::endl << std::endl;

    std::shared_ptr<Resource> emptyPtr;
    std::cout << "空 shared_ptr" << std::endl;
    std::cout << "use_count: " << emptyPtr.use_count() << std::endl;
}

void demonstrateSharedOwnership() {
    printSeparator("共享所有权");

    std::cout << "shared_ptr 的核心特性：多个指针共享一个对象" << std::endl << std::endl;

    std::cout << "--- 拷贝构造 ---" << std::endl << std::endl;

    {
        std::shared_ptr<Resource> ptr1(new Resource(10));
        std::cout << "ptr1 引用计数: " << ptr1.use_count() << std::endl;

        std::shared_ptr<Resource> ptr2(ptr1);  // 拷贝构造
        std::cout << "\n拷贝后:" << std::endl;
        std::cout << "ptr1 引用计数: " << ptr1.use_count() << std::endl;
        std::cout << "ptr2 引用计数: " << ptr2.use_count() << std::endl;

        std::cout << "\n两个指针指向同一对象:" << std::endl;
        std::cout << "ptr1.get() = " << ptr1.get() << std::endl;
        std::cout << "ptr2.get() = " << ptr2.get() << std::endl;

        std::shared_ptr<Resource> ptr3 = ptr1;  // 拷贝赋值
        std::cout << "\n再拷贝一次:" << std::endl;
        std::cout << "引用计数: " << ptr1.use_count() << std::endl;

        std::cout << "\nptr3 离开作用域:" << std::endl;
    }
    std::cout << "ptr2 离开作用域:" << std::endl;
    std::cout << "ptr1 离开作用域，引用计数归零，资源释放" << std::endl;

    std::cout << "\n--- 移动语义 ---" << std::endl << std::endl;

    {
        std::shared_ptr<Resource> ptr1(new Resource(11));
        std::cout << "ptr1 引用计数: " << ptr1.use_count() << std::endl;

        std::shared_ptr<Resource> ptr2 = std::move(ptr1);
        std::cout << "\n移动后:" << std::endl;
        std::cout << "ptr1.use_count(): " << (ptr1 ? ptr1.use_count() : 0) << std::endl;
        std::cout << "ptr2.use_count(): " << ptr2.use_count() << std::endl;
        std::cout << "ptr1 == nullptr: " << std::boolalpha << (ptr1 == nullptr) << std::endl;

        std::cout << "\n⭐ 移动不增加引用计数，只转移所有权" << std::endl;

        std::cout << "\n离开作用域:" << std::endl;
    }
}

void demonstrateReferenceCounting() {
    printSeparator("引用计数详解");

    std::cout << "shared_ptr 使用引用计数跟踪共享对象的所有者数量" << std::endl << std::endl;

    std::cout << "--- 观察引用计数变化 ---" << std::endl << std::endl;

    std::shared_ptr<Resource> ptr1(new Resource(20));
    std::cout << "1. 创建 ptr1，引用计数: " << ptr1.use_count() << std::endl;

    {
        auto ptr2 = ptr1;
        std::cout << "2. 拷贝到 ptr2，引用计数: " << ptr1.use_count() << std::endl;

        {
            auto ptr3 = ptr1;
            std::cout << "3. 拷贝到 ptr3，引用计数: " << ptr1.use_count() << std::endl;

            auto ptr4 = ptr2;
            std::cout << "4. 拷贝到 ptr4，引用计数: " << ptr1.use_count() << std::endl;

            std::cout << "\n   ptr3 离开作用域..." << std::endl;
        }
        std::cout << "   引用计数: " << ptr1.use_count() << std::endl;

        std::cout << "\n   ptr4 离开作用域..." << std::endl;
        std::cout << "   引用计数: " << ptr1.use_count() << std::endl;

        std::cout << "\n   ptr2 离开作用域..." << std::endl;
    }
    std::cout << "   引用计数: " << ptr1.use_count() << std::endl;

    std::cout << "\n--- reset() 减少引用计数 ---" << std::endl << std::endl;

    auto ptr5 = ptr1;
    std::cout << "添加 ptr5，引用计数: " << ptr1.use_count() << std::endl;

    ptr5.reset();  // ptr5 不再指向对象
    std::cout << "ptr5.reset() 后，引用计数: " << ptr1.use_count() << std::endl;
    std::cout << "ptr5 == nullptr: " << (ptr5 == nullptr) << std::endl;

    std::cout << "\n离开作用域:" << std::endl;
}

void demonstrateMakeShared() {
    printSeparator("make_shared");

    std::cout << "std::make_shared: 创建 shared_ptr 的推荐方式" << std::endl;
    std::cout << "• 效率更高（一次内存分配）" << std::endl;
    std::cout << "• 异常安全" << std::endl;
    std::cout << "• 更简洁" << std::endl;

    std::cout << "\n--- 基本用法 ---" << std::endl << std::endl;

    std::cout << "// 传统方式（两次内存分配）" << std::endl;
    std::cout << "std::shared_ptr<Resource> ptr1(new Resource(30));" << std::endl << std::endl;

    std::cout << "// make_shared 方式（一次内存分配）" << std::endl;
    auto ptr1 = std::make_shared<Resource>(30);
    ptr1->use();

    std::cout << "\n--- 性能优势 ---" << std::endl << std::endl;

    std::cout << "传统方式:" << std::endl;
    std::cout << "  1. new Resource 分配对象内存" << std::endl;
    std::cout << "  2. shared_ptr 分配控制块内存" << std::endl;
    std::cout << "  → 两次分配，内存不连续" << std::endl;

    std::cout << "\nmake_shared 方式:" << std::endl;
    std::cout << "  1. 一次分配：对象 + 控制块" << std::endl;
    std::cout << "  → 内存连续，缓存友好" << std::endl;

    std::cout << "\n--- 异常安全 ---" << std::endl << std::endl;

    std::cout << "❌ 潜在问题:" << std::endl;
    std::cout << "void func(std::shared_ptr<T> p, int val);" << std::endl;
    std::cout << "func(std::shared_ptr<T>(new T()), riskyFunc());" << std::endl;
    std::cout << "• riskyFunc() 可能在 new 之后、shared_ptr 构造前抛异常" << std::endl;
    std::cout << "• 导致内存泄漏" << std::endl;

    std::cout << "\n✅ 使用 make_shared:" << std::endl;
    std::cout << "func(std::make_shared<T>(), riskyFunc());" << std::endl;
    std::cout << "• make_shared 是原子操作" << std::endl;
    std::cout << "• 异常安全" << std::endl;

    std::cout << "\n⭐ 应该总是优先使用 make_shared" << std::endl;

    std::cout << "\n离开作用域:" << std::endl;
}

void passByValue(std::shared_ptr<Resource> ptr) {
    std::cout << "  函数内引用计数: " << ptr.use_count() << std::endl;
    ptr->use();
}

void passByConstRef(const std::shared_ptr<Resource>& ptr) {
    std::cout << "  函数内引用计数: " << ptr.use_count() << std::endl;
    ptr->use();
}

std::shared_ptr<Resource> returnShared() {
    auto ptr = std::make_shared<Resource>(40);
    std::cout << "  函数内引用计数: " << ptr.use_count() << std::endl;
    return ptr;  // RVO，可能不增加引用计数
}

void demonstrateFunctionUsage() {
    printSeparator("函数中使用 shared_ptr");

    std::cout << "--- 传值（拷贝）---" << std::endl << std::endl;

    auto ptr1 = std::make_shared<Resource>(41);
    std::cout << "调用前引用计数: " << ptr1.use_count() << std::endl;

    passByValue(ptr1);  // 拷贝，引用计数增加

    std::cout << "调用后引用计数: " << ptr1.use_count() << std::endl;

    std::cout << "\n--- 传 const 引用（不拷贝）---" << std::endl << std::endl;

    std::cout << "调用前引用计数: " << ptr1.use_count() << std::endl;

    passByConstRef(ptr1);  // 不拷贝，引用计数不变

    std::cout << "调用后引用计数: " << ptr1.use_count() << std::endl;

    std::cout << "\n--- 返回 shared_ptr ---" << std::endl << std::endl;

    auto ptr2 = returnShared();
    std::cout << "接收后引用计数: " << ptr2.use_count() << std::endl;

    std::cout << "\n--- 参数传递最佳实践 ---" << std::endl << std::endl;

    std::cout << "1. 不需要共享所有权：传对象引用" << std::endl;
    std::cout << "   void func(const Resource& res);" << std::endl;
    std::cout << "   func(*ptr);" << std::endl;

    std::cout << "\n2. 可选参数：传原始指针" << std::endl;
    std::cout << "   void func(Resource* res);" << std::endl;
    std::cout << "   func(ptr.get());" << std::endl;

    std::cout << "\n3. 确需共享所有权：传 const shared_ptr&" << std::endl;
    std::cout << "   void func(const std::shared_ptr<Resource>& ptr);" << std::endl;

    std::cout << "\n4. 转移所有权：传值或 move" << std::endl;
    std::cout << "   void func(std::shared_ptr<Resource> ptr);" << std::endl;

    std::cout << "\n离开作用域:" << std::endl;
}

void demonstrateCustomDeleters() {
    printSeparator("自定义删除器");

    std::cout << "shared_ptr 也支持自定义删除器" << std::endl;
    std::cout << "• 语法与 unique_ptr 不同" << std::endl;
    std::cout << "• 删除器不影响 shared_ptr 的类型" << std::endl;

    std::cout << "\n--- 函数删除器 ---" << std::endl << std::endl;

    {
        auto deleter = [](Resource* p) {
            std::cout << "  [自定义删除器] 释放 Resource" << std::endl;
            delete p;
        };

        // 注意：不需要在类型参数中指定删除器
        std::shared_ptr<Resource> ptr(new Resource(50), deleter);
        ptr->use();

        std::cout << "离开作用域:" << std::endl;
    }

    std::cout << "\n--- 管理非内存资源 ---" << std::endl << std::endl;

    {
        auto fileDeleter = [](FILE* fp) {
            if (fp) {
                std::cout << "  [删除器] 关闭文件" << std::endl;
                fclose(fp);
            }
        };

        std::shared_ptr<FILE> filePtr(
            fopen("/tmp/test_shared.txt", "w"),
            fileDeleter
        );

        if (filePtr) {
            fprintf(filePtr.get(), "Hello from shared_ptr!\n");
            std::cout << "写入文件成功" << std::endl;
        }

        std::cout << "离开作用域:" << std::endl;
    }

    std::cout << "\n--- 删除器的类型擦除 ---" << std::endl << std::endl;

    std::cout << "shared_ptr 优势：删除器不影响类型" << std::endl << std::endl;

    auto deleter1 = [](Resource* p) { delete p; };
    auto deleter2 = [](Resource* p) { delete p; };

    std::shared_ptr<Resource> p1(new Resource(51), deleter1);
    std::shared_ptr<Resource> p2(new Resource(52), deleter2);

    std::cout << "p1 和 p2 有不同的删除器，但类型相同" << std::endl;
    std::cout << "可以放在同一个容器中" << std::endl;

    std::vector<std::shared_ptr<Resource>> vec;
    vec.push_back(std::move(p1));
    vec.push_back(std::move(p2));

    std::cout << "\n清空容器:" << std::endl;
    vec.clear();
}

void demonstratePointerCasts() {
    printSeparator("指针转换");

    std::cout << "shared_ptr 提供类型安全的转换函数：" << std::endl;
    std::cout << "• static_pointer_cast" << std::endl;
    std::cout << "• dynamic_pointer_cast" << std::endl;
    std::cout << "• const_pointer_cast" << std::endl;

    std::cout << "\n--- 继承层次 ---" << std::endl << std::endl;

    class Base {
    public:
        virtual ~Base() { std::cout << "  [析构] Base" << std::endl; }
        virtual void action() const {
            std::cout << "  Base action" << std::endl;
        }
    };

    class Derived : public Base {
    public:
        ~Derived() override { std::cout << "  [析构] Derived" << std::endl; }
        void action() const override {
            std::cout << "  Derived action" << std::endl;
        }
        void derivedOnly() const {
            std::cout << "  Derived 特有方法" << std::endl;
        }
    };

    std::cout << "--- static_pointer_cast ---" << std::endl << std::endl;

    {
        auto derived = std::make_shared<Derived>();
        std::shared_ptr<Base> base = derived;  // 向上转型（隐式）

        std::cout << "向上转型后引用计数: " << base.use_count() << std::endl;

        // 向下转型（需要确保类型正确）
        auto derived2 = std::static_pointer_cast<Derived>(base);
        std::cout << "向下转型后引用计数: " << derived2.use_count() << std::endl;

        derived2->derivedOnly();

        std::cout << "\n离开作用域:" << std::endl;
    }

    std::cout << "\n--- dynamic_pointer_cast ---" << std::endl << std::endl;

    {
        std::shared_ptr<Base> base = std::make_shared<Derived>();

        // 运行时检查类型
        auto derived = std::dynamic_pointer_cast<Derived>(base);
        if (derived) {
            std::cout << "转换成功" << std::endl;
            derived->derivedOnly();
        } else {
            std::cout << "转换失败" << std::endl;
        }

        std::cout << "\n尝试错误的转换:" << std::endl;
        auto wrong = std::dynamic_pointer_cast<Resource>(base);
        if (!wrong) {
            std::cout << "转换失败（预期）" << std::endl;
        }

        std::cout << "\n离开作用域:" << std::endl;
    }

    std::cout << "\n--- const_pointer_cast ---" << std::endl << std::endl;

    {
        auto constPtr = std::make_shared<const Resource>(60);
        // constPtr->use();  // OK，const 方法

        // 移除 const（小心使用！）
        auto nonConstPtr = std::const_pointer_cast<Resource>(constPtr);
        nonConstPtr->use();

        std::cout << "引用计数: " << constPtr.use_count() << std::endl;

        std::cout << "\n⚠️  移除 const 后修改可能导致未定义行为" << std::endl;

        std::cout << "\n离开作用域:" << std::endl;
    }
}

void demonstrateContainers() {
    printSeparator("与容器配合");

    std::cout << "shared_ptr 很适合存储在容器中：" << std::endl;
    std::cout << "• 可以拷贝" << std::endl;
    std::cout << "• 共享所有权" << std::endl;
    std::cout << "• 清空容器只减少引用计数" << std::endl;

    std::cout << "\n--- vector<shared_ptr> ---" << std::endl << std::endl;

    std::vector<std::shared_ptr<Resource>> resources;

    auto ptr1 = std::make_shared<Resource>(70);
    auto ptr2 = std::make_shared<Resource>(71);
    auto ptr3 = std::make_shared<Resource>(72);

    std::cout << "ptr1 初始引用计数: " << ptr1.use_count() << std::endl;

    resources.push_back(ptr1);  // 拷贝，引用计数增加
    std::cout << "加入 vector 后引用计数: " << ptr1.use_count() << std::endl;

    resources.push_back(ptr2);
    resources.push_back(ptr3);

    std::cout << "\n遍历 vector:" << std::endl;
    for (const auto& ptr : resources) {
        ptr->use();
    }

    std::cout << "\n清空 vector:" << std::endl;
    resources.clear();
    std::cout << "清空后 ptr1 引用计数: " << ptr1.use_count() << std::endl;

    std::cout << "\nptr1 仍然有效:" << std::endl;
    ptr1->use();

    std::cout << "\n--- 多个容器共享对象 ---" << std::endl << std::endl;

    auto shared = std::make_shared<Resource>(73);
    std::cout << "初始引用计数: " << shared.use_count() << std::endl;

    std::vector<std::shared_ptr<Resource>> vec1, vec2;
    vec1.push_back(shared);
    vec2.push_back(shared);

    std::cout << "加入两个 vector 后引用计数: " << shared.use_count() << std::endl;

    vec1.clear();
    std::cout << "清空 vec1 后引用计数: " << shared.use_count() << std::endl;

    vec2.clear();
    std::cout << "清空 vec2 后引用计数: " << shared.use_count() << std::endl;

    std::cout << "\n离开作用域:" << std::endl;
}

void demonstrateCircularReference() {
    printSeparator("循环引用问题");

    std::cout << "⚠️  shared_ptr 的陷阱：循环引用导致内存泄漏" << std::endl << std::endl;

    class Node {
    public:
        explicit Node(int val) : value_(val) {
            std::cout << "  [构造] Node " << value_ << std::endl;
        }

        ~Node() {
            std::cout << "  [析构] Node " << value_ << std::endl;
        }

        void setNext(std::shared_ptr<Node> next) {
            next_ = next;
        }

        int value_;
        std::shared_ptr<Node> next_;
    };

    std::cout << "--- 循环引用示例 ---" << std::endl << std::endl;

    {
        auto node1 = std::make_shared<Node>(1);
        auto node2 = std::make_shared<Node>(2);

        std::cout << "\nnode1 引用计数: " << node1.use_count() << std::endl;
        std::cout << "node2 引用计数: " << node2.use_count() << std::endl;

        node1->setNext(node2);  // node1 -> node2
        std::cout << "\nnode1->next = node2 后:" << std::endl;
        std::cout << "node2 引用计数: " << node2.use_count() << std::endl;

        node2->setNext(node1);  // node2 -> node1 (循环!)
        std::cout << "\nnode2->next = node1 后（循环引用）:" << std::endl;
        std::cout << "node1 引用计数: " << node1.use_count() << std::endl;
        std::cout << "node2 引用计数: " << node2.use_count() << std::endl;

        std::cout << "\n离开作用域..." << std::endl;
    }

    std::cout << "\n⚠️  注意：Node 1 和 Node 2 没有被析构！" << std::endl;
    std::cout << "• node1 和 node2 离开作用域，引用计数各减 1" << std::endl;
    std::cout << "• 但由于循环引用，引用计数仍为 1" << std::endl;
    std::cout << "• 导致内存泄漏！" << std::endl;

    std::cout << "\n解决方案：使用 weak_ptr 打破循环" << std::endl;
    std::cout << "（见 smart_ptr_3.cpp 中的 weak_ptr 详解）" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 优先使用 make_shared" << std::endl;
    std::cout << "   auto ptr = std::make_shared<T>(args...);" << std::endl;

    std::cout << "\n2. 避免从原始指针创建多个 shared_ptr" << std::endl;
    std::cout << "   T* raw = new T();" << std::endl;
    std::cout << "   std::shared_ptr<T> p1(raw);  // ❌" << std::endl;
    std::cout << "   std::shared_ptr<T> p2(raw);  // ❌ 灾难！" << std::endl;

    std::cout << "\n3. 传参时考虑是否真的需要共享所有权" << std::endl;
    std::cout << "   void func(const T& obj);           // 首选" << std::endl;
    std::cout << "   void func(const shared_ptr<T>& p); // 需要时" << std::endl;

    std::cout << "\n4. 小心循环引用" << std::endl;
    std::cout << "   • 使用 weak_ptr 打破循环" << std::endl;
    std::cout << "   • 设计良好的所有权关系" << std::endl;

    std::cout << "\n5. 不要从 this 创建 shared_ptr" << std::endl;
    std::cout << "   class Widget {" << std::endl;
    std::cout << "       void bad() {" << std::endl;
    std::cout << "           shared_ptr<Widget> sp(this);  // ❌ 危险！" << std::endl;
    std::cout << "       }" << std::endl;
    std::cout << "   };" << std::endl;
    std::cout << "   • 使用 enable_shared_from_this" << std::endl;

    std::cout << "\n\n⚠️  性能考虑：" << std::endl << std::endl;

    std::cout << "1. 引用计数开销" << std::endl;
    std::cout << "   • 原子操作（线程安全）" << std::endl;
    std::cout << "   • 比 unique_ptr 慢" << std::endl;

    std::cout << "\n2. 控制块内存开销" << std::endl;
    std::cout << "   • 额外的内存用于引用计数" << std::endl;
    std::cout << "   • make_shared 可减少开销" << std::endl;

    std::cout << "\n3. 缓存行为" << std::endl;
    std::cout << "   • make_shared 更缓存友好" << std::endl;

    std::cout << "\n\n⭐ 何时使用 shared_ptr：" << std::endl;
    std::cout << "  • 需要多个所有者" << std::endl;
    std::cout << "  • 所有权不明确" << std::endl;
    std::cout << "  • 资源共享" << std::endl;
    std::cout << "  • 但如果能用 unique_ptr，就用 unique_ptr！" << std::endl;
}

int main() {
    std::cout << "=== C++11: shared_ptr 详解 ===" << std::endl;

    demonstrateBasics();
    demonstrateSharedOwnership();
    demonstrateReferenceCounting();
    demonstrateMakeShared();
    demonstrateFunctionUsage();
    demonstrateCustomDeleters();
    demonstratePointerCasts();
    demonstrateContainers();
    demonstrateCircularReference();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. shared_ptr 使用引用计数实现共享所有权" << std::endl;
    std::cout << "2. 可以拷贝，每次拷贝引用计数加 1" << std::endl;
    std::cout << "3. 最后一个 shared_ptr 析构时释放对象" << std::endl;
    std::cout << "4. make_shared 更高效、更安全" << std::endl;
    std::cout << "5. 支持自定义删除器（类型擦除）" << std::endl;
    std::cout << "6. 提供类型安全的转换函数" << std::endl;
    std::cout << "7. 小心循环引用导致内存泄漏" << std::endl;
    std::cout << "8. 有性能开销，优先考虑 unique_ptr" << std::endl;
    std::cout << "\nshared_ptr：需要共享所有权时的选择！" << std::endl;

    return 0;
}
