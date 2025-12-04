/**
 * 示例: cpp11_range_for_3.cpp
 * 主题: 范围 for 循环 - 自定义类型的迭代
 *
 * 知识点:
 * - begin() 和 end() 函数要求
 * - 自定义迭代器实现
 * - 容器适配 range-for
 * - 非成员 begin/end
 * - ADL (Argument-Dependent Lookup)
 * - 迭代器特性
 * - 实际容器实现
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_range_for_3
 */

#include <iostream>
#include <string>
#include <vector>
#include <iterator>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("自定义类型迭代基础");

    std::cout << "range-for 循环的工作原理:" << std::endl << std::endl;

    std::cout << "for (auto elem : container) {" << std::endl;
    std::cout << "    // ..." << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n被编译器转换为:" << std::endl << std::endl;

    std::cout << "{" << std::endl;
    std::cout << "    auto&& __range = container;" << std::endl;
    std::cout << "    auto __begin = begin(__range);  // 查找 begin()" << std::endl;
    std::cout << "    auto __end = end(__range);      // 查找 end()" << std::endl;
    std::cout << "    for (; __begin != __end; ++__begin) {" << std::endl;
    std::cout << "        auto elem = *__begin;" << std::endl;
    std::cout << "        // ..." << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 要求 ---" << std::endl << std::endl;

    std::cout << "自定义类型必须提供:" << std::endl;
    std::cout << "1. begin() 函数 - 返回指向第一个元素的迭代器" << std::endl;
    std::cout << "2. end() 函数 - 返回指向末尾后位置的迭代器" << std::endl;
    std::cout << "\n可以是:" << std::endl;
    std::cout << "• 成员函数: container.begin() / container.end()" << std::endl;
    std::cout << "• 非成员函数: begin(container) / end(container)" << std::endl;
}

// ============ 简单范围类 ============

class IntRange {
public:
    IntRange(int start, int end) : start_(start), end_(end) {}

    // 简单迭代器（就是 int 指针的包装）
    class Iterator {
    public:
        Iterator(int value) : value_(value) {}

        // 解引用运算符
        int operator*() const { return value_; }

        // 前缀递增
        Iterator& operator++() {
            ++value_;
            return *this;
        }

        // 比较运算符
        bool operator!=(const Iterator& other) const {
            return value_ != other.value_;
        }

    private:
        int value_;
    };

    // begin() 和 end() 成员函数
    Iterator begin() const { return Iterator(start_); }
    Iterator end() const { return Iterator(end_); }

private:
    int start_, end_;
};

void demonstrateSimpleRange() {
    printSeparator("简单范围类");

    std::cout << "--- 定义 ---" << std::endl << std::endl;

    std::cout << "class IntRange {" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    class Iterator {" << std::endl;
    std::cout << "        int operator*() const;           // 解引用" << std::endl;
    std::cout << "        Iterator& operator++();          // 递增" << std::endl;
    std::cout << "        bool operator!=(const Iterator&); // 比较" << std::endl;
    std::cout << "    };" << std::endl;
    std::cout << std::endl;
    std::cout << "    Iterator begin() const;" << std::endl;
    std::cout << "    Iterator end() const;" << std::endl;
    std::cout << "};\" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    std::cout << "for (int n : IntRange(1, 6)) {" << std::endl;
    std::cout << "    std::cout << n << \" \";" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n输出: ";
    for (int n : IntRange(1, 6)) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n迭代器只需实现 *, ++, != 三个运算符" << std::endl;
}

// ============ 自定义链表 ============

template<typename T>
class SimpleList {
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& value) : data(value), next(nullptr) {}
    };

    Node* head_;
    Node* tail_;
    std::size_t size_;

public:
    SimpleList() : head_(nullptr), tail_(nullptr), size_(0) {}

    ~SimpleList() {
        Node* current = head_;
        while (current) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    // 禁止拷贝（简化示例）
    SimpleList(const SimpleList&) = delete;
    SimpleList& operator=(const SimpleList&) = delete;

    void push_back(const T& value) {
        Node* node = new Node(value);
        if (!head_) {
            head_ = tail_ = node;
        } else {
            tail_->next = node;
            tail_ = node;
        }
        ++size_;
    }

    std::size_t size() const { return size_; }

    // ============ 迭代器实现 ============

    class Iterator {
    public:
        Iterator(Node* node) : node_(node) {}

        T& operator*() { return node_->data; }
        const T& operator*() const { return node_->data; }

        Iterator& operator++() {
            node_ = node_->next;
            return *this;
        }

        Iterator operator++(int) {  // 后缀递增
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const Iterator& other) const {
            return node_ == other.node_;
        }

        bool operator!=(const Iterator& other) const {
            return node_ != other.node_;
        }

    private:
        Node* node_;
    };

    // const 迭代器
    class ConstIterator {
    public:
        ConstIterator(const Node* node) : node_(node) {}

        const T& operator*() const { return node_->data; }

        ConstIterator& operator++() {
            node_ = node_->next;
            return *this;
        }

        bool operator!=(const ConstIterator& other) const {
            return node_ != other.node_;
        }

    private:
        const Node* node_;
    };

    // begin() 和 end()
    Iterator begin() { return Iterator(head_); }
    Iterator end() { return Iterator(nullptr); }

    ConstIterator begin() const { return ConstIterator(head_); }
    ConstIterator end() const { return ConstIterator(nullptr); }
};

void demonstrateCustomList() {
    printSeparator("自定义链表");

    std::cout << "实现自己的容器类" << std::endl << std::endl;

    std::cout << "--- 创建链表 ---" << std::endl << std::endl;

    SimpleList<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_back(40);

    std::cout << "list: { 10, 20, 30, 40 }" << std::endl;

    std::cout << "\n--- 遍历 ---" << std::endl << std::endl;

    std::cout << "for (int n : list) {" << std::endl;
    for (int n : list) {
        std::cout << "  " << n << std::endl;
    }
    std::cout << "}" << std::endl;

    std::cout << "\n--- 修改元素 ---" << std::endl << std::endl;

    std::cout << "for (int& n : list) {" << std::endl;
    std::cout << "    n *= 2;" << std::endl;
    std::cout << "}" << std::endl;

    for (int& n : list) {
        n *= 2;
    }

    std::cout << "\n修改后: ";
    for (int n : list) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n自定义容器完全支持 range-for" << std::endl;
}

// ============ 字符串链表 ============

void demonstrateStringList() {
    printSeparator("字符串链表");

    std::cout << "泛型容器可以存储任何类型" << std::endl << std::endl;

    SimpleList<std::string> names;
    names.push_back("Alice");
    names.push_back("Bob");
    names.push_back("Charlie");

    std::cout << "--- 只读遍历 ---" << std::endl << std::endl;

    std::cout << "for (const auto& name : names) {" << std::endl;
    for (const auto& name : names) {
        std::cout << "  " << name << std::endl;
    }
    std::cout << "}" << std::endl;

    std::cout << "\n--- 修改字符串 ---" << std::endl << std::endl;

    std::cout << "for (auto& name : names) {" << std::endl;
    std::cout << "    name = \"[\" + name + \"]\";" << std::endl;
    std::cout << "}" << std::endl;

    for (auto& name : names) {
        name = "[" + name + "]";
    }

    std::cout << "\n修改后:" << std::endl;
    for (const auto& name : names) {
        std::cout << "  " << name << std::endl;
    }

    std::cout << "\n泛型容器支持任何类型的迭代" << std::endl;
}

// ============ 非成员 begin/end ============

struct Array5 {
    int data[5];
};

// 非成员 begin 和 end 函数
int* begin(Array5& arr) {
    return arr.data;
}

int* end(Array5& arr) {
    return arr.data + 5;
}

const int* begin(const Array5& arr) {
    return arr.data;
}

const int* end(const Array5& arr) {
    return arr.data + 5;
}

void demonstrateNonMemberBeginEnd() {
    printSeparator("非成员 begin/end");

    std::cout << "begin/end 不一定要是成员函数" << std::endl << std::endl;

    std::cout << "--- 定义 ---" << std::endl << std::endl;

    std::cout << "struct Array5 {" << std::endl;
    std::cout << "    int data[5];" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n// 非成员函数" << std::endl;
    std::cout << "int* begin(Array5& arr) { return arr.data; }" << std::endl;
    std::cout << "int* end(Array5& arr) { return arr.data + 5; }" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    Array5 arr = {{1, 2, 3, 4, 5}};

    std::cout << "Array5 arr = {{1, 2, 3, 4, 5}};" << std::endl;
    std::cout << "\nfor (int n : arr) {" << std::endl;

    for (int n : arr) {
        std::cout << "  " << n << std::endl;
    }
    std::cout << "}" << std::endl;

    std::cout << "\nADL 会找到非成员 begin/end 函数" << std::endl;
}

// ============ C 数组 ============

void demonstrateCArray() {
    printSeparator("C 数组支持");

    std::cout << "C 数组原生支持 range-for" << std::endl << std::endl;

    int arr[] = {10, 20, 30, 40, 50};

    std::cout << "int arr[] = {10, 20, 30, 40, 50};" << std::endl;
    std::cout << "\nfor (int n : arr) {" << std::endl;

    for (int n : arr) {
        std::cout << "  " << n << std::endl;
    }
    std::cout << "}" << std::endl;

    std::cout << "\n--- 修改数组 ---" << std::endl << std::endl;

    std::cout << "for (int& n : arr) {" << std::endl;
    std::cout << "    n *= 10;" << std::endl;
    std::cout << "}" << std::endl;

    for (int& n : arr) {
        n *= 10;
    }

    std::cout << "\n修改后: ";
    for (int n : arr) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n编译器知道数组大小，自动生成 begin/end" << std::endl;
}

// ============ 初始化列表 ============

void demonstrateInitializerList() {
    printSeparator("初始化列表");

    std::cout << "std::initializer_list 也支持 range-for" << std::endl << std::endl;

    std::cout << "for (int n : {1, 2, 3, 4, 5}) {" << std::endl;

    for (int n : {1, 2, 3, 4, 5}) {
        std::cout << "  " << n << std::endl;
    }
    std::cout << "}" << std::endl;

    std::cout << "\n临时的初始化列表可以直接遍历" << std::endl;
}

// ============ 实际应用：树的遍历 ============

template<typename T>
class BinaryTree {
private:
    struct Node {
        T data;
        Node* left;
        Node* right;
        Node(const T& value) : data(value), left(nullptr), right(nullptr) {}
    };

    Node* root_;

    void destroyTree(Node* node) {
        if (node) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

    void collectInorder(Node* node, std::vector<T>& result) const {
        if (node) {
            collectInorder(node->left, result);
            result.push_back(node->data);
            collectInorder(node->right, result);
        }
    }

public:
    BinaryTree() : root_(nullptr) {}

    ~BinaryTree() {
        destroyTree(root_);
    }

    void insert(const T& value) {
        if (!root_) {
            root_ = new Node(value);
            return;
        }

        Node* current = root_;
        while (true) {
            if (value < current->data) {
                if (!current->left) {
                    current->left = new Node(value);
                    break;
                } else {
                    current = current->left;
                }
            } else {
                if (!current->right) {
                    current->right = new Node(value);
                    break;
                } else {
                    current = current->right;
                }
            }
        }
    }

    // 中序遍历迭代器（简化版：使用 vector）
    class Iterator {
    public:
        Iterator(const std::vector<T>* vec, std::size_t index)
            : vec_(vec), index_(index) {}

        const T& operator*() const { return (*vec_)[index_]; }

        Iterator& operator++() {
            ++index_;
            return *this;
        }

        bool operator!=(const Iterator& other) const {
            return index_ != other.index_;
        }

    private:
        const std::vector<T>* vec_;
        std::size_t index_;
    };

    // 为 range-for 准备数据
    std::vector<T> inorderData() const {
        std::vector<T> result;
        collectInorder(root_, result);
        return result;
    }

    Iterator begin() const {
        // 注意：这是简化版，实际应该避免临时对象
        static std::vector<T> data;
        data = inorderData();
        return Iterator(&data, 0);
    }

    Iterator end() const {
        static std::vector<T> data;
        return Iterator(&data, data.size());
    }
};

void demonstrateBinaryTree() {
    printSeparator("二叉搜索树遍历");

    std::cout << "复杂数据结构的迭代" << std::endl << std::endl;

    BinaryTree<int> tree;
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);

    std::cout << "插入: 50, 30, 70, 20, 40, 60, 80" << std::endl;

    std::cout << "\n中序遍历:" << std::endl;

    std::cout << "for (int n : tree) {" << std::endl;
    for (int n : tree) {
        std::cout << "  " << n << std::endl;
    }
    std::cout << "}" << std::endl;

    std::cout << "\n任何数据结构都可以适配 range-for" << std::endl;
}

// ============ 迭代器最小要求 ============

void demonstrateIteratorRequirements() {
    printSeparator("迭代器最小要求");

    std::cout << "range-for 需要的迭代器操作:" << std::endl << std::endl;

    std::cout << "1. operator*() - 解引用" << std::endl;
    std::cout << "   返回元素的引用或值" << std::endl;

    std::cout << "\n2. operator++() - 前缀递增" << std::endl;
    std::cout << "   移动到下一个元素" << std::endl;

    std::cout << "\n3. operator!=(const Iterator&) - 不等比较" << std::endl;
    std::cout << "   判断是否到达终点" << std::endl;

    std::cout << "\n--- 可选操作 ---" << std::endl << std::endl;

    std::cout << "• operator++(int) - 后缀递增" << std::endl;
    std::cout << "• operator->() - 成员访问" << std::endl;
    std::cout << "• operator==(const Iterator&) - 相等比较" << std::endl;

    std::cout << "\nrange-for 只需要最小接口" << std::endl;
}

// ============ 适配第三方容器 ============

// 假设这是第三方库的容器
struct ThirdPartyContainer {
    int* data_;
    std::size_t size_;

    ThirdPartyContainer(std::size_t size) : size_(size) {
        data_ = new int[size];
        for (std::size_t i = 0; i < size; ++i) {
            data_[i] = static_cast<int>(i * 10);
        }
    }

    ~ThirdPartyContainer() {
        delete[] data_;
    }

    // 第三方容器没有 begin/end
};

// 适配器：提供非成员 begin/end
int* begin(ThirdPartyContainer& c) {
    return c.data_;
}

int* end(ThirdPartyContainer& c) {
    return c.data_ + c.size_;
}

void demonstrateThirdPartyAdapter() {
    printSeparator("适配第三方容器");

    std::cout << "为第三方容器添加 range-for 支持" << std::endl << std::endl;

    std::cout << "--- 第三方容器（无 begin/end）---" << std::endl << std::endl;

    std::cout << "struct ThirdPartyContainer {" << std::endl;
    std::cout << "    int* data_;" << std::endl;
    std::cout << "    std::size_t size_;" << std::endl;
    std::cout << "    // 没有 begin/end!" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n--- 适配器 ---" << std::endl << std::endl;

    std::cout << "int* begin(ThirdPartyContainer& c) { return c.data_; }" << std::endl;
    std::cout << "int* end(ThirdPartyContainer& c) { return c.data_ + c.size_; }" << std::endl;

    std::cout << "\n--- 使用 ---" << std::endl << std::endl;

    ThirdPartyContainer container(5);

    std::cout << "ThirdPartyContainer container(5);" << std::endl;
    std::cout << "\nfor (int n : container) {" << std::endl;

    for (int n : container) {
        std::cout << "  " << n << std::endl;
    }
    std::cout << "}" << std::endl;

    std::cout << "\n非成员函数让不可修改的类也能用 range-for" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 优先实现成员 begin/end" << std::endl;
    std::cout << "   Iterator begin();" << std::endl;
    std::cout << "   Iterator end();" << std::endl;

    std::cout << "\n2. 提供 const 版本" << std::endl;
    std::cout << "   ConstIterator begin() const;" << std::endl;
    std::cout << "   ConstIterator end() const;" << std::endl;

    std::cout << "\n3. 迭代器实现最小接口" << std::endl;
    std::cout << "   operator*, operator++, operator!=" << std::endl;

    std::cout << "\n4. 第三方容器用非成员 begin/end" << std::endl;
    std::cout << "   Iterator begin(Container& c);" << std::endl;

    std::cout << "\n5. 返回类型一致性" << std::endl;
    std::cout << "   begin() 和 end() 返回相同类型" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. begin() 和 end() 必须可用" << std::endl;
    std::cout << "   通过成员或非成员函数" << std::endl;

    std::cout << "\n2. 迭代器必须支持" << std::endl;
    std::cout << "   • operator*() - 解引用" << std::endl;
    std::cout << "   • operator++() - 递增" << std::endl;
    std::cout << "   • operator!=() - 比较" << std::endl;

    std::cout << "\n3. const 正确性" << std::endl;
    std::cout << "   const 容器应返回 const 迭代器" << std::endl;

    std::cout << "\n4. 生命周期" << std::endl;
    std::cout << "   迭代器不应在容器销毁后使用" << std::endl;

    std::cout << "\n5. 避免临时对象" << std::endl;
    std::cout << "   // for (auto x : getVector()) { }  // 危险！" << std::endl;
    std::cout << "   // 如果返回临时对象，会悬空" << std::endl;

    std::cout << "\n6. ADL 查找" << std::endl;
    std::cout << "   非成员 begin/end 应在容器相同命名空间" << std::endl;

    std::cout << "\n\n💡 设计指南:" << std::endl;
    std::cout << "  • 容器应提供 begin/end" << std::endl;
    std::cout << "  • 迭代器应实现最小接口" << std::endl;
    std::cout << "  • 考虑 const 和非 const 版本" << std::endl;
    std::cout << "  • 遵循标准库迭代器惯例" << std::endl;
    std::cout << "  • 第三方容器用非成员适配" << std::endl;

    std::cout << "\nrange-for 让自定义容器更易用！" << std::endl;
}

void demonstrateComparison() {
    printSeparator("总结对比");

    std::cout << "┌────────────────────┬─────────────┬─────────────┐" << std::endl;
    std::cout << "│      方式          │   优点      │   缺点      │" << std::endl;
    std::cout << "├────────────────────┼─────────────┼─────────────┤" << std::endl;
    std::cout << "│ 成员 begin/end     │  简单直观   │  需修改类   │" << std::endl;
    std::cout << "│ 非成员 begin/end   │  非侵入式   │  需 ADL     │" << std::endl;
    std::cout << "│ C 数组             │  原生支持   │  无         │" << std::endl;
    std::cout << "│ initializer_list   │  直接遍历   │  只读       │" << std::endl;
    std::cout << "└────────────────────┴─────────────┴─────────────┘" << std::endl;

    std::cout << "\n推荐: 优先使用成员函数，第三方容器用非成员适配" << std::endl;
}

int main() {
    std::cout << "=== C++11: 范围 for 循环 - 自定义类型 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateSimpleRange();
    demonstrateCustomList();
    demonstrateStringList();
    demonstrateNonMemberBeginEnd();
    demonstrateCArray();
    demonstrateInitializerList();
    demonstrateBinaryTree();
    demonstrateIteratorRequirements();
    demonstrateThirdPartyAdapter();
    demonstrateComparison();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. range-for 需要 begin() 和 end() 函数" << std::endl;
    std::cout << "2. 可以是成员或非成员函数" << std::endl;
    std::cout << "3. 迭代器需实现 *, ++, != 三个运算符" << std::endl;
    std::cout << "4. C 数组原生支持 range-for" << std::endl;
    std::cout << "5. 提供 const 和非 const 版本" << std::endl;
    std::cout << "6. 非成员函数通过 ADL 查找" << std::endl;
    std::cout << "7. 可以适配第三方容器" << std::endl;
    std::cout << "8. 任何数据结构都可支持 range-for" << std::endl;
    std::cout << "\nrange-for：让自定义容器更易用！" << std::endl;

    return 0;
}
