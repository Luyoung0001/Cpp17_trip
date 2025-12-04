/**
 * 示例: cpp14_constexpr_3.cpp
 * 主题: 编译期算法实现
 *
 * 知识点:
 * - 编译期排序
 * - 编译期查找
 * - 编译期字符串处理
 * - 编译期数学
 * - 算法复杂度
 * - 最佳实践
 *
 * 编译运行:
 * make cpp14_constexpr_3
 */

#include <iostream>
#include <array>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

// ============ 编译期排序 ============

template<typename T, std::size_t N>
constexpr std::array<T, N> bubble_sort(std::array<T, N> arr) {
    for (std::size_t i = 0; i < N; ++i) {
        for (std::size_t j = 0; j < N - 1 - i; ++j) {
            if (arr[j] > arr[j + 1]) {
                T temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
    return arr;
}

void demonstrateSort() {
    printSeparator("编译期排序");

    constexpr std::array<int, 8> unsorted = {5, 2, 8, 1, 9, 3, 7, 4};
    constexpr auto sorted = bubble_sort(unsorted);

    std::cout << "原始: ";
    for (auto x : unsorted) std::cout << x << " ";
    std::cout << "\n排序: ";
    for (auto x : sorted) std::cout << x << " ";
    std::cout << "\n\n编译期冒泡排序" << std::endl;
}

// ============ 编译期查找 ============

template<typename T, std::size_t N>
constexpr int binary_search(const std::array<T, N>& arr, T value) {
    int left = 0, right = N - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == value) return mid;
        if (arr[mid] < value) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

void demonstrateSearch() {
    printSeparator("编译期查找");

    constexpr std::array<int, 7> arr = {1, 3, 5, 7, 9, 11, 13};
    constexpr int idx = binary_search(arr, 7);

    std::cout << "数组: ";
    for (auto x : arr) std::cout << x << " ";
    std::cout << "\n查找 7: 索引 " << idx << std::endl;
    std::cout << "\n编译期二分查找" << std::endl;
}

// ============ 编译期字符串 ============

constexpr int strlen_constexpr(const char* str) {
    int len = 0;
    while (str[len] != '\0') ++len;
    return len;
}

constexpr bool strcmp_constexpr(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) {
        ++s1;
        ++s2;
    }
    return *s1 == *s2;
}

void demonstrateString() {
    printSeparator("编译期字符串");

    constexpr const char* str = "Hello";
    constexpr int len = strlen_constexpr(str);
    std::cout << "strlen(\"Hello\") = " << len << std::endl;

    constexpr bool equal = strcmp_constexpr("test", "test");
    std::cout << "strcmp(\"test\", \"test\") = " << (equal ? "true" : "false") << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");
    std::cout << "✅ 推荐做法:" << std::endl;
    std::cout << "1. 编译期算法优化运行时" << std::endl;
    std::cout << "2. 查找表预计算" << std::endl;
    std::cout << "3. 配置验证" << std::endl;
    std::cout << "\nconstexpr 算法：强大的优化工具！" << std::endl;
}

int main() {
    std::cout << "=== C++14: 编译期算法 ===" << std::endl;
    demonstrateSort();
    demonstrateSearch();
    demonstrateString();
    demonstrateBestPractices();
    std::cout << "\n编译期算法：性能优化的利器！" << std::endl;
    return 0;
}
