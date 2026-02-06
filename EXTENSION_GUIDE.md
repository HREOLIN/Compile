# 编译器扩展指南

本文档提供了扩展简单C编译器的实用指南。

## 目录
1. [添加新的运算符](#添加新的运算符)
2. [添加新的语言特性](#添加新的语言特性)
3. [改进代码生成](#改进代码生成)
4. [优化编译器](#优化编译器)

---

## 添加新的运算符

### 例子：添加增量运算符 (++ 和 --)

**步骤1: 在compiler.h中添加token类型**

```c
typedef enum {
    // ... 现有token ...
    TOKEN_INCREMENT,  // ++
    TOKEN_DECREMENT,  // --
    // ... 其他token ...
} TokenType;
```

**步骤2: 在lexer.c中处理新运算符**

在`tokenize()`函数中添加识别代码：

```c
else if (*p == '+' && *(p+1) == '+') {
    token.type = TOKEN_INCREMENT;
    strcpy(token.value, "++");
    p += 2;
}
else if (*p == '-' && *(p+1) == '-') {
    token.type = TOKEN_DECREMENT;
    strcpy(token.value, "--");
    p += 2;
}
```

**步骤3: 在parser.c中处理新运算符**

修改`parse_factor()`来处理前置++/-:

```c
else if (token.type == TOKEN_INCREMENT || token.type == TOKEN_DECREMENT) {
    Token op = current_token();
    advance();
    ASTNode *operand = parse_factor();
    
    node = create_ast_node(AST_UNARY_OP);
    strcpy(node->value, op.value);
    add_ast_child(node, operand);
}
```

**步骤4: 在codegen.c中生成代码**

在`generate_ast_code()`的AST_UNARY_OP分支中添加：

```c
else if (strcmp(node->value, "++") == 0) {
    emit_code("    inc rcx");
} else if (strcmp(node->value, "--") == 0) {
    emit_code("    dec rcx");
}
```

---

## 添加新的语言特性

### 例子1：添加数组支持

**步骤1: 修改符号表以支持数组**

```c
typedef struct {
    char name[MAX_IDENTIFIER];
    DataType type;
    int size;
    int array_size;  // 新增：数组大小
    int scope;
    int address;
    int is_function;
} Symbol;
```

**步骤2: 在parser.c中处理数组声明**

```c
// 在parse_declaration()中
if (current_token().type == TOKEN_LBRACKET) {
    advance();
    int array_size = atoi(current_token().value);
    match(TOKEN_NUMBER);
    match(TOKEN_RBRACKET);
    
    // 声明数组符号
    add_symbol(name, type, 4 * array_size);
    
    ASTNode *decl = create_ast_node(AST_DECLARATION);
    decl->data_type = type;
    strcpy(decl->value, name);
    // ... 处理初始化 ...
}
```

**步骤3: 在codegen.c中生成数组访问代码**

```c
case AST_ARRAY_ACCESS: {
    emit_code("; Array access: %s", node->value);
    if (node->child_count > 0) {
        generate_ast_code(node->children[0]); // 索引
        emit_code("    mov rax, rcx");
        emit_code("    imul rax, 8");  // 假设元素大小为8字节
        emit_code("    lea rcx, [rbx + rax]");
    }
    break;
}
```

### 例子2：添加指针支持

**步骤1: 修改数据类型枚举**

```c
typedef enum {
    TYPE_VOID, TYPE_INT, TYPE_FLOAT, TYPE_CHAR,
    TYPE_POINTER,    // 新增
    TYPE_ARRAY       // 新增
} DataType;
```

**步骤2: 在parser.c中处理指针声明**

```c
// 在parse_declaration()中
int pointer_level = 0;
while (current_token().type == TOKEN_BITAND) {
    pointer_level++;
    advance();
}

if (pointer_level > 0) {
    // 存储指针级别
    // 修改类型为TYPE_POINTER
}
```

**步骤3: 在codegen.c中处理指针解引用**

```c
// 处理 *ptr
if (strcmp(node->value, "*") == 0 && node->child_count > 0) {
    generate_ast_code(node->children[0]);
    emit_code("    mov rax, rcx");
    emit_code("    mov rcx, [rax]");  // 解引用
}
```

---

## 改进代码生成

### 优化1：改进的寄存器分配

当前实现使用固定的寄存器 (rcx)。可以改进为：

```c
typedef struct {
    char *register_name;
    int available;
    int value;
} Register;

static Register registers[] = {
    {"rax", 1, -1},
    {"rbx", 1, -1},
    {"rcx", 1, -1},
    {"rdx", 1, -1},
    {NULL, 0, -1}
};

static int allocate_register(void) {
    for (int i = 0; registers[i].register_name != NULL; i++) {
        if (registers[i].available) {
            registers[i].available = 0;
            return i;
        }
    }
    error("Out of registers");
    return -1;
}

static void free_register(int reg) {
    registers[reg].available = 1;
    registers[reg].value = -1;
}
```

### 优化2：函数调用约定

正确实现x86-64 System V ABI调用约定：

```c
static const char *arg_registers[] = {
    "rdi",  // 第1个整数参数
    "rsi",  // 第2个整数参数
    "rdx",  // 第3个整数参数
    "rcx",  // 第4个整数参数
    "r8",   // 第5个整数参数
    "r9"    // 第6个整数参数
};

// 在生成函数调用时使用这些寄存器
for (int i = 0; i < node->child_count && i < 6; i++) {
    generate_ast_code(node->children[i]);
    emit_code("    mov %s, rax", arg_registers[i]);
}
```

### 优化3：栈帧管理

改进的栈帧设置：

```c
static int stack_offset = 0;

static void enter_function(void) {
    emit_code("    push rbp");
    emit_code("    mov rbp, rsp");
    stack_offset = 0;
}

static void exit_function(void) {
    emit_code("    mov rsp, rbp");
    emit_code("    pop rbp");
    emit_code("    ret");
}

static int allocate_local(int size) {
    stack_offset += size;
    return -stack_offset;  // 返回相对于rbp的偏移
}
```

---

## 优化编译器

### 优化1：常数折叠

在代码生成阶段进行常数表达式化简：

```c
static int is_constant(ASTNode *node) {
    return node->type == AST_NUMBER;
}

static int evaluate_constant(ASTNode *node) {
    if (node->type == AST_NUMBER) {
        return node->int_value;
    }
    return 0;
}

static void optimize_binary_op(ASTNode *node) {
    if (node->type == AST_BINARY_OP && 
        node->child_count == 2 &&
        is_constant(node->children[0]) &&
        is_constant(node->children[1])) {
        
        int left = evaluate_constant(node->children[0]);
        int right = evaluate_constant(node->children[1]);
        int result = 0;
        
        if (strcmp(node->value, "+") == 0) {
            result = left + right;
        } else if (strcmp(node->value, "-") == 0) {
            result = left - right;
        }
        // ... 其他运算符 ...
        
        // 用常数替换表达式
        node->type = AST_NUMBER;
        node->int_value = result;
        node->child_count = 0;
    }
}
```

### 优化2：死代码消除

检测和移除无法执行的代码：

```c
static int is_unreachable_code(ASTNode *prev) {
    // 如果前一个语句是无条件return，则后续代码无法执行
    if (prev && prev->type == AST_RETURN) {
        return 1;
    }
    return 0;
}
```

### 优化3：符号表改进 - 哈希表

用哈希表替代线性搜索：

```c
#define SYMBOL_TABLE_SIZE 256

typedef struct {
    Symbol symbols[SYMBOL_TABLE_SIZE];
    int size;
} SymbolTable;

static unsigned int hash(const char *name) {
    unsigned int h = 0;
    for (int i = 0; name[i]; i++) {
        h = h * 31 + name[i];
    }
    return h % SYMBOL_TABLE_SIZE;
}

static void add_symbol_hash(const char *name, DataType type, int size) {
    unsigned int idx = hash(name);
    // 处理哈希冲突 (开放寻址或链式法)
    compiler.symbols[idx] = create_symbol(name, type, size);
}

static int find_symbol_hash(const char *name) {
    unsigned int idx = hash(name);
    // 查找符号
    if (strcmp(compiler.symbols[idx].name, name) == 0) {
        return idx;
    }
    return -1;
}
```

### 优化4：更好的错误处理

添加错误恢复机制：

```c
typedef struct {
    int line;
    int column;
    char message[256];
    int error_type;  // ERROR, WARNING, NOTE
} CompilerMessage;

static CompilerMessage messages[MAX_ERRORS];
static int message_count = 0;

void report_error(int line, int column, const char *message) {
    if (message_count < MAX_ERRORS) {
        messages[message_count].line = line;
        messages[message_count].column = column;
        strcpy(messages[message_count].message, message);
        messages[message_count].error_type = ERROR;
        message_count++;
    }
}

void print_error_summary(void) {
    printf("\nCompilation Summary:\n");
    printf("Errors: %d\n", error_count);
    printf("Warnings: %d\n", warning_count);
    
    for (int i = 0; i < message_count; i++) {
        printf("Line %d, Column %d: %s\n",
               messages[i].line,
               messages[i].column,
               messages[i].message);
    }
}
```

---

## 新增高级功能

### 功能1：类型检查

```c
int check_type_compatibility(DataType left, DataType right) {
    if (left == right) return 1;
    
    // 允许的隐式转换
    if ((left == TYPE_INT && right == TYPE_FLOAT) ||
        (left == TYPE_FLOAT && right == TYPE_INT)) {
        return 1;  // 允许（可能需要警告）
    }
    
    return 0;  // 类型不兼容
}
```

### 功能2：中间代码表示 (IR)

添加一个中间表示层以便进行优化：

```c
typedef enum {
    IR_LOAD,      // 加载值
    IR_STORE,     // 存储值
    IR_ADD,       // 加法
    IR_SUB,       // 减法
    IR_MUL,       // 乘法
    IR_DIV,       // 除法
    IR_LABEL,     // 标签
    IR_GOTO,      // 无条件跳转
    IR_COND_GOTO, // 条件跳转
    IR_CALL,      // 函数调用
    IR_RETURN,    // 返回
} IROpType;

typedef struct {
    IROpType op;
    char *result;    // 结果临时值
    char *operand1;  // 操作数1
    char *operand2;  // 操作数2
    int label;       // 用于跳转
} IRInstruction;
```

---

## 测试建议

对新添加的功能进行全面测试：

```c
// test.c
void test_increment() {
    int x = 5;
    int y = ++x;  // y应为6，x应为6
    assert(x == 6);
    assert(y == 6);
}

void test_arrays() {
    int arr[10];
    arr[0] = 5;
    arr[1] = 10;
    assert(arr[0] == 5);
    assert(arr[1] == 10);
}

void test_pointers() {
    int x = 42;
    int *p = &x;
    assert(*p == 42);
}
```

---

## 性能优化建议

| 优化 | 复杂度 | 预期改进 |
|------|--------|---------|
| 符号表哈希化 | 低 | 10倍查询速度 |
| 常数折叠 | 中 | 减少代码大小 |
| 死代码消除 | 中 | 减少代码大小 |
| 循环优化 | 高 | 10-50倍循环速度 |
| 寄存器优化 | 高 | 代码质量提升 |

---

## 参考资源

- **龙书**: Engineering a Compiler (Dragon Book)
- **虎书**: Modern Compiler Implementation in C
- **x86-64 ABI**: System V AMD64 ABI Specification
- **GCC源代码**: 学习实际编译器实现

---

**最后更新**: 2026-02-06
