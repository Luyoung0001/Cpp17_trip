# C++17 学习之旅

> C++ 17 基础知识学习之旅，完全由 AI 生成的学习指南。
> 从继承多态到 C++17，由基础到融会贯通。

## 项目简介

本项目是一个系统化的 C++ 学习教程，包含从基础的继承与多态到 C++17 现代特性的完整学习路径。每个知识点都配有可运行的代码示例，帮助你深入理解 C++ 的各项特性。

## 项目结构

```
Cpp17_trip/
├── examples/          # 所有代码示例
│   ├── basic/        # 基础篇：继承与多态（19个示例）
│   ├── cpp11/        # C++11 特性示例（待添加）
│   ├── cpp14/        # C++14 特性示例（待添加）
│   ├── cpp17/        # C++17 特性示例（待添加）
│   └── advanced/     # 综合应用示例（待添加）
├── build/            # 编译输出目录
├── Makefile          # 主 Makefile
├── Makefile.basic    # 基础篇 Makefile
├── trip.md           # 完整学习大纲
└── README.md         # 本文件
```

## 快速开始

### 环境要求

- C++ 编译器（支持 C++17）：
  - GCC 7+
  - Clang 5+
  - MSVC 2017+
- Make 工具

### 编译并运行第一个示例

```bash
# 显示帮助信息
make help

# 运行第一个示例：公有继承基础
make basic_inheritance_1
```

## 使用指南

### 查看可用示例

```bash
# 显示主帮助信息
make help

# 显示基础篇的所有示例
make basic_help

# 显示其他章节帮助（待添加）
make cpp11_help
make cpp14_help
make cpp17_help
```

### 运行示例

每个示例都有独立的 make 目标，格式为 `make <示例名>`：

```bash
# 基础篇示例
make basic_inheritance_1    # 公有继承基础
make basic_virtual_1        # 虚函数基础
make basic_abstract_1       # 纯虚函数和抽象类
make basic_multi_1          # 基本多重继承
make basic_operator_1       # 算术运算符重载
make basic_special_1        # 拷贝构造和拷贝赋值

# ... 更多示例请使用 make basic_help 查看
```

### 编译所有示例（不运行）

```bash
make all
```

### 清理编译产物

```bash
make clean
```

### 查看项目统计

```bash
make stats
```

## 学习路线

### 第一章：基础篇 - 继承与多态 ✅ (已完成)

**1.1 基本继承** (3个示例)
- `basic_inheritance_1` - 公有继承基础
- `basic_inheritance_2` - 保护继承和私有继承
- `basic_inheritance_3` - 构造函数和析构函数的调用顺序

**1.2 虚函数与动态绑定** (4个示例)
- `basic_virtual_1` - 虚函数基础
- `basic_virtual_2` - 虚函数表和动态绑定
- `basic_virtual_3` - 虚析构函数的重要性
- `basic_virtual_4` - 协变返回类型

**1.3 纯虚函数与抽象类** (3个示例)
- `basic_abstract_1` - 纯虚函数和抽象类
- `basic_abstract_2` - 接口类设计模式
- `basic_abstract_3` - 模板方法模式

**1.4 多重继承** (4个示例)
- `basic_multi_1` - 基本多重继承
- `basic_multi_2` - 菱形继承问题
- `basic_multi_3` - 虚继承解决方案
- `basic_multi_4` - 混入（Mixin）模式

**1.5 运算符重载与特殊成员函数** (5个示例)
- `basic_operator_1` - 算术运算符重载
- `basic_operator_2` - 流运算符重载
- `basic_operator_3` - 下标和函数调用运算符
- `basic_special_1` - 拷贝构造和拷贝赋值
- `basic_special_2` - 三法则和五法则

**总计**: 19 个示例，约 4700 行代码

### 第二章：C++11 特性 🚧 (待添加)

- 自动类型推导 (auto, decltype)
- 移动语义和右值引用 ⭐
- Lambda 表达式 ⭐
- 智能指针 ⭐
- 可变参数模板
- 线程支持库
- ... 更多特性

### 第三章：C++14 特性 🚧 (待添加)

- 泛型 Lambda
- 返回类型推导
- constexpr 函数放松
- ... 更多特性

### 第四章：C++17 特性 🚧 (待添加)

- 结构化绑定 ⭐
- if/switch 初始化语句
- constexpr if ⭐
- 折叠表达式 ⭐
- std::optional, std::variant, std::any
- 文件系统库 ⭐
- ... 更多特性

### 第五章：综合应用 🚧 (待添加)

- 设计模式的现代实现
- 性能优化技巧
- 并发编程实战
- 实用工具类库

## 特色

- ✅ **系统化学习路径**：从基础到高级，循序渐进
- ✅ **可运行代码**：每个示例都能直接编译运行
- ✅ **详细注释**：代码中包含丰富的说明和知识点
- ✅ **实用示例**：贴近实际应用场景
- ✅ **一键运行**：使用 make 命令轻松编译运行
- ✅ **知识点总结**：每个示例都包含知识点总结

## 学习建议

1. **循序渐进**：按照章节顺序学习，不要跳过基础部分
2. **动手实践**：运行每个示例，观察输出结果
3. **修改代码**：尝试修改示例代码，加深理解
4. **阅读注释**：代码中的注释包含重要的知识点
5. **参考大纲**：查看 `trip.md` 了解完整的学习路线

## 常见问题

**Q: 如何查看所有可用的示例？**
A: 运行 `make basic_help` 查看基础篇的所有示例，其他章节同理。

**Q: 编译失败怎么办？**
A: 确保你的编译器支持 C++17 标准，GCC 需要 7.0 以上版本。

**Q: 如何直接运行编译好的程序？**
A: 编译后的程序在 `build/` 目录下，可以直接运行，例如 `./build/basic_inheritance_1`。

**Q: 可以在 Windows 上使用吗？**
A: 可以，但需要安装 MinGW 或使用 WSL。建议使用 Linux 或 macOS 获得最佳体验。

## 贡献

本项目完全由 AI 生成，如有问题或建议，欢迎提 Issue。

## 许可证

MIT License

## 致谢

- C++ 标准委员会
- C++ 社区的所有贡献者
- [cppreference.com](https://cppreference.com) - 最全面的 C++ 参考

---

**开始你的 C++ 现代特性学习之旅吧！** 🚀

```bash
make basic_inheritance_1
```
