# Simple C Compiler

一个用C语言实现的简单编译器，支持基本的C语言功能。

## 功能特性

### 支持的语言功能

1. **数据类型**
   - `int` - 整型
   - `float` - 浮点型
   - `char` - 字符型
   - `void` - 空类型

2. **声明和定义**
   - 变量声明和初始化
   - 函数定义和调用
   - 参数列表

3. **运算符**
   - 算术运算: `+` `-` `*` `/` `%`
   - 赋值: `=`
   - 比较: `==` `!=` `<` `<=` `>` `>=`
   - 逻辑: `&&` `||` `!`
   - 位运算: `&` `|` `^` `~` `<<` `>>`

4. **控制流**
   - `if-else` 条件语句
   - `while` 循环
   - `for` 循环
   - `return` 语句

5. **其他**
   - 代码注释（`//` 和 `/* */`）
   - 块语句 `{}`
   - 数组访问（基础支持）

## 编译器设计

编译器包含三个主要阶段：

### 1. 词法分析 (Lexer)
- 文件: `lexer.c`
- 将源代码分解成tokens
- 处理关键字、标识符、运算符和分隔符

### 2. 语法分析 (Parser)
- 文件: `parser.c`
- 将tokens转换成抽象语法树 (AST)
- 实现递归下降解析
- 管理符号表和作用域

### 3. 代码生成 (Code Generator)
- 文件: `codegen.c`
- 从AST生成x86-64汇编代码
- 处理寄存器分配和内存管理

## 项目结构

```
compiler/
├── compiler.h      - 核心数据结构定义
├── lexer.c         - 词法分析器实现
├── parser.c        - 语法分析器实现
├── codegen.c       - 代码生成器实现
├── main.c          - 主程序入口
├── Makefile        - 编译脚本
├── sample.c        - 示例C程序
└── README.md       - 本文件
```

## 快速开始

### 构建编译器

```bash
cd compiler
make
```

### 运行编译器

**使用内置示例程序：**
```bash
./compiler
```

**编译自定义文件：**
```bash
./compiler sample.c
```

### 清理构建文件

```bash
make clean
```

## 示例程序

### 示例1：阶乘计算

```c
int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main() {
    int result = factorial(5);
    return result;
}
```

### 示例2：简单计算

```c
int add(int a, int b) {
    return a + b;
}

int multiply(int x, int y) {
    int result = x * y;
    return result;
}

int main() {
    int x = 10;
    int y = 20;
    int sum = add(x, y);
    int product = multiply(x, y);
    return sum;
}
```

## 编译器输出

编译器会输出以下信息：

1. **词法分析结果** - 所有tokens的列表
2. **AST结构** - 抽象语法树的树状表示
3. **生成的汇编代码** - x86-64汇编指令
4. **符号表** - 所有声明的变量和函数

示例输出：
```
=== Simple C Compiler ===

Step 1: Lexical Analysis
Tokenized successfully! Total tokens: 45

Step 2: Syntax Analysis
Parsing successful!
AST structure:
PROGRAM
  FUNCTION (main)
    DECLARATION (x)
      NUMBER (10)
    DECLARATION (y)
      NUMBER (20)
    ...

Step 3: Code Generation
Code generation complete!

=== Generated Assembly Code ===
; Generated C Code
.section .data
.section .text
.globl main
main:
    push rbp
    mov rsp, rbp
    ...

=== Symbol Table ===
Name                 Type       Scope      Address
----------------------------------------
factorial            function   0          0
main                 function   0          8
...
```

## 限制和注意事项

1. **当前版本的限制**
   - 生成的汇编代码是概念性的，不是完全可执行的
   - 不支持复杂的指针操作
   - 不支持结构体和联合体
   - 不支持预处理器指令（#define, #include等）

2. **符号表**
   - 支持作用域管理
   - 检测符号重定义

3. **错误处理**
   - 基本的错误报告
   - 显示错误位置（行号和列号）

## 扩展建议

该编译器可以通过以下方式扩展：

1. **增加语言特性**
   - 指针和引用
   - 结构体和联合体
   - 类型转换
   - 更多运算符

2. **改进代码生成**
   - 生成实际可执行的机器代码
   - 优化生成的汇编代码
   - 实现寄存器分配算法

3. **增加标准库支持**
   - printf/scanf的正确实现
   - 字符串处理函数
   - 内存管理函数

4. **改进错误处理**
   - 更详细的错误信息
   - 错误恢复机制
   - 警告系统

5. **代码优化**
   - 常数折叠
   - 死代码删除
   - 循环优化

## 相关概念

- **抽象语法树 (AST)** - 表示程序语法结构的树
- **符号表** - 存储变量和函数信息的表
- **作用域** - 变量和函数的可见范围
- **x86-64汇编** - 64位x86处理器的机器代码

## 学习资源

- 龙书：《编译原理》
- 虎书：《现代编译器实现》
- C语言标准文档

## 许可证

本项目仅供学习和教育用途。

---

**作者**: C Compiler Project
**版本**: 1.0
**最后更新**: 2026-02-06
