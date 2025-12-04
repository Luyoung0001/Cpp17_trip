/**
 * 示例: basic_abstract_2.cpp
 * 主题: 接口类设计模式
 *
 * 知识点:
 * - 使用抽象类定义接口
 * - 依赖倒置原则（DIP）
 * - 面向接口编程
 * - 策略模式的实现
 *
 * 编译运行:
 * make basic_abstract_2
 */

#include <iostream>
#include <string>
#include <vector>
#include <memory>

// ========== 接口定义 ==========

// 日志接口
class ILogger {
public:
    virtual void log(const std::string& message) = 0;
    virtual void error(const std::string& message) = 0;
    virtual ~ILogger() = default;
};

// 控制台日志实现
class ConsoleLogger : public ILogger {
public:
    virtual void log(const std::string& message) override {
        std::cout << "[INFO] " << message << std::endl;
    }

    virtual void error(const std::string& message) override {
        std::cerr << "[ERROR] " << message << std::endl;
    }
};

// 文件日志实现
class FileLogger : public ILogger {
public:
    FileLogger(const std::string& filename) : filename_(filename) {
        std::cout << "FileLogger: 打开文件 " << filename_ << std::endl;
    }

    virtual void log(const std::string& message) override {
        std::cout << "[FILE] " << filename_ << ": " << message << std::endl;
    }

    virtual void error(const std::string& message) override {
        std::cout << "[FILE ERROR] " << filename_ << ": " << message << std::endl;
    }

    ~FileLogger() {
        std::cout << "FileLogger: 关闭文件 " << filename_ << std::endl;
    }

private:
    std::string filename_;
};

// 空日志实现（Null Object 模式）
class NullLogger : public ILogger {
public:
    virtual void log(const std::string&) override {
        // 什么都不做
    }

    virtual void error(const std::string&) override {
        // 什么都不做
    }
};

// ========== 策略模式：排序接口 ==========

class ISortStrategy {
public:
    virtual void sort(std::vector<int>& data) = 0;
    virtual std::string getName() const = 0;
    virtual ~ISortStrategy() = default;
};

// 冒泡排序
class BubbleSort : public ISortStrategy {
public:
    virtual void sort(std::vector<int>& data) override {
        std::cout << "使用冒泡排序..." << std::endl;
        int n = data.size();
        for (int i = 0; i < n - 1; ++i) {
            for (int j = 0; j < n - i - 1; ++j) {
                if (data[j] > data[j + 1]) {
                    std::swap(data[j], data[j + 1]);
                }
            }
        }
    }

    virtual std::string getName() const override {
        return "冒泡排序";
    }
};

// 快速排序（简化版）
class QuickSort : public ISortStrategy {
public:
    virtual void sort(std::vector<int>& data) override {
        std::cout << "使用快速排序..." << std::endl;
        quickSort(data, 0, data.size() - 1);
    }

    virtual std::string getName() const override {
        return "快速排序";
    }

private:
    void quickSort(std::vector<int>& arr, int low, int high) {
        if (low < high) {
            int pi = partition(arr, low, high);
            quickSort(arr, low, pi - 1);
            quickSort(arr, pi + 1, high);
        }
    }

    int partition(std::vector<int>& arr, int low, int high) {
        int pivot = arr[high];
        int i = low - 1;
        for (int j = low; j < high; ++j) {
            if (arr[j] < pivot) {
                ++i;
                std::swap(arr[i], arr[j]);
            }
        }
        std::swap(arr[i + 1], arr[high]);
        return i + 1;
    }
};

// 数据处理器（使用策略模式）
class DataProcessor {
public:
    DataProcessor(ISortStrategy* strategy) : strategy_(strategy) {}

    void setStrategy(ISortStrategy* strategy) {
        strategy_ = strategy;
    }

    void process(std::vector<int>& data) {
        std::cout << "\n使用策略: " << strategy_->getName() << std::endl;
        strategy_->sort(data);
    }

private:
    ISortStrategy* strategy_;
};

// ========== 支付接口示例 ==========

class IPayment {
public:
    virtual bool pay(double amount) = 0;
    virtual std::string getPaymentMethod() const = 0;
    virtual ~IPayment() = default;
};

class CreditCardPayment : public IPayment {
public:
    CreditCardPayment(const std::string& cardNumber)
        : cardNumber_(cardNumber) {}

    virtual bool pay(double amount) override {
        std::cout << "使用信用卡支付 $" << amount << std::endl;
        std::cout << "卡号: ****" << cardNumber_.substr(cardNumber_.length() - 4) << std::endl;
        return true;
    }

    virtual std::string getPaymentMethod() const override {
        return "信用卡";
    }

private:
    std::string cardNumber_;
};

class PayPalPayment : public IPayment {
public:
    PayPalPayment(const std::string& email) : email_(email) {}

    virtual bool pay(double amount) override {
        std::cout << "使用 PayPal 支付 $" << amount << std::endl;
        std::cout << "账户: " << email_ << std::endl;
        return true;
    }

    virtual std::string getPaymentMethod() const override {
        return "PayPal";
    }

private:
    std::string email_;
};

class CashPayment : public IPayment {
public:
    virtual bool pay(double amount) override {
        std::cout << "现金支付 $" << amount << std::endl;
        return true;
    }

    virtual std::string getPaymentMethod() const override {
        return "现金";
    }
};

// 订单系统（依赖接口而不是具体实现）
class Order {
public:
    Order(double amount, ILogger* logger)
        : amount_(amount), logger_(logger), payment_(nullptr) {}

    void setPayment(IPayment* payment) {
        payment_ = payment;
    }

    bool checkout() {
        if (!payment_) {
            logger_->error("未设置支付方式");
            return false;
        }

        logger_->log("开始结账，金额: $" + std::to_string(amount_));
        logger_->log("支付方式: " + payment_->getPaymentMethod());

        bool result = payment_->pay(amount_);

        if (result) {
            logger_->log("支付成功！");
        } else {
            logger_->error("支付失败！");
        }

        return result;
    }

private:
    double amount_;
    ILogger* logger_;
    IPayment* payment_;
};

// 演示日志接口
void demonstrateLogger() {
    std::cout << "=== 日志接口演示 ===" << std::endl << std::endl;

    ConsoleLogger consoleLogger;
    FileLogger fileLogger("app.log");
    NullLogger nullLogger;

    ILogger* loggers[] = {&consoleLogger, &fileLogger, &nullLogger};
    const char* names[] = {"控制台日志", "文件日志", "空日志"};

    for (int i = 0; i < 3; ++i) {
        std::cout << "--- " << names[i] << " ---" << std::endl;
        loggers[i]->log("这是一条信息");
        loggers[i]->error("这是一条错误");
        std::cout << std::endl;
    }
}

// 演示策略模式
void demonstrateSortStrategy() {
    std::cout << "\n=== 策略模式：排序 ===" << std::endl << std::endl;

    std::vector<int> data1 = {64, 34, 25, 12, 22, 11, 90};
    std::vector<int> data2 = data1;  // 复制一份

    BubbleSort bubbleSort;
    QuickSort quickSort;

    DataProcessor processor(&bubbleSort);

    // 使用冒泡排序
    processor.process(data1);
    std::cout << "排序结果: ";
    for (int num : data1) std::cout << num << " ";
    std::cout << std::endl;

    // 运行时切换策略
    processor.setStrategy(&quickSort);
    processor.process(data2);
    std::cout << "排序结果: ";
    for (int num : data2) std::cout << num << " ";
    std::cout << std::endl;
}

// 演示支付接口
void demonstratePayment() {
    std::cout << "\n\n=== 支付接口演示 ===" << std::endl << std::endl;

    ConsoleLogger logger;

    // 订单 1：使用信用卡
    std::cout << "--- 订单 1 ---" << std::endl;
    Order order1(99.99, &logger);
    CreditCardPayment creditCard("1234567890123456");
    order1.setPayment(&creditCard);
    order1.checkout();

    // 订单 2：使用 PayPal
    std::cout << "\n--- 订单 2 ---" << std::endl;
    Order order2(49.99, &logger);
    PayPalPayment paypal("user@example.com");
    order2.setPayment(&paypal);
    order2.checkout();

    // 订单 3：使用现金
    std::cout << "\n--- 订单 3 ---" << std::endl;
    Order order3(29.99, &logger);
    CashPayment cash;
    order3.setPayment(&cash);
    order3.checkout();

    // 订单 4：未设置支付方式
    std::cout << "\n--- 订单 4（错误示例） ---" << std::endl;
    Order order4(19.99, &logger);
    order4.checkout();  // 失败
}

// 接口设计原则
void showPrinciples() {
    std::cout << "\n\n=== 接口设计原则 ===" << std::endl << std::endl;

    std::cout << "1. 依赖倒置原则（DIP）：" << std::endl;
    std::cout << "   - 高层模块不应依赖低层模块，都应依赖抽象" << std::endl;
    std::cout << "   - 抽象不应依赖细节，细节应依赖抽象" << std::endl;

    std::cout << "\n2. 接口隔离原则（ISP）：" << std::endl;
    std::cout << "   - 客户端不应被迫依赖它不使用的方法" << std::endl;
    std::cout << "   - 接口应该小而专注" << std::endl;

    std::cout << "\n3. 开闭原则（OCP）：" << std::endl;
    std::cout << "   - 对扩展开放，对修改关闭" << std::endl;
    std::cout << "   - 通过接口可以轻松添加新实现" << std::endl;

    std::cout << "\n4. 接口设计技巧：" << std::endl;
    std::cout << "   - 使用纯虚函数定义接口" << std::endl;
    std::cout << "   - 接口命名通常以 I 开头（如 ILogger）" << std::endl;
    std::cout << "   - 提供虚析构函数" << std::endl;
    std::cout << "   - 接口应该稳定，避免频繁修改" << std::endl;
    std::cout << "   - 一个类可以实现多个接口" << std::endl;
}

int main() {
    std::cout << "=== 接口类设计模式 ===" << std::endl << std::endl;

    demonstrateLogger();
    demonstrateSortStrategy();
    demonstratePayment();
    showPrinciples();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 接口定义行为契约，不关心实现细节" << std::endl;
    std::cout << "2. 使用纯虚函数创建接口类" << std::endl;
    std::cout << "3. 策略模式允许运行时切换算法" << std::endl;
    std::cout << "4. 依赖接口而不是具体实现（DIP）" << std::endl;
    std::cout << "5. 接口提高代码的可测试性和可维护性" << std::endl;
    std::cout << "6. Null Object 模式可以避免空指针检查" << std::endl;

    return 0;
}
