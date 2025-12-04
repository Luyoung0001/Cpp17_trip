/**
 * 示例: cpp11_move_3.cpp
 * 主题: 返回值优化与移动语义
 *
 * 知识点:
 * - RVO (Return Value Optimization)
 * - NRVO (Named Return Value Optimization)
 * - 函数返回值的移动语义
 * - 何时使用 std::move 返回
 * - 编译器优化与移动的关系
 *
 * 编译运行:
 * make cpp11_move_3
 */

#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <cstring>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// 演示类
class Widget {
public:
    Widget() {
        data_ = new int[100];
        std::cout << "  [构造] Widget" << std::endl;
    }

    Widget(const Widget& other) {
        data_ = new int[100];
        std::memcpy(data_, other.data_, 100 * sizeof(int));
        std::cout << "  [拷贝构造] Widget" << std::endl;
    }

    Widget(Widget&& other) noexcept {
        data_ = other.data_;
        other.data_ = nullptr;
        std::cout << "  [移动构造] Widget" << std::endl;
    }

    Widget& operator=(const Widget& other) {
        if (this != &other) {
            delete[] data_;
            data_ = new int[100];
            std::memcpy(data_, other.data_, 100 * sizeof(int));
        }
        std::cout << "  [拷贝赋值] Widget" << std::endl;
        return *this;
    }

    Widget& operator=(Widget&& other) noexcept {
        if (this != &other) {
            delete[] data_;
            data_ = other.data_;
            other.data_ = nullptr;
        }
        std::cout << "  [移动赋值] Widget" << std::endl;
        return *this;
    }

    ~Widget() {
        std::cout << "  [析构] Widget" << std::endl;
        delete[] data_;
    }

private:
    int* data_;
};

void demonstrateRVO() {
    printSeparator("RVO - 返回值优化");

    std::cout << "RVO (Return Value Optimization)：" << std::endl;
    std::cout << "  编译器直接在调用者的内存中构造返回对象" << std::endl;
    std::cout << "  避免拷贝和移动" << std::endl;
    std::cout << std::endl;

    std::cout << "--- 示例：返回临时对象 ---" << std::endl << std::endl;

    auto createWidget1 = []() -> Widget {
        std::cout << "    创建临时 Widget" << std::endl;
        return Widget();  // RVO：直接在返回位置构造
    };

    std::cout << "Widget w1 = createWidget();" << std::endl;
    Widget w1 = createWidget1();

    std::cout << "\n结果：" << std::endl;
    std::cout << "  只有构造，没有拷贝或移动！" << std::endl;
    std::cout << "  编译器优化掉了拷贝/移动" << std::endl;

    std::cout << "\n析构：" << std::endl;
}

void demonstrateNRVO() {
    printSeparator("NRVO - 命名返回值优化");

    std::cout << "NRVO (Named Return Value Optimization)：" << std::endl;
    std::cout << "  优化命名局部对象的返回" << std::endl;
    std::cout << "  与 RVO 类似，但针对有名字的对象" << std::endl;
    std::cout << std::endl;

    std::cout << "--- 示例：返回局部变量 ---" << std::endl << std::endl;

    auto createWidget2 = []() -> Widget {
        std::cout << "    创建局部 Widget w" << std::endl;
        Widget w;  // 局部变量
        // ... 对 w 进行操作
        return w;  // NRVO：可能直接在返回位置构造
    };

    std::cout << "Widget w2 = createWidget();" << std::endl;
    Widget w2 = createWidget2();

    std::cout << "\n结果（取决于编译器）：" << std::endl;
    std::cout << "  优化启用：只有构造" << std::endl;
    std::cout << "  优化失败：构造 + 移动" << std::endl;

    std::cout << "\nNRVO 比 RVO 更容易失败：" << std::endl;
    std::cout << "  • 多个返回路径" << std::endl;
    std::cout << "  • 返回函数参数" << std::endl;
    std::cout << "  • 复杂的控制流" << std::endl;

    std::cout << "\n析构：" << std::endl;
}

void demonstrateNRVOFailure() {
    printSeparator("NRVO 失败的情况");

    std::cout << "--- 情况 1: 多个返回路径 ---" << std::endl << std::endl;

    auto createConditional = [](bool flag) -> Widget {
        if (flag) {
            std::cout << "    返回 w1" << std::endl;
            Widget w1;
            return w1;  // NRVO 可能失败
        } else {
            std::cout << "    返回 w2" << std::endl;
            Widget w2;
            return w2;  // NRVO 可能失败
        }
    };

    std::cout << "Widget w = createConditional(true);" << std::endl;
    Widget w3 = createConditional(true);

    std::cout << "\n结果：可能有移动构造" << std::endl;
    std::cout << "  编译器无法确定返回哪个对象" << std::endl;
    std::cout << "  退回到移动语义" << std::endl;

    std::cout << "\n--- 情况 2: 返回不同对象 ---" << std::endl << std::endl;

    auto selectWidget = [](Widget& w1, Widget& w2, bool flag) -> Widget {
        return flag ? w1 : w2;  // 不能 NRVO
    };

    std::cout << "Widget selectWidget(Widget& w1, Widget& w2, bool flag) {" << std::endl;
    std::cout << "    return flag ? w1 : w2;  // 拷贝" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n析构：" << std::endl;
}

void demonstrateMoveInReturn() {
    printSeparator("返回语句中的 std::move");

    std::cout << "❌ 错误做法：返回局部对象时使用 std::move" << std::endl << std::endl;

    std::cout << "Widget createWidget() {" << std::endl;
    std::cout << "    Widget w;" << std::endl;
    std::cout << "    return std::move(w);  // ❌ 错误！阻止了 NRVO" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n问题：" << std::endl;
    std::cout << "  • 阻止编译器的 NRVO 优化" << std::endl;
    std::cout << "  • 强制使用移动而不是优化" << std::endl;
    std::cout << "  • 移动比NRVO 慢" << std::endl;

    std::cout << "\n✅ 正确做法：直接返回" << std::endl << std::endl;

    std::cout << "Widget createWidget() {" << std::endl;
    std::cout << "    Widget w;" << std::endl;
    std::cout << "    return w;  // ✅ 正确！让编译器选择最优方式" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n编译器策略：" << std::endl;
    std::cout << "  1. 尝试 NRVO（最快）" << std::endl;
    std::cout << "  2. NRVO 失败时，自动使用移动" << std::endl;
    std::cout << "  3. 移动不可用时，才拷贝" << std::endl;

    auto createCorrect = []() -> Widget {
        Widget w;
        return w;  // 编译器自动优化
    };

    std::cout << "\n--- 实际演示 ---" << std::endl << std::endl;
    std::cout << "Widget w = createCorrect();" << std::endl;
    Widget w4 = createCorrect();

    std::cout << "\n析构：" << std::endl;
}

void demonstrateWhenToUseMove() {
    printSeparator("何时在返回语句中使用 std::move");

    std::cout << "✅ 需要 std::move 的场景：" << std::endl << std::endl;

    std::cout << "1. 返回成员变量" << std::endl << std::endl;

    std::cout << "class MyClass {" << std::endl;
    std::cout << "    Widget data_;" << std::endl;
    std::cout << "public:" << std::endl;
    std::cout << "    Widget release() {" << std::endl;
    std::cout << "        return std::move(data_);  // ✅ 需要 move" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n说明：成员变量不是局部变量，不会自动移动" << std::endl;

    std::cout << "\n2. 返回参数" << std::endl << std::endl;

    std::cout << "Widget process(Widget w) {" << std::endl;
    std::cout << "    // ... 处理 w" << std::endl;
    std::cout << "    return std::move(w);  // ✅ 需要 move" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n说明：参数不会自动移动，需要显式 move" << std::endl;

    std::cout << "\n3. 返回右值引用参数" << std::endl << std::endl;

    std::cout << "Widget forward(Widget&& w) {" << std::endl;
    std::cout << "    return std::move(w);  // ✅ 需要 move" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n说明：右值引用参数本身是左值，需要 move" << std::endl;
}

void demonstrateContainerReturns() {
    printSeparator("返回容器");

    std::cout << "场景：函数返回容器" << std::endl << std::endl;

    auto createVector = []() -> std::vector<int> {
        std::vector<int> vec;
        for (int i = 0; i < 1000; ++i) {
            vec.push_back(i);
        }
        return vec;  // 自动移动或 NRVO
    };

    std::cout << "vector<int> createVector() {" << std::endl;
    std::cout << "    vector<int> vec;" << std::endl;
    std::cout << "    for (int i = 0; i < 1000; ++i)" << std::endl;
    std::cout << "        vec.push_back(i);" << std::endl;
    std::cout << "    return vec;  // 高效！" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\nvector<int> result = createVector();" << std::endl;
    std::vector<int> result = createVector();

    std::cout << "\n结果：" << std::endl;
    std::cout << "  • NRVO 或移动，非常高效" << std::endl;
    std::cout << "  • 即使是大容器也不慢" << std::endl;
    std::cout << "  result.size() = " << result.size() << std::endl;

    std::cout << "\n⭐ C++11 后，直接返回大对象是安全且高效的！" << std::endl;
}

void demonstrateRVOWithStrings() {
    printSeparator("string 的返回值优化");

    auto createString = []() -> std::string {
        std::string str = "Hello, World!";
        str += " How are you?";
        return str;  // 优化
    };

    std::cout << "string createString() {" << std::endl;
    std::cout << "    string str = \"Hello, World!\";" << std::endl;
    std::cout << "    str += \" How are you?\";" << std::endl;
    std::cout << "    return str;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\nstring result = createString();" << std::endl;
    std::string result = createString();

    std::cout << "result = \"" << result << "\"" << std::endl;

    std::cout << "\n说明：" << std::endl;
    std::cout << "  • std::string 支持移动语义" << std::endl;
    std::cout << "  • 返回大字符串也很高效" << std::endl;
    std::cout << "  • 不需要担心性能" << std::endl;
}

void demonstrateCompilerOptimization() {
    printSeparator("编译器优化策略");

    std::cout << "C++11/14/17 的优化保证：" << std::endl << std::endl;

    std::cout << "优先级从高到低：" << std::endl;
    std::cout << "  1. RVO/NRVO（强制优化，C++17）" << std::endl;
    std::cout << "  2. 移动构造" << std::endl;
    std::cout << "  3. 拷贝构造" << std::endl;

    std::cout << "\n--- 不同标准的保证 ---" << std::endl << std::endl;

    std::cout << "C++11/14：" << std::endl;
    std::cout << "  • 允许但不强制 RVO/NRVO" << std::endl;
    std::cout << "  • 优化失败时自动尝试移动" << std::endl;

    std::cout << "\nC++17：" << std::endl;
    std::cout << "  • 强制某些情况下的 RVO（prvalue）" << std::endl;
    std::cout << "  • 移动更加可靠" << std::endl;

    std::cout << "\n--- 如何查看优化效果 ---" << std::endl << std::endl;

    std::cout << "编译选项：" << std::endl;
    std::cout << "  g++ -std=c++17 -fno-elide-constructors  // 禁用 RVO" << std::endl;
    std::cout << "  g++ -std=c++17                          // 启用 RVO" << std::endl;

    std::cout << "\n对比：" << std::endl;
    std::cout << "  禁用：构造 + 移动" << std::endl;
    std::cout << "  启用：只有构造" << std::endl;
}

void demonstratePracticalAdvice() {
    printSeparator("实践建议");

    std::cout << "✅ 正确做法：" << std::endl << std::endl;

    std::cout << "1. 按值返回局部对象" << std::endl;
    std::cout << "   Widget create() {" << std::endl;
    std::cout << "       Widget w;" << std::endl;
    std::cout << "       return w;  // ✅ 不要用 std::move" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n2. 信任编译器优化" << std::endl;
    std::cout << "   • 编译器比我们聪明" << std::endl;
    std::cout << "   • 会自动选择最优策略" << std::endl;

    std::cout << "\n3. 返回成员/参数时用 std::move" << std::endl;
    std::cout << "   Widget release() {" << std::endl;
    std::cout << "       return std::move(data_);  // ✅" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n4. 放心返回大对象" << std::endl;
    std::cout << "   • vector、string、unique_ptr 等" << std::endl;
    std::cout << "   • 移动语义让这些操作高效" << std::endl;

    std::cout << "\n\n❌ 错误做法：" << std::endl << std::endl;

    std::cout << "1. 对局部变量用 std::move" << std::endl;
    std::cout << "   return std::move(local);  // ❌ 阻止 NRVO" << std::endl;

    std::cout << "\n2. 过度担心性能而用指针" << std::endl;
    std::cout << "   Widget* create() {  // ❌ 不必要" << std::endl;
    std::cout << "       return new Widget();" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n3. 使用输出参数" << std::endl;
    std::cout << "   void create(Widget& out);  // ❌ C++03 风格" << std::endl;
    std::cout << "   Widget create();  // ✅ 现代 C++ 风格" << std::endl;

    std::cout << "\n\n⭐ 记住：" << std::endl;
    std::cout << "  现代 C++ 中，按值返回大对象是推荐做法！" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践总结");

    std::cout << "⭐ 核心原则：" << std::endl << std::endl;

    std::cout << "1. 默认按值返回" << std::endl;
    std::cout << "   T create() { T obj; return obj; }" << std::endl;

    std::cout << "\n2. 不要对返回的局部变量使用 std::move" << std::endl;
    std::cout << "   return obj;  // 不要写 return std::move(obj);" << std::endl;

    std::cout << "\n3. 信任编译器" << std::endl;
    std::cout << "   • 编译器会应用 RVO/NRVO" << std::endl;
    std::cout << "   • 优化失败时自动移动" << std::endl;
    std::cout << "   • 移动失败时才拷贝" << std::endl;

    std::cout << "\n4. 返回成员/参数时需要 std::move" << std::endl;
    std::cout << "   return std::move(member_);  // 需要" << std::endl;
    std::cout << "   return std::move(param);    // 需要" << std::endl;

    std::cout << "\n5. 性能不再是返回大对象的障碍" << std::endl;
    std::cout << "   • vector、string 等可以安全返回" << std::endl;
    std::cout << "   • 代码更简洁、更安全" << std::endl;

    std::cout << "\n\n⭐ 记忆口诀：" << std::endl;
    std::cout << "  局部变量，直接返回" << std::endl;
    std::cout << "  成员参数，需要 move" << std::endl;
    std::cout << "  信任编译器，不要多余优化" << std::endl;
}

int main() {
    std::cout << "=== C++11: 返回值优化与移动语义 ===" << std::endl;

    demonstrateRVO();
    demonstrateNRVO();
    demonstrateNRVOFailure();
    demonstrateMoveInReturn();
    demonstrateWhenToUseMove();
    demonstrateContainerReturns();
    demonstrateRVOWithStrings();
    demonstrateCompilerOptimization();
    demonstratePracticalAdvice();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. RVO/NRVO：编译器优化，避免拷贝和移动" << std::endl;
    std::cout << "2. 不要对返回的局部变量使用 std::move" << std::endl;
    std::cout << "3. 返回成员变量或参数时需要 std::move" << std::endl;
    std::cout << "4. 编译器策略：NRVO > 移动 > 拷贝" << std::endl;
    std::cout << "5. C++11 后可以安全高效地返回大对象" << std::endl;
    std::cout << "6. 信任编译器，让它选择最优策略" << std::endl;
    std::cout << "7. 按值返回是现代 C++ 的推荐做法" << std::endl;

    return 0;
}
