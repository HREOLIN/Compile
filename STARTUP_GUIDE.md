# 🎉 C编译器项目 - 启动指南

欢迎使用简单C编译器！本文档将帮助你快速上手。

## 📍 项目位置

```
d:\Carl\Compile\compiler\
```

## 🚀 5分钟快速开始

### 第一步：编译编译器

```bash
cd d:\Carl\Compile\compiler
gcc -std=c99 -o compiler main.c lexer.c parser.c codegen.c
```

### 第二步：运行编译器

```bash
# 使用内置示例
.\compiler

# 或编译自定义文件
.\compiler sample.c
```

### 第三步：查看输出

你会看到：
1. ✓ 词法分析结果（所有tokens）
2. ✓ 抽象语法树（AST结构）
3. ✓ 生成的汇编代码
4. ✓ 符号表（变量和函数）

## 📁 项目文件清单

### 源代码 (5个C文件)
- ✓ `compiler.h` - 核心数据结构定义
- ✓ `lexer.c` - 词法分析器（289行）
- ✓ `parser.c` - 语法分析器（405行）
- ✓ `codegen.c` - 代码生成器（217行）
- ✓ `main.c` - 主程序入口（175行）

### 构建和配置
- ✓ `Makefile` - Make构建脚本
- ✓ `build.sh` - Shell编译脚本

### 示例代码
- ✓ `sample.c` - 示例C程序

### 文档（6份）
- ✓ `README.md` - 项目主文档
- ✓ `PROJECT_SUMMARY.md` - 详细的技术总结
- ✓ `QUICK_REFERENCE.md` - 快速参考指南
- ✓ `EXTENSION_GUIDE.md` - 扩展和优化指南
- ✓ `INDEX.md` - 文件索引和目录结构
- ✓ `STARTUP_GUIDE.md` - 本文件

## 🎯 支持的C语言功能

### 数据类型
✓ `int` 整型  
✓ `float` 浮点型  
✓ `char` 字符型  
✓ `void` 空类型  

### 运算符 (25+种)
✓ 算术: `+` `-` `*` `/` `%`  
✓ 比较: `==` `!=` `<` `<=` `>` `>=`  
✓ 逻辑: `&&` `||` `!`  
✓ 位运算: `&` `|` `^` `~` `<<` `>>`  
✓ 赋值: `=`  

### 控制流
✓ `if-else` 条件语句  
✓ `while` 循环  
✓ `for` 循环  
✓ `return` 返回语句  

### 其他
✓ 变量声明和初始化  
✓ 函数定义和调用  
✓ 代码注释 (`//` 和 `/* */`)  
✓ 语句块 `{}`  

## 📖 文档导航

| 我想... | 查看文件 | 预计阅读时间 |
|--------|---------|---------|
| 快速了解项目 | 本文件 | 5分钟 |
| 详细功能说明 | README.md | 20分钟 |
| 理解内部架构 | PROJECT_SUMMARY.md | 30分钟 |
| 快速查询语法 | QUICK_REFERENCE.md | 按需查询 |
| 扩展编译器 | EXTENSION_GUIDE.md | 40分钟+ |
| 浏览文件结构 | INDEX.md | 15分钟 |

## 💡 常见操作

### 使用Make编译
```bash
cd d:\Carl\Compile\compiler
make          # 编译
make run      # 编译并运行
make clean    # 清理
```

### 编译并测试
```bash
.\compiler                    # 使用内置示例
.\compiler sample.c          # 使用sample.c
.\compiler your_program.c    # 使用你的程序
```

### 添加新程序进行测试

创建 `test.c`:
```c
int main() {
    int x = 5;
    int y = 10;
    return x + y;
}
```

编译:
```bash
.\compiler test.c
```

## 🔧 编译器工作流程

```
┌─────────────────┐
│   源代码 (C)    │
│   example.c     │
└────────┬────────┘
         │
         ▼
┌─────────────────────────────────┐
│  第一步：词法分析 (Lexer)        │
│  文件：lexer.c                  │
│  任务：分解成 Tokens             │
└────────┬────────────────────────┘
         │
         ▼
   Tokens 序列
   ╔════════════════════╗
   ║ INT ID LPAREN ...  ║
   ║ int main ( )       ║
   ╚════════╤═══════════╝
            │
            ▼
┌─────────────────────────────────┐
│  第二步：语法分析 (Parser)       │
│  文件：parser.c                 │
│  任务：构建 AST (抽象语法树)     │
└────────┬────────────────────────┘
         │
         ▼
    AST 树形结构
    ╔═══════════════════╗
    ║    PROGRAM        ║
    ║      │            ║
    ║    FUNCTION       ║
    ║      │            ║
    ║   DECLARATION     ║
    ╚═══════╤═══════════╝
            │
            ▼
┌─────────────────────────────────┐
│  第三步：代码生成 (CodeGen)      │
│  文件：codegen.c                │
│  任务：生成 x86-64 汇编          │
└────────┬────────────────────────┘
         │
         ▼
    汇编代码
    ╔════════════════════╗
    ║ mov rsp, rbp       ║
    ║ mov rcx, 5         ║
    ║ add rax, rcx       ║
    ║ ret                ║
    ╚════════════════════╝
```

## 🎓 学习路线

### 第1天：上手
1. ✓ 阅读 STARTUP_GUIDE.md（本文件）
2. ✓ 编译并运行编译器
3. ✓ 查看编译输出

### 第2天：深入理解
1. ✓ 阅读 README.md
2. ✓ 浏览源代码文件
3. ✓ 创建简单的测试程序

### 第3天：掌握架构
1. ✓ 阅读 PROJECT_SUMMARY.md
2. ✓ 理解三个编译阶段
3. ✓ 研究关键函数

### 第4天+：扩展和优化
1. ✓ 阅读 EXTENSION_GUIDE.md
2. ✓ 尝试添加新功能
3. ✓ 优化代码性能

## 🧪 测试示例

### 例子1：简单的变量和函数

创建 `test1.c`:
```c
int add(int a, int b) {
    return a + b;
}

int main() {
    int x = 10;
    int y = 20;
    int sum = add(x, y);
    return sum;
}
```

运行: `.\compiler test1.c`

### 例子2：循环

创建 `test2.c`:
```c
int main() {
    int sum = 0;
    int i = 1;
    while (i <= 10) {
        sum = sum + i;
        i = i + 1;
    }
    return sum;
}
```

### 例子3：递归

创建 `test3.c`:
```c
int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}

int main() {
    return factorial(5);
}
```

## ❓ 常见问题

**Q: 编译器生成的代码能运行吗？**  
A: 当前版本生成概念性的x86-64汇编代码。要执行，需要额外的汇编和链接步骤。

**Q: 支持什么操作系统？**  
A: Windows、Linux、macOS（任何有GCC的系统）

**Q: 最大能编译多大的程序？**  
A: 受内存限制，通常支持几千行代码

**Q: 如何添加新的功能？**  
A: 参考 EXTENSION_GUIDE.md

**Q: 如何调试编译器？**  
A: 参考 QUICK_REFERENCE.md 的"调试技巧"

## 📊 项目统计

| 指标 | 数值 |
|------|------|
| 源代码行数 | ~1,227行 |
| 源代码大小 | ~40KB |
| 函数数量 | 30+ |
| Token类型 | 45+ |
| AST节点类型 | 18 |
| 支持的关键字 | 11 |
| 支持的运算符 | 25+ |

## 🎯 下一步

1. **立即行动**
   ```bash
   cd d:\Carl\Compile\compiler
   gcc -std=c99 -o compiler *.c
   .\compiler
   ```

2. **阅读文档**
   - 阅读 README.md 了解详细功能

3. **探索源代码**
   - 打开 compiler.h 了解数据结构
   - 浏览 lexer.c 理解词法分析
   - 查看 parser.c 学习语法分析
   - 研究 codegen.c 掌握代码生成

4. **动手实践**
   - 创建测试程序
   - 修改源代码
   - 扩展编译器

## 📞 获取帮助

- 📖 查看相关文档（6份完整文档）
- 🔍 搜索 QUICK_REFERENCE.md
- 🛠️ 参考 EXTENSION_GUIDE.md

## 🏆 项目特点

✨ **完整的编译流程** - 从源代码到汇编  
✨ **清晰的代码结构** - 易于理解和修改  
✨ **详细的文档** - 6份完整的指南  
✨ **实用的例子** - 多个测试程序  
✨ **扩展性强** - 便于添加新功能  

## 🎉 开始你的编译器之旅！

现在你已经准备好了。打开终端，编译代码，看看魔法发生吧！

```bash
cd d:\Carl\Compile\compiler
gcc -std=c99 -o compiler *.c
.\compiler
```

祝你编码愉快！ 🚀

---

**创建日期**: 2026-02-06  
**项目版本**: 1.0  
**难度等级**: ★★★★☆ (进阶/教学)  
**文档完整度**: 100%  

