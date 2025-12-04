/**
 * 示例: cpp11_smart_ptr_5.cpp
 * 主题: 智能指针自定义删除器
 *
 * 知识点:
 * - 删除器的概念和作用
 * - unique_ptr 自定义删除器
 * - shared_ptr 自定义删除器
 * - 函数指针删除器
 * - Lambda 删除器
 * - 函数对象删除器
 * - 文件句柄管理
 * - C API 资源管理
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_smart_ptr_5
 */

#include <iostream>
#include <string>
#include <memory>
#include <cstdio>
#include <functional>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("删除器基本概念");

    std::cout << "删除器 (Deleter):" << std::endl;
    std::cout << "• 智能指针释放资源时调用的函数" << std::endl;
    std::cout << "• 默认使用 delete 或 delete[]" << std::endl;
    std::cout << "• 可自定义以管理非内存资源" << std::endl;
    std::cout << "• 实现 RAII 管理任意资源" << std::endl;

    std::cout << "\n--- 默认删除器 ---" << std::endl << std::endl;

    std::cout << "template<typename T>" << std::endl;
    std::cout << "struct default_delete {" << std::endl;
    std::cout << "    void operator()(T* ptr) const {" << std::endl;
    std::cout << "        delete ptr;  // 默认行为" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    std::cout << "\n自定义删除器可以:" << std::endl;
    std::cout << "• 释放文件句柄" << std::endl;
    std::cout << "• 关闭网络连接" << std::endl;
    std::cout << "• 释放 C API 资源" << std::endl;
    std::cout << "• 返回对象到对象池" << std::endl;
}

// ============ 函数指针删除器 ============

void customDelete(int* ptr) {
    std::cout << "  [customDelete] 释放内存: " << *ptr << std::endl;
    delete ptr;
}

void demonstrateFunctionDeleter() {
    printSeparator("函数指针删除器");

    std::cout << "--- unique_ptr 函数指针删除器 ---" << std::endl << std::endl;

    std::cout << "void customDelete(int* ptr) {" << std::endl;
    std::cout << "    std::cout << \"释放: \" << *ptr << std::endl;" << std::endl;
    std::cout << "    delete ptr;" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n创建:" << std::endl;
    std::cout << "std::unique_ptr<int, decltype(&customDelete)>" << std::endl;
    std::cout << "    ptr(new int(42), &customDelete);" << std::endl;

    {
        std::unique_ptr<int, decltype(&customDelete)>
            ptr(new int(42), &customDelete);
        std::cout << "\nptr 值: " << *ptr << std::endl;
        std::cout << "离开作用域..." << std::endl;
    }

    std::cout << "\n--- shared_ptr 函数指针删除器 ---" << std::endl << std::endl;

    std::cout << "创建:" << std::endl;
    std::cout << "std::shared_ptr<int> ptr(new int(100), customDelete);" << std::endl;

    {
        std::shared_ptr<int> ptr(new int(100), customDelete);
        std::cout << "\nptr 值: " << *ptr << std::endl;
        std::cout << "引用计数: " << ptr.use_count() << std::endl;
        std::cout << "离开作用域..." << std::endl;
    }

    std::cout << "\nshared_ptr 的删除器类型不在模板参数中" << std::endl;
}

// ============ Lambda 删除器 ============

void demonstrateLambdaDeleter() {
    printSeparator("Lambda 删除器");

    std::cout << "Lambda 是最常用的自定义删除器方式" << std::endl << std::endl;

    std::cout << "--- unique_ptr Lambda 删除器 ---" << std::endl << std::endl;

    auto deleter = [](int* ptr) {
        std::cout << "  [Lambda] 释放: " << *ptr << std::endl;
        delete ptr;
    };

    std::cout << "auto deleter = [](int* ptr) {" << std::endl;
    std::cout << "    std::cout << \"释放: \" << *ptr << std::endl;" << std::endl;
    std::cout << "    delete ptr;" << std::endl;
    std::cout << "};" << std::endl;

    {
        std::unique_ptr<int, decltype(deleter)> ptr(new int(200), deleter);
        std::cout << "\nptr 值: " << *ptr << std::endl;
        std::cout << "离开作用域..." << std::endl;
    }

    std::cout << "\n--- shared_ptr Lambda 删除器 ---" << std::endl << std::endl;

    {
        std::shared_ptr<int> ptr(new int(300), [](int* p) {
            std::cout << "  [内联Lambda] 释放: " << *p << std::endl;
            delete p;
        });

        std::cout << "内联 lambda:" << std::endl;
        std::cout << "std::shared_ptr<int> ptr(new int(300), [](int* p) {" << std::endl;
        std::cout << "    delete p;" << std::endl;
        std::cout << "});" << std::endl;

        std::cout << "\nptr 值: " << *ptr << std::endl;
        std::cout << "离开作用域..." << std::endl;
    }

    std::cout << "\nLambda 简洁且可内联" << std::endl;
}

// ============ 函数对象删除器 ============

struct ArrayDeleter {
    void operator()(int* ptr) const {
        std::cout << "  [ArrayDeleter] 释放数组" << std::endl;
        delete[] ptr;
    }
};

struct ResourceLogger {
    std::string name;

    ResourceLogger(const std::string& n) : name(n) {}

    void operator()(int* ptr) const {
        std::cout << "  [" << name << "] 释放资源: " << *ptr << std::endl;
        delete ptr;
    }
};

void demonstrateFunctorDeleter() {
    printSeparator("函数对象删除器");

    std::cout << "--- 简单函数对象 ---" << std::endl << std::endl;

    std::cout << "struct ArrayDeleter {" << std::endl;
    std::cout << "    void operator()(int* ptr) const {" << std::endl;
    std::cout << "        delete[] ptr;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    {
        std::unique_ptr<int, ArrayDeleter> arr(new int[5], ArrayDeleter());
        arr[0] = 1;
        arr[1] = 2;
        std::cout << "\narr[0] = " << arr[0] << ", arr[1] = " << arr[1] << std::endl;
        std::cout << "离开作用域..." << std::endl;
    }

    std::cout << "\n--- 有状态的函数对象 ---" << std::endl << std::endl;

    std::cout << "struct ResourceLogger {" << std::endl;
    std::cout << "    std::string name;" << std::endl;
    std::cout << "    void operator()(int* ptr) const {" << std::endl;
    std::cout << "        std::cout << name << \" 释放资源\" << std::endl;" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "};" << std::endl;

    {
        ResourceLogger logger("Database");
        std::unique_ptr<int, ResourceLogger> ptr(new int(999), logger);
        std::cout << "\nptr 值: " << *ptr << std::endl;
        std::cout << "离开作用域..." << std::endl;
    }

    std::cout << "\n函数对象可以携带状态" << std::endl;
}

// ============ 文件句柄管理 ============

void demonstrateFileHandle() {
    printSeparator("文件句柄管理");

    std::cout << "使用智能指针管理 C 风格文件" << std::endl << std::endl;

    std::cout << "--- unique_ptr 管理 FILE* ---" << std::endl << std::endl;

    std::cout << "std::unique_ptr<FILE, decltype(&fclose)>" << std::endl;
    std::cout << "    file(fopen(\"test.txt\", \"w\"), &fclose);" << std::endl;

    {
        // 创建临时文件
        std::unique_ptr<FILE, decltype(&fclose)>
            file(fopen("/tmp/smart_ptr_test.txt", "w"), &fclose);

        if (file) {
            fputs("Hello, Smart Pointer!\n", file.get());
            std::cout << "\n文件写入成功" << std::endl;
        }
        std::cout << "离开作用域，文件自动关闭..." << std::endl;
    }

    std::cout << "\n--- shared_ptr 管理 FILE* ---" << std::endl << std::endl;

    std::cout << "std::shared_ptr<FILE> file(fopen(...), fclose);" << std::endl;
    std::cout << "注意: shared_ptr 不需要 decltype" << std::endl;

    {
        std::shared_ptr<FILE> file(
            fopen("/tmp/smart_ptr_test.txt", "r"),
            [](FILE* f) {
                std::cout << "  [Lambda] 关闭文件" << std::endl;
                if (f) fclose(f);
            }
        );

        if (file) {
            char buffer[100];
            if (fgets(buffer, sizeof(buffer), file.get())) {
                std::cout << "\n读取内容: " << buffer;
            }
        }
        std::cout << "离开作用域..." << std::endl;
    }

    std::cout << "\nRAII 自动管理文件资源" << std::endl;
}

// ============ C API 资源管理 ============

// 模拟 C API
struct CHandle {
    int id;
};

CHandle* create_handle(int id) {
    CHandle* h = new CHandle{id};
    std::cout << "  [C API] 创建 handle id=" << id << std::endl;
    return h;
}

void destroy_handle(CHandle* h) {
    if (h) {
        std::cout << "  [C API] 销毁 handle id=" << h->id << std::endl;
        delete h;
    }
}

void demonstrateCApiManagement() {
    printSeparator("C API 资源管理");

    std::cout << "管理第三方 C 库的资源" << std::endl << std::endl;

    std::cout << "// C API" << std::endl;
    std::cout << "CHandle* create_handle(int id);" << std::endl;
    std::cout << "void destroy_handle(CHandle* h);" << std::endl;

    std::cout << "\n--- unique_ptr 封装 ---" << std::endl << std::endl;

    {
        std::unique_ptr<CHandle, decltype(&destroy_handle)>
            handle(create_handle(1), &destroy_handle);

        std::cout << "handle id: " << handle->id << std::endl;
        std::cout << "离开作用域..." << std::endl;
    }

    std::cout << "\n--- 类型别名简化 ---" << std::endl << std::endl;

    using HandlePtr = std::unique_ptr<CHandle, decltype(&destroy_handle)>;

    std::cout << "using HandlePtr = std::unique_ptr<CHandle, " << std::endl;
    std::cout << "                      decltype(&destroy_handle)>;" << std::endl;

    {
        auto makeHandle = [](int id) {
            return HandlePtr(create_handle(id), &destroy_handle);
        };

        auto h1 = makeHandle(10);
        auto h2 = makeHandle(20);

        std::cout << "\nh1 id: " << h1->id << std::endl;
        std::cout << "h2 id: " << h2->id << std::endl;
        std::cout << "离开作用域..." << std::endl;
    }

    std::cout << "\n类型别名让代码更清晰" << std::endl;
}

// ============ 数组删除器 ============

void demonstrateArrayDeleter() {
    printSeparator("数组删除器");

    std::cout << "--- 标准数组删除器 ---" << std::endl << std::endl;

    std::cout << "std::default_delete<int[]>:" << std::endl;

    {
        std::unique_ptr<int[]> arr(new int[5]);
        for (int i = 0; i < 5; ++i) {
            arr[i] = i * 10;
        }
        std::cout << "数组内容: ";
        for (int i = 0; i < 5; ++i) {
            std::cout << arr[i] << " ";
        }
        std::cout << std::endl;
        // 自动使用 delete[]
    }

    std::cout << "\n--- shared_ptr 数组删除器 ---" << std::endl << std::endl;

    std::cout << "C++11/14/17 需要手动指定删除器:" << std::endl;

    {
        std::shared_ptr<int> arr(
            new int[5],
            std::default_delete<int[]>()
        );
        // 注意: 只能用 arr.get()[i] 访问
        arr.get()[0] = 100;
        arr.get()[1] = 200;
        std::cout << "arr[0] = " << arr.get()[0] << std::endl;
        std::cout << "arr[1] = " << arr.get()[1] << std::endl;
    }

    std::cout << "\nC++20 起支持 shared_ptr<T[]>" << std::endl;
}

// ============ 对象池返回 ============

class PoolObject {
public:
    PoolObject(int id) : id_(id) {
        std::cout << "  [PoolObject] 创建 id=" << id << std::endl;
    }

    ~PoolObject() {
        std::cout << "  [PoolObject] 销毁 id=" << id_ << std::endl;
    }

    int id() const { return id_; }

private:
    int id_;
};

class ObjectPool {
public:
    std::unique_ptr<PoolObject, std::function<void(PoolObject*)>>
    acquire(int id) {
        auto obj = new PoolObject(id);
        return std::unique_ptr<PoolObject, std::function<void(PoolObject*)>>(
            obj,
            [this](PoolObject* p) {
                std::cout << "  [Pool] 返回对象 id=" << p->id() << std::endl;
                delete p;  // 实际应该放回池中
            }
        );
    }
};

void demonstrateObjectPool() {
    printSeparator("对象池返回");

    std::cout << "自定义删除器可以将对象返回到池中" << std::endl << std::endl;

    ObjectPool pool;

    std::cout << "--- 获取对象 ---" << std::endl << std::endl;

    {
        auto obj1 = pool.acquire(1);
        auto obj2 = pool.acquire(2);

        std::cout << "\n使用对象:" << std::endl;
        std::cout << "obj1 id = " << obj1->id() << std::endl;
        std::cout << "obj2 id = " << obj2->id() << std::endl;

        std::cout << "\n离开作用域..." << std::endl;
    }

    std::cout << "\n对象自动返回池中（或释放）" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 优先使用 Lambda 删除器" << std::endl;
    std::cout << "   简洁，可内联优化" << std::endl;

    std::cout << "\n2. 使用类型别名" << std::endl;
    std::cout << "   using FilePtr = unique_ptr<FILE, decltype(&fclose)>;" << std::endl;

    std::cout << "\n3. 封装工厂函数" << std::endl;
    std::cout << "   auto makeFile(const char* path, const char* mode) {" << std::endl;
    std::cout << "       return FilePtr(fopen(path, mode), &fclose);" << std::endl;
    std::cout << "   }" << std::endl;

    std::cout << "\n4. shared_ptr 不需要删除器类型" << std::endl;
    std::cout << "   删除器存储在控制块中，类型擦除" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. unique_ptr 删除器影响类型" << std::endl;
    std::cout << "   unique_ptr<T, D1> 和 unique_ptr<T, D2> 是不同类型" << std::endl;

    std::cout << "\n2. shared_ptr 删除器不影响类型" << std::endl;
    std::cout << "   shared_ptr<T> 可以有不同删除器" << std::endl;

    std::cout << "\n3. 空指针也会调用删除器" << std::endl;
    std::cout << "   删除器应该处理 nullptr" << std::endl;

    std::cout << "\n4. Lambda 删除器大小" << std::endl;
    std::cout << "   无捕获 Lambda: 0 大小" << std::endl;
    std::cout << "   有捕获 Lambda: 增加大小" << std::endl;

    std::cout << "\n\n💡 应用场景:" << std::endl;
    std::cout << "  • 文件句柄 (FILE*)" << std::endl;
    std::cout << "  • 数据库连接" << std::endl;
    std::cout << "  • 网络套接字" << std::endl;
    std::cout << "  • GUI 句柄" << std::endl;
    std::cout << "  • 第三方 C 库资源" << std::endl;
    std::cout << "  • 对象池" << std::endl;
    std::cout << "  • 自定义内存分配器" << std::endl;

    std::cout << "\n自定义删除器：让智能指针管理任何资源！" << std::endl;
}

int main() {
    std::cout << "=== C++11: 智能指针自定义删除器 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateFunctionDeleter();
    demonstrateLambdaDeleter();
    demonstrateFunctorDeleter();
    demonstrateFileHandle();
    demonstrateCApiManagement();
    demonstrateArrayDeleter();
    demonstrateObjectPool();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 删除器决定如何释放资源" << std::endl;
    std::cout << "2. 默认删除器使用 delete" << std::endl;
    std::cout << "3. unique_ptr 删除器是类型的一部分" << std::endl;
    std::cout << "4. shared_ptr 删除器存储在控制块" << std::endl;
    std::cout << "5. Lambda 删除器最常用最简洁" << std::endl;
    std::cout << "6. 可以管理文件、句柄等非内存资源" << std::endl;
    std::cout << "7. 类型别名简化复杂类型声明" << std::endl;
    std::cout << "8. RAII 管理任意资源的关键技术" << std::endl;
    std::cout << "\n自定义删除器：RAII 的终极武器！" << std::endl;

    return 0;
}
