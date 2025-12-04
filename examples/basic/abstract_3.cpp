/**
 * 示例: basic_abstract_3.cpp
 * 主题: 模板方法模式
 *
 * 知识点:
 * - 模板方法模式的实现
 * - 使用抽象类定义算法骨架
 * - 钩子方法（Hook Method）
 * - 控制反转（Hollywood Principle）
 *
 * 编译运行:
 * make basic_abstract_3
 */

#include <iostream>
#include <string>
#include <vector>

// ========== 基本模板方法模式 ==========

// 抽象基类：定义算法骨架
class DataProcessor {
public:
    // 模板方法：定义算法的骨架（不能被重写）
    void process() {
        std::cout << "\n========== 开始数据处理 ==========" << std::endl;

        loadData();      // 步骤 1：加载数据
        validateData();  // 步骤 2：验证数据

        if (needsTransform()) {  // 钩子方法
            transformData();     // 步骤 3：转换数据（可选）
        }

        processData();   // 步骤 4：处理数据
        saveData();      // 步骤 5：保存数据

        std::cout << "========== 数据处理完成 ==========" << std::endl;
    }

    virtual ~DataProcessor() = default;

protected:
    // 抽象方法：子类必须实现
    virtual void loadData() = 0;
    virtual void processData() = 0;
    virtual void saveData() = 0;

    // 钩子方法：子类可以选择重写
    virtual bool needsTransform() const {
        return false;  // 默认不需要转换
    }

    virtual void transformData() {
        std::cout << "  [默认] 数据转换（无操作）" << std::endl;
    }

    // 具体方法：有默认实现，子类可以重写
    virtual void validateData() {
        std::cout << "  [默认] 验证数据" << std::endl;
    }
};

// 具体类：CSV 数据处理器
class CSVProcessor : public DataProcessor {
protected:
    virtual void loadData() override {
        std::cout << "  [CSV] 从 CSV 文件加载数据" << std::endl;
    }

    virtual void processData() override {
        std::cout << "  [CSV] 处理 CSV 数据" << std::endl;
    }

    virtual void saveData() override {
        std::cout << "  [CSV] 保存数据到 CSV 文件" << std::endl;
    }
};

// 具体类：JSON 数据处理器
class JSONProcessor : public DataProcessor {
protected:
    virtual void loadData() override {
        std::cout << "  [JSON] 从 JSON 文件加载数据" << std::endl;
    }

    virtual void validateData() override {
        std::cout << "  [JSON] 验证 JSON 格式" << std::endl;
    }

    virtual bool needsTransform() const override {
        return true;  // JSON 需要转换
    }

    virtual void transformData() override {
        std::cout << "  [JSON] 转换 JSON 结构" << std::endl;
    }

    virtual void processData() override {
        std::cout << "  [JSON] 处理 JSON 数据" << std::endl;
    }

    virtual void saveData() override {
        std::cout << "  [JSON] 保存数据到 JSON 文件" << std::endl;
    }
};

// ========== 游戏 AI 模板方法 ==========

class GameAI {
public:
    // 模板方法：AI 的回合
    void takeTurn() {
        std::cout << "\n--- " << getName() << " 的回合 ---" << std::endl;

        collectResources();
        buildStructures();
        buildUnits();
        attack();

        if (needsDefense()) {
            defend();
        }
    }

    virtual ~GameAI() = default;

protected:
    // 抽象方法
    virtual std::string getName() const = 0;
    virtual void buildStructures() = 0;
    virtual void buildUnits() = 0;
    virtual void attack() = 0;

    // 具体方法
    void collectResources() {
        std::cout << "  收集资源" << std::endl;
    }

    // 钩子方法
    virtual bool needsDefense() const {
        return false;
    }

    virtual void defend() {
        std::cout << "  防御" << std::endl;
    }
};

// 进攻型 AI
class AggressiveAI : public GameAI {
protected:
    virtual std::string getName() const override {
        return "进攻型 AI";
    }

    virtual void buildStructures() override {
        std::cout << "  建造兵营" << std::endl;
    }

    virtual void buildUnits() override {
        std::cout << "  大量生产攻击单位" << std::endl;
    }

    virtual void attack() override {
        std::cout << "  全力进攻敌人！" << std::endl;
    }
};

// 防守型 AI
class DefensiveAI : public GameAI {
protected:
    virtual std::string getName() const override {
        return "防守型 AI";
    }

    virtual void buildStructures() override {
        std::cout << "  建造防御塔" << std::endl;
    }

    virtual void buildUnits() override {
        std::cout << "  生产少量防御单位" << std::endl;
    }

    virtual void attack() override {
        std::cout << "  谨慎试探性进攻" << std::endl;
    }

    virtual bool needsDefense() const override {
        return true;  // 总是需要防御
    }

    virtual void defend() override {
        std::cout << "  加强防御阵地！" << std::endl;
    }
};

// ========== 测试框架模板方法 ==========

class TestCase {
public:
    // 模板方法：运行测试
    void run() {
        std::cout << "\n=== 运行测试: " << getName() << " ===" << std::endl;

        setUp();

        try {
            runTest();
            std::cout << "  ✓ 测试通过" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "  ✗ 测试失败: " << e.what() << std::endl;
        }

        tearDown();
    }

    virtual ~TestCase() = default;

protected:
    // 抽象方法
    virtual std::string getName() const = 0;
    virtual void runTest() = 0;

    // 钩子方法
    virtual void setUp() {
        std::cout << "  [setUp] 默认初始化" << std::endl;
    }

    virtual void tearDown() {
        std::cout << "  [tearDown] 默认清理" << std::endl;
    }
};

// 具体测试用例
class DatabaseTest : public TestCase {
protected:
    virtual std::string getName() const override {
        return "数据库连接测试";
    }

    virtual void setUp() override {
        std::cout << "  [setUp] 连接数据库" << std::endl;
    }

    virtual void runTest() override {
        std::cout << "  [runTest] 执行数据库查询" << std::endl;
        std::cout << "  [runTest] 验证查询结果" << std::endl;
    }

    virtual void tearDown() override {
        std::cout << "  [tearDown] 关闭数据库连接" << std::endl;
    }
};

class NetworkTest : public TestCase {
protected:
    virtual std::string getName() const override {
        return "网络通信测试";
    }

    virtual void setUp() override {
        std::cout << "  [setUp] 启动网络服务" << std::endl;
    }

    virtual void runTest() override {
        std::cout << "  [runTest] 发送网络请求" << std::endl;
        std::cout << "  [runTest] 验证响应" << std::endl;
    }

    virtual void tearDown() override {
        std::cout << "  [tearDown] 停止网络服务" << std::endl;
    }
};

// 演示基本数据处理
void demonstrateDataProcessing() {
    std::cout << "=== 数据处理模板方法 ===" << std::endl;

    CSVProcessor csvProc;
    csvProc.process();

    JSONProcessor jsonProc;
    jsonProc.process();
}

// 演示游戏 AI
void demonstrateGameAI() {
    std::cout << "\n\n=== 游戏 AI 模板方法 ===" << std::endl;

    AggressiveAI aggressive;
    aggressive.takeTurn();

    DefensiveAI defensive;
    defensive.takeTurn();
}

// 演示测试框架
void demonstrateTestFramework() {
    std::cout << "\n\n=== 测试框架模板方法 ===" << std::endl;

    std::vector<TestCase*> tests;
    tests.push_back(new DatabaseTest());
    tests.push_back(new NetworkTest());

    for (TestCase* test : tests) {
        test->run();
    }

    // 清理
    for (TestCase* test : tests) {
        delete test;
    }
}

// 设计原则
void showPrinciples() {
    std::cout << "\n\n=== 模板方法模式原则 ===" << std::endl << std::endl;

    std::cout << "定义：" << std::endl;
    std::cout << "  在基类中定义算法的骨架，将一些步骤延迟到子类实现" << std::endl;

    std::cout << "\n组成部分：" << std::endl;
    std::cout << "1. 模板方法（非虚）：定义算法骨架，调用其他方法" << std::endl;
    std::cout << "2. 抽象方法（纯虚）：子类必须实现" << std::endl;
    std::cout << "3. 具体方法（虚）：有默认实现，子类可以重写" << std::endl;
    std::cout << "4. 钩子方法（虚）：提供可选的扩展点" << std::endl;

    std::cout << "\n优点：" << std::endl;
    std::cout << "1. 代码复用：公共代码在基类，避免重复" << std::endl;
    std::cout << "2. 控制反转：父类调用子类操作（好莱坞原则）" << std::endl;
    std::cout << "3. 扩展灵活：只需重写部分方法" << std::endl;
    std::cout << "4. 符合开闭原则：对扩展开放，对修改关闭" << std::endl;

    std::cout << "\n缺点：" << std::endl;
    std::cout << "1. 增加类的数量" << std::endl;
    std::cout << "2. 继承带来的紧耦合" << std::endl;
    std::cout << "3. 阅读代码需要跳转多个类" << std::endl;

    std::cout << "\n使用场景：" << std::endl;
    std::cout << "1. 多个类有相似的算法结构" << std::endl;
    std::cout << "2. 需要控制子类的扩展点" << std::endl;
    std::cout << "3. 提取公共行为到父类" << std::endl;
    std::cout << "4. 框架设计（如测试框架、游戏引擎等）" << std::endl;
}

int main() {
    std::cout << "=== 模板方法模式 ===" << std::endl << std::endl;

    demonstrateDataProcessing();
    demonstrateGameAI();
    demonstrateTestFramework();
    showPrinciples();

    std::cout << "\n\n=== 知识点总结 ===" << std::endl;
    std::cout << "1. 模板方法定义算法骨架，具体步骤由子类实现" << std::endl;
    std::cout << "2. 模板方法通常是非虚的，不允许子类重写" << std::endl;
    std::cout << "3. 抽象方法必须由子类实现" << std::endl;
    std::cout << "4. 钩子方法提供可选的扩展点" << std::endl;
    std::cout << "5. 实现了好莱坞原则：Don't call us, we'll call you" << std::endl;
    std::cout << "6. 是一种代码复用的重要技术" << std::endl;

    return 0;
}
