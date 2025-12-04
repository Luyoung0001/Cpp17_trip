/**
 * 示例: cpp11_misc_4.cpp
 * 主题: 其他特性 - chrono 时间库
 *
 * 知识点:
 * - duration 时间段
 * - time_point 时间点
 * - 时钟类型
 * - 时间单位转换
 * - 计时器实现
 * - 休眠函数
 * - 字面量后缀
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_misc_4
 */

#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <iomanip>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("chrono 时间库基础");

    std::cout << "C++11 chrono 库:" << std::endl;
    std::cout << "• <chrono> 头文件" << std::endl;
    std::cout << "• 类型安全的时间表示" << std::endl;
    std::cout << "• duration (时间段)" << std::endl;
    std::cout << "• time_point (时间点)" << std::endl;
    std::cout << "• clock (时钟)" << std::endl;

    std::cout << "\n--- 命名空间 ---" << std::endl << std::endl;

    std::cout << "std::chrono::duration" << std::endl;
    std::cout << "std::chrono::time_point" << std::endl;
    std::cout << "std::chrono::system_clock" << std::endl;
    std::cout << "std::chrono::steady_clock" << std::endl;
    std::cout << "std::chrono::high_resolution_clock" << std::endl;
}

// ============ duration 时间段 ============

void demonstrateDuration() {
    printSeparator("duration 时间段");

    using namespace std::chrono;

    std::cout << "--- 预定义 duration 类型 ---" << std::endl << std::endl;

    std::cout << "nanoseconds  (纳秒)" << std::endl;
    std::cout << "microseconds (微秒)" << std::endl;
    std::cout << "milliseconds (毫秒)" << std::endl;
    std::cout << "seconds      (秒)" << std::endl;
    std::cout << "minutes      (分钟)" << std::endl;
    std::cout << "hours        (小时)" << std::endl;

    std::cout << "\n--- 创建 duration ---" << std::endl << std::endl;

    seconds sec(10);
    milliseconds ms(1500);
    hours h(2);

    std::cout << "seconds(10): " << sec.count() << " 秒" << std::endl;
    std::cout << "milliseconds(1500): " << ms.count() << " 毫秒" << std::endl;
    std::cout << "hours(2): " << h.count() << " 小时" << std::endl;

    std::cout << "\n--- 单位转换 ---" << std::endl << std::endl;

    auto ms_from_sec = duration_cast<milliseconds>(sec);
    std::cout << "10 秒 = " << ms_from_sec.count() << " 毫秒" << std::endl;

    auto sec_from_h = duration_cast<seconds>(h);
    std::cout << "2 小时 = " << sec_from_h.count() << " 秒" << std::endl;

    std::cout << "\n--- 算术运算 ---" << std::endl << std::endl;

    auto total = seconds(30) + milliseconds(500);
    std::cout << "30秒 + 500毫秒 = " << duration_cast<milliseconds>(total).count()
              << " 毫秒" << std::endl;

    auto diff = minutes(5) - seconds(120);
    std::cout << "5分钟 - 120秒 = " << duration_cast<seconds>(diff).count()
              << " 秒" << std::endl;
}

// ============ 时钟类型 ============

void demonstrateClocks() {
    printSeparator("时钟类型");

    using namespace std::chrono;

    std::cout << "--- system_clock ---" << std::endl << std::endl;

    std::cout << "• 系统时间（墙钟）" << std::endl;
    std::cout << "• 可以转换为 time_t" << std::endl;
    std::cout << "• 可能受系统时间调整影响" << std::endl;

    auto now = system_clock::now();
    auto time_t_now = system_clock::to_time_t(now);
    std::cout << "当前时间: " << std::ctime(&time_t_now);

    std::cout << "\n--- steady_clock ---" << std::endl << std::endl;

    std::cout << "• 单调递增时钟" << std::endl;
    std::cout << "• 不受系统时间调整影响" << std::endl;
    std::cout << "• 适合测量时间间隔" << std::endl;

    std::cout << "\n--- high_resolution_clock ---" << std::endl << std::endl;

    std::cout << "• 最高精度时钟" << std::endl;
    std::cout << "• 通常是 steady_clock 或 system_clock 的别名" << std::endl;

    std::cout << "\n推荐: 计时用 steady_clock，日期用 system_clock" << std::endl;
}

// ============ 计时器 ============

void demonstrateTimer() {
    printSeparator("计时器");

    using namespace std::chrono;

    std::cout << "--- 测量代码执行时间 ---" << std::endl << std::endl;

    auto start = steady_clock::now();

    // 模拟工作
    int sum = 0;
    for (int i = 0; i < 1000000; ++i) {
        sum += i;
    }

    auto end = steady_clock::now();
    auto duration = duration_cast<microseconds>(end - start);

    std::cout << "计算 1 到 1000000 的和" << std::endl;
    std::cout << "结果: " << sum << std::endl;
    std::cout << "耗时: " << duration.count() << " 微秒" << std::endl;

    std::cout << "\n--- 毫秒精度 ---" << std::endl << std::endl;

    start = steady_clock::now();
    std::this_thread::sleep_for(milliseconds(100));
    end = steady_clock::now();

    auto ms = duration_cast<milliseconds>(end - start);
    std::cout << "sleep_for(100ms) 实际耗时: " << ms.count() << " 毫秒" << std::endl;
}

// ============ 休眠函数 ============

void demonstrateSleep() {
    printSeparator("休眠函数");

    using namespace std::chrono;

    std::cout << "--- sleep_for ---" << std::endl << std::endl;

    std::cout << "std::this_thread::sleep_for(milliseconds(100));" << std::endl;
    std::cout << "休眠 100 毫秒..." << std::endl;

    auto start = steady_clock::now();
    std::this_thread::sleep_for(milliseconds(100));
    auto end = steady_clock::now();

    std::cout << "实际耗时: " << duration_cast<milliseconds>(end - start).count()
              << " 毫秒" << std::endl;

    std::cout << "\n--- sleep_until ---" << std::endl << std::endl;

    std::cout << "std::this_thread::sleep_until(time_point);" << std::endl;
    std::cout << "休眠到指定时间点..." << std::endl;

    auto wake_time = steady_clock::now() + milliseconds(50);
    start = steady_clock::now();
    std::this_thread::sleep_until(wake_time);
    end = steady_clock::now();

    std::cout << "实际耗时: " << duration_cast<milliseconds>(end - start).count()
              << " 毫秒" << std::endl;
}

// ============ 实际应用 ============

class Timer {
public:
    void start() {
        start_ = std::chrono::steady_clock::now();
    }

    void stop() {
        end_ = std::chrono::steady_clock::now();
    }

    double elapsedMilliseconds() const {
        return std::chrono::duration<double, std::milli>(end_ - start_).count();
    }

    double elapsedSeconds() const {
        return std::chrono::duration<double>(end_ - start_).count();
    }

private:
    std::chrono::steady_clock::time_point start_;
    std::chrono::steady_clock::time_point end_;
};

void demonstratePracticalTimer() {
    printSeparator("实际应用：计时器类");

    Timer timer;

    std::cout << "--- Timer 类使用 ---" << std::endl << std::endl;

    timer.start();

    // 模拟工作
    volatile int x = 0;
    for (int i = 0; i < 10000000; ++i) {
        x += i;
    }

    timer.stop();

    std::cout << "耗时: " << std::fixed << std::setprecision(3)
              << timer.elapsedMilliseconds() << " ms" << std::endl;
    std::cout << "耗时: " << timer.elapsedSeconds() << " s" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 计时用 steady_clock" << std::endl;
    std::cout << "   不受系统时间影响" << std::endl;

    std::cout << "\n2. 使用 duration_cast 转换" << std::endl;
    std::cout << "   明确单位转换" << std::endl;

    std::cout << "\n3. 使用预定义类型" << std::endl;
    std::cout << "   seconds, milliseconds 等" << std::endl;

    std::cout << "\n4. count() 获取数值" << std::endl;
    std::cout << "   duration 是类型安全的" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. duration_cast 向下取整" << std::endl;
    std::cout << "   可能损失精度" << std::endl;

    std::cout << "\n2. system_clock 可能跳变" << std::endl;
    std::cout << "   NTP 同步时" << std::endl;

    std::cout << "\n3. sleep 不保证精确" << std::endl;
    std::cout << "   可能稍长" << std::endl;

    std::cout << "\nchrono：类型安全的时间处理！" << std::endl;
}

int main() {
    std::cout << "=== C++11: chrono 时间库 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateDuration();
    demonstrateClocks();
    demonstrateTimer();
    demonstrateSleep();
    demonstratePracticalTimer();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. duration 表示时间段" << std::endl;
    std::cout << "2. time_point 表示时间点" << std::endl;
    std::cout << "3. steady_clock 适合计时" << std::endl;
    std::cout << "4. system_clock 获取当前时间" << std::endl;
    std::cout << "5. duration_cast 单位转换" << std::endl;
    std::cout << "6. sleep_for 休眠" << std::endl;
    std::cout << "\nchrono：现代时间处理方案！" << std::endl;

    return 0;
}
