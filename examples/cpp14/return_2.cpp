/**
 * 示例: cpp14_return_2.cpp
 * 主题: 返回类型推导 - decltype(auto)
 *
 * 知识点:
 * - decltype(auto) 语法
 * - 保持引用和 cv 限定符
 * - 与 auto 的区别
 * - 返回引用的正确方式
 * - 避免悬空引用
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_return_2
 */

#include <iostream>
#include <string>
#include <vector>
#include <map>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("decltype(auto) 基础");

    std::cout << "decltype(auto):" << std::endl;
    std::cout << "• 精确保持表达式类型" << std::endl;
    std::cout << "• 保留引用" << std::endl;
    std::cout << "• 保留 const/volatile" << std::endl;
    std::cout << "• C++14 引入" << std::endl;

    std::cout << "\n--- auto vs decltype(auto) ---" << std::endl << std::endl;

    std::cout << "auto: 按值推导，去除引用和顶层 const" << std::endl;
    std::cout << "decltype(auto): 完全按表达式类型推导" << std::endl;

    std::cout << "\n示例:" << std::endl;
    std::cout << "int& func();" << std::endl;
    std::cout << "auto x = func();          // int (去除引用)" << std::endl;
    std::cout << "decltype(auto) y = func(); // int& (保持引用)" << std::endl;
}

// ============ 基本用法 ============

int value = 42;

int& getRef() {
    return value;
}

const int& getConstRef() {
    return value;
}

int getValue() {
    return value;
}

void demonstrateBasicUsage() {
    printSeparator("基本用法");

    std::cout << "--- auto 推导 ---" << std::endl << std::endl;

    auto a1 = getRef();         // int
    auto a2 = getConstRef();    // int
    auto a3 = getValue();       // int

    std::cout << "auto a1 = getRef();      // int (去除引用)" << std::endl;
    std::cout << "auto a2 = getConstRef(); // int (去除 const 和引用)" << std::endl;
    std::cout << "auto a3 = getValue();    // int" << std::endl;

    a1 = 100;
    std::cout << "\na1 = 100;" << std::endl;
    std::cout << "value = " << value << " (未改变，a1 是副本)" << std::endl;

    std::cout << "\n--- decltype(auto) 推导 ---" << std::endl << std::endl;

    decltype(auto) d1 = getRef();       // int&
    decltype(auto) d2 = getConstRef();  // const int&
    decltype(auto) d3 = getValue();     // int

    std::cout << "decltype(auto) d1 = getRef();      // int&" << std::endl;
    std::cout << "decltype(auto) d2 = getConstRef(); // const int&" << std::endl;
    std::cout << "decltype(auto) d3 = getValue();    // int" << std::endl;

    d1 = 200;
    std::cout << "\nd1 = 200;" << std::endl;
    std::cout << "value = " << value << " (已改变，d1 是引用)" << std::endl;

    std::cout << "\ndecltype(auto) 保持精确类型" << std::endl;
}

// ============ 函数返回类型 ============

template<typename Container, typename Index>
auto accessAuto(Container& c, Index i) {
    return c[i];  // 返回副本
}

template<typename Container, typename Index>
decltype(auto) accessDecltype(Container& c, Index i) {
    return c[i];  // 返回引用（如果 c[i] 是引用）
}

void demonstrateFunctionReturn() {
    printSeparator("函数返回类型");

    std::cout << "--- 容器访问 ---" << std::endl << std::endl;

    std::vector<int> vec = {1, 2, 3, 4, 5};

    std::cout << "vector<int> vec = {1, 2, 3, 4, 5};" << std::endl << std::endl;

    std::cout << "使用 auto:" << std::endl;
    auto& elem1 = vec[0];
    std::cout << "auto& elem1 = vec[0];  // 必须显式 &" << std::endl;

    std::cout << "\n使用 decltype(auto):" << std::endl;
    std::cout << "decltype(auto) elem2 = vec[0];  // 自动是引用" << std::endl;

    std::cout << "\n--- 模板函数 ---" << std::endl << std::endl;

    std::cout << "template<typename Container, typename Index>" << std::endl;
    std::cout << "auto accessAuto(Container& c, Index i) {" << std::endl;
    std::cout << "    return c[i];  // 返回副本" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    auto copy = accessAuto(vec, 0);
    copy = 999;
    std::cout << "auto copy = accessAuto(vec, 0);" << std::endl;
    std::cout << "copy = 999;" << std::endl;
    std::cout << "vec[0] = " << vec[0] << " (未改变)" << std::endl;

    std::cout << "\ntemplate<typename Container, typename Index>" << std::endl;
    std::cout << "decltype(auto) accessDecltype(Container& c, Index i) {" << std::endl;
    std::cout << "    return c[i];  // 返回引用" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    decltype(auto) ref = accessDecltype(vec, 0);
    ref = 100;
    std::cout << "decltype(auto) ref = accessDecltype(vec, 0);" << std::endl;
    std::cout << "ref = 100;" << std::endl;
    std::cout << "vec[0] = " << vec[0] << " (已改变)" << std::endl;

    std::cout << "\ndecltype(auto) 适合完美转发返回值" << std::endl;
}

// ============ 保持 cv 限定符 ============

const int const_value = 100;

const int& getConstValue() {
    return const_value;
}

void demonstrateCVQualifiers() {
    printSeparator("保持 cv 限定符");

    std::cout << "--- auto 去除 const ---" << std::endl << std::endl;

    auto a = getConstValue();  // int
    std::cout << "auto a = getConstValue();  // int (去除 const)" << std::endl;

    a = 200;  // OK
    std::cout << "a = 200;  // OK" << std::endl;

    std::cout << "\n--- decltype(auto) 保持 const ---" << std::endl << std::endl;

    decltype(auto) d = getConstValue();  // const int&
    std::cout << "decltype(auto) d = getConstValue();  // const int&" << std::endl;

    // d = 200;  // 编译错误
    std::cout << "// d = 200;  // 编译错误：const" << std::endl;

    std::cout << "\n--- 顶层 const ---" << std::endl << std::endl;

    const int top_const = 42;

    auto a2 = top_const;           // int
    decltype(auto) d2 = top_const; // const int

    std::cout << "const int top_const = 42;" << std::endl;
    std::cout << "auto a2 = top_const;           // int" << std::endl;
    std::cout << "decltype(auto) d2 = top_const; // const int" << std::endl;

    a2 = 100;  // OK
    // d2 = 100;  // 错误

    std::cout << "\ndecltype(auto) 保持所有限定符" << std::endl;
}

// ============ 返回表达式 ============

int x = 10, y = 20;

decltype(auto) getMax() {
    return x > y ? x : y;  // 返回 int&
}

decltype(auto) compute() {
    return x + y;  // 返回 int (prvalue)
}

void demonstrateExpressionReturn() {
    printSeparator("返回表达式");

    std::cout << "--- 条件表达式 ---" << std::endl << std::endl;

    std::cout << "int x = 10, y = 20;" << std::endl;
    std::cout << std::endl;
    std::cout << "decltype(auto) getMax() {" << std::endl;
    std::cout << "    return x > y ? x : y;  // 返回引用" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    decltype(auto) max_ref = getMax();
    std::cout << "getMax() = " << max_ref << std::endl;

    max_ref = 999;
    std::cout << "max_ref = 999;" << std::endl;
    std::cout << "y = " << y << " (已改变)" << std::endl;

    std::cout << "\n--- 算术表达式 ---" << std::endl << std::endl;

    x = 10; y = 20;
    std::cout << "decltype(auto) compute() {" << std::endl;
    std::cout << "    return x + y;  // 返回 int (右值)" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    decltype(auto) sum = compute();
    std::cout << "compute() = " << sum << std::endl;

    std::cout << "\ndecltype(auto) 保持表达式的值类别" << std::endl;
}

// ============ 避免悬空引用 ============

decltype(auto) dangerousReturn() {
    int local = 42;
    return local;  // 返回 int，安全
}

decltype(auto) veryDangerous() {
    int local = 42;
    return (local);  // 返回 int&，危险！
}

void demonstrateDanglingReference() {
    printSeparator("避免悬空引用");

    std::cout << "--- 安全：返回值 ---" << std::endl << std::endl;

    std::cout << "decltype(auto) dangerousReturn() {" << std::endl;
    std::cout << "    int local = 42;" << std::endl;
    std::cout << "    return local;  // 返回 int" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    auto result1 = dangerousReturn();
    std::cout << "result = " << result1 << "  // 安全" << std::endl;

    std::cout << "\n--- 危险：返回局部变量引用 ---" << std::endl << std::endl;

    std::cout << "decltype(auto) veryDangerous() {" << std::endl;
    std::cout << "    int local = 42;" << std::endl;
    std::cout << "    return (local);  // 返回 int& !!!悬空" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    std::cout << "⚠️  (local) 带括号使其成为左值表达式" << std::endl;
    std::cout << "⚠️  decltype((local)) 是 int&" << std::endl;
    std::cout << "⚠️  返回后成为悬空引用" << std::endl;

    std::cout << "\n--- 安全规则 ---" << std::endl << std::endl;

    std::cout << "1. return local;     // 安全，返回值" << std::endl;
    std::cout << "2. return (local);   // 危险，返回引用" << std::endl;
    std::cout << "3. return std::move(local);  // 安全，返回右值" << std::endl;

    std::cout << "\n小心括号！" << std::endl;
}

// ============ Lambda 中使用 ============

void demonstrateLambda() {
    printSeparator("Lambda 中使用");

    std::cout << "--- Lambda 返回类型 ---" << std::endl << std::endl;

    int value = 42;

    auto lambda_auto = [&value]() -> auto {
        return value;  // 返回 int
    };

    auto lambda_decltype = [&value]() -> decltype(auto) {
        return value;  // 返回 int&
    };

    std::cout << "auto lambda_auto = [&value]() -> auto {" << std::endl;
    std::cout << "    return value;  // 返回 int" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    auto copy = lambda_auto();
    copy = 100;
    std::cout << "auto copy = lambda_auto();" << std::endl;
    std::cout << "copy = 100;" << std::endl;
    std::cout << "value = " << value << " (未改变)" << std::endl;

    std::cout << "\nauto lambda_decltype = [&value]() -> decltype(auto) {" << std::endl;
    std::cout << "    return value;  // 返回 int&" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    decltype(auto) ref = lambda_decltype();
    ref = 200;
    std::cout << "decltype(auto) ref = lambda_decltype();" << std::endl;
    std::cout << "ref = 200;" << std::endl;
    std::cout << "value = " << value << " (已改变)" << std::endl;

    std::cout << "\nLambda 也支持 decltype(auto)" << std::endl;
}

// ============ 实际应用 ============

template<typename Container>
class Wrapper {
public:
    Wrapper(Container& c) : container_(c) {}

    decltype(auto) operator[](std::size_t i) {
        return container_[i];  // 完美转发返回类型
    }

    decltype(auto) front() {
        return container_.front();
    }

    decltype(auto) back() {
        return container_.back();
    }

private:
    Container& container_;
};

void demonstratePractical() {
    printSeparator("实际应用");

    std::cout << "--- 容器包装器 ---" << std::endl << std::endl;

    std::vector<int> vec = {1, 2, 3, 4, 5};
    Wrapper<std::vector<int>> wrapper(vec);

    std::cout << "template<typename Container>" << std::endl;
    std::cout << "class Wrapper {" << std::endl;
    std::cout << "    decltype(auto) operator[](size_t i) {" << std::endl;
    std::cout << "        return container_[i];" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl << std::endl;

    std::cout << "原始 vec[0] = " << vec[0] << std::endl;

    wrapper[0] = 999;
    std::cout << "wrapper[0] = 999;" << std::endl;
    std::cout << "vec[0] = " << vec[0] << " (已改变)" << std::endl;

    std::cout << "\n--- Map 访问 ---" << std::endl << std::endl;

    std::map<std::string, int> scores = {
        {"Alice", 95},
        {"Bob", 87}
    };

    auto get_score = [&scores](const std::string& name) -> decltype(auto) {
        return scores[name];
    };

    std::cout << "scores[\"Alice\"] = " << scores["Alice"] << std::endl;

    get_score("Alice") = 100;
    std::cout << "get_score(\"Alice\") = 100;" << std::endl;
    std::cout << "scores[\"Alice\"] = " << scores["Alice"] << std::endl;

    std::cout << "\ndecltype(auto) 保持容器语义" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 转发容器元素引用" << std::endl;
    std::cout << "   decltype(auto) operator[](size_t)" << std::endl;

    std::cout << "\n2. 模板函数完美转发" << std::endl;
    std::cout << "   保持原始类型" << std::endl;

    std::cout << "\n3. 需要引用时用 decltype(auto)" << std::endl;
    std::cout << "   而非显式 auto&" << std::endl;

    std::cout << "\n4. Lambda 返回引用" << std::endl;
    std::cout << "   -> decltype(auto)" << std::endl;

    std::cout << "\n5. 保持 cv 限定符" << std::endl;
    std::cout << "   不丢失 const" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 小心返回局部变量引用" << std::endl;
    std::cout << "   return (local) 是引用" << std::endl;

    std::cout << "\n2. 理解表达式值类别" << std::endl;
    std::cout << "   左值 vs 右值" << std::endl;

    std::cout << "\n3. 括号改变语义" << std::endl;
    std::cout << "   (expr) 可能是引用" << std::endl;

    std::cout << "\n4. 不是总需要 decltype(auto)" << std::endl;
    std::cout << "   按值返回时用 auto" << std::endl;

    std::cout << "\n5. 可能降低可读性" << std::endl;
    std::cout << "   不明确返回类型" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 容器包装器" << std::endl;
    std::cout << "  • 完美转发返回值" << std::endl;
    std::cout << "  • 保持引用语义" << std::endl;
    std::cout << "  • 模板泛型代码" << std::endl;

    std::cout << "\n\n💡 避免使用:" << std::endl;
    std::cout << "  • 简单按值返回" << std::endl;
    std::cout << "  • 可读性重要时" << std::endl;
    std::cout << "  • 返回局部变量" << std::endl;

    std::cout << "\ndecltype(auto)：精确类型推导！" << std::endl;
}

int main() {
    std::cout << "=== C++14: decltype(auto) ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateBasicUsage();
    demonstrateFunctionReturn();
    demonstrateCVQualifiers();
    demonstrateExpressionReturn();
    demonstrateDanglingReference();
    demonstrateLambda();
    demonstratePractical();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. decltype(auto) 精确推导" << std::endl;
    std::cout << "2. 保持引用和 cv 限定符" << std::endl;
    std::cout << "3. 与 auto 不同" << std::endl;
    std::cout << "4. 用于函数返回类型" << std::endl;
    std::cout << "5. 小心悬空引用" << std::endl;
    std::cout << "6. 括号改变语义" << std::endl;
    std::cout << "7. 适合完美转发" << std::endl;
    std::cout << "8. 保持容器语义" << std::endl;
    std::cout << "\ndecltype(auto)：类型推导的精确工具！" << std::endl;

    return 0;
}
