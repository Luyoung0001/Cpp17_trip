/**
 * 示例: cpp11_lambda_2.cpp
 * 主题: Lambda 捕获列表详解
 *
 * 知识点:
 * - 值捕获详解
 * - 引用捕获详解
 * - 混合捕获
 * - this 指针捕获
 * - 初始化捕获（C++14预告）
 * - 捕获的生命周期问题
 * - 捕获最佳实践
 *
 * 编译运行:
 * make cpp11_lambda_2
 */

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <memory>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateCaptureBasics() {
    printSeparator("捕获列表基础");

    std::cout << "捕获列表语法：[capture-list]" << std::endl << std::endl;

    std::cout << "--- 捕获方式 ---" << std::endl << std::endl;

    std::cout << "[]        : 不捕获任何变量" << std::endl;
    std::cout << "[=]       : 值捕获所有外部变量" << std::endl;
    std::cout << "[&]       : 引用捕获所有外部变量" << std::endl;
    std::cout << "[x]       : 值捕获 x" << std::endl;
    std::cout << "[&x]      : 引用捕获 x" << std::endl;
    std::cout << "[=, &x]   : 默认值捕获，x 引用捕获" << std::endl;
    std::cout << "[&, x]    : 默认引用捕获，x 值捕获" << std::endl;
    std::cout << "[this]    : 捕获 this 指针" << std::endl;

    std::cout << "\n--- 基本示例 ---" << std::endl << std::endl;

    int a = 10;
    int b = 20;

    auto noCapture = []() {
        std::cout << "  不捕获任何变量" << std::endl;
    };
    noCapture();

    auto captureByValue = [a, b]() {
        std::cout << "  值捕获: a = " << a << ", b = " << b << std::endl;
    };
    captureByValue();

    auto captureByRef = [&a, &b]() {
        a = 100;
        b = 200;
        std::cout << "  引用捕获并修改: a = " << a << ", b = " << b << std::endl;
    };
    captureByRef();
    std::cout << "  外部: a = " << a << ", b = " << b << std::endl;
}

void demonstrateValueCapture() {
    printSeparator("值捕获详解");

    std::cout << "值捕获特点：" << std::endl;
    std::cout << "  • 创建变量的副本" << std::endl;
    std::cout << "  • 捕获时刻的值" << std::endl;
    std::cout << "  • 默认为 const" << std::endl;
    std::cout << "  • 外部修改不影响 Lambda" << std::endl;

    std::cout << "\n--- 示例 1: 捕获时刻 ---" << std::endl << std::endl;

    int x = 10;
    auto capture = [x]() {
        std::cout << "  Lambda 内 x = " << x << std::endl;
    };

    x = 100;  // 修改外部变量
    std::cout << "修改后外部 x = " << x << std::endl;
    std::cout << "调用 Lambda:" << std::endl;
    capture();  // 仍然输出 10

    std::cout << "\n--- 示例 2: const 性质 ---" << std::endl << std::endl;

    int y = 20;
    auto tryModify = [y]() {
        // y = 30;  // 错误！值捕获是 const
        std::cout << "  值捕获是 const，不能修改" << std::endl;
        std::cout << "  y = " << y << std::endl;
    };
    tryModify();

    std::cout << "\n--- 示例 3: 使用 [=] 捕获全部 ---" << std::endl << std::endl;

    int a = 1, b = 2, c = 3;
    auto captureAll = [=]() {
        std::cout << "  a = " << a << ", b = " << b << ", c = " << c << std::endl;
    };

    std::cout << "[=] 捕获所有变量:" << std::endl;
    captureAll();

    std::cout << "\n⚠️  注意：[=] 按需捕获，只捕获实际使用的变量" << std::endl;
}

void demonstrateReferenceCapture() {
    printSeparator("引用捕获详解");

    std::cout << "引用捕获特点：" << std::endl;
    std::cout << "  • 不创建副本" << std::endl;
    std::cout << "  • 可以修改原变量" << std::endl;
    std::cout << "  • 外部修改会影响 Lambda" << std::endl;
    std::cout << "  • 注意生命周期问题" << std::endl;

    std::cout << "\n--- 示例 1: 修改外部变量 ---" << std::endl << std::endl;

    int count = 0;
    auto increment = [&count]() {
        count++;
        std::cout << "  Lambda 内 count = " << count << std::endl;
    };

    increment();
    increment();
    increment();
    std::cout << "外部 count = " << count << std::endl;

    std::cout << "\n--- 示例 2: 外部修改影响 Lambda ---" << std::endl << std::endl;

    int value = 10;
    auto showValue = [&value]() {
        std::cout << "  Lambda 看到 value = " << value << std::endl;
    };

    showValue();
    value = 20;
    std::cout << "修改 value = 20" << std::endl;
    showValue();  // 看到修改后的值

    std::cout << "\n--- 示例 3: 使用 [&] 捕获全部 ---" << std::endl << std::endl;

    int x = 1, y = 2;
    auto modifyAll = [&]() {
        x *= 10;
        y *= 10;
    };

    std::cout << "修改前: x = " << x << ", y = " << y << std::endl;
    modifyAll();
    std::cout << "修改后: x = " << x << ", y = " << y << std::endl;
}

void demonstrateMixedCapture() {
    printSeparator("混合捕获");

    std::cout << "混合捕获语法：" << std::endl;
    std::cout << "  [=, &x]  : 默认值捕获，x 引用捕获" << std::endl;
    std::cout << "  [&, x]   : 默认引用捕获，x 值捕获" << std::endl;
    std::cout << "  [a, &b]  : a 值捕获，b 引用捕获" << std::endl;

    std::cout << "\n--- 示例 1: 默认值，特定引用 ---" << std::endl << std::endl;

    int a = 1, b = 2, c = 3;

    auto mixed1 = [=, &c]() {
        // a 和 b 是值捕获（不可修改）
        // c 是引用捕获（可以修改）
        c = 30;
        std::cout << "  a = " << a << ", b = " << b << ", c = " << c << std::endl;
    };

    mixed1();
    std::cout << "外部 c = " << c << std::endl;

    std::cout << "\n--- 示例 2: 默认引用，特定值 ---" << std::endl << std::endl;

    int x = 10, y = 20;

    auto mixed2 = [&, y]() {
        // x 是引用捕获（可以修改）
        // y 是值捕获（不可修改）
        x = 100;
        std::cout << "  x = " << x << ", y = " << y << std::endl;
    };

    mixed2();
    std::cout << "外部 x = " << x << std::endl;

    std::cout << "\n--- 示例 3: 显式指定每个变量 ---" << std::endl << std::endl;

    int m = 1, n = 2, p = 3;

    auto explicit_ = [m, &n, p]() {
        // m: 值, n: 引用, p: 值
        n = 200;
        std::cout << "  m = " << m << ", n = " << n << ", p = " << p << std::endl;
    };

    explicit_();
    std::cout << "外部 n = " << n << std::endl;

    std::cout << "\n⭐ 推荐：显式指定每个捕获，避免意外" << std::endl;
}

void demonstrateMutableLambda() {
    printSeparator("mutable Lambda");

    std::cout << "mutable 关键字：允许修改值捕获的变量" << std::endl << std::endl;

    std::cout << "--- 没有 mutable ---" << std::endl << std::endl;

    int count = 0;
    auto noMutable = [count]() {
        // count++;  // 错误！值捕获是 const
        std::cout << "  不能修改 count" << std::endl;
    };
    noMutable();

    std::cout << "\n--- 有 mutable ---" << std::endl << std::endl;

    auto withMutable = [count]() mutable {
        count++;  // OK！mutable 允许修改
        std::cout << "  Lambda 内 count = " << count << std::endl;
    };

    withMutable();  // count = 1
    withMutable();  // count = 2
    withMutable();  // count = 3
    std::cout << "外部 count = " << count << " (没变，因为是值捕获)" << std::endl;

    std::cout << "\n--- 实用示例：计数器 ---" << std::endl << std::endl;

    auto counter = [n = 0]() mutable {
        return ++n;
    };

    std::cout << "counter() = " << counter() << std::endl;
    std::cout << "counter() = " << counter() << std::endl;
    std::cout << "counter() = " << counter() << std::endl;

    std::cout << "\n⭐ mutable 让 Lambda 有状态" << std::endl;
}

class MyClass {
public:
    void demonstrateThisCapture() {
        std::cout << "--- this 指针捕获 ---" << std::endl << std::endl;

        value_ = 100;

        // 捕获 this
        auto captureThis = [this]() {
            std::cout << "  value_ = " << value_ << std::endl;
            value_ = 200;
        };

        captureThis();
        std::cout << "修改后 value_ = " << value_ << std::endl;

        // [=] 默认捕获 this
        auto captureAll = [=]() {
            std::cout << "  [=] 也捕获 this: " << value_ << std::endl;
        };
        captureAll();

        // C++17: [*this] 值捕获对象
        // auto captureObject = [*this]() { ... };
    }

private:
    int value_ = 0;
};

void demonstrateThisCapture() {
    printSeparator("this 指针捕获");

    std::cout << "在成员函数中捕获 this：" << std::endl << std::endl;

    std::cout << "class MyClass {" << std::endl;
    std::cout << "    int value_;" << std::endl;
    std::cout << "    void method() {" << std::endl;
    std::cout << "        auto lambda = [this]() {" << std::endl;
    std::cout << "            value_ = 10;  // 访问成员" << std::endl;
    std::cout << "        };" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n实际演示：" << std::endl << std::endl;

    MyClass obj;
    obj.demonstrateThisCapture();

    std::cout << "\n⚠️  注意：捕获 this 是指针，注意对象生命周期" << std::endl;
}

void demonstrateLifetimeIssues() {
    printSeparator("捕获生命周期问题");

    std::cout << "⚠️  常见陷阱：捕获的变量已销毁" << std::endl << std::endl;

    std::cout << "--- 危险示例 ---" << std::endl << std::endl;

    std::cout << "std::function<int()> createBadLambda() {" << std::endl;
    std::cout << "    int local = 42;" << std::endl;
    std::cout << "    return [&local]() {" << std::endl;
    std::cout << "        return local;  // ❌ local 已销毁！" << std::endl;
    std::cout << "    };" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n问题：" << std::endl;
    std::cout << "  • 函数返回后 local 被销毁" << std::endl;
    std::cout << "  • Lambda 持有悬空引用" << std::endl;
    std::cout << "  • 调用时未定义行为" << std::endl;

    std::cout << "\n--- 正确示例 ---" << std::endl << std::endl;

    std::cout << "std::function<int()> createGoodLambda() {" << std::endl;
    std::cout << "    int local = 42;" << std::endl;
    std::cout << "    return [local]() {" << std::endl;
    std::cout << "        return local;  // ✅ 值捕获，安全" << std::endl;
    std::cout << "    };" << std::endl;
    std::cout << "}" << std::endl;

    // 实际演示
    auto goodLambda = []() {
        int local = 42;
        return [local]() { return local; };
    }();

    std::cout << "\n调用安全的 Lambda: " << goodLambda() << std::endl;

    std::cout << "\n--- 规则 ---" << std::endl << std::endl;

    std::cout << "1. Lambda 存活时间长于捕获变量 → 用值捕获" << std::endl;
    std::cout << "2. Lambda 立即执行 → 可以用引用捕获" << std::endl;
    std::cout << "3. Lambda 存储到 std::function → 小心引用捕获" << std::endl;
    std::cout << "4. 返回 Lambda → 必须用值捕获" << std::endl;
}

void demonstrateCaptureExpressions() {
    printSeparator("捕获表达式 (C++14)");

    std::cout << "C++14 初始化捕获（预告）：" << std::endl << std::endl;

    std::cout << "// 移动捕获" << std::endl;
    std::cout << "auto ptr = make_unique<int>(42);" << std::endl;
    std::cout << "auto lambda = [p = std::move(ptr)]() {" << std::endl;
    std::cout << "    return *p;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n// 重命名捕获" << std::endl;
    std::cout << "int x = 10;" << std::endl;
    std::cout << "auto lambda = [value = x]() {" << std::endl;
    std::cout << "    return value;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n// 表达式捕获" << std::endl;
    std::cout << "auto lambda = [sum = a + b]() {" << std::endl;
    std::cout << "    return sum;" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n⭐ C++14 的初始化捕获大大增强了灵活性" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("捕获最佳实践");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 显式捕获每个变量" << std::endl;
    std::cout << "   auto f = [x, &y]() { ... };  // 明确" << std::endl;
    std::cout << "   auto f = [=]() { ... };      // 不推荐" << std::endl;

    std::cout << "\n2. 返回 Lambda 用值捕获" << std::endl;
    std::cout << "   return [value]() { return value; };  // 安全" << std::endl;

    std::cout << "\n3. 立即执行的算法用引用捕获" << std::endl;
    std::cout << "   sort(v.begin(), v.end(), [&](...) { ... });  // OK" << std::endl;

    std::cout << "\n4. 小心 this 捕获" << std::endl;
    std::cout << "   • 确保对象存活" << std::endl;
    std::cout << "   • 考虑 [*this] (C++17)" << std::endl;

    std::cout << "\n5. 避免 [=] 捕获大对象" << std::endl;
    std::cout << "   • 显式指定需要的变量" << std::endl;
    std::cout << "   • 用引用捕获大对象" << std::endl;

    std::cout << "\n6. mutable 用于有状态的 Lambda" << std::endl;
    std::cout << "   auto counter = [n=0]() mutable { return ++n; };" << std::endl;

    std::cout << "\n\n⚠️  常见错误：" << std::endl << std::endl;

    std::cout << "1. 引用捕获局部变量然后返回 Lambda" << std::endl;
    std::cout << "2. 忘记 this 的生命周期" << std::endl;
    std::cout << "3. [=] 隐式捕获太多变量" << std::endl;
    std::cout << "4. 混淆值捕获和引用捕获的行为" << std::endl;

    std::cout << "\n\n⭐ 记住：" << std::endl;
    std::cout << "  • 值捕获：创建副本，默认 const" << std::endl;
    std::cout << "  • 引用捕获：不拷贝，可修改，注意生命周期" << std::endl;
    std::cout << "  • mutable：允许修改值捕获的变量" << std::endl;
    std::cout << "  • 显式捕获比默认捕获更安全" << std::endl;
}

int main() {
    std::cout << "=== C++11: Lambda 捕获列表详解 ===" << std::endl;

    demonstrateCaptureBasics();
    demonstrateValueCapture();
    demonstrateReferenceCapture();
    demonstrateMixedCapture();
    demonstrateMutableLambda();
    demonstrateThisCapture();
    demonstrateLifetimeIssues();
    demonstrateCaptureExpressions();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. [=] 值捕获全部，[&] 引用捕获全部" << std::endl;
    std::cout << "2. 值捕获创建副本，默认 const" << std::endl;
    std::cout << "3. 引用捕获不拷贝，可以修改外部变量" << std::endl;
    std::cout << "4. mutable 允许修改值捕获的变量" << std::endl;
    std::cout << "5. [this] 捕获成员函数的 this 指针" << std::endl;
    std::cout << "6. 返回 Lambda 必须用值捕获" << std::endl;
    std::cout << "7. 显式捕获比默认捕获更清晰安全" << std::endl;
    std::cout << "8. C++14 初始化捕获提供更多灵活性" << std::endl;

    return 0;
}
