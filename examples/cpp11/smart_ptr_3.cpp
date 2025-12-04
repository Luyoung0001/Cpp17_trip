/**
 * 示例: cpp11_smart_ptr_3.cpp
 * 主题: weak_ptr 弱引用智能指针
 *
 * 知识点:
 * - weak_ptr 的基本用法与原理
 * - 解决循环引用问题
 * - lock() 方法安全访问
 * - expired() 检查对象是否存活
 * - 与 shared_ptr 配合使用
 * - 观察者模式实现
 * - 缓存系统实现
 * - 打破所有权循环
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_smart_ptr_3
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <map>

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
    printSeparator("weak_ptr 基础");

    std::cout << "weak_ptr: 弱引用智能指针" << std::endl;
    std::cout << "• 不拥有对象，不增加引用计数" << std::endl;
    std::cout << "• 观察 shared_ptr 管理的对象" << std::endl;
    std::cout << "• 必须配合 shared_ptr 使用" << std::endl;
    std::cout << "• 可以检测对象是否还存活" << std::endl;

    std::cout << "\n--- 基本用法 ---" << std::endl << std::endl;

    std::weak_ptr<Resource> weak;

    {
        auto shared = std::make_shared<Resource>(1);
        std::cout << "shared 引用计数: " << shared.use_count() << std::endl;

        weak = shared;  // weak_ptr 指向 shared_ptr 的对象
        std::cout << "weak 赋值后:" << std::endl;
        std::cout << "  shared 引用计数: " << shared.use_count() << std::endl;
        std::cout << "  weak 不增加引用计数！" << std::endl;

        std::cout << "\nshared 离开作用域:" << std::endl;
    }  // Resource 被销毁

    std::cout << "\nshared 销毁后:" << std::endl;
    std::cout << "weak 仍然存在，但对象已销毁" << std::endl;
    std::cout << "weak.expired(): " << std::boolalpha << weak.expired() << std::endl;
}

void demonstrateLock() {
    printSeparator("lock() 安全访问");

    std::cout << "lock(): 尝试从 weak_ptr 获取 shared_ptr" << std::endl;
    std::cout << "• 如果对象存活，返回有效的 shared_ptr" << std::endl;
    std::cout << "• 如果对象已销毁，返回空 shared_ptr" << std::endl;
    std::cout << "• 线程安全" << std::endl;

    std::cout << "\n--- 对象存活时 ---" << std::endl << std::endl;

    std::weak_ptr<Resource> weak;

    {
        auto shared = std::make_shared<Resource>(10);
        weak = shared;

        std::cout << "尝试 lock():" << std::endl;
        if (auto locked = weak.lock()) {
            std::cout << "  lock() 成功" << std::endl;
            locked->use();
            std::cout << "  临时 shared_ptr 引用计数: " << locked.use_count() << std::endl;
        } else {
            std::cout << "  lock() 失败" << std::endl;
        }

        std::cout << "\n原 shared_ptr 引用计数: " << shared.use_count() << std::endl;
        std::cout << "离开内层作用域:" << std::endl;
    }

    std::cout << "\n--- 对象销毁后 ---" << std::endl << std::endl;

    std::cout << "尝试 lock():" << std::endl;
    if (auto locked = weak.lock()) {
        std::cout << "  lock() 成功" << std::endl;
        locked->use();
    } else {
        std::cout << "  lock() 失败（对象已销毁）" << std::endl;
    }

    std::cout << "\n⭐ lock() 提供了安全的访问机制" << std::endl;
}

void demonstrateExpired() {
    printSeparator("expired() 检查对象");

    std::cout << "expired(): 检查对象是否还存活" << std::endl;
    std::cout << "• 返回 true 表示对象已销毁" << std::endl;
    std::cout << "• 返回 false 表示对象可能存活" << std::endl;
    std::cout << "• 注意：expired() 后对象可能立即被销毁" << std::endl;

    std::cout << "\n--- 使用示例 ---" << std::endl << std::endl;

    std::weak_ptr<Resource> weak;

    {
        auto shared = std::make_shared<Resource>(20);
        weak = shared;

        std::cout << "对象存活:" << std::endl;
        std::cout << "  weak.expired() = " << std::boolalpha << weak.expired() << std::endl;
        std::cout << "  weak.use_count() = " << weak.use_count() << std::endl;

        std::cout << "\n离开作用域:" << std::endl;
    }

    std::cout << "\n对象销毁:" << std::endl;
    std::cout << "  weak.expired() = " << weak.expired() << std::endl;
    std::cout << "  weak.use_count() = " << weak.use_count() << std::endl;

    std::cout << "\n--- 竞态条件警告 ---" << std::endl << std::endl;

    std::cout << "❌ 不安全的代码:" << std::endl;
    std::cout << "if (!weak.expired()) {" << std::endl;
    std::cout << "    weak.lock()->use();  // 可能已经销毁！" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n✅ 安全的代码:" << std::endl;
    std::cout << "if (auto locked = weak.lock()) {" << std::endl;
    std::cout << "    locked->use();  // 保证对象存活" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n⭐ 总是使用 lock()，不要依赖 expired()" << std::endl;
}

void demonstrateCircularReferenceSolution() {
    printSeparator("解决循环引用");

    std::cout << "weak_ptr 的主要用途：打破循环引用" << std::endl << std::endl;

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

        std::shared_ptr<Node> getNext() const {
            return next_.lock();  // 安全访问
        }

        int value_;
        std::weak_ptr<Node> next_;  // 使用 weak_ptr 而不是 shared_ptr
    };

    std::cout << "--- 使用 weak_ptr 打破循环 ---" << std::endl << std::endl;

    {
        auto node1 = std::make_shared<Node>(1);
        auto node2 = std::make_shared<Node>(2);

        std::cout << "\nnode1 引用计数: " << node1.use_count() << std::endl;
        std::cout << "node2 引用计数: " << node2.use_count() << std::endl;

        node1->setNext(node2);  // node1 -> node2 (weak_ptr)
        std::cout << "\nnode1->next = node2 后:" << std::endl;
        std::cout << "node2 引用计数: " << node2.use_count() << std::endl;
        std::cout << "  (weak_ptr 不增加引用计数)" << std::endl;

        node2->setNext(node1);  // node2 -> node1 (weak_ptr)
        std::cout << "\nnode2->next = node1 后:" << std::endl;
        std::cout << "node1 引用计数: " << node1.use_count() << std::endl;
        std::cout << "  (weak_ptr 不增加引用计数)" << std::endl;

        std::cout << "\n访问 next 节点:" << std::endl;
        if (auto next = node1->getNext()) {
            std::cout << "node1 的 next 值: " << next->value_ << std::endl;
        }

        std::cout << "\n离开作用域..." << std::endl;
    }

    std::cout << "\n✅ Node 1 和 Node 2 正确析构！" << std::endl;
    std::cout << "weak_ptr 打破了循环引用" << std::endl;
}

void demonstrateObserverPattern() {
    printSeparator("观察者模式");

    std::cout << "使用 weak_ptr 实现观察者模式：" << std::endl;
    std::cout << "• 主题（Subject）持有观察者的 weak_ptr" << std::endl;
    std::cout << "• 观察者可以随时销毁" << std::endl;
    std::cout << "• 自动清理失效的观察者" << std::endl;

    std::cout << "\n--- 实现 ---" << std::endl << std::endl;

    class Observer {
    public:
        explicit Observer(int id) : id_(id) {
            std::cout << "  [构造] Observer " << id_ << std::endl;
        }

        ~Observer() {
            std::cout << "  [析构] Observer " << id_ << std::endl;
        }

        void notify(int value) {
            std::cout << "  Observer " << id_ << " 收到通知: " << value << std::endl;
        }

    private:
        int id_;
    };

    class Subject {
    public:
        void attach(std::shared_ptr<Observer> observer) {
            observers_.push_back(observer);
        }

        void notify(int value) {
            std::cout << "通知所有观察者..." << std::endl;

            // 清理失效的观察者
            observers_.erase(
                std::remove_if(observers_.begin(), observers_.end(),
                               [](const std::weak_ptr<Observer>& weak) {
                                   return weak.expired();
                               }),
                observers_.end()
            );

            // 通知有效的观察者
            for (auto& weak : observers_) {
                if (auto observer = weak.lock()) {
                    observer->notify(value);
                }
            }

            std::cout << "当前有效观察者数: " << observers_.size() << std::endl;
        }

    private:
        std::vector<std::weak_ptr<Observer>> observers_;
    };

    std::cout << "--- 演示 ---" << std::endl << std::endl;

    Subject subject;

    auto obs1 = std::make_shared<Observer>(1);
    auto obs2 = std::make_shared<Observer>(2);

    subject.attach(obs1);
    subject.attach(obs2);

    std::cout << "\n第一次通知:" << std::endl;
    subject.notify(100);

    std::cout << "\n销毁 Observer 2:" << std::endl;
    obs2.reset();

    std::cout << "\n第二次通知:" << std::endl;
    subject.notify(200);

    std::cout << "\n⭐ weak_ptr 允许观察者自由销毁" << std::endl;

    std::cout << "\n离开作用域:" << std::endl;
}

void demonstrateCache() {
    printSeparator("缓存系统");

    std::cout << "使用 weak_ptr 实现缓存：" << std::endl;
    std::cout << "• 缓存不拥有对象" << std::endl;
    std::cout << "• 对象可以被外部释放" << std::endl;
    std::cout << "• 自动清理失效的缓存项" << std::endl;

    std::cout << "\n--- 实现 ---" << std::endl << std::endl;

    class Resource {
    public:
        explicit Resource(const std::string& name) : name_(name) {
            std::cout << "  [创建] Resource \"" << name_ << "\"" << std::endl;
        }

        ~Resource() {
            std::cout << "  [销毁] Resource \"" << name_ << "\"" << std::endl;
        }

        const std::string& getName() const { return name_; }

    private:
        std::string name_;
    };

    class ResourceCache {
    public:
        std::shared_ptr<Resource> getResource(const std::string& name) {
            // 检查缓存
            auto it = cache_.find(name);
            if (it != cache_.end()) {
                if (auto resource = it->second.lock()) {
                    std::cout << "  缓存命中: \"" << name << "\"" << std::endl;
                    return resource;
                } else {
                    std::cout << "  缓存失效: \"" << name << "\"" << std::endl;
                    cache_.erase(it);
                }
            }

            // 创建新资源
            std::cout << "  缓存未命中，创建: \"" << name << "\"" << std::endl;
            auto resource = std::make_shared<Resource>(name);
            cache_[name] = resource;
            return resource;
        }

        size_t size() const { return cache_.size(); }

    private:
        std::map<std::string, std::weak_ptr<Resource>> cache_;
    };

    std::cout << "--- 演示 ---" << std::endl << std::endl;

    ResourceCache cache;

    std::cout << "第一次获取 \"foo\":" << std::endl;
    auto res1 = cache.getResource("foo");
    std::cout << "缓存大小: " << cache.size() << std::endl;

    std::cout << "\n第二次获取 \"foo\" (缓存命中):" << std::endl;
    auto res2 = cache.getResource("foo");
    std::cout << "res1 == res2: " << (res1 == res2) << std::endl;

    std::cout << "\n获取 \"bar\":" << std::endl;
    auto res3 = cache.getResource("bar");

    std::cout << "\n释放 \"foo\":" << std::endl;
    res1.reset();
    res2.reset();

    std::cout << "\n再次获取 \"foo\" (缓存失效，重新创建):" << std::endl;
    auto res4 = cache.getResource("foo");

    std::cout << "\n⭐ weak_ptr 允许对象在不使用时自动释放" << std::endl;

    std::cout << "\n离开作用域:" << std::endl;
}

void demonstrateParentChild() {
    printSeparator("父子关系");

    std::cout << "使用 weak_ptr 表示父子关系：" << std::endl;
    std::cout << "• 父节点拥有子节点 (shared_ptr)" << std::endl;
    std::cout << "• 子节点引用父节点 (weak_ptr)" << std::endl;
    std::cout << "• 避免循环引用" << std::endl;

    std::cout << "\n--- 实现 ---" << std::endl << std::endl;

    class TreeNode {
    public:
        explicit TreeNode(const std::string& name) : name_(name) {
            std::cout << "  [构造] TreeNode \"" << name_ << "\"" << std::endl;
        }

        ~TreeNode() {
            std::cout << "  [析构] TreeNode \"" << name_ << "\"" << std::endl;
        }

        void setParent(std::shared_ptr<TreeNode> parent) {
            parent_ = parent;
        }

        void addChild(std::shared_ptr<TreeNode> child) {
            children_.push_back(child);
            child->setParent(shared_from_this());
        }

        std::shared_ptr<TreeNode> getParent() const {
            return parent_.lock();
        }

        const std::string& getName() const { return name_; }

    private:
        std::string name_;
        std::weak_ptr<TreeNode> parent_;  // weak_ptr 指向父节点
        std::vector<std::shared_ptr<TreeNode>> children_;  // shared_ptr 拥有子节点
    };

    // 注意：TreeNode 需要继承 enable_shared_from_this
    class TreeNodeImpl : public std::enable_shared_from_this<TreeNodeImpl> {
    public:
        explicit TreeNodeImpl(const std::string& name) : name_(name) {
            std::cout << "  [构造] TreeNodeImpl \"" << name_ << "\"" << std::endl;
        }

        ~TreeNodeImpl() {
            std::cout << "  [析构] TreeNodeImpl \"" << name_ << "\"" << std::endl;
        }

        void addChild(std::shared_ptr<TreeNodeImpl> child) {
            children_.push_back(child);
            child->parent_ = shared_from_this();
        }

        std::shared_ptr<TreeNodeImpl> getParent() const {
            return parent_.lock();
        }

        const std::string& getName() const { return name_; }

    private:
        std::string name_;
        std::weak_ptr<TreeNodeImpl> parent_;
        std::vector<std::shared_ptr<TreeNodeImpl>> children_;
    };

    std::cout << "--- 演示 ---" << std::endl << std::endl;

    {
        auto root = std::make_shared<TreeNodeImpl>("root");
        auto child1 = std::make_shared<TreeNodeImpl>("child1");
        auto child2 = std::make_shared<TreeNodeImpl>("child2");

        root->addChild(child1);
        root->addChild(child2);

        std::cout << "\n访问父节点:" << std::endl;
        if (auto parent = child1->getParent()) {
            std::cout << "child1 的父节点: \"" << parent->getName() << "\"" << std::endl;
        }

        std::cout << "\n离开作用域..." << std::endl;
    }

    std::cout << "\n✅ 所有节点正确析构" << std::endl;
    std::cout << "weak_ptr 打破了父子循环引用" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 总是使用 lock() 访问对象" << std::endl;
    std::cout << "   if (auto ptr = weak.lock()) {" << std::endl;
    std::cout << "       ptr->use();" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n2. 不要依赖 expired() 然后 lock()" << std::endl;
    std::cout << "   ❌ if (!weak.expired()) weak.lock()->use();" << std::endl;
    std::cout << "   ✅ if (auto ptr = weak.lock()) ptr->use();" << std::endl;

    std::cout << "\n3. 打破循环引用" << std::endl;
    std::cout << "   • 父节点用 shared_ptr 拥有子节点" << std::endl;
    std::cout << "   • 子节点用 weak_ptr 引用父节点" << std::endl;

    std::cout << "\n4. 缓存系统" << std::endl;
    std::cout << "   • 缓存持有 weak_ptr" << std::endl;
    std::cout << "   • 允许对象被外部释放" << std::endl;

    std::cout << "\n5. 观察者模式" << std::endl;
    std::cout << "   • 主题持有观察者的 weak_ptr" << std::endl;
    std::cout << "   • 观察者可以自由销毁" << std::endl;

    std::cout << "\n\n⚠️  常见陷阱：" << std::endl << std::endl;

    std::cout << "1. 不能从 weak_ptr 直接访问对象" << std::endl;
    std::cout << "   // weak->use();  // 错误！" << std::endl;
    std::cout << "   // 必须先 lock()" << std::endl;

    std::cout << "\n2. lock() 返回的 shared_ptr 会增加引用计数" << std::endl;
    std::cout << "   auto locked = weak.lock();" << std::endl;
    std::cout << "   // locked 存活期间，对象不会被销毁" << std::endl;

    std::cout << "\n3. weak_ptr 本身也有开销" << std::endl;
    std::cout << "   • 需要控制块" << std::endl;
    std::cout << "   • 弱引用计数" << std::endl;

    std::cout << "\n4. 竞态条件" << std::endl;
    std::cout << "   • 多线程环境下小心使用" << std::endl;
    std::cout << "   • lock() 是原子的" << std::endl;

    std::cout << "\n\n⭐ 何时使用 weak_ptr：" << std::endl;
    std::cout << "  • 打破 shared_ptr 循环引用" << std::endl;
    std::cout << "  • 观察对象但不拥有" << std::endl;
    std::cout << "  • 缓存系统" << std::endl;
    std::cout << "  • 观察者模式" << std::endl;
    std::cout << "  • 父子关系（子->父）" << std::endl;

    std::cout << "\n\n⭐ weak_ptr 的三个核心方法：" << std::endl;
    std::cout << "  • lock(): 获取 shared_ptr（最常用）" << std::endl;
    std::cout << "  • expired(): 检查是否失效" << std::endl;
    std::cout << "  • use_count(): 获取强引用计数" << std::endl;
}

int main() {
    std::cout << "=== C++11: weak_ptr 详解 ===" << std::endl;

    demonstrateBasics();
    demonstrateLock();
    demonstrateExpired();
    demonstrateCircularReferenceSolution();
    demonstrateObserverPattern();
    demonstrateCache();
    demonstrateParentChild();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. weak_ptr 不拥有对象，不增加引用计数" << std::endl;
    std::cout << "2. 必须通过 lock() 获取 shared_ptr 才能访问对象" << std::endl;
    std::cout << "3. 主要用于打破 shared_ptr 的循环引用" << std::endl;
    std::cout << "4. expired() 检查对象是否还存活" << std::endl;
    std::cout << "5. 适用于观察者模式和缓存系统" << std::endl;
    std::cout << "6. 父子关系中子节点应该持有父节点的 weak_ptr" << std::endl;
    std::cout << "7. lock() 是线程安全的原子操作" << std::endl;
    std::cout << "8. 总是检查 lock() 的返回值" << std::endl;
    std::cout << "\nweak_ptr：观察而不拥有的智能选择！" << std::endl;

    return 0;
}
