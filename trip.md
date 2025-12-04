# C++17 学习之旅完整大纲

> 从继承多态到 C++17，由基础到融会贯通的系统学习指南

## 项目结构说明

```
Cpp17_trip/
├── examples/          # 所有代码示例
│   ├── basic/        # 基础篇：继承与多态
│   ├── cpp11/        # C++11 特性示例
│   ├── cpp14/        # C++14 特性示例
│   ├── cpp17/        # C++17 特性示例
│   └── advanced/     # 综合应用示例
├── Makefile          # 统一构建文件
├── trip.md           # 本学习大纲
└── README.md         # 项目说明
```

## 使用方式

```bash
# 编译并运行单个示例
make basic_inheritance_1

# 编译并运行 C++11 移动语义示例
make cpp11_move_1

# 编译所有示例
make all

# 清理编译文件
make clean
```

---

## 第一章：基础篇 - 继承与多态

### 1.1 基本继承
**目标**: 理解类的继承关系和访问控制

**示例代码**:
- `basic_inheritance_1` - 公有继承基础
- `basic_inheritance_2` - 保护继承和私有继承
- `basic_inheritance_3` - 构造函数和析构函数的调用顺序

**知识点**:
- public/protected/private 继承的区别
- 基类和派生类的构造顺序
- 成员访问权限规则

### 1.2 虚函数与动态绑定
**目标**: 掌握运行时多态的实现机制

**示例代码**:
- `basic_virtual_1` - 虚函数基础
- `basic_virtual_2` - 虚函数表和动态绑定
- `basic_virtual_3` - 虚析构函数的重要性
- `basic_virtual_4` - 协变返回类型

**知识点**:
- 虚函数的声明和使用
- 虚函数表（vtable）机制
- 虚析构函数防止内存泄漏
- override 关键字（C++11预告）

### 1.3 纯虚函数与抽象类
**目标**: 理解接口设计和抽象基类

**示例代码**:
- `basic_abstract_1` - 纯虚函数和抽象类
- `basic_abstract_2` - 接口类设计模式
- `basic_abstract_3` - 模板方法模式

**知识点**:
- 纯虚函数的声明 `= 0`
- 抽象类不能实例化
- 接口设计最佳实践

### 1.4 多重继承
**目标**: 理解多重继承的使用和问题

**示例代码**:
- `basic_multi_1` - 基本多重继承
- `basic_multi_2` - 菱形继承问题
- `basic_multi_3` - 虚继承解决方案
- `basic_multi_4` - 混入（Mixin）模式

**知识点**:
- 多重继承的语法
- 二义性问题和解决
- 虚继承的原理和开销
- 接口与实现分离

### 1.5 运算符重载与特殊成员函数
**目标**: 掌握运算符重载和特殊成员函数

**示例代码**:
- `basic_operator_1` - 算术运算符重载
- `basic_operator_2` - 流运算符重载
- `basic_operator_3` - 下标和函数调用运算符
- `basic_special_1` - 拷贝构造和拷贝赋值
- `basic_special_2` - 三/五法则

**知识点**:
- 运算符重载规则
- 成员 vs 非成员运算符函数
- 三法则/五法则（C++11预告）

---

## 第二章：C++11 - 现代 C++ 的开端

### 2.1 自动类型推导
**目标**: 使用 auto 和 decltype 简化代码

**示例代码**:
- `cpp11_auto_1` - auto 基础用法
- `cpp11_auto_2` - auto 与引用、指针、const
- `cpp11_decltype_1` - decltype 类型推导
- `cpp11_decltype_2` - decltype(auto) C++14预告

**知识点**:
- auto 关键字的类型推导规则
- decltype 的使用场景
- 尾置返回类型
- 类型推导的限制

### 2.2 统一初始化
**目标**: 使用花括号初始化统一语法

**示例代码**:
- `cpp11_init_1` - 列表初始化基础
- `cpp11_init_2` - 初始化列表 initializer_list
- `cpp11_init_3` - 防止窄化转换
- `cpp11_init_4` - 构造函数选择规则

**知识点**:
- 统一初始化语法 `{}`
- std::initializer_list
- 直接初始化 vs 拷贝初始化
- 最令人烦恼的解析

### 2.3 nullptr 和类型安全
**目标**: 使用 nullptr 替代 NULL

**示例代码**:
- `cpp11_nullptr_1` - nullptr 基础
- `cpp11_nullptr_2` - nullptr 与函数重载
- `cpp11_nullptr_3` - nullptr 的类型安全性

**知识点**:
- nullptr 的类型 nullptr_t
- nullptr vs NULL vs 0
- 重载决议的改进

### 2.4 右值引用与移动语义 ⭐
**目标**: 理解移动语义，提升程序性能

**示例代码**:
- `cpp11_move_1` - 左值和右值的区别
- `cpp11_move_2` - 右值引用基础
- `cpp11_move_3` - 移动构造函数
- `cpp11_move_4` - 移动赋值运算符
- `cpp11_move_5` - std::move 的使用
- `cpp11_move_6` - 移动语义的性能对比
- `cpp11_move_7` - 返回值优化（RVO/NRVO）

**知识点**:
- 左值 lvalue vs 右值 rvalue
- 右值引用 T&&
- 移动构造和移动赋值
- std::move 强制转换
- 五法则（Rule of Five）

### 2.5 完美转发
**目标**: 理解万能引用和完美转发

**示例代码**:
- `cpp11_forward_1` - 万能引用（转发引用）
- `cpp11_forward_2` - std::forward 完美转发
- `cpp11_forward_3` - 引用折叠规则
- `cpp11_forward_4` - 工厂函数模式

**知识点**:
- 万能引用 T&& 的特殊推导
- std::forward 保持值类别
- 引用折叠规则
- 完美转发的应用场景

### 2.6 Lambda 表达式 ⭐
**目标**: 掌握匿名函数的使用

**示例代码**:
- `cpp11_lambda_1` - Lambda 基础语法
- `cpp11_lambda_2` - 捕获列表详解
- `cpp11_lambda_3` - 可变 lambda (mutable)
- `cpp11_lambda_4` - Lambda 与 STL 算法
- `cpp11_lambda_5` - Lambda 返回类型推导
- `cpp11_lambda_6` - 递归 lambda

**知识点**:
- Lambda 表达式语法 `[capture](params){body}`
- 捕获方式：值捕获、引用捕获、隐式捕获
- mutable 关键字
- Lambda 与函数对象的关系

### 2.7 智能指针 ⭐
**目标**: 使用智能指针实现自动内存管理

**示例代码**:
- `cpp11_smart_ptr_1` - unique_ptr 独占所有权
- `cpp11_smart_ptr_2` - shared_ptr 共享所有权
- `cpp11_smart_ptr_3` - weak_ptr 打破循环引用
- `cpp11_smart_ptr_4` - make_unique/make_shared
- `cpp11_smart_ptr_5` - 自定义删除器
- `cpp11_smart_ptr_6` - 智能指针与多态

**知识点**:
- std::unique_ptr 独占语义
- std::shared_ptr 引用计数
- std::weak_ptr 观察者模式
- RAII 原则的应用
- 智能指针的性能考虑

### 2.8 constexpr 编译期计算
**目标**: 在编译期进行计算和优化

**示例代码**:
- `cpp11_constexpr_1` - constexpr 变量
- `cpp11_constexpr_2` - constexpr 函数
- `cpp11_constexpr_3` - constexpr 构造函数
- `cpp11_constexpr_4` - 编译期计算示例

**知识点**:
- constexpr 的基本规则
- 编译期 vs 运行期
- constexpr 的限制（C++11）
- 模板元编程的替代方案

### 2.9 类的增强特性
**目标**: 掌握 C++11 类的新特性

**示例代码**:
- `cpp11_class_1` - 委托构造函数
- `cpp11_class_2` - 继承构造函数
- `cpp11_class_3` - override 和 final
- `cpp11_class_4` - 默认和删除函数
- `cpp11_class_5` - 显式转换运算符
- `cpp11_class_6` - 非静态成员初始化

**知识点**:
- 委托构造减少代码重复
- 继承构造函数
- override 防止错误
- final 禁止继承/重写
- = default 和 = delete
- explicit 转换运算符

### 2.10 范围 for 循环
**目标**: 简化容器遍历

**示例代码**:
- `cpp11_range_for_1` - 基础范围 for
- `cpp11_range_for_2` - 引用和 const 引用
- `cpp11_range_for_3` - 自定义类型的迭代

**知识点**:
- 范围 for 的语法
- begin()/end() 要求
- 结构化绑定预告（C++17）

### 2.11 强类型枚举
**目标**: 使用 enum class 提高类型安全

**示例代码**:
- `cpp11_enum_1` - enum class 基础
- `cpp11_enum_2` - 指定底层类型
- `cpp11_enum_3` - 前向声明枚举

**知识点**:
- enum class vs enum
- 作用域和类型安全
- 显式转换

### 2.12 可变参数模板 ⭐
**目标**: 实现任意数量参数的模板

**示例代码**:
- `cpp11_variadic_1` - 参数包基础
- `cpp11_variadic_2` - 递归展开参数包
- `cpp11_variadic_3` - sizeof... 运算符
- `cpp11_variadic_4` - 完美转发与参数包
- `cpp11_variadic_5` - 实现 tuple

**知识点**:
- 参数包语法 `...`
- 递归模板展开
- 折叠表达式预告（C++17）

### 2.13 类型萃取与 type_traits
**目标**: 使用类型特征进行编译期检查

**示例代码**:
- `cpp11_traits_1` - 基础类型萃取
- `cpp11_traits_2` - is_same, is_base_of 等
- `cpp11_traits_3` - enable_if SFINAE
- `cpp11_traits_4` - 自定义类型萃取

**知识点**:
- std::is_integral, is_class 等
- std::enable_if 条件编译
- SFINAE 原则
- 编译期类型检查

### 2.14 线程支持库 ⭐
**目标**: 使用标准库进行多线程编程

**示例代码**:
- `cpp11_thread_1` - 创建和管理线程
- `cpp11_thread_2` - mutex 互斥量
- `cpp11_thread_3` - lock_guard 和 unique_lock
- `cpp11_thread_4` - condition_variable 条件变量
- `cpp11_thread_5` - future 和 promise
- `cpp11_thread_6` - async 异步任务
- `cpp11_thread_7` - 线程安全的单例模式

**知识点**:
- std::thread 创建线程
- std::mutex 互斥
- RAII 锁管理
- 条件变量的等待/通知
- future/promise 异步结果
- std::async 简化异步

### 2.15 原子操作
**目标**: 使用原子类型实现无锁编程

**示例代码**:
- `cpp11_atomic_1` - 原子类型基础
- `cpp11_atomic_2` - 内存顺序
- `cpp11_atomic_3` - 自旋锁实现
- `cpp11_atomic_4` - 无锁数据结构

**知识点**:
- std::atomic 模板
- memory_order 枚举
- compare_exchange
- 原子操作的性能

### 2.16 其他实用特性
**目标**: 掌握其他常用的 C++11 特性

**示例代码**:
- `cpp11_misc_1` - static_assert 静态断言
- `cpp11_misc_2` - 正则表达式库
- `cpp11_misc_3` - 随机数库
- `cpp11_misc_4` - 时间库 chrono
- `cpp11_misc_5` - 元组 tuple
- `cpp11_misc_6` - 函数包装器 function
- `cpp11_misc_7` - bind 绑定器

**知识点**:
- static_assert 编译期检查
- std::regex 正则匹配
- <random> 真随机数
- std::chrono 时间工具
- std::tuple 异构容器
- std::function 类型擦除
- std::bind 参数绑定

---

## 第三章：C++14 - 改进与完善

### 3.1 泛型 Lambda
**目标**: 使用 auto 参数创建泛型 lambda

**示例代码**:
- `cpp14_lambda_1` - auto 参数基础
- `cpp14_lambda_2` - 泛型 lambda 与模板
- `cpp14_lambda_3` - 广义捕获（初始化捕获）
- `cpp14_lambda_4` - 完美转发 lambda

**知识点**:
- lambda 参数类型 auto
- 捕获表达式 `[x = expr]`
- 移动捕获
- lambda 与 decltype(auto)

### 3.2 返回类型推导
**目标**: 简化函数返回类型声明

**示例代码**:
- `cpp14_return_1` - auto 返回类型推导
- `cpp14_return_2` - decltype(auto) 保持引用
- `cpp14_return_3` - 多返回语句的推导
- `cpp14_return_4` - 递归函数的返回类型

**知识点**:
- auto 推导返回类型
- decltype(auto) 的用法
- 返回引用的正确方式
- 推导规则的限制

### 3.3 constexpr 函数放松
**目标**: 在 constexpr 中使用更多语句

**示例代码**:
- `cpp14_constexpr_1` - 局部变量和循环
- `cpp14_constexpr_2` - constexpr 成员函数
- `cpp14_constexpr_3` - 编译期算法实现
- `cpp14_constexpr_4` - constexpr vs template

**知识点**:
- C++14 放松的限制
- 允许的语句类型
- 编译期计算优势
- constexpr 容器（部分支持）

### 3.4 变量模板
**目标**: 定义参数化的变量

**示例代码**:
- `cpp14_var_template_1` - 变量模板基础
- `cpp14_var_template_2` - 类型特征简化
- `cpp14_var_template_3` - 数学常量模板

**知识点**:
- 变量模板语法
- _v 后缀约定（如 is_same_v）
- pi<T> 等常量模板

### 3.5 [[deprecated]] 属性
**目标**: 标记废弃的代码

**示例代码**:
- `cpp14_deprecated_1` - 废弃函数和类
- `cpp14_deprecated_2` - 自定义废弃消息

**知识点**:
- [[deprecated]] 语法
- 编译器警告
- API 演化策略

### 3.6 二进制字面量和数字分隔符
**目标**: 提高数字字面量的可读性

**示例代码**:
- `cpp14_literals_1` - 二进制字面量 0b
- `cpp14_literals_2` - 数字分隔符
- `cpp14_literals_3` - 实用案例（位掩码等）

**知识点**:
- 0b 前缀
- 单引号分隔符 `1'000'000`
- 提高大数字可读性

### 3.7 标准库改进
**目标**: 使用 C++14 标准库新特性

**示例代码**:
- `cpp14_std_1` - make_unique 工厂函数
- `cpp14_std_2` - shared_timed_mutex
- `cpp14_std_3` - exchange 工具函数
- `cpp14_std_4` - 用户自定义字面量

**知识点**:
- std::make_unique
- std::exchange
- std::shared_timed_mutex
- 字面量运算符

---

## 第四章：C++17 - 现代 C++ 的成熟

### 4.1 结构化绑定 ⭐
**目标**: 从复合类型中解包多个值

**示例代码**:
- `cpp17_binding_1` - 基础结构化绑定
- `cpp17_binding_2` - 绑定数组和 tuple
- `cpp17_binding_3` - 绑定结构体成员
- `cpp17_binding_4` - 在循环中使用
- `cpp17_binding_5` - 引用和 const 绑定

**知识点**:
- auto [a, b, c] = expr 语法
- 支持的类型：数组、tuple-like、结构体
- 与范围 for 结合
- cv 限定符和引用

### 4.2 if/switch 初始化语句
**目标**: 在条件语句中声明临时变量

**示例代码**:
- `cpp17_init_stmt_1` - if 带初始化
- `cpp17_init_stmt_2` - switch 带初始化
- `cpp17_init_stmt_3` - 限制变量作用域
- `cpp17_init_stmt_4` - 与结构化绑定结合

**知识点**:
- if (init; condition) 语法
- 变量作用域限制
- 提高代码可读性
- 最佳实践

### 4.3 constexpr if ⭐
**目标**: 编译期条件分支

**示例代码**:
- `cpp17_constexpr_if_1` - 基础 constexpr if
- `cpp17_constexpr_if_2` - 简化模板元编程
- `cpp17_constexpr_if_3` - 替代 SFINAE
- `cpp17_constexpr_if_4` - 类型分发
- `cpp17_constexpr_if_5` - 递归终止条件

**知识点**:
- if constexpr 语法
- 编译期分支裁剪
- 简化模板代码
- 与 type_traits 结合

### 4.4 折叠表达式 ⭐
**目标**: 简化可变参数模板的参数包展开

**示例代码**:
- `cpp17_fold_1` - 一元折叠基础
- `cpp17_fold_2` - 二元折叠
- `cpp17_fold_3` - 实现通用函数（sum, print）
- `cpp17_fold_4` - 逻辑运算折叠
- `cpp17_fold_5` - 与 lambda 结合

**知识点**:
- 一元左折叠 `(... op pack)`
- 一元右折叠 `(pack op ...)`
- 二元折叠 `(init op ... op pack)`
- 支持的运算符

### 4.5 std::optional ⭐
**目标**: 表示可能不存在的值

**示例代码**:
- `cpp17_optional_1` - optional 基础
- `cpp17_optional_2` - 值访问和检查
- `cpp17_optional_3` - 工厂函数模式
- `cpp17_optional_4` - 链式调用 and_then/or_else
- `cpp17_optional_5` - 与异常处理对比

**知识点**:
- std::optional<T> 类型
- has_value(), value(), value_or()
- 隐式 bool 转换
- 替代指针和异常

### 4.6 std::variant ⭐
**目标**: 类型安全的联合体

**示例代码**:
- `cpp17_variant_1` - variant 基础
- `cpp17_variant_2` - std::visit 访问者
- `cpp17_variant_3` - 泛型 lambda 访问
- `cpp17_variant_4` - 状态机实现
- `cpp17_variant_5` - 异常安全性

**知识点**:
- std::variant<T1, T2, ...>
- std::get<T> 和 std::get_if<T>
- std::visit 访问模式
- 类型安全的 union

### 4.7 std::any
**目标**: 类型安全的 void* 替代

**示例代码**:
- `cpp17_any_1` - any 基础
- `cpp17_any_2` - any_cast 类型转换
- `cpp17_any_3` - 类型擦除应用
- `cpp17_any_4` - 性能考虑

**知识点**:
- std::any 类型
- type() 运行时类型查询
- any_cast 转换
- 使用场景和限制

### 4.8 std::string_view ⭐
**目标**: 高效的字符串视图

**示例代码**:
- `cpp17_string_view_1` - string_view 基础
- `cpp17_string_view_2` - 避免不必要的拷贝
- `cpp17_string_view_3` - 子串和解析
- `cpp17_string_view_4` - 生命周期陷阱
- `cpp17_string_view_5` - 性能对比

**知识点**:
- std::string_view 非拥有视图
- 零拷贝字符串操作
- 悬垂引用风险
- 最佳实践

### 4.9 文件系统库 ⭐
**目标**: 跨平台的文件系统操作

**示例代码**:
- `cpp17_filesystem_1` - 路径操作
- `cpp17_filesystem_2` - 文件和目录操作
- `cpp17_filesystem_3` - 递归遍历目录
- `cpp17_filesystem_4` - 文件属性和权限
- `cpp17_filesystem_5` - 临时文件和符号链接

**知识点**:
- std::filesystem::path
- 目录迭代器
- 文件查询和修改
- 跨平台路径处理

### 4.10 并行算法
**目标**: 使用执行策略并行化 STL 算法

**示例代码**:
- `cpp17_parallel_1` - 执行策略基础
- `cpp17_parallel_2` - 并行排序和搜索
- `cpp17_parallel_3` - 并行归约
- `cpp17_parallel_4` - 性能测量
- `cpp17_parallel_5` - 注意事项

**知识点**:
- std::execution::seq/par/par_unseq
- 并行算法的要求
- 数据竞争避免
- 性能提升场景

### 4.11 类模板参数推导（CTAD）
**目标**: 简化类模板实例化

**示例代码**:
- `cpp17_ctad_1` - CTAD 基础
- `cpp17_ctad_2` - 推导指引
- `cpp17_ctad_3` - 标准库容器的 CTAD
- `cpp17_ctad_4` - 自定义推导指引

**知识点**:
- 类模板参数推导
- 推导指引（deduction guides）
- std::pair, std::tuple 简化
- 何时需要显式指引

### 4.12 inline 变量
**目标**: 头文件中定义全局变量

**示例代码**:
- `cpp17_inline_var_1` - inline 变量基础
- `cpp17_inline_var_2` - 静态成员变量
- `cpp17_inline_var_3` - 常量和配置

**知识点**:
- inline 变量语法
- ODR（一处定义规则）
- 简化单例模式

### 4.13 嵌套命名空间
**目标**: 简化命名空间声明

**示例代码**:
- `cpp17_namespace_1` - 嵌套命名空间语法
- `cpp17_namespace_2` - 命名空间组织

**知识点**:
- namespace A::B::C 语法
- 代码组织最佳实践

### 4.14 其他语言特性
**目标**: 掌握 C++17 其他改进

**示例代码**:
- `cpp17_misc_1` - 保证的拷贝省略
- `cpp17_misc_2` - 异常规范简化
- `cpp17_misc_3` - __has_include 预处理
- `cpp17_misc_4` - UTF-8 字符字面量
- `cpp17_misc_5` - 十六进制浮点字面量
- `cpp17_misc_6` - 属性命名空间

**知识点**:
- 值类别和拷贝省略
- noexcept 类型系统
- 条件编译改进
- 字面量增强

---

## 第五章：综合应用与最佳实践

### 5.1 设计模式的现代实现
**目标**: 用现代 C++ 重新实现经典设计模式

**示例代码**:
- `advanced_pattern_1` - 单例模式（线程安全）
- `advanced_pattern_2` - 工厂模式（智能指针）
- `advanced_pattern_3` - 观察者模式（weak_ptr）
- `advanced_pattern_4` - 策略模式（lambda）
- `advanced_pattern_5` - 访问者模式（variant + visit）
- `advanced_pattern_6` - CRTP 静态多态

**知识点**:
- 现代 C++ 简化模式实现
- 性能优化技巧
- 类型安全改进

### 5.2 异常安全和 RAII
**目标**: 编写异常安全的代码

**示例代码**:
- `advanced_exception_1` - RAII 资源管理
- `advanced_exception_2` - 异常安全等级
- `advanced_exception_3` - 强异常安全保证
- `advanced_exception_4` - noexcept 与移动语义

**知识点**:
- RAII 惯用法
- 基本/强/不抛出保证
- copy-and-swap 技巧
- noexcept 优化

### 5.3 现代 C++ 性能优化
**目标**: 掌握性能优化技巧

**示例代码**:
- `advanced_perf_1` - 移动语义性能提升
- `advanced_perf_2` - 完美转发避免拷贝
- `advanced_perf_3` - string_view 零拷贝
- `advanced_perf_4` - constexpr 编译期计算
- `advanced_perf_5` - 内联和编译器优化
- `advanced_perf_6` - 缓存友好的数据结构

**知识点**:
- 避免不必要的拷贝
- 编译期计算
- 内存布局优化
- 性能测量工具

### 5.4 泛型编程和元编程
**目标**: 编写高度通用的代码

**示例代码**:
- `advanced_generic_1` - 概念模拟（C++20预告）
- `advanced_generic_2` - SFINAE 技巧集合
- `advanced_generic_3` - 编译期类型列表
- `advanced_generic_4` - 表达式模板
- `advanced_generic_5` - 类型擦除技术

**知识点**:
- 模板特化和偏特化
- SFINAE 和 enable_if
- 编译期算法
- 类型擦除

### 5.5 并发编程实战
**目标**: 构建线程安全的并发程序

**示例代码**:
- `advanced_concurrency_1` - 线程池实现
- `advanced_concurrency_2` - 生产者-消费者模式
- `advanced_concurrency_3` - 无锁队列
- `advanced_concurrency_4` - 并行任务系统
- `advanced_concurrency_5` - 协程模拟（C++20预告）

**知识点**:
- 线程同步技巧
- 无锁编程
- 任务并行模式
- 性能和正确性权衡

### 5.6 实用工具类库
**目标**: 实现常用的工具类

**示例代码**:
- `advanced_utils_1` - 作用域守卫（Scope Guard）
- `advanced_utils_2` - 懒加载容器
- `advanced_utils_3` - 对象池
- `advanced_utils_4` - 函数式编程工具
- `advanced_utils_5` - 编译期字符串

**知识点**:
- RAII 应用
- 延迟初始化
- 内存复用
- 函数式风格

### 5.7 与 C 和其他语言交互
**目标**: 实现跨语言互操作

**示例代码**:
- `advanced_interop_1` - C API 封装
- `advanced_interop_2` - 插件系统
- `advanced_interop_3` - JNI/Python C API 集成

**知识点**:
- extern "C" 链接
- ABI 兼容性
- 跨语言内存管理

---

## 第六章：项目实战

### 6.1 命令行工具
**项目**: 实现一个完整的命令行参数解析器

**功能**:
- 选项解析（短选项/长选项）
- 子命令支持
- 类型安全的参数转换
- 帮助信息生成

**涉及特性**: variant, optional, string_view, 结构化绑定

### 6.2 JSON 解析器
**项目**: 从零实现一个 JSON 解析器

**功能**:
- 符合 JSON 标准
- 错误处理和定位
- 对象模型和查询 API
- 序列化和反序列化

**涉及特性**: variant, optional, any, 递归解析

### 6.3 HTTP 服务器（简化版）
**项目**: 实现一个基础的 HTTP/1.1 服务器

**功能**:
- 多线程处理请求
- 路由和中间件
- 静态文件服务
- WebSocket 支持（可选）

**涉及特性**: 线程池, filesystem, string_view, lambda

### 6.4 表达式计算器
**项目**: 实现一个支持变量和函数的计算器

**功能**:
- 词法分析和语法分析
- 表达式求值
- 自定义函数
- 编译期常量折叠

**涉及特性**: variant, optional, constexpr if, 递归下降

### 6.5 对象序列化框架
**项目**: 实现类似 Protobuf 的序列化框架

**功能**:
- 反射和序列化
- 支持多种格式（二进制/JSON）
- 版本兼容性
- 代码生成（可选）

**涉及特性**: 模板元编程, type_traits, 完美转发

---

## 学习路线建议

### 初级学习路线（4-6 周）
1. **第一周**: 基础篇全部（继承与多态）
2. **第二周**: C++11 基础（2.1-2.6）
3. **第三周**: C++11 智能指针和类增强（2.7-2.9）
4. **第四周**: C++14 全部 + C++17 基础（3.1-3.7, 4.1-4.2）
5. **第五周**: C++17 重点特性（4.3-4.8）
6. **第六周**: 综合练习和小项目

### 中级学习路线（8-10 周）
在初级基础上增加：
1. **C++11 高级特性**: 可变参数模板、类型萃取（2.12-2.13）
2. **并发编程**: 线程库和原子操作（2.14-2.15）
3. **C++17 高级特性**: filesystem、并行算法（4.9-4.10）
4. **设计模式**: 现代实现（5.1）
5. **性能优化**: 实战技巧（5.3）
6. **中型项目**: JSON 解析器或命令行工具（6.1-6.2）

### 高级学习路线（12-16 周）
完整学习所有章节：
1. 系统学习所有基础和高级特性
2. 深入泛型编程和元编程（5.4）
3. 并发编程实战（5.5）
4. 完成多个综合项目（6.1-6.5）
5. 阅读和分析优秀开源项目代码
6. 性能调优和最佳实践总结

---

## 每个示例的结构

每个代码示例文件应包含：

```cpp
/**
 * 示例: cpp11_move_1.cpp
 * 主题: 左值和右值的区别
 *
 * 知识点:
 * - 左值（lvalue）和右值（rvalue）的定义
 * - 如何区分左值和右值
 * - 左值引用和右值引用
 *
 * 编译运行:
 * make cpp11_move_1
 */

#include <iostream>
#include <string>

// 演示代码...

int main() {
    // 示例代码...

    std::cout << "=== 示例说明 ===" << std::endl;
    // 输出说明...

    return 0;
}
```

---

## Makefile 结构示例

```makefile
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

# 基础篇
basic_inheritance_1: examples/basic/inheritance_1.cpp
	$(CXX) $(CXXFLAGS) $< -o build/$@ && ./build/$@

# C++11
cpp11_move_1: examples/cpp11/move_1.cpp
	$(CXX) $(CXXFLAGS) $< -o build/$@ && ./build/$@

# C++14
cpp14_lambda_1: examples/cpp14/lambda_1.cpp
	$(CXX) $(CXXFLAGS) $< -o build/$@ && ./build/$@

# C++17
cpp17_binding_1: examples/cpp17/binding_1.cpp
	$(CXX) $(CXXFLAGS) $< -o build/$@ && ./build/$@

# 综合项目
advanced_pattern_1: examples/advanced/pattern_1.cpp
	$(CXX) $(CXXFLAGS) $< -o build/$@ && ./build/$@

all: basic_all cpp11_all cpp14_all cpp17_all advanced_all

clean:
	rm -rf build/*

.PHONY: all clean
```

---

## 学习建议

### 1. 循序渐进
- 不要跳过基础篇，继承和多态是理解现代 C++ 的基础
- 按顺序学习，后面的特性常常依赖前面的概念
- 每学完一个小节，确保理解透彻再继续

### 2. 动手实践
- 每个示例都要亲自编译运行
- 尝试修改代码，观察结果变化
- 写注释总结自己的理解

### 3. 对比学习
- 对比传统 C++ 和现代 C++ 的写法
- 理解新特性解决了什么问题
- 思考何时该用、何时不该用

### 4. 性能意识
- 关注移动语义、完美转发等性能相关特性
- 使用性能测试验证优化效果
- 理解编译器的优化机制

### 5. 安全第一
- 使用智能指针管理内存
- 编写异常安全的代码
- 利用类型系统防止错误

### 6. 阅读标准
- 适当时候阅读 C++ 标准文档
- 理解特性的设计动机
- 关注边界情况和陷阱

### 7. 实战项目
- 完成每章的实战项目
- 尝试用现代 C++ 重构老代码
- 参与开源项目贡献

---

## 参考资源

### 书籍
- **Effective Modern C++** (Scott Meyers)
- **C++ Primer** (第5版)
- **The C++ Programming Language** (Bjarne Stroustrup)
- **C++17 - The Complete Guide** (Nicolai M. Josuttis)

### 在线资源
- cppreference.com - 最全面的 C++ 参考
- isocpp.org - C++ 标准委员会官网
- compiler explorer (godbolt.org) - 在线编译器
- cppinsights.io - 查看编译器的代码转换

### 工具
- 编译器: GCC 7+, Clang 5+, MSVC 2017+
- 调试: GDB, LLDB
- 性能分析: perf, Valgrind, Google Benchmark
- 静态分析: clang-tidy, cppcheck

---

## 总计示例数量

- **基础篇**: ~20 个示例
- **C++11**: ~60 个示例
- **C++14**: ~15 个示例
- **C++17**: ~45 个示例
- **综合应用**: ~25 个示例
- **项目实战**: 5 个完整项目

**总计**: 约 170+ 个代码示例，覆盖从基础到高级的完整学习路径。

---

## 版本历史

- **v1.0** (2025-11-21): 初始版本，完整大纲
- 后续根据学习反馈持续更新

---

**开始你的现代 C++ 之旅吧！** 🚀
