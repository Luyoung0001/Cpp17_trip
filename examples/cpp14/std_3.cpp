/**
 * 示例: cpp14_std_3.cpp
 * 主题: std::exchange - 交换工具函数
 *
 * 知识点:
 * - std::exchange 基础
 * - 原子替换操作
 * - 移动语义应用
 * - 实现移动操作
 * - 与 std::swap 对比
 * - 链表操作
 * - 状态机模式
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_std_3
 */

#include <iostream>
#include <utility>
#include <string>
#include <vector>
#include <memory>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("exchange 基础");

    std::cout << "C++14 std::exchange:" << std::endl;
    std::cout << "• 替换对象的值" << std::endl;
    std::cout << "• 返回旧值" << std::endl;
    std::cout << "• 类似原子操作的语义" << std::endl;
    std::cout << "• 简化移动操作" << std::endl;

    std::cout << "\n--- 函数签名 ---" << std::endl << std::endl;

    std::cout << "template<class T, class U = T>" << std::endl;
    std::cout << "T exchange(T& obj, U&& new_value);" << std::endl;

    std::cout << "\n功能: obj = new_value; return old_value;" << std::endl;

    std::cout << "\n--- 等价代码 ---" << std::endl << std::endl;

    std::cout << "// exchange 等价于:" << std::endl;
    std::cout << "T old_value = std::move(obj);" << std::endl;
    std::cout << "obj = std::forward<U>(new_value);" << std::endl;
    std::cout << "return old_value;" << std::endl;
}

// ============ 基本用法 ============

void demonstrateBasicUsage() {
    printSeparator("基本用法");

    std::cout << "--- 基础类型 ---" << std::endl << std::endl;

    int x = 10;
    std::cout << "x = " << x << std::endl;

    int old_x = std::exchange(x, 20);

    std::cout << "old_x = std::exchange(x, 20);" << std::endl;
    std::cout << "x = " << x << ", old_x = " << old_x << std::endl;

    std::cout << "\n--- 字符串 ---" << std::endl << std::endl;

    std::string str = "hello";
    std::cout << "str = \"" << str << "\"" << std::endl;

    std::string old_str = std::exchange(str, "world");

    std::cout << "old_str = std::exchange(str, \"world\");" << std::endl;
    std::cout << "str = \"" << str << "\", old_str = \"" << old_str << "\"" << std::endl;

    std::cout << "\n--- 指针 ---" << std::endl << std::endl;

    int* ptr = new int(42);
    std::cout << "*ptr = " << *ptr << ", ptr = " << ptr << std::endl;

    int* old_ptr = std::exchange(ptr, nullptr);

    std::cout << "old_ptr = std::exchange(ptr, nullptr);" << std::endl;
    std::cout << "ptr = " << ptr << " (nullptr)" << std::endl;
    std::cout << "*old_ptr = " << *old_ptr << std::endl;

    delete old_ptr;

    std::cout << "\nexchange 返回旧值，设置新值" << std::endl;
}

// ============ 与 swap 对比 ============

void demonstrateVsSwap() {
    printSeparator("与 swap 对比");

    std::cout << "--- std::swap ---" << std::endl << std::endl;

    int a = 1, b = 2;
    std::cout << "a = " << a << ", b = " << b << std::endl;

    std::swap(a, b);

    std::cout << "std::swap(a, b);" << std::endl;
    std::cout << "a = " << a << ", b = " << b << std::endl;
    std::cout << "两个变量交换，无返回值" << std::endl;

    std::cout << "\n--- std::exchange ---" << std::endl << std::endl;

    int x = 10;
    std::cout << "x = " << x << std::endl;

    int old = std::exchange(x, 20);

    std::cout << "int old = std::exchange(x, 20);" << std::endl;
    std::cout << "x = " << x << ", old = " << old << std::endl;
    std::cout << "替换变量，返回旧值" << std::endl;

    std::cout << "\n--- 区别总结 ---" << std::endl << std::endl;

    std::cout << "swap: 交换两个变量" << std::endl;
    std::cout << "exchange: 替换并返回旧值" << std::endl;
    std::cout << "\nexchange 更适合单向替换" << std::endl;
}

// ============ 移动操作 ============

class Resource {
private:
    std::string name_;
    int* data_;

public:
    Resource(const std::string& name, int value)
        : name_(name), data_(new int(value)) {
        std::cout << "  Resource 构造: " << name_ << std::endl;
    }

    // 移动构造函数
    Resource(Resource&& other) noexcept
        : name_(std::exchange(other.name_, ""))
        , data_(std::exchange(other.data_, nullptr)) {
        std::cout << "  Resource 移动构造: " << name_ << std::endl;
    }

    // 移动赋值运算符
    Resource& operator=(Resource&& other) noexcept {
        if (this != &other) {
            delete data_;
            name_ = std::exchange(other.name_, "");
            data_ = std::exchange(other.data_, nullptr);
            std::cout << "  Resource 移动赋值: " << name_ << std::endl;
        }
        return *this;
    }

    ~Resource() {
        if (data_) {
            std::cout << "  Resource 析构: " << name_ << std::endl;
        } else {
            std::cout << "  Resource 析构: (已移动)" << std::endl;
        }
        delete data_;
    }

    void show() const {
        std::cout << "  Resource: name=" << name_
                  << ", data=" << (data_ ? std::to_string(*data_) : "null") << std::endl;
    }
};

void demonstrateMoveOperations() {
    printSeparator("移动操作实现");

    std::cout << "--- 使用 exchange 实现移动构造 ---" << std::endl << std::endl;

    std::cout << "Resource(Resource&& other) noexcept" << std::endl;
    std::cout << "    : name_(std::exchange(other.name_, \"\"))" << std::endl;
    std::cout << "    , data_(std::exchange(other.data_, nullptr))" << std::endl;
    std::cout << "{}" << std::endl << std::endl;

    Resource r1("original", 42);
    r1.show();

    std::cout << "\n移动构造:" << std::endl;
    Resource r2(std::move(r1));

    std::cout << "\n移动后:" << std::endl;
    r1.show();
    r2.show();

    std::cout << "\n--- 使用 exchange 实现移动赋值 ---" << std::endl << std::endl;

    Resource r3("r3", 100);
    r3.show();

    std::cout << "\n移动赋值:" << std::endl;
    r3 = std::move(r2);

    std::cout << "\n移动后:" << std::endl;
    r2.show();
    r3.show();

    std::cout << "\nexchange 简化移动操作实现" << std::endl;
}

// ============ 链表操作 ============

struct ListNode {
    int value;
    ListNode* next;

    ListNode(int v, ListNode* n = nullptr) : value(v), next(n) {}
};

class LinkedList {
private:
    ListNode* head_ = nullptr;

public:
    ~LinkedList() {
        while (head_) {
            delete std::exchange(head_, head_->next);
        }
    }

    void push_front(int value) {
        head_ = new ListNode(value, head_);
    }

    // 使用 exchange 弹出头节点
    int pop_front() {
        if (!head_) {
            throw std::runtime_error("empty list");
        }

        ListNode* old_head = std::exchange(head_, head_->next);
        int value = old_head->value;
        delete old_head;
        return value;
    }

    void print() const {
        std::cout << "  ";
        for (ListNode* node = head_; node; node = node->next) {
            std::cout << node->value;
            if (node->next) std::cout << " -> ";
        }
        std::cout << std::endl;
    }
};

void demonstrateLinkedList() {
    printSeparator("链表操作");

    LinkedList list;

    std::cout << "--- 构建链表 ---" << std::endl << std::endl;

    list.push_front(3);
    list.push_front(2);
    list.push_front(1);

    std::cout << "链表: ";
    list.print();

    std::cout << "\n--- 使用 exchange 弹出 ---" << std::endl << std::endl;

    std::cout << "pop_front: ListNode* old = std::exchange(head_, head_->next);" << std::endl << std::endl;

    std::cout << "弹出: " << list.pop_front() << std::endl;
    std::cout << "链表: ";
    list.print();

    std::cout << "弹出: " << list.pop_front() << std::endl;
    std::cout << "链表: ";
    list.print();

    std::cout << "\nexchange 简化链表指针操作" << std::endl;
}

// ============ 状态机 ============

enum class State { IDLE, RUNNING, PAUSED, STOPPED };

std::string stateToString(State s) {
    switch (s) {
        case State::IDLE: return "IDLE";
        case State::RUNNING: return "RUNNING";
        case State::PAUSED: return "PAUSED";
        case State::STOPPED: return "STOPPED";
    }
    return "UNKNOWN";
}

class StateMachine {
private:
    State state_ = State::IDLE;

public:
    // 转换状态并返回旧状态
    State transition(State new_state) {
        State old_state = std::exchange(state_, new_state);
        std::cout << "  状态转换: " << stateToString(old_state)
                  << " -> " << stateToString(new_state) << std::endl;
        return old_state;
    }

    State getState() const { return state_; }

    // 检查并转换
    bool transitionIf(State expected, State new_state) {
        if (state_ == expected) {
            transition(new_state);
            return true;
        }
        std::cout << "  转换失败: 当前状态是 " << stateToString(state_)
                  << ", 期望 " << stateToString(expected) << std::endl;
        return false;
    }
};

void demonstrateStateMachine() {
    printSeparator("状态机模式");

    StateMachine sm;

    std::cout << "--- 状态转换 ---" << std::endl << std::endl;

    sm.transition(State::RUNNING);
    sm.transition(State::PAUSED);
    sm.transition(State::RUNNING);
    sm.transition(State::STOPPED);

    std::cout << "\n--- 条件转换 ---" << std::endl << std::endl;

    StateMachine sm2;
    sm2.transitionIf(State::IDLE, State::RUNNING);
    sm2.transitionIf(State::IDLE, State::PAUSED);  // 失败
    sm2.transitionIf(State::RUNNING, State::STOPPED);

    std::cout << "\nexchange 简化状态转换" << std::endl;
}

// ============ 实际应用 ============

class Connection {
private:
    bool connected_ = false;
    std::string server_;

public:
    bool connect(const std::string& server) {
        if (std::exchange(connected_, true)) {
            std::cout << "  已经连接到: " << server_ << std::endl;
            return false;
        }
        server_ = server;
        std::cout << "  连接到: " << server_ << std::endl;
        return true;
    }

    bool disconnect() {
        if (!std::exchange(connected_, false)) {
            std::cout << "  未连接" << std::endl;
            return false;
        }
        std::cout << "  断开连接: " << server_ << std::endl;
        server_.clear();
        return true;
    }

    bool isConnected() const { return connected_; }
};

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- 连接管理 ---" << std::endl << std::endl;

    Connection conn;

    conn.connect("server1.com");
    conn.connect("server2.com");  // 失败，已连接
    conn.disconnect();
    conn.disconnect();  // 失败，未连接
    conn.connect("server3.com");

    std::cout << "\n--- 计数器重置 ---" << std::endl << std::endl;

    int counter = 10;
    std::cout << "counter = " << counter << std::endl;

    int processed = std::exchange(counter, 0);
    std::cout << "处理了 " << processed << " 个项目" << std::endl;
    std::cout << "counter = " << counter << " (已重置)" << std::endl;

    std::cout << "\n--- 标志位检查 ---" << std::endl << std::endl;

    bool dirty = true;
    std::cout << "dirty = " << (dirty ? "true" : "false") << std::endl;

    if (std::exchange(dirty, false)) {
        std::cout << "数据已更改，需要保存" << std::endl;
    }

    std::cout << "dirty = " << (dirty ? "true" : "false") << " (已清除)" << std::endl;

    std::cout << "\nexchange 简化标志位操作" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 移动操作实现" << std::endl;
    std::cout << "   移动并置空源对象" << std::endl;

    std::cout << "\n2. 链表/树指针操作" << std::endl;
    std::cout << "   替换并获取旧指针" << std::endl;

    std::cout << "\n3. 状态转换" << std::endl;
    std::cout << "   设置新状态返回旧状态" << std::endl;

    std::cout << "\n4. 标志位清除" << std::endl;
    std::cout << "   检查并清除" << std::endl;

    std::cout << "\n5. 计数器重置" << std::endl;
    std::cout << "   获取计数并归零" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 非原子操作" << std::endl;
    std::cout << "   多线程需加锁" << std::endl;

    std::cout << "\n2. 与 atomic_exchange 不同" << std::endl;
    std::cout << "   std::exchange 非线程安全" << std::endl;

    std::cout << "\n3. 理解返回值" << std::endl;
    std::cout << "   返回的是旧值" << std::endl;

    std::cout << "\n4. 移动语义" << std::endl;
    std::cout << "   新值使用移动赋值" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 移动构造/赋值" << std::endl;
    std::cout << "  • 链表操作" << std::endl;
    std::cout << "  • 状态机" << std::endl;
    std::cout << "  • 标志位处理" << std::endl;
    std::cout << "  • 计数器重置" << std::endl;
    std::cout << "  • 资源转移" << std::endl;

    std::cout << "\n\n💡 何时不用:" << std::endl;
    std::cout << "  • 需要双向交换 (用 swap)" << std::endl;
    std::cout << "  • 需要原子操作 (用 atomic_exchange)" << std::endl;
    std::cout << "  • 简单赋值" << std::endl;

    std::cout << "\nstd::exchange：简洁的替换工具！" << std::endl;
}

int main() {
    std::cout << "=== C++14: std::exchange 工具函数 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicUsage();
    demonstrateVsSwap();
    demonstrateMoveOperations();
    demonstrateLinkedList();
    demonstrateStateMachine();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 替换值并返回旧值" << std::endl;
    std::cout << "2. 类似原子操作语义" << std::endl;
    std::cout << "3. 简化移动操作" << std::endl;
    std::cout << "4. 链表指针操作" << std::endl;
    std::cout << "5. 状态转换" << std::endl;
    std::cout << "6. 与 swap 不同" << std::endl;
    std::cout << "7. 非线程安全" << std::endl;
    std::cout << "8. 使用移动语义" << std::endl;
    std::cout << "\nstd::exchange：C++14 的实用工具！" << std::endl;

    return 0;
}
