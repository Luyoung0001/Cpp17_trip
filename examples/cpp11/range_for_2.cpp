/**
 * 示例: cpp11_range_for_2.cpp
 * 主题: 范围 for 循环 - 引用和 const 引用
 *
 * 知识点:
 * - 值遍历 vs 引用遍历
 * - const 引用遍历
 * - 何时使用哪种方式
 * - 性能考虑
 * - 修改容器元素
 * - auto 与引用的结合
 * - 常见错误
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_range_for_2
 */

#include <iostream>
#include <string>
#include <vector>
#include <list>
#include <map>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("引用遍历基础概念");

    std::cout << "范围 for 循环的三种遍历方式:" << std::endl << std::endl;

    std::cout << "1. 值拷贝遍历:" << std::endl;
    std::cout << "   for (T elem : container)  // 拷贝每个元素" << std::endl;

    std::cout << "\n2. 引用遍历:" << std::endl;
    std::cout << "   for (T& elem : container)  // 引用原元素，可修改" << std::endl;

    std::cout << "\n3. const 引用遍历:" << std::endl;
    std::cout << "   for (const T& elem : container)  // 引用原元素，只读" << std::endl;

    std::cout << "\n选择依据:" << std::endl;
    std::cout << "• 需要修改元素 → 引用" << std::endl;
    std::cout << "• 只读访问大对象 → const 引用" << std::endl;
    std::cout << "• 只读访问小对象 → 值拷贝或 const 引用" << std::endl;
}

// ============ 值遍历 vs 引用遍历 ============

void demonstrateValueVsReference() {
    printSeparator("值遍历 vs 引用遍历");

    std::vector<int> numbers = {1, 2, 3, 4, 5};

    std::cout << "原始数据: ";
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- 值拷贝遍历（不能修改）---" << std::endl << std::endl;

    std::cout << "for (int n : numbers) {" << std::endl;
    std::cout << "    n *= 2;  // 修改的是副本！" << std::endl;
    std::cout << "}" << std::endl;

    for (int n : numbers) {
        n *= 2;  // 修改副本
    }

    std::cout << "\n尝试翻倍后: ";
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << " (没有改变)" << std::endl;

    std::cout << "\n--- 引用遍历（可以修改）---" << std::endl << std::endl;

    std::cout << "for (int& n : numbers) {" << std::endl;
    std::cout << "    n *= 2;  // 修改原元素" << std::endl;
    std::cout << "}" << std::endl;

    for (int& n : numbers) {
        n *= 2;  // 修改原元素
    }

    std::cout << "\n翻倍后: ";
    for (int n : numbers) {
        std::cout << n << " ";
    }
    std::cout << " (改变了)" << std::endl;

    std::cout << "\n引用遍历可以修改原始数据" << std::endl;
}

// ============ const 引用遍历 ============

class HeavyObject {
public:
    HeavyObject(int id) : id_(id), data_(10000, id) {
        std::cout << "  [HeavyObject] 构造 id=" << id << std::endl;
    }

    HeavyObject(const HeavyObject& other) : id_(other.id_), data_(other.data_) {
        std::cout << "  [HeavyObject] 拷贝构造 id=" << id_ << std::endl;
    }

    int getId() const { return id_; }

private:
    int id_;
    std::vector<int> data_;  // 模拟大对象
};

void demonstrateConstReference() {
    printSeparator("const 引用遍历");

    std::cout << "--- 创建大对象容器 ---" << std::endl << std::endl;

    std::vector<HeavyObject> objects;
    objects.reserve(3);  // 避免扩容时拷贝
    objects.emplace_back(1);
    objects.emplace_back(2);
    objects.emplace_back(3);

    std::cout << "\n--- 值拷贝遍历（低效）---" << std::endl << std::endl;

    std::cout << "for (HeavyObject obj : objects)  // 每次拷贝！" << std::endl;
    std::cout << "遍历:" << std::endl;

    for (HeavyObject obj : objects) {
        std::cout << "  id = " << obj.getId() << std::endl;
    }

    std::cout << "\n3 次拷贝构造！" << std::endl;

    std::cout << "\n--- const 引用遍历（高效）---" << std::endl << std::endl;

    std::cout << "for (const HeavyObject& obj : objects)  // 无拷贝" << std::endl;
    std::cout << "遍历:" << std::endl;

    for (const HeavyObject& obj : objects) {
        std::cout << "  id = " << obj.getId() << std::endl;
    }

    std::cout << "\n0 次拷贝！" << std::endl;

    std::cout << "\n大对象必须使用 const 引用遍历" << std::endl;
}

// ============ 字符串遍历 ============

void demonstrateStringTraversal() {
    printSeparator("字符串遍历");

    std::vector<std::string> words = {"Hello", "World", "C++11"};

    std::cout << "--- 值遍历（拷贝字符串）---" << std::endl << std::endl;

    std::cout << "for (std::string word : words)  // 拷贝字符串" << std::endl;
    for (std::string word : words) {
        std::cout << "  " << word << std::endl;
    }

    std::cout << "\n--- const 引用遍历（推荐）---" << std::endl << std::endl;

    std::cout << "for (const std::string& word : words)  // 无拷贝" << std::endl;
    for (const std::string& word : words) {
        std::cout << "  " << word << std::endl;
    }

    std::cout << "\n--- 引用遍历并修改 ---" << std::endl << std::endl;

    std::cout << "for (std::string& word : words) {" << std::endl;
    std::cout << "    word += \"!\";  // 修改原字符串" << std::endl;
    std::cout << "}" << std::endl;

    for (std::string& word : words) {
        word += "!";
    }

    std::cout << "\n修改后:" << std::endl;
    for (const std::string& word : words) {
        std::cout << "  " << word << std::endl;
    }

    std::cout << "\n字符串通常用 const 引用遍历" << std::endl;
}

// ============ auto 与引用 ============

void demonstrateAutoWithReference() {
    printSeparator("auto 与引用结合");

    std::vector<std::string> names = {"Alice", "Bob", "Charlie"};

    std::cout << "--- auto（值拷贝）---" << std::endl << std::endl;

    std::cout << "for (auto name : names)  // auto 推导为 std::string" << std::endl;
    for (auto name : names) {
        std::cout << "  " << name << std::endl;
    }

    std::cout << "\n--- auto&（引用）---" << std::endl << std::endl;

    std::cout << "for (auto& name : names)  // auto& 推导为 std::string&" << std::endl;
    for (auto& name : names) {
        name = "[" + name + "]";
    }

    for (const auto& name : names) {
        std::cout << "  " << name << std::endl;
    }

    std::cout << "\n--- const auto&（const 引用）---" << std::endl << std::endl;

    std::cout << "for (const auto& name : names)  // const std::string&" << std::endl;
    for (const auto& name : names) {
        std::cout << "  " << name << std::endl;
    }

    std::cout << "\n推荐: for (const auto& elem : container)" << std::endl;
}

// ============ map 遍历 ============

void demonstrateMapTraversal() {
    printSeparator("map 遍历");

    std::map<std::string, int> ages = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35}
    };

    std::cout << "--- 值拷贝遍历 pair ---" << std::endl << std::endl;

    std::cout << "for (std::pair<std::string, int> p : ages)  // 错误类型！" << std::endl;
    std::cout << "// 实际应该是 std::pair<const std::string, int>" << std::endl;

    std::cout << "\n--- const 引用遍历（推荐）---" << std::endl << std::endl;

    std::cout << "for (const auto& pair : ages)" << std::endl;
    for (const auto& pair : ages) {
        std::cout << "  " << pair.first << ": " << pair.second << std::endl;
    }

    std::cout << "\n--- 修改 value ---" << std::endl << std::endl;

    std::cout << "for (auto& pair : ages) {" << std::endl;
    std::cout << "    pair.second += 1;  // 可以修改 value" << std::endl;
    std::cout << "    // pair.first = \"X\";  // ❌ 不能修改 key！" << std::endl;
    std::cout << "}" << std::endl;

    for (auto& pair : ages) {
        pair.second += 1;
    }

    std::cout << "\n修改后:" << std::endl;
    for (const auto& pair : ages) {
        std::cout << "  " << pair.first << ": " << pair.second << std::endl;
    }

    std::cout << "\nmap 的 key 是 const，不能修改" << std::endl;
}

// ============ 性能对比 ============

void demonstratePerformance() {
    printSeparator("性能考虑");

    std::cout << "--- 小对象（int, char, double 等）---" << std::endl << std::endl;

    std::cout << "for (int n : numbers)         // OK，拷贝开销小" << std::endl;
    std::cout << "for (const int& n : numbers)  // 也 OK" << std::endl;

    std::cout << "\n小对象拷贝和引用性能差异不大" << std::endl;

    std::cout << "\n--- 大对象（string, vector, 自定义类等）---" << std::endl << std::endl;

    std::cout << "for (std::string s : strings)         // ❌ 低效！" << std::endl;
    std::cout << "for (const std::string& s : strings)  // ✅ 高效" << std::endl;

    std::cout << "\n大对象必须使用引用" << std::endl;

    std::cout << "\n--- 性能规则 ---" << std::endl << std::endl;

    std::cout << "┌──────────────────┬─────────────────────┐" << std::endl;
    std::cout << "│   对象类型       │   推荐遍历方式       │" << std::endl;
    std::cout << "├──────────────────┼─────────────────────┤" << std::endl;
    std::cout << "│ int, double      │  值 或 const引用    │" << std::endl;
    std::cout << "│ char, bool       │  值 或 const引用    │" << std::endl;
    std::cout << "│ 指针             │  值 或 const引用    │" << std::endl;
    std::cout << "│ string           │  const引用          │" << std::endl;
    std::cout << "│ vector, map      │  const引用          │" << std::endl;
    std::cout << "│ 自定义大对象     │  const引用          │" << std::endl;
    std::cout << "└──────────────────┴─────────────────────┘" << std::endl;

    std::cout << "\n统一使用 const auto& 最安全" << std::endl;
}

// ============ 常见错误 ============

void demonstrateCommonMistakes() {
    printSeparator("常见错误");

    std::cout << "--- 错误 1: 期望修改但用值遍历 ---" << std::endl << std::endl;

    std::vector<int> nums = {1, 2, 3};

    std::cout << "// 期望翻倍" << std::endl;
    std::cout << "for (int n : nums) {  // ❌ 值拷贝" << std::endl;
    std::cout << "    n *= 2;           // 修改的是副本" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << "// nums 没有改变！" << std::endl;

    std::cout << "\n正确做法:" << std::endl;
    std::cout << "for (int& n : nums) {  // ✅ 引用" << std::endl;
    std::cout << "    n *= 2;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 错误 2: 大对象用值遍历 ---" << std::endl << std::endl;

    std::cout << "std::vector<std::string> strings = {...};" << std::endl;
    std::cout << "for (std::string s : strings) {  // ❌ 每次拷贝字符串" << std::endl;
    std::cout << "    process(s);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n正确做法:" << std::endl;
    std::cout << "for (const std::string& s : strings) {  // ✅ 无拷贝" << std::endl;
    std::cout << "    process(s);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 错误 3: map 类型写错 ---" << std::endl << std::endl;

    std::cout << "// map<string, int> 的 value_type 是" << std::endl;
    std::cout << "// pair<const string, int>，不是 pair<string, int>！" << std::endl;
    std::cout << "\n推荐使用 auto 避免类型错误" << std::endl;
}

// ============ 实际应用 ============

struct Student {
    std::string name;
    int score;
};

void demonstratePracticalExample() {
    printSeparator("实际应用示例");

    std::vector<Student> students = {
        {"Alice", 85},
        {"Bob", 90},
        {"Charlie", 78}
    };

    std::cout << "--- 只读遍历（打印信息）---" << std::endl << std::endl;

    std::cout << "for (const auto& student : students) {" << std::endl;
    for (const auto& student : students) {
        std::cout << "  " << student.name << ": " << student.score << std::endl;
    }
    std::cout << "}" << std::endl;

    std::cout << "\n--- 修改遍历（加分）---" << std::endl << std::endl;

    std::cout << "for (auto& student : students) {" << std::endl;
    std::cout << "    student.score += 5;  // 每人加 5 分" << std::endl;
    std::cout << "}" << std::endl;

    for (auto& student : students) {
        student.score += 5;
    }

    std::cout << "\n加分后:" << std::endl;
    for (const auto& student : students) {
        std::cout << "  " << student.name << ": " << student.score << std::endl;
    }

    std::cout << "\n--- 计算平均分 ---" << std::endl << std::endl;

    int total = 0;
    for (const auto& student : students) {
        total += student.score;
    }
    double avg = static_cast<double>(total) / students.size();

    std::cout << "平均分: " << avg << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 默认使用 const auto&" << std::endl;
    std::cout << "   for (const auto& elem : container)" << std::endl;
    std::cout << "   • 避免拷贝" << std::endl;
    std::cout << "   • 防止意外修改" << std::endl;

    std::cout << "\n2. 需要修改时使用 auto&" << std::endl;
    std::cout << "   for (auto& elem : container)" << std::endl;

    std::cout << "\n3. 小的基本类型可以用值" << std::endl;
    std::cout << "   for (int n : numbers)  // int 拷贝开销小" << std::endl;

    std::cout << "\n4. 避免手写复杂类型" << std::endl;
    std::cout << "   // ❌ for (std::pair<const std::string, int>& p : map)" << std::endl;
    std::cout << "   // ✅ for (auto& p : map)" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 引用遍历不能用于临时对象" << std::endl;
    std::cout << "   // for (auto& x : getVector())  // 危险！" << std::endl;

    std::cout << "\n2. vector<bool> 特殊" << std::endl;
    std::cout << "   // auto& 不能用于 vector<bool>" << std::endl;
    std::cout << "   // 使用 auto 或 auto&&" << std::endl;

    std::cout << "\n3. map 的 key 是 const" << std::endl;
    std::cout << "   // 不能修改 map 的 key" << std::endl;

    std::cout << "\n\n💡 选择指南:" << std::endl;
    std::cout << "  • 只读访问 → const auto&" << std::endl;
    std::cout << "  • 需要修改 → auto&" << std::endl;
    std::cout << "  • 小类型只读 → auto 或 const auto&" << std::endl;

    std::cout << "\nconst auto& 是最通用的选择！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 范围 for 循环 - 引用遍历 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateValueVsReference();
    demonstrateConstReference();
    demonstrateStringTraversal();
    demonstrateAutoWithReference();
    demonstrateMapTraversal();
    demonstratePerformance();
    demonstrateCommonMistakes();
    demonstratePracticalExample();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 值遍历会拷贝每个元素" << std::endl;
    std::cout << "2. 引用遍历可以修改原元素" << std::endl;
    std::cout << "3. const 引用遍历只读且高效" << std::endl;
    std::cout << "4. 大对象必须用 const 引用" << std::endl;
    std::cout << "5. 推荐默认使用 const auto&" << std::endl;
    std::cout << "6. 需要修改时使用 auto&" << std::endl;
    std::cout << "7. 使用 auto 避免类型错误" << std::endl;
    std::cout << "8. map 的 key 不能修改" << std::endl;
    std::cout << "\nconst auto& 是最安全高效的选择！" << std::endl;

    return 0;
}
