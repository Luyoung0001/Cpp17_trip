/**
 * 示例: cpp11_misc_3.cpp
 * 主题: 其他特性 - random 随机数库
 *
 * 知识点:
 * - 随机数引擎
 * - 随机数分布
 * - std::random_device
 * - 均匀分布
 * - 正态分布
 * - 种子设置
 * - 与 rand() 的区别
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_misc_3
 */

#include <iostream>
#include <random>
#include <string>
#include <vector>
#include <map>
#include <iomanip>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("随机数库基础");

    std::cout << "C++11 随机数库:" << std::endl;
    std::cout << "• <random> 头文件" << std::endl;
    std::cout << "• 分离引擎和分布" << std::endl;
    std::cout << "• 高质量随机数" << std::endl;
    std::cout << "• 可预测和可重现" << std::endl;

    std::cout << "\n--- 架构 ---" << std::endl << std::endl;

    std::cout << "引擎 (Engine): 产生原始随机数" << std::endl;
    std::cout << "  • mt19937 (梅森旋转)" << std::endl;
    std::cout << "  • default_random_engine" << std::endl;
    std::cout << "  • random_device (真随机)" << std::endl;

    std::cout << "\n分布 (Distribution): 转换为特定范围/形状" << std::endl;
    std::cout << "  • uniform_int_distribution" << std::endl;
    std::cout << "  • uniform_real_distribution" << std::endl;
    std::cout << "  • normal_distribution" << std::endl;
}

// ============ 随机数引擎 ============

void demonstrateEngines() {
    printSeparator("随机数引擎");

    std::cout << "--- mt19937 (梅森旋转) ---" << std::endl << std::endl;

    std::mt19937 gen1(42);  // 固定种子
    std::cout << "mt19937(42) 前 5 个数:" << std::endl;
    for (int i = 0; i < 5; ++i) {
        std::cout << "  " << gen1() << std::endl;
    }

    std::cout << "\n--- random_device (真随机) ---" << std::endl << std::endl;

    std::random_device rd;
    std::cout << "random_device 前 3 个数:" << std::endl;
    for (int i = 0; i < 3; ++i) {
        std::cout << "  " << rd() << std::endl;
    }

    std::cout << "\n--- 推荐做法 ---" << std::endl << std::endl;

    std::cout << "std::random_device rd;" << std::endl;
    std::cout << "std::mt19937 gen(rd());  // 用真随机数作种子" << std::endl;

    std::cout << "\nmt19937 快速且质量高，用 random_device 播种" << std::endl;
}

// ============ 均匀分布 ============

void demonstrateUniform() {
    printSeparator("均匀分布");

    std::random_device rd;
    std::mt19937 gen(rd());

    std::cout << "--- 整数均匀分布 ---" << std::endl << std::endl;

    std::uniform_int_distribution<int> dice(1, 6);

    std::cout << "掷骰子 10 次:" << std::endl;
    for (int i = 0; i < 10; ++i) {
        std::cout << dice(gen) << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- 实数均匀分布 ---" << std::endl << std::endl;

    std::uniform_real_distribution<double> real_dist(0.0, 1.0);

    std::cout << "[0.0, 1.0) 随机数:" << std::endl;
    for (int i = 0; i < 5; ++i) {
        std::cout << "  " << std::fixed << std::setprecision(4)
                  << real_dist(gen) << std::endl;
    }

    std::cout << "\n--- 统计分布 ---" << std::endl << std::endl;

    std::uniform_int_distribution<int> dist(1, 6);
    std::map<int, int> histogram;

    for (int i = 0; i < 10000; ++i) {
        ++histogram[dist(gen)];
    }

    std::cout << "10000 次掷骰分布:" << std::endl;
    for (const auto& p : histogram) {
        std::cout << p.first << ": " << std::string(p.second / 100, '*') << std::endl;
    }
}

// ============ 正态分布 ============

void demonstrateNormal() {
    printSeparator("正态分布");

    std::random_device rd;
    std::mt19937 gen(rd());

    std::normal_distribution<double> dist(100.0, 15.0);  // 均值 100，标准差 15

    std::cout << "正态分布 (μ=100, σ=15)" << std::endl;
    std::cout << "模拟 IQ 分数:" << std::endl << std::endl;

    std::map<int, int> histogram;
    for (int i = 0; i < 10000; ++i) {
        int value = static_cast<int>(dist(gen));
        int bucket = (value / 10) * 10;
        ++histogram[bucket];
    }

    for (const auto& p : histogram) {
        if (p.first >= 50 && p.first <= 150) {
            std::cout << std::setw(3) << p.first << ": "
                      << std::string(p.second / 50, '*') << std::endl;
        }
    }
}

// ============ 其他分布 ============

void demonstrateOtherDistributions() {
    printSeparator("其他分布");

    std::random_device rd;
    std::mt19937 gen(rd());

    std::cout << "--- bernoulli_distribution (伯努利) ---" << std::endl << std::endl;

    std::bernoulli_distribution coin(0.5);  // 50% 概率
    int heads = 0;
    for (int i = 0; i < 100; ++i) {
        if (coin(gen)) ++heads;
    }
    std::cout << "抛硬币 100 次，正面: " << heads << " 次" << std::endl;

    std::cout << "\n--- poisson_distribution (泊松) ---" << std::endl << std::endl;

    std::poisson_distribution<int> arrivals(4.0);  // 平均 4
    std::cout << "每小时到达人数 (10 小时): ";
    for (int i = 0; i < 10; ++i) {
        std::cout << arrivals(gen) << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- discrete_distribution (离散) ---" << std::endl << std::endl;

    std::discrete_distribution<int> weighted({1, 2, 3, 4});  // 权重
    std::map<int, int> counts;
    for (int i = 0; i < 1000; ++i) {
        ++counts[weighted(gen)];
    }

    std::cout << "加权随机 (权重 1:2:3:4):" << std::endl;
    for (const auto& p : counts) {
        std::cout << "  " << p.first << ": " << p.second << std::endl;
    }
}

// ============ 洗牌 ============

void demonstrateShuffle() {
    printSeparator("洗牌算法");

    std::random_device rd;
    std::mt19937 gen(rd());

    std::vector<int> cards(10);
    for (int i = 0; i < 10; ++i) {
        cards[i] = i + 1;
    }

    std::cout << "原始顺序: ";
    for (int c : cards) std::cout << c << " ";
    std::cout << std::endl;

    std::shuffle(cards.begin(), cards.end(), gen);

    std::cout << "洗牌后: ";
    for (int c : cards) std::cout << c << " ";
    std::cout << std::endl;

    std::cout << "\nstd::shuffle 使用现代随机数引擎" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 使用 random_device 播种" << std::endl;
    std::cout << "   std::mt19937 gen(std::random_device{}());" << std::endl;

    std::cout << "\n2. 引擎和分布分开" << std::endl;
    std::cout << "   引擎重用，分布按需创建" << std::endl;

    std::cout << "\n3. 避免使用 rand()" << std::endl;
    std::cout << "   质量差，范围限制" << std::endl;

    std::cout << "\n4. 需要可重现时用固定种子" << std::endl;
    std::cout << "   测试和调试场景" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. random_device 可能较慢" << std::endl;
    std::cout << "   只用于播种" << std::endl;

    std::cout << "\n2. 某些平台 random_device 不是真随机" << std::endl;
    std::cout << "   Windows MinGW 等" << std::endl;

    std::cout << "\n3. 不要频繁重新播种" << std::endl;
    std::cout << "   影响随机性" << std::endl;

    std::cout << "\n<random> 比 rand() 更好的选择！" << std::endl;
}

int main() {
    std::cout << "=== C++11: random 随机数库 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateEngines();
    demonstrateUniform();
    demonstrateNormal();
    demonstrateOtherDistributions();
    demonstrateShuffle();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. 引擎 + 分布架构" << std::endl;
    std::cout << "2. mt19937 是首选引擎" << std::endl;
    std::cout << "3. random_device 提供种子" << std::endl;
    std::cout << "4. 均匀、正态等多种分布" << std::endl;
    std::cout << "5. std::shuffle 洗牌" << std::endl;
    std::cout << "6. 避免使用 rand()" << std::endl;
    std::cout << "\nrandom：现代随机数生成！" << std::endl;

    return 0;
}
