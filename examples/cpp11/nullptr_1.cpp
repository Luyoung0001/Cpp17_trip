/**
 * 示例: cpp11_nullptr_1.cpp
 * 主题: nullptr 基础
 *
 * 知识点:
 * - C++03 空指针的问题
 * - nullptr 的引入
 * - nullptr 的基本用法
 * - nullptr 与各种指针类型
 * - 实际应用场景
 *
 * 编译运行:
 * make cpp11_nullptr_1
 */

#include <iostream>
#include <string>
#include <memory>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateOldProblems() {
    printSeparator("C++03 的空指针问题");

    std::cout << "C++03 使用 NULL 或 0 表示空指针：" << std::endl << std::endl;

    std::cout << "--- 问题 1: NULL 的本质 ---" << std::endl << std::endl;

    std::cout << "NULL 通常定义为：" << std::endl;
    std::cout << "  #define NULL 0        // 或" << std::endl;
    std::cout << "  #define NULL ((void*)0)" << std::endl;
    std::cout << std::endl;
    std::cout << "问题：NULL 是整数 0，不是真正的指针类型！" << std::endl;

    std::cout << "\n--- 问题 2: 重载歧义 ---" << std::endl << std::endl;

    auto func1 = [](int x) {
        std::cout << "  调用 func(int): " << x << std::endl;
    };

    auto func2 = [](int* p) {
        std::cout << "  调用 func(int*): "
                  << (p ? "非空" : "nullptr") << std::endl;
    };

    std::cout << "void func(int x);" << std::endl;
    std::cout << "void func(int* p);" << std::endl;
    std::cout << std::endl;

    // func(NULL);  // C++03: 可能调用 func(int)！
    std::cout << "func(NULL);  // 歧义！可能调用 func(int)" << std::endl;
    std::cout << "  期望调用 func(int*)，实际可能调用 func(int)" << std::endl;

    func1(0);    // 明确调用 int 版本
    int* p = nullptr;
    func2(p);    // 明确调用 int* 版本

    std::cout << "\n--- 问题 3: 类型不明确 ---" << std::endl << std::endl;

    std::cout << "int* p1 = NULL;  // NULL 是整数，需要隐式转换" << std::endl;
    std::cout << "int* p2 = 0;     // 0 是整数，需要隐式转换" << std::endl;
    std::cout << std::endl;
    std::cout << "问题：" << std::endl;
    std::cout << "  • 依赖隐式转换" << std::endl;
    std::cout << "  • 类型不安全" << std::endl;
    std::cout << "  • 在模板中可能出错" << std::endl;
}

void demonstrateNullptrBasics() {
    printSeparator("nullptr 基础用法");

    std::cout << "C++11 引入 nullptr 关键字：" << std::endl;
    std::cout << "  • 类型：std::nullptr_t" << std::endl;
    std::cout << "  • 可以隐式转换为任何指针类型" << std::endl;
    std::cout << "  • 不能转换为整数（更安全）" << std::endl;
    std::cout << std::endl;

    std::cout << "--- 基本使用 ---" << std::endl << std::endl;

    // 初始化各种指针
    int* p1 = nullptr;
    double* p2 = nullptr;
    char* p3 = nullptr;
    void* p4 = nullptr;

    std::cout << "int* p1 = nullptr;" << std::endl;
    std::cout << "double* p2 = nullptr;" << std::endl;
    std::cout << "char* p3 = nullptr;" << std::endl;
    std::cout << "void* p4 = nullptr;" << std::endl;
    std::cout << std::endl;

    std::cout << "p1 == nullptr: " << std::boolalpha << (p1 == nullptr) << std::endl;
    std::cout << "p2 == nullptr: " << (p2 == nullptr) << std::endl;

    // 成员指针
    struct MyClass { int value; };
    int MyClass::*mp = nullptr;

    std::cout << "\n--- 成员指针 ---" << std::endl;
    std::cout << "int MyClass::*mp = nullptr;" << std::endl;
    std::cout << "mp == nullptr: " << (mp == nullptr) << std::endl;

    // 函数指针
    void (*fp)(int) = nullptr;

    std::cout << "\n--- 函数指针 ---" << std::endl;
    std::cout << "void (*fp)(int) = nullptr;" << std::endl;
    std::cout << "fp == nullptr: " << (fp == nullptr) << std::endl;
}

void demonstrateNullptrWithPointers() {
    printSeparator("nullptr 与各种指针类型");

    std::cout << "--- 1. 原始指针 ---" << std::endl << std::endl;

    int value = 42;
    int* p1 = &value;
    int* p2 = nullptr;

    std::cout << "int value = 42;" << std::endl;
    std::cout << "int* p1 = &value;" << std::endl;
    std::cout << "int* p2 = nullptr;" << std::endl;
    std::cout << std::endl;

    std::cout << "p1 == nullptr: " << std::boolalpha << (p1 == nullptr) << std::endl;
    std::cout << "p2 == nullptr: " << (p2 == nullptr) << std::endl;

    if (p1) {
        std::cout << "*p1 = " << *p1 << std::endl;
    }

    if (!p2) {
        std::cout << "p2 是空指针" << std::endl;
    }

    std::cout << "\n--- 2. 智能指针 ---" << std::endl << std::endl;

    std::unique_ptr<int> up1 = nullptr;
    std::shared_ptr<int> sp1 = nullptr;

    std::cout << "std::unique_ptr<int> up1 = nullptr;" << std::endl;
    std::cout << "std::shared_ptr<int> sp1 = nullptr;" << std::endl;
    std::cout << std::endl;

    std::cout << "up1 == nullptr: " << (up1 == nullptr) << std::endl;
    std::cout << "sp1 == nullptr: " << (sp1 == nullptr) << std::endl;

    // 赋值
    auto up2 = std::make_unique<int>(100);
    std::cout << "\nauto up2 = make_unique<int>(100);" << std::endl;
    std::cout << "up2 == nullptr: " << (up2 == nullptr) << std::endl;
    std::cout << "*up2 = " << *up2 << std::endl;

    // 重置为空
    up2 = nullptr;
    std::cout << "\nup2 = nullptr;" << std::endl;
    std::cout << "up2 == nullptr: " << (up2 == nullptr) << std::endl;

    std::cout << "\n--- 3. 指针比较 ---" << std::endl << std::endl;

    int* p3 = nullptr;
    int* p4 = nullptr;

    std::cout << "int* p3 = nullptr;" << std::endl;
    std::cout << "int* p4 = nullptr;" << std::endl;
    std::cout << std::endl;

    std::cout << "p3 == p4: " << (p3 == p4) << std::endl;
    std::cout << "p3 == nullptr: " << (p3 == nullptr) << std::endl;
    std::cout << "nullptr == p4: " << (nullptr == p4) << std::endl;
}

void demonstrateNullptrInFunctions() {
    printSeparator("函数参数中的 nullptr");

    std::cout << "--- 函数重载解析 ---" << std::endl << std::endl;

    auto func = [](int x) {
        std::cout << "  调用 func(int): " << x << std::endl;
    };

    auto funcPtr = [](int* p) {
        std::cout << "  调用 func(int*): ";
        if (p) std::cout << *p << std::endl;
        else std::cout << "nullptr" << std::endl;
    };

    std::cout << "void func(int x);" << std::endl;
    std::cout << "void func(int* p);" << std::endl;
    std::cout << std::endl;

    func(0);           // 调用 int 版本
    funcPtr(nullptr);  // 明确调用 int* 版本

    std::cout << "func(0);        ";
    std::cout << "func(nullptr);  ";

    // 默认参数
    auto process = [](int* data = nullptr) {
        if (data) {
            std::cout << "  处理数据: " << *data << std::endl;
        } else {
            std::cout << "  没有数据" << std::endl;
        }
    };

    std::cout << "\n--- 默认参数 ---" << std::endl << std::endl;

    std::cout << "void process(int* data = nullptr);" << std::endl;
    std::cout << std::endl;

    std::cout << "process();  // 使用默认参数 nullptr" << std::endl;
    process();

    int value = 42;
    std::cout << "\nprocess(&value);" << std::endl;
    process(&value);

    // 可选参数
    std::cout << "\n--- 表示可选参数 ---" << std::endl << std::endl;

    auto createWidget = [](const std::string& name, int* size = nullptr) {
        std::cout << "  创建 Widget: " << name;
        if (size) {
            std::cout << ", 大小: " << *size;
        }
        std::cout << std::endl;
    };

    std::cout << "void createWidget(const string& name, int* size = nullptr);" << std::endl;
    std::cout << std::endl;

    std::cout << "createWidget(\"Widget1\");" << std::endl;
    createWidget("Widget1");

    int s = 100;
    std::cout << "\ncreateWidget(\"Widget2\", &s);" << std::endl;
    createWidget("Widget2", &s);
}

void demonstrateNullptrChecks() {
    printSeparator("nullptr 检查");

    std::cout << "--- 方式 1: 直接布尔转换 ---" << std::endl << std::endl;

    int* p1 = nullptr;

    std::cout << "int* p1 = nullptr;" << std::endl;
    std::cout << std::endl;

    std::cout << "if (p1) { ... }  // 检查非空" << std::endl;
    if (p1) {
        std::cout << "  p1 非空" << std::endl;
    } else {
        std::cout << "  p1 是空" << std::endl;
    }

    std::cout << "\nif (!p1) { ... }  // 检查空" << std::endl;
    if (!p1) {
        std::cout << "  p1 是空" << std::endl;
    }

    std::cout << "\n--- 方式 2: 显式比较 ---" << std::endl << std::endl;

    std::cout << "if (p1 == nullptr) { ... }" << std::endl;
    if (p1 == nullptr) {
        std::cout << "  p1 == nullptr" << std::endl;
    }

    std::cout << "\nif (p1 != nullptr) { ... }" << std::endl;
    if (p1 != nullptr) {
        std::cout << "  p1 != nullptr" << std::endl;
    } else {
        std::cout << "  p1 是 nullptr" << std::endl;
    }

    std::cout << "\n--- 推荐风格 ---" << std::endl << std::endl;

    std::cout << "✅ 简洁检查：" << std::endl;
    std::cout << "   if (ptr) { ... }    // 非空时执行" << std::endl;
    std::cout << "   if (!ptr) { ... }   // 空时执行" << std::endl;

    std::cout << "\n✅ 显式检查（更清晰）：" << std::endl;
    std::cout << "   if (ptr != nullptr) { ... }" << std::endl;
    std::cout << "   if (ptr == nullptr) { ... }" << std::endl;

    std::cout << "\n两种方式都可以，根据团队风格选择" << std::endl;
}

void demonstratePracticalUseCases() {
    printSeparator("实际应用场景");

    std::cout << "--- 场景 1: 资源管理 ---" << std::endl << std::endl;

    class Resource {
    private:
        int* data;
    public:
        Resource() : data(nullptr) {
            std::cout << "  [Resource 默认构造]" << std::endl;
        }

        Resource(int value) : data(new int(value)) {
            std::cout << "  [Resource 构造: " << value << "]" << std::endl;
        }

        ~Resource() {
            if (data != nullptr) {
                std::cout << "  [Resource 释放资源]" << std::endl;
                delete data;
                data = nullptr;
            }
        }

        bool hasData() const { return data != nullptr; }

        int getData() const {
            if (data) return *data;
            return -1;
        }
    };

    std::cout << "Resource r1;" << std::endl;
    Resource r1;
    std::cout << "r1.hasData() = " << std::boolalpha << r1.hasData() << std::endl;

    std::cout << "\nResource r2(42);" << std::endl;
    Resource r2(42);
    std::cout << "r2.hasData() = " << r2.hasData() << std::endl;
    std::cout << "r2.getData() = " << r2.getData() << std::endl;

    std::cout << "\n--- 场景 2: 可选返回值 ---" << std::endl << std::endl;

    auto findValue = [](int target) -> int* {
        static int values[] = {10, 20, 30, 40, 50};
        for (int& v : values) {
            if (v == target) return &v;
        }
        return nullptr;  // 未找到
    };

    std::cout << "int* findValue(int target) {" << std::endl;
    std::cout << "    // ... 查找" << std::endl;
    std::cout << "    return nullptr;  // 未找到" << std::endl;
    std::cout << "}" << std::endl;
    std::cout << std::endl;

    int* result = findValue(30);
    std::cout << "int* result = findValue(30);" << std::endl;
    if (result != nullptr) {
        std::cout << "找到: " << *result << std::endl;
    } else {
        std::cout << "未找到" << std::endl;
    }

    result = findValue(999);
    std::cout << "\nresult = findValue(999);" << std::endl;
    if (result == nullptr) {
        std::cout << "未找到" << std::endl;
    }

    std::cout << "\n--- 场景 3: 延迟初始化 ---" << std::endl << std::endl;

    class LazyInit {
    private:
        mutable int* cache = nullptr;

    public:
        int getValue() const {
            if (cache == nullptr) {
                std::cout << "  [首次计算并缓存]" << std::endl;
                cache = new int(100);
            }
            return *cache;
        }

        ~LazyInit() {
            delete cache;
        }
    };

    std::cout << "LazyInit obj;" << std::endl;
    LazyInit obj;

    std::cout << "obj.getValue();  // 首次调用" << std::endl;
    std::cout << "返回: " << obj.getValue() << std::endl;

    std::cout << "\nobj.getValue();  // 第二次调用" << std::endl;
    std::cout << "返回: " << obj.getValue() << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 使用 nullptr 的场景：" << std::endl << std::endl;

    std::cout << "1. 初始化指针" << std::endl;
    std::cout << "   int* p = nullptr;  // 而不是 NULL 或 0" << std::endl;

    std::cout << "\n2. 重置指针" << std::endl;
    std::cout << "   delete p;" << std::endl;
    std::cout << "   p = nullptr;  // 防止悬空指针" << std::endl;

    std::cout << "\n3. 表示空值或无效值" << std::endl;
    std::cout << "   Node* parent = nullptr;  // 根节点无父节点" << std::endl;

    std::cout << "\n4. 函数默认参数" << std::endl;
    std::cout << "   void func(int* ptr = nullptr);" << std::endl;

    std::cout << "\n5. 返回值表示\"未找到\"" << std::endl;
    std::cout << "   return nullptr;  // 查找失败" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. 删除后置空" << std::endl;
    std::cout << "   delete ptr;" << std::endl;
    std::cout << "   ptr = nullptr;  // 避免悬空指针" << std::endl;

    std::cout << "\n2. 访问前检查" << std::endl;
    std::cout << "   if (ptr != nullptr) {" << std::endl;
    std::cout << "       *ptr = value;  // 安全" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n3. 优先使用智能指针" << std::endl;
    std::cout << "   unique_ptr<int> p = nullptr;  // 自动管理" << std::endl;

    std::cout << "\n4. 考虑使用 std::optional (C++17)" << std::endl;
    std::cout << "   optional<int> value;  // 更明确的语义" << std::endl;

    std::cout << "\n\n⭐ 核心原则：" << std::endl;
    std::cout << "  • 永远使用 nullptr，不要用 NULL 或 0" << std::endl;
    std::cout << "  • nullptr 类型安全，避免重载歧义" << std::endl;
    std::cout << "  • 在现代 C++ 中，nullptr 是唯一正确的选择" << std::endl;
}

int main() {
    std::cout << "=== C++11: nullptr 基础 ===" << std::endl;

    demonstrateOldProblems();
    demonstrateNullptrBasics();
    demonstrateNullptrWithPointers();
    demonstrateNullptrInFunctions();
    demonstrateNullptrChecks();
    demonstratePracticalUseCases();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. nullptr 是 C++11 引入的空指针字面量" << std::endl;
    std::cout << "2. 类型是 std::nullptr_t，可转换为任何指针类型" << std::endl;
    std::cout << "3. 解决了 NULL/0 的类型安全问题" << std::endl;
    std::cout << "4. 避免函数重载时的歧义" << std::endl;
    std::cout << "5. 适用于原始指针、智能指针、成员指针、函数指针" << std::endl;
    std::cout << "6. 永远使用 nullptr，不要用 NULL 或 0" << std::endl;

    return 0;
}
