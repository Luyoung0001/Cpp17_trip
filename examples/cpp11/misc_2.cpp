/**
 * 示例: cpp11_misc_2.cpp
 * 主题: 其他特性 - regex 正则表达式库
 *
 * 知识点:
 * - std::regex 基本用法
 * - regex_match 完全匹配
 * - regex_search 搜索匹配
 * - regex_replace 替换
 * - 捕获组
 * - regex_iterator
 * - 正则表达式语法
 * - 性能考虑
 * - 最佳实践
 *
 * 编译运行:
 * make cpp11_misc_2
 */

#include <iostream>
#include <string>
#include <regex>
#include <vector>

void printSeparator(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl << std::endl;
}

void demonstrateBasicConcept() {
    printSeparator("正则表达式基础");

    std::cout << "C++11 正则表达式库:" << std::endl;
    std::cout << "• <regex> 头文件" << std::endl;
    std::cout << "• std::regex 正则对象" << std::endl;
    std::cout << "• 支持多种语法风格" << std::endl;
    std::cout << "• 完全匹配、搜索、替换" << std::endl;

    std::cout << "\n--- 基本语法 ---" << std::endl << std::endl;

    std::cout << "#include <regex>" << std::endl;
    std::cout << std::endl;
    std::cout << "std::regex pattern(\"\\\\d+\");  // 匹配数字" << std::endl;
    std::cout << "std::smatch match;" << std::endl;
    std::cout << std::endl;
    std::cout << "if (std::regex_search(str, match, pattern)) {" << std::endl;
    std::cout << "    // 找到匹配" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n注意: C++ 字符串中反斜杠需要转义" << std::endl;
}

// ============ regex_match 完全匹配 ============

void demonstrateRegexMatch() {
    printSeparator("regex_match 完全匹配");

    std::cout << "regex_match 要求整个字符串匹配" << std::endl << std::endl;

    // 简单匹配
    std::regex pattern1("\\d{3}-\\d{4}");  // 电话号码格式

    std::cout << "正则: \\d{3}-\\d{4}" << std::endl << std::endl;

    std::string test1 = "123-4567";
    std::string test2 = "12-4567";
    std::string test3 = "abc-1234";
    std::string test4 = "123-4567-890";

    std::cout << "\"" << test1 << "\": " << std::boolalpha
              << std::regex_match(test1, pattern1) << std::endl;
    std::cout << "\"" << test2 << "\": "
              << std::regex_match(test2, pattern1) << std::endl;
    std::cout << "\"" << test3 << "\": "
              << std::regex_match(test3, pattern1) << std::endl;
    std::cout << "\"" << test4 << "\": "
              << std::regex_match(test4, pattern1) << std::endl;

    std::cout << "\n--- 邮箱验证 ---" << std::endl << std::endl;

    std::regex email_pattern(R"([a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,})");

    std::vector<std::string> emails = {
        "user@example.com",
        "test.email@domain.co.uk",
        "invalid@",
        "no-at-sign.com"
    };

    for (const auto& email : emails) {
        bool valid = std::regex_match(email, email_pattern);
        std::cout << email << ": " << (valid ? "有效" : "无效") << std::endl;
    }

    std::cout << "\nregex_match 用于格式验证" << std::endl;
}

// ============ regex_search 搜索匹配 ============

void demonstrateRegexSearch() {
    printSeparator("regex_search 搜索匹配");

    std::cout << "regex_search 在字符串中搜索模式" << std::endl << std::endl;

    std::string text = "今天是 2024-01-15，明天是 2024-01-16";
    std::regex date_pattern(R"(\d{4}-\d{2}-\d{2})");
    std::smatch match;

    std::cout << "文本: " << text << std::endl;
    std::cout << "正则: \\d{4}-\\d{2}-\\d{2}" << std::endl << std::endl;

    if (std::regex_search(text, match, date_pattern)) {
        std::cout << "找到匹配: " << match[0] << std::endl;
        std::cout << "位置: " << match.position() << std::endl;
        std::cout << "长度: " << match.length() << std::endl;
    }

    std::cout << "\n--- 搜索所有匹配 ---" << std::endl << std::endl;

    std::string::const_iterator searchStart(text.cbegin());
    int count = 0;

    while (std::regex_search(searchStart, text.cend(), match, date_pattern)) {
        std::cout << "匹配 " << ++count << ": " << match[0] << std::endl;
        searchStart = match.suffix().first;
    }

    std::cout << "\nregex_search 找到第一个匹配" << std::endl;
}

// ============ 捕获组 ============

void demonstrateCaptureGroups() {
    printSeparator("捕获组");

    std::cout << "使用括号创建捕获组" << std::endl << std::endl;

    std::string text = "John Smith: john.smith@email.com";
    std::regex pattern(R"((\w+) (\w+): ([\w.]+@[\w.]+))");
    std::smatch match;

    std::cout << "文本: " << text << std::endl;
    std::cout << "正则: (\\w+) (\\w+): ([\\w.]+@[\\w.]+)" << std::endl << std::endl;

    if (std::regex_search(text, match, pattern)) {
        std::cout << "完整匹配 [0]: " << match[0] << std::endl;
        std::cout << "捕获组 [1] (名): " << match[1] << std::endl;
        std::cout << "捕获组 [2] (姓): " << match[2] << std::endl;
        std::cout << "捕获组 [3] (邮箱): " << match[3] << std::endl;
    }

    std::cout << "\n--- 解析日期 ---" << std::endl << std::endl;

    std::string date = "2024-01-15";
    std::regex date_pattern(R"((\d{4})-(\d{2})-(\d{2}))");

    if (std::regex_match(date, match, date_pattern)) {
        std::cout << "日期: " << date << std::endl;
        std::cout << "年: " << match[1] << std::endl;
        std::cout << "月: " << match[2] << std::endl;
        std::cout << "日: " << match[3] << std::endl;
    }

    std::cout << "\n捕获组用于提取子串" << std::endl;
}

// ============ regex_replace 替换 ============

void demonstrateRegexReplace() {
    printSeparator("regex_replace 替换");

    std::cout << "使用正则表达式替换文本" << std::endl << std::endl;

    // 简单替换
    std::string text1 = "Hello World";
    std::regex pattern1("World");
    std::string result1 = std::regex_replace(text1, pattern1, "C++");

    std::cout << "原文: " << text1 << std::endl;
    std::cout << "替换后: " << result1 << std::endl;

    std::cout << "\n--- 使用捕获组引用 ---" << std::endl << std::endl;

    std::string text2 = "John Smith, Jane Doe";
    std::regex name_pattern(R"((\w+) (\w+))");
    std::string result2 = std::regex_replace(text2, name_pattern, "$2, $1");

    std::cout << "原文: " << text2 << std::endl;
    std::cout << "姓名反转: " << result2 << std::endl;

    std::cout << "\n--- 清理空白 ---" << std::endl << std::endl;

    std::string text3 = "Hello    World   C++";
    std::regex space_pattern(R"(\s+)");
    std::string result3 = std::regex_replace(text3, space_pattern, " ");

    std::cout << "原文: \"" << text3 << "\"" << std::endl;
    std::cout << "清理后: \"" << result3 << "\"" << std::endl;

    std::cout << "\n--- 隐藏敏感信息 ---" << std::endl << std::endl;

    std::string text4 = "电话: 138-1234-5678，卡号: 6222-0000-1234-5678";
    std::regex sensitive(R"(\d{4}(-\d{4}){2,})");
    std::string result4 = std::regex_replace(text4, sensitive, "****-****-****");

    std::cout << "原文: " << text4 << std::endl;
    std::cout << "隐藏后: " << result4 << std::endl;

    std::cout << "\nregex_replace 强大的文本处理工具" << std::endl;
}

// ============ regex_iterator ============

void demonstrateRegexIterator() {
    printSeparator("regex_iterator 迭代器");

    std::cout << "遍历所有匹配" << std::endl << std::endl;

    std::string text = "苹果 100g 5元，香蕉 200g 3元，橙子 150g 4元";
    std::regex price_pattern(R"((\d+)元)");

    std::cout << "文本: " << text << std::endl;
    std::cout << "正则: (\\d+)元" << std::endl << std::endl;

    std::sregex_iterator begin(text.begin(), text.end(), price_pattern);
    std::sregex_iterator end;

    std::cout << "所有价格:" << std::endl;
    int total = 0;
    for (auto it = begin; it != end; ++it) {
        std::cout << "  " << (*it)[0] << " (数值: " << (*it)[1] << ")" << std::endl;
        total += std::stoi((*it)[1]);
    }
    std::cout << "总计: " << total << "元" << std::endl;

    std::cout << "\n--- 提取所有链接 ---" << std::endl << std::endl;

    std::string html = R"(<a href="http://a.com">A</a> <a href="http://b.com">B</a>)";
    std::regex link_pattern(R"(href="([^"]+)")");

    std::sregex_iterator link_begin(html.begin(), html.end(), link_pattern);

    std::cout << "链接:" << std::endl;
    for (auto it = link_begin; it != end; ++it) {
        std::cout << "  " << (*it)[1] << std::endl;
    }

    std::cout << "\nregex_iterator 遍历所有匹配结果" << std::endl;
}

// ============ 正则表达式语法 ============

void demonstrateRegexSyntax() {
    printSeparator("正则表达式语法");

    std::cout << "--- 常用元字符 ---" << std::endl << std::endl;

    std::cout << ".   任意字符（除换行）" << std::endl;
    std::cout << "\\d  数字 [0-9]" << std::endl;
    std::cout << "\\w  单词字符 [a-zA-Z0-9_]" << std::endl;
    std::cout << "\\s  空白字符" << std::endl;
    std::cout << "\\D  非数字" << std::endl;
    std::cout << "\\W  非单词字符" << std::endl;
    std::cout << "\\S  非空白" << std::endl;

    std::cout << "\n--- 量词 ---" << std::endl << std::endl;

    std::cout << "*   零或多次" << std::endl;
    std::cout << "+   一或多次" << std::endl;
    std::cout << "?   零或一次" << std::endl;
    std::cout << "{n} 恰好 n 次" << std::endl;
    std::cout << "{n,} 至少 n 次" << std::endl;
    std::cout << "{n,m} n 到 m 次" << std::endl;

    std::cout << "\n--- 锚点 ---" << std::endl << std::endl;

    std::cout << "^   行首" << std::endl;
    std::cout << "$   行尾" << std::endl;
    std::cout << "\\b  单词边界" << std::endl;

    std::cout << "\n--- 字符类 ---" << std::endl << std::endl;

    std::cout << "[abc]   a、b 或 c" << std::endl;
    std::cout << "[^abc]  非 a、b、c" << std::endl;
    std::cout << "[a-z]   a 到 z" << std::endl;

    std::cout << "\n--- C++ 中的转义 ---" << std::endl << std::endl;

    std::cout << "普通字符串: \"\\\\d+\"  → \\d+" << std::endl;
    std::cout << "原始字符串: R\"(\\d+)\" → \\d+" << std::endl;

    std::cout << "\n推荐使用 R\"()\" 原始字符串" << std::endl;
}

// ============ 正则选项 ============

void demonstrateRegexOptions() {
    printSeparator("正则选项");

    std::cout << "std::regex 构造函数选项" << std::endl << std::endl;

    // 忽略大小写
    std::regex case_insensitive("hello", std::regex::icase);

    std::cout << "--- icase 忽略大小写 ---" << std::endl << std::endl;

    std::cout << "std::regex(\"hello\", std::regex::icase)" << std::endl;
    std::cout << "\"HELLO\": " << std::boolalpha
              << std::regex_match("HELLO", case_insensitive) << std::endl;
    std::cout << "\"hello\": "
              << std::regex_match("hello", case_insensitive) << std::endl;
    std::cout << "\"HeLLo\": "
              << std::regex_match("HeLLo", case_insensitive) << std::endl;

    std::cout << "\n--- 语法风格 ---" << std::endl << std::endl;

    std::cout << "std::regex::ECMAScript  (默认，类似 JavaScript)" << std::endl;
    std::cout << "std::regex::basic       (基本 POSIX)" << std::endl;
    std::cout << "std::regex::extended    (扩展 POSIX)" << std::endl;
    std::cout << "std::regex::awk         (AWK 风格)" << std::endl;
    std::cout << "std::regex::grep        (grep 风格)" << std::endl;
    std::cout << "std::regex::egrep       (egrep 风格)" << std::endl;

    std::cout << "\n推荐使用默认的 ECMAScript 语法" << std::endl;
}

// ============ 性能考虑 ============

void demonstratePerformance() {
    printSeparator("性能考虑");

    std::cout << "正则表达式的性能注意事项" << std::endl << std::endl;

    std::cout << "--- 编译开销 ---" << std::endl << std::endl;

    std::cout << "// 差: 每次都编译" << std::endl;
    std::cout << "for (...) {" << std::endl;
    std::cout << "    std::regex pattern(\"...\");  // ❌" << std::endl;
    std::cout << "    regex_match(str, pattern);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n// 好: 编译一次" << std::endl;
    std::cout << "std::regex pattern(\"...\");  // ✅" << std::endl;
    std::cout << "for (...) {" << std::endl;
    std::cout << "    regex_match(str, pattern);" << std::endl;
    std::cout << "}" << std::endl;

    std::cout << "\n--- 复杂度警告 ---" << std::endl << std::endl;

    std::cout << "• 避免嵌套量词: (a+)+" << std::endl;
    std::cout << "• 避免回溯陷阱" << std::endl;
    std::cout << "• 简单模式用字符串函数" << std::endl;

    std::cout << "\n--- 异常处理 ---" << std::endl << std::endl;

    std::cout << "try {" << std::endl;
    std::cout << "    std::regex pattern(\"[invalid\");" << std::endl;
    std::cout << "} catch (const std::regex_error& e) {" << std::endl;
    std::cout << "    // 处理无效正则" << std::endl;
    std::cout << "}" << std::endl;

    // 演示异常
    try {
        std::regex bad_pattern("[invalid");
    } catch (const std::regex_error& e) {
        std::cout << "\n捕获异常: " << e.what() << std::endl;
    }

    std::cout << "\n正则表达式需要预编译并重用" << std::endl;
}

void demonstrateBestPractices() {
    printSeparator("最佳实践");

    std::cout << "✅ 推荐做法:" << std::endl << std::endl;

    std::cout << "1. 使用原始字符串" << std::endl;
    std::cout << "   R\"(\\d+)\" 而非 \"\\\\d+\"" << std::endl;

    std::cout << "\n2. 预编译正则对象" << std::endl;
    std::cout << "   避免重复编译" << std::endl;

    std::cout << "\n3. 处理 regex_error 异常" << std::endl;
    std::cout << "   验证用户输入的正则" << std::endl;

    std::cout << "\n4. 简单匹配用字符串函数" << std::endl;
    std::cout << "   find, substr 更高效" << std::endl;

    std::cout << "\n5. 使用捕获组提取数据" << std::endl;
    std::cout << "   (pattern) 和 match[n]" << std::endl;

    std::cout << "\n\n⚠️  注意事项:" << std::endl << std::endl;

    std::cout << "1. 性能可能不如预期" << std::endl;
    std::cout << "   C++ regex 实现较慢" << std::endl;

    std::cout << "\n2. 贪婪匹配是默认" << std::endl;
    std::cout << "   使用 *? +? 进行懒惰匹配" << std::endl;

    std::cout << "\n3. 注意字符编码" << std::endl;
    std::cout << "   主要支持 ASCII" << std::endl;

    std::cout << "\n\n💡 使用场景:" << std::endl;
    std::cout << "  • 格式验证（邮箱、电话）" << std::endl;
    std::cout << "  • 文本搜索和提取" << std::endl;
    std::cout << "  • 字符串替换" << std::endl;
    std::cout << "  • 日志分析" << std::endl;

    std::cout << "\nregex：强大的文本处理工具！" << std::endl;
}

int main() {
    std::cout << "=== C++11: regex 正则表达式 ===" << std::endl;

    demonstrateBasicConcept();
    demonstrateRegexMatch();
    demonstrateRegexSearch();
    demonstrateCaptureGroups();
    demonstrateRegexReplace();
    demonstrateRegexIterator();
    demonstrateRegexSyntax();
    demonstrateRegexOptions();
    demonstratePerformance();
    demonstrateBestPractices();

    std::cout << "\n\n=== 核心知识点总结 ===" << std::endl;
    std::cout << "1. regex_match 完全匹配" << std::endl;
    std::cout << "2. regex_search 搜索匹配" << std::endl;
    std::cout << "3. regex_replace 替换" << std::endl;
    std::cout << "4. 捕获组提取子串" << std::endl;
    std::cout << "5. regex_iterator 遍历" << std::endl;
    std::cout << "6. 使用原始字符串" << std::endl;
    std::cout << "7. 预编译正则对象" << std::endl;
    std::cout << "8. 注意性能开销" << std::endl;
    std::cout << "\nregex：文本处理利器！" << std::endl;

    return 0;
}
