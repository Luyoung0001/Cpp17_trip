/**
 * 示例: cpp11_lambda_5.cpp
 * 主题: Lambda 实战应用
 *
 * 知识点:
 * - Lambda 在事件处理中的应用
 * - Lambda 在异步编程中的应用
 * - Lambda 在资源管理中的应用
 * - Lambda 在设计模式中的应用
 * - 实际项目案例
 * - Lambda 编程技巧
 *
 * 编译运行:
 * make cpp11_lambda_5
 */

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <memory>
#include <algorithm>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateEventHandling() {
    printSeparator("事件处理");

    std::cout << "场景：GUI 按钮事件处理" << std::endl << std::endl;

    // 简化的 Button 类
    class Button {
    public:
        explicit Button(std::string name) : name_(std::move(name)) {}

        void setOnClick(std::function<void()> handler) {
            onClick_ = std::move(handler);
        }

        void click() {
            std::cout << "  [" << name_ << "] 被点击" << std::endl;
            if (onClick_) {
                onClick_();
            }
        }

    private:
        std::string name_;
        std::function<void()> onClick_;
    };

    std::cout << "--- 使用 Lambda 处理事件 ---" << std::endl << std::endl;

    Button button1("Button1");
    button1.setOnClick([]() {
        std::cout << "  处理 Button1 点击" << std::endl;
    });

    Button button2("Button2");
    int clickCount = 0;
    button2.setOnClick([&clickCount]() {
        clickCount++;
        std::cout << "  Button2 被点击了 " << clickCount << " 次" << std::endl;
    });

    std::cout << "button1.click():" << std::endl;
    button1.click();

    std::cout << "\nbutton2.click() 三次:" << std::endl;
    button2.click();
    button2.click();
    button2.click();

    std::cout << "\n⭐ Lambda 让事件处理代码更简洁、就地" << std::endl;
}

void demonstrateObserverPattern() {
    printSeparator("观察者模式");

    std::cout << "使用 Lambda 实现观察者模式：" << std::endl << std::endl;

    class Subject {
    public:
        void attach(std::function<void(int)> observer) {
            observers_.push_back(std::move(observer));
        }

        void notify(int value) {
            std::cout << "  通知所有观察者，值: " << value << std::endl;
            for (auto& observer : observers_) {
                observer(value);
            }
        }

    private:
        std::vector<std::function<void(int)>> observers_;
    };

    Subject subject;

    // 添加观察者
    subject.attach([](int v) {
        std::cout << "    观察者 1 收到: " << v << std::endl;
    });

    subject.attach([](int v) {
        std::cout << "    观察者 2 收到: " << v * 2 << std::endl;
    });

    subject.attach([](int v) {
        if (v > 50) {
            std::cout << "    观察者 3: 值太大！" << std::endl;
        }
    });

    std::cout << "--- 触发通知 ---" << std::endl << std::endl;

    subject.notify(42);
    std::cout << std::endl;
    subject.notify(100);

    std::cout << "\n⭐ Lambda 简化了观察者的注册" << std::endl;
}

void demonstrateStrategyPattern() {
    printSeparator("策略模式");

    std::cout << "使用 Lambda 实现策略模式：" << std::endl << std::endl;

    class Calculator {
    public:
        void setStrategy(std::function<int(int, int)> strategy) {
            strategy_ = std::move(strategy);
        }

        int execute(int a, int b) {
            return strategy_(a, b);
        }

    private:
        std::function<int(int, int)> strategy_;
    };

    Calculator calc;

    std::cout << "--- 动态切换策略 ---" << std::endl << std::endl;

    // 加法策略
    calc.setStrategy([](int a, int b) { return a + b; });
    std::cout << "加法: 10 + 5 = " << calc.execute(10, 5) << std::endl;

    // 减法策略
    calc.setStrategy([](int a, int b) { return a - b; });
    std::cout << "减法: 10 - 5 = " << calc.execute(10, 5) << std::endl;

    // 乘法策略
    calc.setStrategy([](int a, int b) { return a * b; });
    std::cout << "乘法: 10 * 5 = " << calc.execute(10, 5) << std::endl;

    // 自定义策略
    calc.setStrategy([](int a, int b) {
        return a * a + b * b;  // a² + b²
    });
    std::cout << "自定义: 10² + 5² = " << calc.execute(10, 5) << std::endl;

    std::cout << "\n⭐ Lambda 让策略切换灵活且简洁" << std::endl;
}

void demonstrateResourceManagement() {
    printSeparator("资源管理");

    std::cout << "使用 Lambda 自定义删除器：" << std::endl << std::endl;

    std::cout << "--- FILE* 的 RAII 包装 ---" << std::endl << std::endl;

    auto fileDeleter = [](FILE* fp) {
        if (fp) {
            std::cout << "  [Deleter] 关闭文件" << std::endl;
            // fclose(fp);  // 实际使用时取消注释
        }
    };

    std::cout << "auto fileDeleter = [](FILE* fp) {" << std::endl;
    std::cout << "    if (fp) fclose(fp);" << std::endl;
    std::cout << "};" << std::endl;
    std::cout << std::endl;
    std::cout << "std::unique_ptr<FILE, decltype(fileDeleter)> file;" << std::endl;

    std::cout << "\n--- 自定义资源的 RAII ---" << std::endl << std::endl;

    // 模拟资源句柄
    struct Handle { int id; };

    auto handleDeleter = [](Handle* h) {
        if (h) {
            std::cout << "  [Deleter] 释放 Handle " << h->id << std::endl;
            delete h;
        }
    };

    {
        std::unique_ptr<Handle, decltype(handleDeleter)> resource(
            new Handle{42}, handleDeleter);
        std::cout << "使用 Handle " << resource->id << std::endl;
        std::cout << "离开作用域..." << std::endl;
    }
    std::cout << "Handle 已自动释放" << std::endl;

    std::cout << "\n--- shared_ptr 的自定义删除器 ---" << std::endl << std::endl;

    {
        std::shared_ptr<Handle> sp(new Handle{100}, [](Handle* h) {
            std::cout << "  [shared_ptr Deleter] 释放 Handle " << h->id << std::endl;
            delete h;
        });
        std::cout << "使用 shared_ptr<Handle> " << sp->id << std::endl;
    }
    std::cout << "shared_ptr 已释放" << std::endl;

    std::cout << "\n⭐ Lambda 简化了自定义删除器的编写" << std::endl;
}

void demonstrateCallbacks() {
    printSeparator("回调机制");

    std::cout << "场景：异步操作的成功/失败回调" << std::endl << std::endl;

    class AsyncOperation {
    public:
        void execute(std::function<void(bool, const std::string&)> callback) {
            std::cout << "  执行异步操作..." << std::endl;

            // 模拟异步操作
            bool success = true;
            std::string result = success ? "操作成功" : "操作失败";

            callback(success, result);
        }

        void executeWithHandlers(
            std::function<void(const std::string&)> onSuccess,
            std::function<void(const std::string&)> onError) {

            std::cout << "  执行异步操作..." << std::endl;

            // 模拟
            bool success = true;
            if (success) {
                onSuccess("数据已获取");
            } else {
                onError("网络错误");
            }
        }
    };

    AsyncOperation op;

    std::cout << "--- 单一回调 ---" << std::endl << std::endl;

    op.execute([](bool success, const std::string& result) {
        if (success) {
            std::cout << "  ✅ " << result << std::endl;
        } else {
            std::cout << "  ❌ " << result << std::endl;
        }
    });

    std::cout << "\n--- 分离的成功/失败回调 ---" << std::endl << std::endl;

    op.executeWithHandlers(
        [](const std::string& data) {
            std::cout << "  成功回调: " << data << std::endl;
        },
        [](const std::string& error) {
            std::cout << "  错误回调: " << error << std::endl;
        }
    );

    std::cout << "\n⭐ Lambda 让回调代码更清晰" << std::endl;
}

void demonstrateDataTransform() {
    printSeparator("数据转换管道");

    std::cout << "使用 Lambda 链式处理数据：" << std::endl << std::endl;

    std::vector<int> data{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    std::cout << "原始数据: ";
    for (int n : data) std::cout << n << " ";
    std::cout << std::endl;

    // 过滤 → 变换 → 累积
    std::vector<int> evens;
    std::copy_if(data.begin(), data.end(), std::back_inserter(evens),
                 [](int n) { return n % 2 == 0; });

    std::vector<int> squared;
    std::transform(evens.begin(), evens.end(), std::back_inserter(squared),
                   [](int n) { return n * n; });

    int sum = std::accumulate(squared.begin(), squared.end(), 0,
                              [](int acc, int n) { return acc + n; });

    std::cout << "\n处理流程：" << std::endl;
    std::cout << "1. 过滤偶数: ";
    for (int n : evens) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "2. 平方: ";
    for (int n : squared) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "3. 求和: " << sum << std::endl;

    std::cout << "\n⭐ Lambda 让数据处理管道清晰易读" << std::endl;
}

void demonstrateConfigurableFactory() {
    printSeparator("可配置工厂");

    std::cout << "使用 Lambda 实现灵活的工厂函数：" << std::endl << std::endl;

    class Widget {
    public:
        explicit Widget(int id) : id_(id) {
            std::cout << "  创建 Widget " << id_ << std::endl;
        }
        int id() const { return id_; }
    private:
        int id_;
    };

    class WidgetFactory {
    public:
        using Creator = std::function<std::unique_ptr<Widget>()>;

        void registerCreator(const std::string& type, Creator creator) {
            creators_[type] = std::move(creator);
        }

        std::unique_ptr<Widget> create(const std::string& type) {
            auto it = creators_.find(type);
            if (it != creators_.end()) {
                return it->second();
            }
            return nullptr;
        }

    private:
        std::map<std::string, Creator> creators_;
    };

    WidgetFactory factory;

    // 注册创建函数
    factory.registerCreator("simple", []() {
        return std::make_unique<Widget>(1);
    });

    factory.registerCreator("complex", []() {
        return std::make_unique<Widget>(999);
    });

    int nextId = 100;
    factory.registerCreator("sequential", [&nextId]() {
        return std::make_unique<Widget>(nextId++);
    });

    std::cout << "--- 创建对象 ---" << std::endl << std::endl;

    auto w1 = factory.create("simple");
    auto w2 = factory.create("complex");
    auto w3 = factory.create("sequential");
    auto w4 = factory.create("sequential");

    std::cout << "\n⭐ Lambda 让工厂注册灵活可扩展" << std::endl;
}

void demonstrateLazyEvaluation() {
    printSeparator("延迟求值");

    std::cout << "使用 Lambda 实现延迟计算：" << std::endl << std::endl;

    template<typename T>
    class Lazy {
    public:
        explicit Lazy(std::function<T()> generator)
            : generator_(std::move(generator)) {}

        T& get() {
            if (!value_) {
                std::cout << "  [Lazy] 首次访问，执行计算" << std::endl;
                value_ = std::make_unique<T>(generator_());
            }
            return *value_;
        }

    private:
        std::function<T()> generator_;
        std::unique_ptr<T> value_;
    };

    Lazy<int> lazyValue([]() {
        std::cout << "  [Generator] 执行昂贵计算..." << std::endl;
        return 42 * 42;
    });

    std::cout << "创建 Lazy 对象（未计算）" << std::endl;
    std::cout << "\n第一次访问:" << std::endl;
    std::cout << "值: " << lazyValue.get() << std::endl;

    std::cout << "\n第二次访问（使用缓存）:" << std::endl;
    std::cout << "值: " << lazyValue.get() << std::endl;

    std::cout << "\n⭐ Lambda 让延迟求值实现简单" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("Lambda 实战最佳实践");

    std::cout << "✅ 实战技巧：" << std::endl << std::endl;

    std::cout << "1. 事件处理" << std::endl;
    std::cout << "   • 将事件处理逻辑就地定义" << std::endl;
    std::cout << "   • 捕获必要的上下文" << std::endl;
    std::cout << "   • 使用 std::function 存储回调" << std::endl;

    std::cout << "\n2. 设计模式" << std::endl;
    std::cout << "   • 策略模式：Lambda 作为策略" << std::endl;
    std::cout << "   • 观察者模式：Lambda 作为观察者" << std::endl;
    std::cout << "   • 工厂模式：Lambda 作为创建函数" << std::endl;

    std::cout << "\n3. 资源管理" << std::endl;
    std::cout << "   • unique_ptr/shared_ptr 的自定义删除器" << std::endl;
    std::cout << "   • RAII 包装器" << std::endl;

    std::cout << "\n4. 异步编程" << std::endl;
    std::cout << "   • 成功/失败回调" << std::endl;
    std::cout << "   • 延迟执行" << std::endl;
    std::cout << "   • 任务队列" << std::endl;

    std::cout << "\n5. 数据处理" << std::endl;
    std::cout << "   • 过滤、变换、累积" << std::endl;
    std::cout << "   • 管道式处理" << std::endl;
    std::cout << "   • 惰性求值" << std::endl;

    std::cout << "\n\n⚠️  注意事项：" << std::endl << std::endl;

    std::cout << "1. 捕获生命周期" << std::endl;
    std::cout << "   • 回调中小心引用捕获" << std::endl;
    std::cout << "   • 确保捕获的对象存活" << std::endl;

    std::cout << "\n2. 性能考虑" << std::endl;
    std::cout << "   • std::function 有开销" << std::endl;
    std::cout << "   • 考虑使用模板替代" << std::endl;

    std::cout << "\n3. 异常安全" << std::endl;
    std::cout << "   • Lambda 中的异常处理" << std::endl;
    std::cout << "   • noexcept 的使用" << std::endl;

    std::cout << "\n\n⭐ Lambda 让现代 C++ 更表达力、更灵活！" << std::endl;
}

int main() {
    std::cout << "=== C++11: Lambda 实战应用 ===" << std::endl;

    demonstrateEventHandling();
    demonstrateObserverPattern();
    demonstrateStrategyPattern();
    demonstrateResourceManagement();
    demonstrateCallbacks();
    demonstrateDataTransform();
    demonstrateConfigurableFactory();
    demonstrateLazyEvaluation();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. Lambda 简化事件处理代码" << std::endl;
    std::cout << "2. 设计模式中 Lambda 替代函数对象" << std::endl;
    std::cout << "3. unique_ptr/shared_ptr 自定义删除器" << std::endl;
    std::cout << "4. 回调机制的清晰实现" << std::endl;
    std::cout << "5. 数据处理管道式编程" << std::endl;
    std::cout << "6. 工厂模式的灵活扩展" << std::endl;
    std::cout << "7. 延迟求值和惰性计算" << std::endl;
    std::cout << "8. Lambda 是现代 C++ 实战的核心工具" << std::endl;

    return 0;
}
