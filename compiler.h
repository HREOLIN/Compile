#ifndef COMPILER_H
#define COMPILER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 10000
#define MAX_SYMBOL_TABLE 1000
#define MAX_CODE 10000
#define MAX_IDENTIFIER 256
#define MAX_STRING 256

/* Token类型定义 */
typedef enum {
    /* 关键字 */
    TOKEN_INT, TOKEN_FLOAT, TOKEN_CHAR, TOKEN_VOID,
    TOKEN_IF, TOKEN_ELSE, TOKEN_WHILE, TOKEN_FOR, TOKEN_RETURN,
    TOKEN_PRINTF, TOKEN_SCANF,
    
    /* 标识符和常数 */
    TOKEN_ID, TOKEN_NUMBER, TOKEN_STRING,
    
    /* 运算符 */
    TOKEN_PLUS, TOKEN_MINUS, TOKEN_MUL, TOKEN_DIV, TOKEN_MOD,
    TOKEN_ASSIGN, TOKEN_EQ, TOKEN_NE, TOKEN_LT, TOKEN_LE, TOKEN_GT, TOKEN_GE,
    TOKEN_AND, TOKEN_OR, TOKEN_NOT,
    TOKEN_BITAND, TOKEN_BITOR, TOKEN_BITXOR, TOKEN_BITNOT, TOKEN_LSHIFT, TOKEN_RSHIFT,
    
    /* 分隔符 */
    TOKEN_LPAREN, TOKEN_RPAREN, TOKEN_LBRACE, TOKEN_RBRACE, TOKEN_LBRACKET, TOKEN_RBRACKET,
    TOKEN_SEMICOLON, TOKEN_COMMA, TOKEN_DOT, TOKEN_ARROW,
    
    /* 特殊 */
    TOKEN_EOF,
    TOKEN_NEWLINE
} TokenType;

/* Token结构 */
typedef struct {
    TokenType type;
    char value[MAX_IDENTIFIER];
    int line;
    int column;
} Token;

/* 数据类型 */
typedef enum {
    TYPE_VOID, TYPE_INT, TYPE_FLOAT, TYPE_CHAR, TYPE_POINTER, TYPE_ARRAY
} DataType;

/* 符号表项 */
typedef struct {
    char name[MAX_IDENTIFIER];
    DataType type;
    int size;
    int scope; /* 作用域深度 */
    int address; /* 内存地址或偏移量 */
    int is_function;
    int param_count;
} Symbol;

/* AST节点类型 */
typedef enum {
    AST_PROGRAM, AST_FUNCTION, AST_VARIABLE, AST_ASSIGNMENT,
    AST_IF, AST_WHILE, AST_FOR, AST_RETURN,
    AST_CALL, AST_BINARY_OP, AST_UNARY_OP,
    AST_NUMBER, AST_STRING, AST_IDENTIFIER, AST_ARRAY_ACCESS,
    AST_BLOCK, AST_DECLARATION
} ASTNodeType;

/* AST节点 */
typedef struct ASTNode {
    ASTNodeType type;
    DataType data_type;
    char value[MAX_IDENTIFIER];
    struct ASTNode **children;
    int child_count;
    int capacity;
    /* 额外信息 */
    int int_value;
    float float_value;
    char string_value[MAX_STRING];
} ASTNode;

/* 编译器上下文 */
typedef struct {
    Token tokens[MAX_TOKENS];
    int token_count;
    int current_token;
    
    Symbol symbols[MAX_SYMBOL_TABLE];
    int symbol_count;
    int scope_depth;
    
    char code[MAX_CODE][256];
    int code_count;
    
    int error_count;
    int line_number;
} Compiler;

/* 全局编译器实例 */
extern Compiler compiler;

/* 函数声明 */

/* lexer.c */
void tokenize(const char *source);
void print_tokens(void);

/* parser.c */
ASTNode* parse(void);
ASTNode* parse_program(void);
ASTNode* parse_declaration(void);
ASTNode* parse_function_def(const char *name, DataType return_type);
ASTNode* parse_function(void);
ASTNode* parse_statement(void);
ASTNode* parse_expression(void);
ASTNode* parse_term(void);
ASTNode* parse_factor(void);

/* codegen.c */
void generate_code(ASTNode *ast);
void emit_code(const char *format, ...);

/* 工具函数 */
void add_symbol(const char *name, DataType type, int size);
int find_symbol(const char *name);
void push_scope(void);
void pop_scope(void);
Token current_token(void);
Token peek_token(void);
void advance(void);
void match(TokenType type);
void error(const char *message);
ASTNode* create_ast_node(ASTNodeType type);
void add_ast_child(ASTNode *parent, ASTNode *child);

#endif
