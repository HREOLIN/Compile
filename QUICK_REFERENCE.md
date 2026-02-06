# C编译器 - 快速参考指南

## 快速开始

### 编译编译器
```bash
cd d:/Carl/Compile/compiler
make              # 或手动: gcc -o compiler *.c
```

### 运行编译器
```bash
./compiler              # 使用内置示例
./compiler program.c    # 编译指定文件
```

---

## 编译器架构速览

```
源代码 → [词法分析] → Tokens → [语法分析] → AST → [代码生成] → 汇编代码
         (lexer.c)            (parser.c)        (codegen.c)
```

---

## 支持的语言结构

### 1. 变量声明
```c
int x;              // 声明
int y = 10;         // 声明并初始化
float z = 3.14;
char c = 'A';
```

### 2. 函数定义
```c
返回类型 函数名(参数列表) {
    函数体
    return 值;
}

// 例子
int add(int a, int b) {
    return a + b;
}

void printHello() {
    // 没有返回值
}
```

### 3. 运算符
```c
// 算术
a + b           // 加法
a - b           // 减法
a * b           // 乘法
a / b           // 整除
a % b           // 取模

// 赋值
x = 10;         // 赋值

// 比较
a == b          // 等于
a != b          // 不等于
a < b           // 小于
a <= b          // 小于等于
a > b           // 大于
a >= b          // 大于等于

// 逻辑
a && b          // 逻辑AND
a || b          // 逻辑OR
!a              // 逻辑NOT

// 位运算
a & b           // 按位AND
a | b           // 按位OR
a ^ b           // 按位XOR
~a              // 按位NOT
a << n          // 左移
a >> n          // 右移
```

### 4. 控制流
```c
// if-else
if (条件) {
    // then块
} else {
    // else块
}

// while循环
while (条件) {
    // 循环体
}

// for循环
for (初始化; 条件; 步长) {
    // 循环体
}

// return语句
return 值;
```

### 5. 注释
```c
// 单行注释
/* 多行注释 */
```

---

## 数据结构

### Token (词法单元)
```c
Token {
    TokenType type      // INT, ID, NUMBER, etc.
    char value[256]     // token的值 ("10", "x", "+", etc.)
    int line            // 源代码行号
    int column          // 源代码列号
}
```

### ASTNode (抽象语法树节点)
```c
ASTNode {
    ASTNodeType type         // PROGRAM, FUNCTION, IF, WHILE, etc.
    DataType data_type       // INT, FLOAT, CHAR, VOID
    char value[256]          // 节点值 (变量名, 运算符, etc.)
    ASTNode **children       // 子节点数组
    int child_count          // 子节点数量
    int int_value            // 整数值
    float float_value        // 浮点值
}
```

### Symbol (符号表项)
```c
Symbol {
    char name[256]      // 符号名
    DataType type       // 数据类型
    int scope           // 作用域深度
    int address         // 内存地址
    int is_function     // 是否为函数
}
```

---

## 文件对应关系

| 文件 | 主要功能 | 关键函数 |
|------|---------|---------|
| lexer.c | 词法分析 | `tokenize()` |
| parser.c | 语法分析 | `parse()`, `parse_expression()`, `parse_statement()` |
| codegen.c | 代码生成 | `generate_code()`, `emit_code()` |
| main.c | 主程序 | `main()` |

---

## 常见任务

### 任务1：添加新的关键字

1. 在 `compiler.h` 中添加 token类型：
   ```c
   TOKEN_NEWKEYWORD
   ```

2. 在 `lexer.c` 中的 `get_keyword_type()` 添加：
   ```c
   if (strcmp(str, "keyword") == 0) return TOKEN_NEWKEYWORD;
   ```

3. 在 `lexer.c` 中的 `is_keyword()` 添加：
   ```c
   "keyword",  // 在关键字数组中
   ```

### 任务2：添加新的数据类型

1. 在 `compiler.h` 中修改 `DataType` 枚举：
   ```c
   typedef enum {
       TYPE_VOID, TYPE_INT, TYPE_FLOAT, TYPE_CHAR, TYPE_DOUBLE
   } DataType;
   ```

2. 在 `parser.c` 中的 `parse_declaration()` 添加处理：
   ```c
   if (token.type == TOKEN_DOUBLE) type = TYPE_DOUBLE;
   ```

### 任务3：修改生成的汇编代码

编辑 `codegen.c` 中的 `generate_ast_code()` 函数，找到相应的 case 语句并修改 `emit_code()` 调用。

---

## 调试技巧

### 查看生成的tokens
内置示例会打印所有tokens，查看格式：
```
Token: INT = 'int' (line 1)
Token: ID = 'x' (line 1)
```

### 查看AST结构
编译器会打印树状的AST结构，例如：
```
PROGRAM
  FUNCTION (main)
    DECLARATION (x)
      NUMBER (10)
    RETURN
      IDENTIFIER (x)
```

### 查看符号表
编译器会打印所有声明的符号：
```
Name                 Type       Scope      Address
main                 function   0          8
x                    int        1          8
```

### 添加调试输出
在代码中添加 `printf()` 来追踪执行：
```c
printf("DEBUG: Parsing expression\n");
```

编译时使用 `-g` 标志以支持调试：
```bash
gcc -g -o compiler *.c
```

---

## 性能参考

| 操作 | 复杂度 | 注释 |
|------|--------|------|
| 词法分析 | O(n) | n = 源代码字符数 |
| 语法分析 | O(n) | n = token数量 |
| 代码生成 | O(n) | n = AST节点数 |
| 符号表查询 | O(s) | s = 符号数量 (线性搜索) |
| 符号表插入 | O(1) | 常数时间 |

---

## 示例程序合集

### 例子1：计阶乘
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

### 例子2：循环求和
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

### 例子3：For循环
```c
int main() {
    int result = 1;
    int i;
    for (i = 1; i <= 5; i = i + 1) {
        result = result * i;
    }
    return result;
}
```

### 例子4：条件判断
```c
int main() {
    int x = 10;
    int y = 20;
    if (x < y) {
        return x;
    } else {
        return y;
    }
}
```

### 例子5：多函数调用
```c
int add(int a, int b) {
    return a + b;
}

int multiply(int a, int b) {
    return a * b;
}

int main() {
    int x = add(3, 4);      // 7
    int y = multiply(x, 2); // 14
    return y;
}
```

---

## 常见问题

**Q: 编译器能生成可执行文件吗？**
A: 不能。当前版本生成概念性的x86-64汇编代码。要创建可执行文件，需要额外的链接器支持。

**Q: 支持递归调用吗？**
A: 支持。编译器能正确处理函数递归调用。

**Q: 支持全局变量吗？**
A: 部分支持。当前符号表管理支持全局作用域（depth=0）。

**Q: 如何添加新的内置函数？**
A: 在 `lexer.c` 中识别函数名，在 `parser.c` 中处理参数，在 `codegen.c` 中生成调用代码。

**Q: 最大支持多少行代码？**
A: 取决于内存。MAX_TOKENS=10000, MAX_CODE=10000, 每行最多256字符。

---

## 资源链接

- **项目主文档**: README.md
- **项目总结**: PROJECT_SUMMARY.md  
- **扩展指南**: EXTENSION_GUIDE.md
- **编译器源代码**: compiler.h, lexer.c, parser.c, codegen.c, main.c

---

**最后更新**: 2026-02-06
**版本**: 1.0
