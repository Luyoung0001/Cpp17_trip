/**
 * 示例: cpp11_lambda_3.cpp
 * 主题: Lambda 与 STL 算法
 *
 * 知识点:
 * - Lambda 在各种 STL 算法中的应用
 * - 排序与比较
 * - 查找与过滤
 * - 变换与累积
 * - 自定义谓词
 * - Lambda 的性能优势
 *
 * 编译运行:
 * make cpp11_lambda_3
 */

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <numeric>
#include <functional>
#include <map>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

template<typename T>
void printVector(const std::string& label, const std::vector<T>& vec) {
    std::cout << label << ": ";
    for (const auto& item : vec) {
        std::cout << item << " ";
    }
    std::cout << std::endl;
}

void demonstrateSorting() {
    printSeparator("排序算法");

    std::vector<int> numbers{5, 2, 8, 1, 9, 3, 7, 4, 6};
    printVector("原始", numbers);

    std::cout << "\n--- std::sort ---" << std::endl << std::endl;

    // 升序排序
    auto vec1 = numbers;
    std::sort(vec1.begin(), vec1.end(), [](int a, int b) {
        return a < b;
    });
    printVector("升序", vec1);

    // 降序排序
    auto vec2 = numbers;
    std::sort(vec2.begin(), vec2.end(), [](int a, int b) {
        return a > b;
    });
    printVector("降序", vec2);

    std::cout << "\n--- 复杂对象排序 ---" << std::endl << std::endl;

    struct Person {
        std::string name;
        int age;
    };

    std::vector<Person> people{
        {"Alice", 30}, {"Bob", 25}, {"Charlie", 35}, {"Diana", 28}
    };

    std::cout << "按年龄排序：" << std::endl;
    std::sort(people.begin(), people.end(),
              [](const Person& a, const Person& b) {
                  return a.age < b.age;
              });

    for (const auto& p : people) {
        std::cout << "  " << p.name << ": " << p.age << std::endl;
    }

    std::cout << "\n按名字排序：" << std::endl;
    std::sort(people.begin(), people.end(),
              [](const Person& a, const Person& b) {
                  return a.name < b.name;
              });

    for (const auto& p : people) {
        std::cout << "  " << p.name << ": " << p.age << std::endl;
    }

    std::cout << "\n--- std::stable_sort ---" << std::endl << std::endl;

    std::cout << "stable_sort 保持相等元素的相对顺序" << std::endl;
    std::cout << "用法与 sort 相同" << std::endl;
}

void demonstrateFinding() {
    printSeparator("查找算法");

    std::vector<int> numbers{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    printVector("数据", numbers);

    std::cout << "\n--- std::find_if ---" << std::endl << std::endl;

    // 查找第一个偶数
    auto it1 = std::find_if(numbers.begin(), numbers.end(),
                            [](int n) { return n % 2 == 0; });
    if (it1 != numbers.end()) {
        std::cout << "第一个偶数: " << *it1 << std::endl;
    }

    // 查找第一个大于 7 的数
    auto it2 = std::find_if(numbers.begin(), numbers.end(),
                            [](int n) { return n > 7; });
    if (it2 != numbers.end()) {
        std::cout << "第一个 > 7 的数: " << *it2 << std::endl;
    }

    std::cout << "\n--- std::find_if_not ---" << std::endl << std::endl;

    // 查找第一个非偶数
    auto it3 = std::find_if_not(numbers.begin(), numbers.end(),
                                [](int n) { return n % 2 == 0; });
    if (it3 != numbers.end()) {
        std::cout << "第一个非偶数: " << *it3 << std::endl;
    }

    std::cout << "\n--- std::any_of / all_of / none_of ---" << std::endl << std::endl;

    bool anyEven = std::any_of(numbers.begin(), numbers.end(),
                               [](int n) { return n % 2 == 0; });
    std::cout << "存在偶数: " << std::boolalpha << anyEven << std::endl;

    bool allPositive = std::all_of(numbers.begin(), numbers.end(),
                                   [](int n) { return n > 0; });
    std::cout << "全部为正: " << allPositive << std::endl;

    bool noneNegative = std::none_of(numbers.begin(), numbers.end(),
                                     [](int n) { return n < 0; });
    std::cout << "无负数: " << noneNegative << std::endl;

    std::cout << "\n--- 带捕获的查找 ---" << std::endl << std::endl;

    int threshold = 5;
    auto it4 = std::find_if(numbers.begin(), numbers.end(),
                            [threshold](int n) { return n > threshold; });
    if (it4 != numbers.end()) {
        std::cout << "第一个 > " << threshold << " 的数: " << *it4 << std::endl;
    }
}

void demonstrateCounting() {
    printSeparator("计数算法");

    std::vector<int> numbers{1, 2, 2, 3, 3, 3, 4, 4, 4, 4, 5};
    printVector("数据", numbers);

    std::cout << "\n--- std::count_if ---" << std::endl << std::endl;

    int evenCount = std::count_if(numbers.begin(), numbers.end(),
                                  [](int n) { return n % 2 == 0; });
    std::cout << "偶数个数: " << evenCount << std::endl;

    int threshold = 3;
    int gtCount = std::count_if(numbers.begin(), numbers.end(),
                                [threshold](int n) { return n > threshold; });
    std::cout << "大于 " << threshold << " 的个数: " << gtCount << std::endl;

    std::cout << "\n--- 统计字符串 ---" << std::endl << std::endl;

    std::vector<std::string> words{"apple", "banana", "cherry", "date", "elderberry"};

    int longWords = std::count_if(words.begin(), words.end(),
                                  [](const std::string& s) { return s.length() > 5; });
    std::cout << "长度 > 5 的单词数: " << longWords << std::endl;
}

void demonstrateTransform() {
    printSeparator("变换算法");

    std::vector<int> numbers{1, 2, 3, 4, 5};
    printVector("原始", numbers);

    std::cout << "\n--- std::transform (一元) ---" << std::endl << std::endl;

    // 平方
    std::vector<int> squared(numbers.size());
    std::transform(numbers.begin(), numbers.end(), squared.begin(),
                   [](int n) { return n * n; });
    printVector("平方", squared);

    // 翻倍
    std::vector<int> doubled(numbers.size());
    std::transform(numbers.begin(), numbers.end(), doubled.begin(),
                   [](int n) { return n * 2; });
    printVector("翻倍", doubled);

    std::cout << "\n--- std::transform (二元) ---" << std::endl << std::endl;

    std::vector<int> a{1, 2, 3, 4, 5};
    std::vector<int> b{10, 20, 30, 40, 50};
    std::vector<int> sum(5);

    std::transform(a.begin(), a.end(), b.begin(), sum.begin(),
                   [](int x, int y) { return x + y; });
    printVector("a + b", sum);

    std::cout << "\n--- 字符串变换 ---" << std::endl << std::endl;

    std::vector<std::string> words{"hello", "world", "cpp"};
    std::vector<std::string> upper(words.size());

    std::transform(words.begin(), words.end(), upper.begin(),
                   [](std::string s) {
                       for (char& c : s) c = std::toupper(c);
                       return s;
                   });

    std::cout << "大写: ";
    for (const auto& w : upper) std::cout << w << " ";
    std::cout << std::endl;
}

void demonstrateAccumulate() {
    printSeparator("累积算法");

    std::vector<int> numbers{1, 2, 3, 4, 5};
    printVector("数据", numbers);

    std::cout << "\n--- std::accumulate ---" << std::endl << std::endl;

    // 求和
    int sum = std::accumulate(numbers.begin(), numbers.end(), 0,
                              [](int acc, int n) { return acc + n; });
    std::cout << "求和: " << sum << std::endl;

    // 求积
    int product = std::accumulate(numbers.begin(), numbers.end(), 1,
                                  [](int acc, int n) { return acc * n; });
    std::cout << "求积: " << product << std::endl;

    // 平方和
    int sumSquares = std::accumulate(numbers.begin(), numbers.end(), 0,
                                     [](int acc, int n) { return acc + n * n; });
    std::cout << "平方和: " << sumSquares << std::endl;

    std::cout << "\n--- 字符串连接 ---" << std::endl << std::endl;

    std::vector<std::string> words{"Hello", "World", "C++"};
    std::string sentence = std::accumulate(
        words.begin(), words.end(), std::string{},
        [](const std::string& acc, const std::string& word) {
            return acc.empty() ? word : acc + " " + word;
        });
    std::cout << "连接: \"" << sentence << "\"" << std::endl;
}

void demonstrateFiltering() {
    printSeparator("过滤算法");

    std::vector<int> numbers{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    printVector("原始", numbers);

    std::cout << "\n--- std::copy_if ---" << std::endl << std::endl;

    std::vector<int> evens;
    std::copy_if(numbers.begin(), numbers.end(), std::back_inserter(evens),
                 [](int n) { return n % 2 == 0; });
    printVector("偶数", evens);

    std::vector<int> odds;
    std::copy_if(numbers.begin(), numbers.end(), std::back_inserter(odds),
                 [](int n) { return n % 2 != 0; });
    printVector("奇数", odds);

    std::cout << "\n--- std::remove_if + erase ---" << std::endl << std::endl;

    auto vec = numbers;
    auto newEnd = std::remove_if(vec.begin(), vec.end(),
                                 [](int n) { return n % 2 == 0; });
    vec.erase(newEnd, vec.end());
    printVector("移除偶数后", vec);

    std::cout << "\n--- std::partition ---" << std::endl << std::endl;

    auto vec2 = numbers;
    auto mid = std::partition(vec2.begin(), vec2.end(),
                              [](int n) { return n % 2 == 0; });
    printVector("分区后", vec2);
    std::cout << "分区点位置: " << std::distance(vec2.begin(), mid) << std::endl;
}

void demonstrateForEach() {
    printSeparator("遍历算法");

    std::vector<int> numbers{1, 2, 3, 4, 5};

    std::cout << "--- std::for_each ---" << std::endl << std::endl;

    std::cout << "打印每个元素: ";
    std::for_each(numbers.begin(), numbers.end(),
                  [](int n) { std::cout << n << " "; });
    std::cout << std::endl;

    std::cout << "\n修改每个元素 (引用捕获): ";
    std::for_each(numbers.begin(), numbers.end(),
                  [](int& n) { n *= 2; });
    for (int n : numbers) std::cout << n << " ";
    std::cout << std::endl;

    std::cout << "\n--- 带状态的 for_each ---" << std::endl << std::endl;

    int sum = 0;
    std::for_each(numbers.begin(), numbers.end(),
                  [&sum](int n) { sum += n; });
    std::cout << "累加结果: " << sum << std::endl;
}

void demonstratePracticalExample() {
    printSeparator("实际应用示例");

    std::cout << "场景：处理学生成绩" << std::endl << std::endl;

    struct Student {
        std::string name;
        int score;
    };

    std::vector<Student> students{
        {"Alice", 85}, {"Bob", 72}, {"Charlie", 90},
        {"Diana", 68}, {"Eve", 95}, {"Frank", 78}
    };

    // 1. 按成绩排序
    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b) {
                  return a.score > b.score;  // 降序
              });

    std::cout << "1. 成绩排名：" << std::endl;
    for (const auto& s : students) {
        std::cout << "   " << s.name << ": " << s.score << std::endl;
    }

    // 2. 计算平均分
    int total = std::accumulate(students.begin(), students.end(), 0,
                                [](int sum, const Student& s) {
                                    return sum + s.score;
                                });
    double avg = static_cast<double>(total) / students.size();
    std::cout << "\n2. 平均分: " << avg << std::endl;

    // 3. 统计及格人数
    int passCount = std::count_if(students.begin(), students.end(),
                                  [](const Student& s) { return s.score >= 60; });
    std::cout << "\n3. 及格人数: " << passCount << std::endl;

    // 4. 筛选优秀学生
    std::vector<Student> excellent;
    std::copy_if(students.begin(), students.end(), std::back_inserter(excellent),
                 [](const Student& s) { return s.score >= 90; });
    std::cout << "\n4. 优秀学生 (>=90)：" << std::endl;
    for (const auto& s : excellent) {
        std::cout << "   " << s.name << std::endl;
    }

    // 5. 提取姓名列表
    std::vector<std::string> names(students.size());
    std::transform(students.begin(), students.end(), names.begin(),
                   [](const Student& s) { return s.name; });
    std::cout << "\n5. 姓名列表: ";
    for (const auto& n : names) std::cout << n << " ";
    std::cout << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("Lambda 与 STL 最佳实践");

    std::cout << "✅ 推荐做法：" << std::endl << std::endl;

    std::cout << "1. 短小的 Lambda 写在算法调用处" << std::endl;
    std::cout << "   sort(v.begin(), v.end(), [](int a, int b) { return a > b; });" << std::endl;

    std::cout << "\n2. 复杂逻辑提取为命名函数" << std::endl;
    std::cout << "   auto complexPredicate = [](const Item& x) { ... };" << std::endl;
    std::cout << "   find_if(v.begin(), v.end(), complexPredicate);" << std::endl;

    std::cout << "\n3. 使用 const 引用避免拷贝" << std::endl;
    std::cout << "   [](const BigObject& obj) { return obj.value(); }" << std::endl;

    std::cout << "\n4. 利用捕获共享状态" << std::endl;
    std::cout << "   int sum = 0;" << std::endl;
    std::cout << "   for_each(v.begin(), v.end(), [&sum](int n) { sum += n; });" << std::endl;

    std::cout << "\n5. 返回值类型通常可以自动推导" << std::endl;
    std::cout << "   [](int n) { return n * n; }  // 推导为 int" << std::endl;

    std::cout << "\n\n⭐ Lambda 让 STL 算法更加强大和易用！" << std::endl;
}

int main() {
    std::cout << "=== C++11: Lambda 与 STL 算法 ===" << std::endl;

    demonstrateSorting();
    demonstrateFinding();
    demonstrateCounting();
    demonstrateTransform();
    demonstrateAccumulate();
    demonstrateFiltering();
    demonstrateForEach();
    demonstratePracticalExample();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. sort/stable_sort 使用 Lambda 自定义排序" << std::endl;
    std::cout << "2. find_if/any_of/all_of/none_of 使用 Lambda 谓词" << std::endl;
    std::cout << "3. count_if 统计满足条件的元素" << std::endl;
    std::cout << "4. transform 变换每个元素" << std::endl;
    std::cout << "5. accumulate 累积操作" << std::endl;
    std::cout << "6. copy_if/remove_if 过滤元素" << std::endl;
    std::cout << "7. for_each 遍历并操作元素" << std::endl;
    std::cout << "8. Lambda 让 STL 算法更简洁、更灵活" << std::endl;

    return 0;
}
