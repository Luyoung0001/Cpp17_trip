/**
 * 示例: cpp14_deprecated_2.cpp
 * 主题: [[deprecated]] 实际应用与迁移策略
 *
 * 知识点:
 * - API 版本演进
 * - 废弃迁移策略
 * - 条件废弃
 * - 文档与废弃
 * - 大型项目实践
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_deprecated_2
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <functional>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// ============ API 版本演进示例 ============

// V1 API (已废弃)
namespace v1 {
    [[deprecated("V1 API 已废弃，请使用 v2::User")]]
    struct User {
        std::string name;
        int age;

        User(const std::string& n, int a) : name(n), age(a) {}
    };

    [[deprecated("使用 v2::createUser()")]]
    User* createUser(const std::string& name, int age) {
        return new User(name, age);
    }

    [[deprecated("使用 v2::printUser()")]]
    void printUser(const User& u) {
        std::cout << "User: " << u.name << ", " << u.age << std::endl;
    }
}

// V2 API (当前版本)
namespace v2 {
    struct User {
        std::string name;
        int age;
        std::string email;  // 新增字段

        User(const std::string& n, int a, const std::string& e = "")
            : name(n), age(a), email(e) {}
    };

    std::unique_ptr<User> createUser(const std::string& name, int age,
                                      const std::string& email = "") {
        return std::make_unique<User>(name, age, email);
    }

    void printUser(const User& u) {
        std::cout << "User: " << u.name << ", " << u.age;
        if (!u.email.empty()) {
            std::cout << ", " << u.email;
        }
        std::cout << std::endl;
    }
}

void demonstrateAPIEvolution() {
    printSeparator("API 版本演进");

    std::cout << "--- V1 API (已废弃) ---" << std::endl << std::endl;

    std::cout << "namespace v1 {" << std::endl;
    std::cout << "    [[deprecated(\"...\")]]" << std::endl;
    std::cout << "    struct User { ... };" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    // v1::User* u1 = v1::createUser("Alice", 25);  // 警告
    // v1::printUser(*u1);

    std::cout << "--- V2 API (当前) ---" << std::endl << std::endl;

    auto u2 = v2::createUser("Alice", 25, "alice@example.com");
    v2::printUser(*u2);

    std::cout << "\nAPI 演进: v1 -> v2" << std::endl;
    std::cout << "• 使用智能指针代替裸指针" << std::endl;
    std::cout << "• 添加新字段 (email)" << std::endl;
    std::cout << "• 保持向后兼容" << std::endl;
}

// ============ 函数签名变更 ============

class DataProcessor {
public:
    // 旧签名 (已废弃)
    [[deprecated("使用 process(const std::string&, const Options&) 代替")]]
    void process(const char* data) {
        std::cout << "处理 (旧): " << data << std::endl;
    }

    [[deprecated("使用 process(const std::string&, const Options&) 代替")]]
    void process(const std::string& data) {
        process(data, Options{});  // 转发到新版本
    }

    // 新签名选项结构
    struct Options {
        bool verbose = false;
        bool async = false;
        int timeout = 30;
    };

    // 新签名 (推荐)
    void process(const std::string& data, const Options& opts) {
        std::cout << "处理 (新): " << data;
        if (opts.verbose) {
            std::cout << " [verbose]";
        }
        if (opts.async) {
            std::cout << " [async]";
        }
        std::cout << std::endl;
    }
};

void demonstrateSignatureChange() {
    printSeparator("函数签名变更");

    DataProcessor dp;

    std::cout << "--- 旧签名 (废弃) ---" << std::endl << std::endl;

    std::cout << "void process(const char* data);" << std::endl;
    std::cout << "void process(const std::string& data);" << std::endl << std::endl;

    // dp.process("test");  // 警告
    // dp.process(std::string("test"));  // 警告

    std::cout << "--- 新签名 (推荐) ---" << std::endl << std::endl;

    std::cout << "void process(const std::string& data, const Options& opts);" << std::endl << std::endl;

    DataProcessor::Options opts;
    opts.verbose = true;
    dp.process("test data", opts);

    std::cout << "\n新签名提供更多灵活性" << std::endl;
}

// ============ 渐进式废弃策略 ============

class LegacyDatabase {
public:
    // 阶段 1: 标记废弃但保留功能
    [[deprecated("将在 v3.0 移除，请使用 ModernDatabase")]]
    void connect(const std::string& host) {
        std::cout << "Legacy connect: " << host << std::endl;
    }

    [[deprecated("将在 v3.0 移除")]]
    void query(const std::string& sql) {
        std::cout << "Legacy query: " << sql << std::endl;
    }

    [[deprecated("将在 v3.0 移除")]]
    void close() {
        std::cout << "Legacy close" << std::endl;
    }
};

class ModernDatabase {
public:
    struct ConnectionOptions {
        std::string host;
        int port = 5432;
        std::string database;
        bool ssl = true;
    };

    void connect(const ConnectionOptions& opts) {
        std::cout << "Modern connect: " << opts.host << ":" << opts.port;
        if (opts.ssl) std::cout << " (SSL)";
        std::cout << std::endl;
    }

    template<typename... Args>
    void query(const std::string& sql, Args&&... args) {
        std::cout << "Modern query: " << sql << std::endl;
        // 参数化查询更安全
    }

    void close() {
        std::cout << "Modern close" << std::endl;
    }
};

void demonstrateGradualDeprecation() {
    printSeparator("渐进式废弃策略");

    std::cout << "--- 废弃时间表 ---" << std::endl << std::endl;

    std::cout << "v2.0: 标记 [[deprecated]]" << std::endl;
    std::cout << "v2.5: 编译警告提升为错误 (可选)" << std::endl;
    std::cout << "v3.0: 完全移除旧 API" << std::endl;

    std::cout << "\n--- 迁移示例 ---" << std::endl << std::endl;

    std::cout << "旧代码:" << std::endl;
    std::cout << "LegacyDatabase db;" << std::endl;
    std::cout << "db.connect(\"localhost\");" << std::endl;

    std::cout << "\n新代码:" << std::endl;
    ModernDatabase mdb;
    ModernDatabase::ConnectionOptions opts;
    opts.host = "localhost";
    opts.port = 5432;
    opts.ssl = true;
    mdb.connect(opts);

    std::cout << "\n渐进式迁移给用户时间适应" << std::endl;
}

// ============ 条件废弃 (通过宏) ============

// 版本控制宏
#define LIBRARY_VERSION 2

#if LIBRARY_VERSION >= 2
    #define DEPRECATED_V1 [[deprecated("V1 API，将在 V3 移除")]]
#else
    #define DEPRECATED_V1
#endif

#if LIBRARY_VERSION >= 3
    #define DEPRECATED_V2 [[deprecated("V2 API，将在 V4 移除")]]
#else
    #define DEPRECATED_V2
#endif

DEPRECATED_V1
void oldFunction_v1() {
    std::cout << "V1 函数" << std::endl;
}

DEPRECATED_V2
void oldFunction_v2() {
    std::cout << "V2 函数" << std::endl;
}

void currentFunction() {
    std::cout << "当前版本函数" << std::endl;
}

void demonstrateConditionalDeprecation() {
    printSeparator("条件废弃");

    std::cout << "--- 版本控制宏 ---" << std::endl << std::endl;

    std::cout << "#define LIBRARY_VERSION 2" << std::endl << std::endl;

    std::cout << "#if LIBRARY_VERSION >= 2" << std::endl;
    std::cout << "    #define DEPRECATED_V1 [[deprecated(\"...\")]]" << std::endl;
    std::cout << "#else" << std::endl;
    std::cout << "    #define DEPRECATED_V1" << std::endl;
    std::cout << "#endif" << std::endl << std::endl;

    std::cout << "当前 LIBRARY_VERSION = " << LIBRARY_VERSION << std::endl;
    std::cout << "• V1 API: 已废弃" << std::endl;
    std::cout << "• V2 API: 当前版本" << std::endl;

    // oldFunction_v1();  // 警告 (如果 VERSION >= 2)
    oldFunction_v2();  // 无警告 (如果 VERSION < 3)
    currentFunction();

    std::cout << "\n条件废弃允许灵活控制" << std::endl;
}

// ============ 库开发者实践 ============

namespace mylib {
    // 内部实现细节命名空间
    namespace detail {
        // 内部函数不需要废弃，直接重构
        void internal_helper() {}
    }

    // 公共 API - 需要谨慎废弃
    namespace api {
        // 版本 1 - 废弃
        namespace v1 {
            [[deprecated("使用 api::v2::Config")]]
            struct Config {
                std::string name;
            };
        }

        // 版本 2 - 当前
        namespace v2 {
            struct Config {
                std::string name;
                std::string version;
                bool debug = false;
            };
        }

        // 版本无关的别名 (指向最新版本)
        using Config = v2::Config;
    }

    // 便捷别名
    using Config = api::Config;
}

void demonstrateLibraryPractice() {
    printSeparator("库开发者实践");

    std::cout << "--- 命名空间版本管理 ---" << std::endl << std::endl;

    std::cout << "namespace mylib {" << std::endl;
    std::cout << "    namespace api {" << std::endl;
    std::cout << "        namespace v1 { [[deprecated]] struct Config; }" << std::endl;
    std::cout << "        namespace v2 { struct Config; }" << std::endl;
    std::cout << "        using Config = v2::Config;  // 别名指向最新" << std::endl;
    std::cout << "    }" << std::endl;
    std::cout << "}" << std::endl << std::endl;

    // 使用最新版本
    mylib::Config cfg;
    cfg.name = "MyApp";
    cfg.version = "1.0";
    std::cout << "mylib::Config: " << cfg.name << " v" << cfg.version << std::endl;

    // 显式使用旧版本会警告
    // mylib::api::v1::Config old_cfg;  // 警告

    std::cout << "\n--- 建议 ---" << std::endl << std::endl;
    std::cout << "• 内部实现可自由重构" << std::endl;
    std::cout << "• 公共 API 需要废弃过程" << std::endl;
    std::cout << "• 使用版本命名空间" << std::endl;
    std::cout << "• 提供版本无关别名" << std::endl;
}

// ============ 迁移辅助工具 ============

// 包装函数帮助迁移
template<typename NewFunc, typename OldFunc>
class DeprecationWrapper {
    NewFunc newFunc;
    OldFunc oldFunc;
    std::string message;

public:
    DeprecationWrapper(NewFunc nf, OldFunc of, const std::string& msg)
        : newFunc(nf), oldFunc(of), message(msg) {}

    // 调用新函数
    template<typename... Args>
    auto callNew(Args&&... args) {
        return newFunc(std::forward<Args>(args)...);
    }

    // 调用旧函数 (带警告输出)
    template<typename... Args>
    [[deprecated("使用 callNew() 代替")]]
    auto callOld(Args&&... args) {
        std::cerr << "Warning: " << message << std::endl;
        return oldFunc(std::forward<Args>(args)...);
    }
};

// 辅助函数
int newAdd(int a, int b) { return a + b; }
int oldAdd(int a, int b) { return a + b; }  // 假设有不同实现

void demonstrateMigrationHelpers() {
    printSeparator("迁移辅助工具");

    std::cout << "--- 包装类示例 ---" << std::endl << std::endl;

    DeprecationWrapper<decltype(&newAdd), decltype(&oldAdd)>
        addWrapper(newAdd, oldAdd, "oldAdd 已废弃，请使用 newAdd");

    std::cout << "newAdd(1, 2) = " << addWrapper.callNew(1, 2) << std::endl;

    // addWrapper.callOld(1, 2);  // 编译警告 + 运行时警告

    std::cout << "\n--- 迁移清单 ---" << std::endl << std::endl;
    std::cout << "1. 识别所有废弃 API 使用" << std::endl;
    std::cout << "2. 了解替代方案" << std::endl;
    std::cout << "3. 编写迁移测试" << std::endl;
    std::cout << "4. 逐步替换" << std::endl;
    std::cout << "5. 验证功能正确" << std::endl;
}

// ============ 文档集成 ============

void demonstrateDocumentation() {
    printSeparator("文档与废弃");

    std::cout << "--- 废弃文档模板 ---" << std::endl << std::endl;

    std::cout << "/**" << std::endl;
    std::cout << " * @deprecated 自 v2.0 起废弃" << std::endl;
    std::cout << " * @see newFunction() 替代方案" << std::endl;
    std::cout << " * @note 将在 v3.0 移除" << std::endl;
    std::cout << " *" << std::endl;
    std::cout << " * 迁移指南:" << std::endl;
    std::cout << " * 旧: oldFunction(a, b)" << std::endl;
    std::cout << " * 新: newFunction(Options{a, b})" << std::endl;
    std::cout << " */" << std::endl;
    std::cout << "[[deprecated(\"使用 newFunction() 代替\")]]" << std::endl;
    std::cout << "void oldFunction();" << std::endl;

    std::cout << "\n--- CHANGELOG 示例 ---" << std::endl << std::endl;
    std::cout << "## v2.0.0" << std::endl;
    std::cout << "### Deprecated" << std::endl;
    std::cout << "- `oldFunction()` - 使用 `newFunction()` 代替" << std::endl;
    std::cout << "- `OldClass` - 使用 `NewClass` 代替" << std::endl;
    std::cout << std::endl;
    std::cout << "### Migration Guide" << std::endl;
    std::cout << "详细迁移步骤..." << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践总结");

    std::cout << "✅ API 演进策略:" << std::endl << std::endl;

    std::cout << "1. 语义化版本控制" << std::endl;
    std::cout << "   MAJOR.MINOR.PATCH" << std::endl;

    std::cout << "\n2. 废弃周期" << std::endl;
    std::cout << "   至少一个主版本的警告期" << std::endl;

    std::cout << "\n3. 清晰的迁移路径" << std::endl;
    std::cout << "   提供详细迁移指南" << std::endl;

    std::cout << "\n4. 自动化检测" << std::endl;
    std::cout << "   CI 中检查废弃警告" << std::endl;

    std::cout << "\n\n✅ 废弃消息指南:" << std::endl << std::endl;

    std::cout << "好的消息:" << std::endl;
    std::cout << "[[deprecated(\"使用 foo() 代替，将在 v3.0 移除\")]]" << std::endl;

    std::cout << "\n不好的消息:" << std::endl;
    std::cout << "[[deprecated]]  // 无说明" << std::endl;
    std::cout << "[[deprecated(\"已废弃\")]]  // 无替代方案" << std::endl;

    std::cout << "\n\n⚠️  常见错误:" << std::endl << std::endl;

    std::cout << "1. 废弃后立即移除" << std::endl;
    std::cout << "   应给用户迁移时间" << std::endl;

    std::cout << "\n2. 缺少替代方案" << std::endl;
    std::cout << "   应先提供新 API" << std::endl;

    std::cout << "\n3. 文档不同步" << std::endl;
    std::cout << "   废弃时更新文档" << std::endl;

    std::cout << "\n[[deprecated]]：负责任的 API 演进！" << std::endl;
}

int main() {
    std::cout << "=== C++14: [[deprecated]] 实际应用 ===" << std::endl;

    demonstrateAPIEvolution();
    demonstrateSignatureChange();
    demonstrateGradualDeprecation();
    demonstrateConditionalDeprecation();
    demonstrateLibraryPractice();
    demonstrateMigrationHelpers();
    demonstrateDocumentation();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. API 版本演进需要废弃周期" << std::endl;
    std::cout << "2. 渐进式废弃给用户迁移时间" << std::endl;
    std::cout << "3. 条件废弃支持版本控制" << std::endl;
    std::cout << "4. 命名空间管理 API 版本" << std::endl;
    std::cout << "5. 提供清晰的迁移路径" << std::endl;
    std::cout << "6. 文档与代码同步更新" << std::endl;
    std::cout << "7. CI 集成废弃检查" << std::endl;
    std::cout << "\n[[deprecated]]：专业的 API 管理工具！" << std::endl;

    return 0;
}
