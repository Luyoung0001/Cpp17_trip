# C++11/14/17 核心知识点总结

> 本文档总结了 C++11/14/17 中最重要的特性和必须掌握的知识点

---

## 第二章：C++11 - 现代 C++ 的开端

### 2.1 自动类型推导 ⭐⭐⭐

**示例**: `make cpp11_auto_1`

**核心概念**:
```cpp
auto x = 10;           // int
auto vec = std::vector<int>{1, 2, 3};
auto it = vec.begin(); // std::vector<int>::iterator
```

**必须掌握**:
- `auto` 会丢失 const 和引用，需要显式添加
- 使用 `const auto&` 避免不必要的拷贝
- 特别适合迭代器、复杂类型、lambda 等

---

### 2.4 右值引用与移动语义 ⭐⭐⭐⭐⭐ (最重要)

**示例**: `make cpp11_move_1`, `make cpp11_move_2`

**核心概念**:

| 术语 | 定义 | 特征 |
|------|------|------|
| 左值 (lvalue) | 有名字的对象 | 可取地址，持久存在 |
| 右值 (rvalue) | 临时对象 | 不可取地址，即将销毁 |
| 右值引用 | `T&&` | 绑定到右值 |

```cpp
// 右值引用语法
int&& rref = 20;  // 绑定到右值

// std::move 将左值转换为右值引用
std::string s1 = "Hello";
std::string s2 = std::move(s1);  // s1 被移走
```

**移动语义的核心**:
```cpp
// 移动构造函数
MyClass(MyClass&& other) noexcept {
    data_ = other.data_;     // 偷走资源
    other.data_ = nullptr;   // 置空源对象
}

// 移动赋值运算符
MyClass& operator=(MyClass&& other) noexcept {
    if (this != &other) {
        delete[] data_;
        data_ = other.data_;
        other.data_ = nullptr;
    }
    return *this;
}
```

**必须掌握**:
1. 移动语义避免不必要的深拷贝
2. `std::move` 只是类型转换，不会移动任何东西
3. 移动操作应标记为 `noexcept`
4. 移动后对象处于"有效但未指定"状态
5. **五法则**: 析构、拷贝构造、拷贝赋值、移动构造、移动赋值

---

### 2.6 Lambda 表达式 ⭐⭐⭐⭐⭐

**示例**: `make cpp11_lambda_1`

**语法**:
```cpp
[capture](params) -> return_type { body }
```

**捕获方式**:
| 语法 | 含义 |
|------|------|
| `[]` | 不捕获 |
| `[=]` | 值捕获所有外部变量 |
| `[&]` | 引用捕获所有外部变量 |
| `[x]` | 值捕获 x |
| `[&x]` | 引用捕获 x |
| `[=, &x]` | 默认值捕获，x 引用捕获 |

**必须掌握**:
```cpp
// 基本用法
auto add = [](int a, int b) { return a + b; };

// 捕获外部变量
int factor = 10;
auto multiply = [factor](int x) { return x * factor; };

// 与 STL 算法配合
std::sort(vec.begin(), vec.end(), [](int a, int b) {
    return a > b;  // 降序
});
```

---

### 2.7 智能指针 ⭐⭐⭐⭐⭐

**示例**: `make cpp11_smart_ptr_1`, `make cpp11_smart_ptr_2`

**三种智能指针**:

| 类型 | 所有权 | 特点 |
|------|--------|------|
| `unique_ptr` | 独占 | 不能拷贝，只能移动 |
| `shared_ptr` | 共享 | 引用计数 |
| `weak_ptr` | 观察 | 不增加引用计数，打破循环引用 |

**必须掌握**:
```cpp
// unique_ptr - 首选
auto ptr = std::make_unique<MyClass>(args);  // C++14
std::unique_ptr<MyClass> ptr(new MyClass()); // C++11

// shared_ptr
auto ptr = std::make_shared<MyClass>(args);

// 转移所有权
auto ptr2 = std::move(ptr);  // unique_ptr 只能移动
```

**最佳实践**:
- **默认使用 `unique_ptr`**
- 只在真正需要共享时使用 `shared_ptr`
- 使用 `make_unique`/`make_shared` 而不是 `new`

---

### 2.14 线程支持库 ⭐⭐⭐⭐

**示例**: `make cpp11_thread_1`

**核心组件**:
```cpp
#include <thread>
#include <mutex>

// 创建线程
std::thread t(function, args...);
t.join();   // 等待完成
t.detach(); // 分离

// 互斥锁
std::mutex mtx;
std::lock_guard<std::mutex> lock(mtx);  // RAII 自动加锁解锁
```

---

## 第三章：C++14 - 改进与完善

### 3.1 泛型 Lambda ⭐⭐⭐

**示例**: `make cpp14_lambda_1`

```cpp
// Lambda 参数使用 auto（类似模板）
auto print = [](const auto& value) {
    std::cout << value << std::endl;
};

print(42);      // int
print(3.14);    // double
print("Hello"); // const char*

// 初始化捕获（移动捕获）
auto ptr = std::make_unique<int>(42);
auto lambda = [ptr = std::move(ptr)]() {
    std::cout << *ptr << std::endl;
};
```

---

### 3.2 返回类型推导 ⭐⭐⭐

**示例**: `make cpp14_return_1`

```cpp
// auto 返回类型
auto add(int a, int b) {
    return a + b;  // 推导为 int
}

// decltype(auto) 保持引用和 cv 限定符
decltype(auto) getRef() {
    static int x = 10;
    return (x);  // 返回 int&
}
```

---

## 第四章：C++17 - 现代 C++ 的成熟

### 4.1 结构化绑定 ⭐⭐⭐⭐⭐ (最实用)

**示例**: `make cpp17_binding_1`

```cpp
// 从 tuple/pair 解包
auto [id, name, score] = std::tuple{1, "Alice", 95.5};

// 从结构体解包
struct Point { int x, y; };
auto [x, y] = Point{10, 20};

// 在 map 遍历中使用（最常用！）
std::map<std::string, int> ages{{"Alice", 25}, {"Bob", 30}};

for (const auto& [name, age] : ages) {
    std::cout << name << ": " << age << std::endl;
}
```

---

### 4.2 if/switch 初始化语句 ⭐⭐⭐

**示例**: `make cpp17_if_init_1`

```cpp
// 限制变量作用域
if (auto it = map.find(key); it != map.end()) {
    // 使用 it
}  // it 作用域结束

// 常用于锁
if (std::lock_guard lock(mutex); condition) {
    // ...
}
```

---

### 4.5 std::optional ⭐⭐⭐⭐⭐

**示例**: `make cpp17_optional_1`

```cpp
// 表示可能不存在的值
std::optional<int> divide(int a, int b) {
    if (b == 0) return std::nullopt;
    return a / b;
}

// 使用
auto result = divide(10, 2);
if (result) {
    std::cout << *result << std::endl;  // 10 / 2 = 5
}

// value_or 提供默认值
std::cout << result.value_or(-1) << std::endl;
```

**替代方案对比**:
| 方式 | 缺点 |
|------|------|
| 返回特殊值 (-1, nullptr) | 语义不清晰 |
| 抛出异常 | 性能开销，控制流复杂 |
| **std::optional** | ✅ 类型安全，语义清晰 |

---

### 4.6 std::variant ⭐⭐⭐⭐

**示例**: `make cpp17_variant_1`

```cpp
// 类型安全的 union
std::variant<int, double, std::string> v;

v = 42;
v = 3.14;
v = "Hello";

// 访问
if (std::holds_alternative<std::string>(v)) {
    std::cout << std::get<std::string>(v) << std::endl;
}

// std::visit
std::visit([](const auto& value) {
    std::cout << value << std::endl;
}, v);
```

---

## 学习优先级

| 优先级 | 特性 | 重要程度 |
|--------|------|----------|
| 1 | 移动语义 (右值引用, std::move) | ⭐⭐⭐⭐⭐ |
| 2 | 智能指针 (unique_ptr, shared_ptr) | ⭐⭐⭐⭐⭐ |
| 3 | Lambda 表达式 | ⭐⭐⭐⭐⭐ |
| 4 | 结构化绑定 (C++17) | ⭐⭐⭐⭐⭐ |
| 5 | std::optional (C++17) | ⭐⭐⭐⭐⭐ |
| 6 | auto 类型推导 | ⭐⭐⭐ |
| 7 | 线程库 | ⭐⭐⭐⭐ |
| 8 | std::variant | ⭐⭐⭐⭐ |
| 9 | 泛型 Lambda (C++14) | ⭐⭐⭐ |
| 10 | if 初始化语句 (C++17) | ⭐⭐⭐ |

---

## 快速运行示例

```bash
# C++11
make cpp11_move_1        # 左值和右值
make cpp11_move_2        # std::move 和移动语义
make cpp11_lambda_1      # Lambda 表达式
make cpp11_smart_ptr_1   # unique_ptr
make cpp11_smart_ptr_2   # shared_ptr
make cpp11_thread_1      # 线程基础

# C++14
make cpp14_lambda_1      # 泛型 Lambda
make cpp14_return_1      # 返回类型推导

# C++17
make cpp17_binding_1     # 结构化绑定
make cpp17_if_init_1     # if 初始化语句
make cpp17_optional_1    # std::optional
make cpp17_variant_1     # std::variant
```

---

## 参考资源

- [cppreference.com](https://cppreference.com) - 最权威的 C++ 参考
- [Effective Modern C++](https://www.oreilly.com/library/view/effective-modern-c/9781491908419/) - Scott Meyers
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/) - 官方编码指南
