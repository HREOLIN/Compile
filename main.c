#include "compiler.h"

/* 示例程序：阶乘计算 */
const char sample_program[] = 
    "int factorial(int n) {\n"
    "    if (n <= 1) {\n"
    "        return 1;\n"
    "    }\n"
    "    return n * factorial(n - 1);\n"
    "}\n"
    "\n"
    "int main() {\n"
    "    int result = factorial(5);\n"
    "    return result;\n"
    "}\n";

void print_ast(ASTNode *node, int depth);

void print_ast(ASTNode *node, int depth) {
    if (!node) return;
    
    for (int i = 0; i < depth; i++) printf("  ");
    
    const char *type_name = "UNKNOWN";
    switch (node->type) {
        case AST_PROGRAM: type_name = "PROGRAM"; break;
        case AST_FUNCTION: type_name = "FUNCTION"; break;
        case AST_VARIABLE: type_name = "VARIABLE"; break;
        case AST_DECLARATION: type_name = "DECLARATION"; break;
        case AST_ASSIGNMENT: type_name = "ASSIGNMENT"; break;
        case AST_IF: type_name = "IF"; break;
        case AST_WHILE: type_name = "WHILE"; break;
        case AST_FOR: type_name = "FOR"; break;
        case AST_RETURN: type_name = "RETURN"; break;
        case AST_CALL: type_name = "CALL"; break;
        case AST_BINARY_OP: type_name = "BINARY_OP"; break;
        case AST_UNARY_OP: type_name = "UNARY_OP"; break;
        case AST_NUMBER: type_name = "NUMBER"; break;
        case AST_STRING: type_name = "STRING"; break;
        case AST_IDENTIFIER: type_name = "IDENTIFIER"; break;
        case AST_ARRAY_ACCESS: type_name = "ARRAY_ACCESS"; break;
        case AST_BLOCK: type_name = "BLOCK"; break;
        default: break;
    }
    
    printf("%s", type_name);
    if (node->value[0] != '\0') {
        printf(" (%s)", node->value);
    }
    printf("\n");
    
    for (int i = 0; i < node->child_count; i++) {
        print_ast(node->children[i], depth + 1);
    }
}

void print_generated_code(void) {
    printf("\n=== Generated Assembly Code ===\n");
    for (int i = 0; i < compiler.code_count; i++) {
        printf("%s\n", compiler.code[i]);
    }
}

void print_symbol_table(void) {
    printf("\n=== Symbol Table ===\n");
    printf("%-20s %-10s %-10s %-10s\n", "Name", "Type", "Scope", "Address");
    printf("----------------------------------------\n");
    
    for (int i = 0; i < compiler.symbol_count; i++) {
        Symbol *sym = &compiler.symbols[i];
        const char *type_name = "UNKNOWN";
        
        switch (sym->type) {
            case TYPE_INT: type_name = "int"; break;
            case TYPE_FLOAT: type_name = "float"; break;
            case TYPE_CHAR: type_name = "char"; break;
            case TYPE_VOID: type_name = "void"; break;
            default: break;
        }
        
        printf("%-20s %-10s %-10d %-10d\n", sym->name, type_name, sym->scope, sym->address);
    }
}

int main(int argc, char *argv[]) {
    const char *source = sample_program;
    
    /* 如果提供了文件名，读取文件 */
    if (argc > 1) {
        FILE *f = fopen(argv[1], "r");
        if (!f) {
            fprintf(stderr, "Cannot open file: %s\n", argv[1]);
            return 1;
        }
        
        /* 读取文件内容 */
        static char buffer[10000];
        fseek(f, 0, SEEK_END);
        long size = ftell(f);
        fseek(f, 0, SEEK_SET);
        
        if (size > 0) {
            fread(buffer, 1, size, f);
            buffer[size] = '\0';
            source = buffer;
        }
        
        fclose(f);
    }
    
    printf("=== Simple C Compiler ===\n\n");
    printf("Source Code:\n");
    printf("---\n%s\n---\n\n", source);
    
    /* 词法分析 */
    printf("Step 1: Lexical Analysis\n");
    tokenize(source);
    printf("Tokenized successfully! Total tokens: %d\n\n", compiler.token_count);
    
    if (argc <= 1) { /* 只在使用示例时打印tokens */
        print_tokens();
    }
    
    /* 语法分析 */
    printf("\nStep 2: Syntax Analysis\n");
    ASTNode *ast = parse();
    
    if (compiler.error_count > 0) {
        fprintf(stderr, "Parsing failed with %d errors\n", compiler.error_count);
        return 1;
    }
    
    printf("Parsing successful!\n");
    printf("AST structure:\n");
    print_ast(ast, 0);
    
    /* 代码生成 */
    printf("\nStep 3: Code Generation\n");
    generate_code(ast);
    printf("Code generation complete!\n");
    print_generated_code();
    
    /* 输出符号表 */
    print_symbol_table();
    
    if (compiler.error_count > 0) {
        fprintf(stderr, "\nCompilation failed with %d errors\n", compiler.error_count);
        return 1;
    }
    
    printf("\n=== Compilation Successful ===\n");
    return 0;
}
