# ========================================
# C++17 学习之旅 - 主 Makefile
# ========================================
#
# 使用方法:
#   make <target>     - 编译并运行指定示例
#   make help         - 显示帮助信息
#   make basic_help   - 显示基础篇帮助
#   make clean        - 清理编译产物
#
# 示例:
#   make basic_inheritance_1    - 运行公有继承基础示例
#   make cpp11_move_1           - 运行移动语义示例
#
# ========================================

# 编译器配置
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -Wpedantic -g -O2

# 目录配置
BUILD_DIR := build
EXAMPLES_DIR := examples

# 确保构建目录存在
$(shell mkdir -p $(BUILD_DIR))

# 导入各章节的 Makefile
include Makefile.basic
include Makefile.cpp11
include Makefile.cpp14
include Makefile.cpp17
# include Makefile.advanced # 后续添加

# ========================================
# 通用目标
# ========================================

# 默认目标：显示帮助
.DEFAULT_GOAL := help

# 帮助信息
help:
	@echo "╔════════════════════════════════════════════════════════════════╗"
	@echo "║          C++17 学习之旅 - 完整学习指南                         ║"
	@echo "╠════════════════════════════════════════════════════════════════╣"
	@echo "║  从继承多态到 C++17，由基础到融会贯通                          ║"
	@echo "╚════════════════════════════════════════════════════════════════╝"
	@echo ""
	@echo "使用方法:"
	@echo "  make <示例名>         编译并运行指定示例"
	@echo "  make help            显示此帮助信息"
	@echo "  make clean           清理所有编译产物"
	@echo ""
	@echo "各章节帮助:"
	@echo "  make basic_help      第一章：基础篇 - 继承与多态 (19个示例)"
	@echo "  make cpp11_help      第二章：C++11 特性 (待添加)"
	@echo "  make cpp14_help      第三章：C++14 特性 (待添加)"
	@echo "  make cpp17_help      第四章：C++17 特性 (待添加)"
	@echo "  make advanced_help   第五章：综合应用 (待添加)"
	@echo ""
	@echo "快速开始:"
	@echo "  make basic_inheritance_1    运行第一个示例"
	@echo ""
	@echo "提示: 使用 Tab 键自动补全示例名称"
	@echo ""

# 清理
clean:
	@echo "清理构建目录..."
	rm -rf $(BUILD_DIR)/*
	@echo "清理完成"

# 创建构建目录
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# ========================================
# 章节目标（待添加）
# ========================================

# 占位符帮助
advanced_help:
	@echo "综合应用章节尚未添加，敬请期待..."

# ========================================
# 全部编译目标
# ========================================

# 编译所有示例（不运行）
all: basic_all_build cpp11_all_build cpp14_all_build cpp17_all_build
	@echo ""
	@echo "所有示例编译完成！"
	@echo "可执行文件在 $(BUILD_DIR)/ 目录下"

# 统计信息
stats:
	@echo "项目统计:"
	@echo "  源文件数量: $$(find examples -name '*.cpp' | wc -l)"
	@echo "  总代码行数: $$(find examples -name '*.cpp' | xargs wc -l | tail -1)"
	@echo "  编译产物: $$(ls -1 $(BUILD_DIR) 2>/dev/null | wc -l) 个"

# ========================================
# PHONY 声明
# ========================================

.PHONY: help clean all stats \
        basic_help cpp11_help cpp14_help cpp17_help advanced_help
