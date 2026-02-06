# 项目文件索引和目录结构

## 项目位置
```
d:\Carl\Compile\compiler\
```

## 完整目录结构

```
compiler/
│
├── 【源代码文件】
│   ├── compiler.h          (141行)  - 核心头文件，包含所有数据结构定义
│   ├── lexer.c             (289行)  - 词法分析器实现
│   ├── parser.c            (405行)  - 语法分析器和AST构建
│   ├── codegen.c           (217行)  - 代码生成器
│   └── main.c              (175行)  - 主程序入口
│
├── 【构建和配置文件】
│   ├── Makefile            - Make构建脚本
│   └── build.sh            - 编译和测试脚本
│
├── 【示例和测试文件】
│   └── sample.c            - 示例C程序
│
├── 【文档文件】
│   ├── README.md                    - 项目主文档
│   ├── PROJECT_SUMMARY.md           - 项目详细总结
│   ├── QUICK_REFERENCE.md           - 快速参考指南
│   ├── EXTENSION_GUIDE.md           - 扩展和优化指南
│   ├── INDEX.md                     - 本文件
│   └── COMPILATION_NOTES.md         - 编译说明（本文件下面）
│
└── 【生成的文件】(编译后)
    ├── compiler             - 可执行文件
    ├── *.o                  - 目标文件
    └── 其他编译产物
```

## 文件详解

### 源代码文件 (5个)

#### 1. compiler.h (141行)
**作用**: 核心数据结构定义和函数声明

**主要内容**:
- Token类型枚举 (30+ 种token)
- Token结构定义
- DataType枚举 (5种基本类型)
- ASTNodeType枚举 (18种节点类型)
- ASTNode结构定义
- Symbol结构定义
- Compiler全局上下文结构
- 所有函数的前向声明

**关键常量**:
```c
MAX_TOKENS = 10000      // 最大token数
MAX_SYMBOL_TABLE = 1000 // 最大符号数
MAX_CODE = 10000        // 最大代码行数
MAX_IDENTIFIER = 256    // 最大标识符长度
MAX_STRING = 256        // 最大字符串长度
```

#### 2. lexer.c (289行)
**作用**: 源代码词法分析

**主要函数**:
- `tokenize(const char *source)` - 词法分析主函数
- `is_keyword(const char *str)` - 检查是否为关键字
- `get_keyword_type(const char *str)` - 获取关键字对应的token类型
- `read_identifier(const char **source, Token *token)` - 读取标识符
- `read_number(const char **source, Token *token)` - 读取数字
- `read_string(const char **source, Token *token)` - 读取字符串
- `print_tokens(void)` - 打印所有tokens用于调试

**支持的特性**:
- 关键字识别 (11个关键字)
- 多字符运算符处理
- 单行和多行注释
- 字符串转义序列
- 行号和列号追踪

#### 3. parser.c (405行)
**作用**: 语法分析和AST构建

**主要函数**:
- `parse(void)` - 解析主入口
- `parse_program(void)` - 解析整个程序
- `parse_declaration(void)` - 解析声明
- `parse_function_def(...)` - 解析函数定义
- `parse_statement(void)` - 解析语句
- `parse_expression(void)` - 解析表达式
- `parse_term(void)` - 解析项
- `parse_factor(void)` - 解析因子
- `current_token()`, `peek_token()`, `advance()` - Token管理
- `add_symbol()`, `find_symbol()` - 符号表操作
- `push_scope()`, `pop_scope()` - 作用域管理
- `create_ast_node()`, `add_ast_child()` - AST管理

**支持的语法**:
- 变量声明和初始化
- 函数定义和调用
- 表达式 (算术, 逻辑, 比较, 赋值)
- 控制流 (if-else, while, for)
- 语句块和作用域

#### 4. codegen.c (217行)
**作用**: 从AST生成x86-64汇编代码

**主要函数**:
- `generate_code(ASTNode *ast)` - 代码生成主函数
- `emit_code(const char *format, ...)` - 发射汇编代码行
- `generate_ast_code(ASTNode *node)` - 递归生成代码

**生成的汇编指令**:
- 数据移动: mov
- 算术: add, sub, imul, idiv
- 比较和跳转: cmp, test, jz, jmp
- 函数调用: call, ret, push, pop
- 位操作: neg, inc, dec

**支持的构造**:
- 函数声明和定义
- 变量初始化
- 二元和一元运算
- 条件语句 (if-else)
- 循环语句 (while, for)
- 函数调用

#### 5. main.c (175行)
**作用**: 编译器驱动程序

**主要函数**:
- `main(int argc, char *argv[])` - 编译器入口点
- `print_ast(ASTNode *node, int depth)` - 打印AST树
- `print_generated_code(void)` - 打印生成的汇编代码
- `print_symbol_table(void)` - 打印符号表

**工作流程**:
1. 读取源代码 (从内置示例或文件)
2. 执行词法分析 (tokenization)
3. 执行语法分析 (parsing)
4. 执行代码生成 (code generation)
5. 输出结果报告

**输出内容**:
- 源代码显示
- Tokens列表
- AST树结构
- 生成的汇编代码
- 符号表

### 构建文件

#### Makefile
**作用**: 自动化编译和构建

**目标**:
```makefile
all       # 默认目标，编译编译器
clean     # 删除所有生成的文件
run       # 编译并运行（使用示例）
test      # 编译并测试（使用sample.c）
```

**使用**:
```bash
make              # 编译
make run          # 编译并运行
make clean        # 清理
```

#### build.sh
**作用**: Shell脚本化的构建和测试

**功能**:
- 编译编译器
- 运行内置示例
- 测试sample.c
- 检查编译结果

### 示例和测试文件

#### sample.c
**内容**: 一个简单的C程序示例

```c
int add(int a, int b) { return a + b; }
int multiply(int x, int y) { int result = x * y; return result; }
int main() { int x = 10; int y = 20; ... }
```

**用途**: 
- 测试编译器的多函数程序支持
- 演示变量声明和初始化
- 演示函数定义和调用

### 文档文件

#### README.md
**内容**: 项目的完整入门指南

**章节**:
- 项目概述
- 功能特性
- 编译器设计
- 快速开始
- 示例程序
- 编译器输出说明
- 限制和注意事项
- 扩展建议

**目标读者**: 新用户，想要快速了解项目

#### PROJECT_SUMMARY.md
**内容**: 项目的详细技术总结

**章节**:
- 项目概述
- 核心架构
- 文件结构
- 各模块详解
- 支持的语言特性
- 使用示例
- 编译和运行
- 设计亮点
- 扩展建议
- 学习价值

**目标读者**: 想要深入理解项目内部结构的开发者

#### QUICK_REFERENCE.md
**内容**: 快速参考和常见任务指南

**章节**:
- 快速开始
- 架构速览
- 支持的语言结构
- 数据结构简介
- 文件对应关系
- 常见任务
- 调试技巧
- 性能参考
- 示例程序合集
- 常见问题

**目标读者**: 需要快速查找信息的开发者

#### EXTENSION_GUIDE.md
**内容**: 详细的扩展和优化指南

**章节**:
- 添加新的运算符
- 添加新的语言特性
- 改进代码生成
- 优化编译器
- 新增高级功能
- 测试建议
- 性能优化

**目标读者**: 想要扩展编译器的开发者

#### INDEX.md (本文件)
**内容**: 项目文件索引和目录结构说明

---

## 核心算法概述

### 词法分析算法
```
对每个字符:
  - 跳过空白字符
  - 识别关键字或标识符
  - 识别数字或字符串
  - 识别运算符和分隔符
  - 处理注释
  → 生成Token
```

### 语法分析算法
```
递归下降解析:
  parse_program()
  ├─ parse_declaration() 或 parse_statement()
  │  ├─ parse_function_def()
  │  ├─ parse_statement()
  │  │  ├─ if / while / for 语句
  │  │  ├─ 块 {}
  │  │  └─ 表达式语句
  │  └─ parse_expression()
  │     ├─ parse_term()
  │     └─ parse_factor()
  │        ├─ 数字、字符串、标识符
  │        ├─ 括号表达式
  │        └─ 一元运算符
  → 生成AST
```

### 代码生成算法
```
遍历AST节点:
  对每个节点:
    - 递归处理子节点
    - 发射相应的汇编指令
    - 管理寄存器 (目前使用固定rcx)
    - 追踪栈帧
  → 生成汇编代码
```

---

## 文件大小统计

| 文件 | 行数 | 字节数 | 作用 |
|------|------|--------|------|
| compiler.h | 141 | ~4.5KB | 数据结构定义 |
| lexer.c | 289 | ~9.2KB | 词法分析 |
| parser.c | 405 | ~13.1KB | 语法分析 |
| codegen.c | 217 | ~7.1KB | 代码生成 |
| main.c | 175 | ~5.8KB | 主程序 |
| **总计** | **1227** | **~39.7KB** | 源代码总量 |

---

## 编译命令

### 单步编译
```bash
gcc -c -Wall -Wextra -g -std=c99 lexer.c
gcc -c -Wall -Wextra -g -std=c99 parser.c
gcc -c -Wall -Wextra -g -std=c99 codegen.c
gcc -c -Wall -Wextra -g -std=c99 main.c
gcc -o compiler lexer.o parser.o codegen.o main.o
```

### 一步编译
```bash
gcc -Wall -Wextra -g -std=c99 -o compiler main.c lexer.c parser.c codegen.c
```

### 使用Make
```bash
make              # 编译
make clean        # 清理
make run          # 编译并运行
```

---

## 修改指南

### 要添加新的关键字？
→ 编辑: `lexer.c` + `compiler.h`
→ 参考: QUICK_REFERENCE.md 的"任务1"

### 要添加新的数据类型？
→ 编辑: `parser.c` + `compiler.h`
→ 参考: QUICK_REFERENCE.md 的"任务2"

### 要修改生成的汇编代码？
→ 编辑: `codegen.c`
→ 参考: QUICK_REFERENCE.md 的"任务3"

### 要添加新的语言特性（如指针、数组）？
→ 参考: EXTENSION_GUIDE.md

### 要优化编译器性能？
→ 参考: EXTENSION_GUIDE.md 的"优化编译器"章节

---

## 快速导航

| 我想... | 查看文件 | 相关部分 |
|--------|---------|---------|
| 快速上手 | README.md | "快速开始" |
| 理解架构 | PROJECT_SUMMARY.md | "编译器设计" |
| 查找语法 | QUICK_REFERENCE.md | "支持的语言结构" |
| 添加功能 | EXTENSION_GUIDE.md | 各相关章节 |
| 修改代码 | QUICK_REFERENCE.md | "常见任务" |
| 调试问题 | QUICK_REFERENCE.md | "调试技巧" |
| 查看源代码 | *.c 文件 | 相应的模块 |

---

## 常用路径

```
项目根: d:/Carl/Compile/compiler/
源代码: compiler.h, *.c
文档: *.md
示例: sample.c
可执行文件: compiler (编译后生成)
```

---

## 版本历史

**v1.0 (2026-02-06)**
- 初始版本
- 完整的词法分析、语法分析、代码生成
- 支持基本C语言特性
- 包含详细文档

---

## 许可证

本项目仅供学习和教育用途。

---

**最后更新**: 2026-02-06
**维护人**: C Compiler Project
**难度等级**: ★★★★☆ (进阶/教学)
