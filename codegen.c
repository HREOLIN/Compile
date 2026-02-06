#include "compiler.h"
#include <stdarg.h>

/* 代码生成器 */

void emit_code(const char *format, ...) {
    if (compiler.code_count >= MAX_CODE) {
        error("Code buffer overflow");
        return;
    }
    
    va_list args;
    va_start(args, format);
    vsnprintf(compiler.code[compiler.code_count], 256, format, args);
    va_end(args);
    
    compiler.code_count++;
}

static void generate_ast_code(ASTNode *node) {
    if (!node) return;
    
    switch (node->type) {
        case AST_PROGRAM:
            emit_code("; Generated C Code");
            emit_code(".section .data");
            emit_code(".section .text");
            emit_code(".globl main");
            
            for (int i = 0; i < node->child_count; i++) {
                generate_ast_code(node->children[i]);
            }
            break;
            
        case AST_FUNCTION: {
            emit_code(""); /* 空行 */
            emit_code("%s:", node->value);
            emit_code("    push rbp");
            emit_code("    mov rsp, rbp");
            
            for (int i = 0; i < node->child_count; i++) {
                generate_ast_code(node->children[i]);
            }
            
            emit_code("    pop rbp");
            emit_code("    ret");
            break;
        }
            
        case AST_DECLARATION: {
            char sym_name[MAX_IDENTIFIER];
            strcpy(sym_name, node->value);
            add_symbol(sym_name, node->data_type, 4);
            
            if (node->child_count > 0) {
                emit_code("; Variable initialization: %s", sym_name);
                generate_ast_code(node->children[0]);
            }
            break;
        }
            
        case AST_BINARY_OP: {
            if (strcmp(node->value, "=") == 0) {
                emit_code("; Assignment");
                if (node->child_count >= 2) {
                    generate_ast_code(node->children[1]); /* 右边 */
                    emit_code("    mov rax, rcx");
                    generate_ast_code(node->children[0]); /* 左边 */
                    emit_code("    mov [rax], rcx");
                }
            } else {
                emit_code("; Binary operation: %s", node->value);
                if (node->child_count >= 2) {
                    generate_ast_code(node->children[0]);
                    emit_code("    mov rax, rcx");
                    generate_ast_code(node->children[1]);
                    
                    if (strcmp(node->value, "+") == 0) {
                        emit_code("    add rax, rcx");
                    } else if (strcmp(node->value, "-") == 0) {
                        emit_code("    sub rax, rcx");
                    } else if (strcmp(node->value, "*") == 0) {
                        emit_code("    imul rax, rcx");
                    } else if (strcmp(node->value, "/") == 0) {
                        emit_code("    cdq");
                        emit_code("    idiv rcx");
                    } else if (strcmp(node->value, "==") == 0) {
                        emit_code("    cmp rax, rcx");
                        emit_code("    sete al");
                        emit_code("    movzx rax, al");
                    }
                    
                    emit_code("    mov rcx, rax");
                }
            }
            break;
        }
            
        case AST_UNARY_OP: {
            emit_code("; Unary operation: %s", node->value);
            if (node->child_count > 0) {
                generate_ast_code(node->children[0]);
                
                if (strcmp(node->value, "-") == 0) {
                    emit_code("    neg rcx");
                } else if (strcmp(node->value, "!") == 0) {
                    emit_code("    test rcx, rcx");
                    emit_code("    sete al");
                    emit_code("    movzx rcx, al");
                }
            }
            break;
        }
            
        case AST_NUMBER: {
            int val = node->int_value;
            emit_code("    mov rcx, %d", val);
            break;
        }
            
        case AST_STRING: {
            emit_code("; String: %s", node->value);
            break;
        }
            
        case AST_IDENTIFIER: {
            int sym_idx = find_symbol(node->value);
            if (sym_idx >= 0) {
                int addr = compiler.symbols[sym_idx].address;
                emit_code("    mov rax, [rbp - %d]", addr);
                emit_code("    mov rcx, rax");
            } else {
                char msg[256];
                snprintf(msg, sizeof(msg), "Undefined symbol: %s", node->value);
                error(msg);
            }
            break;
        }
            
        case AST_CALL: {
            emit_code("; Function call: %s", node->value);
            
            /* 处理参数 */
            char *arg_regs[] = {"rdi", "rsi", "rdx", "rcx", "r8", "r9"};
            for (int i = 0; i < node->child_count && i < 6; i++) {
                generate_ast_code(node->children[i]);
                emit_code("    mov %s, rcx", arg_regs[i]);
            }
            
            emit_code("    call %s", node->value);
            emit_code("    mov rcx, rax");
            break;
        }
            
        case AST_RETURN: {
            emit_code("; Return");
            if (node->child_count > 0) {
                generate_ast_code(node->children[0]);
                emit_code("    mov rax, rcx");
            } else {
                emit_code("    xor rax, rax");
            }
            break;
        }
            
        case AST_IF: {
            emit_code("; If statement");
            static int if_count = 0;
            int label = if_count++;
            
            if (node->child_count > 0) {
                generate_ast_code(node->children[0]); /* 条件 */
                emit_code("    test rcx, rcx");
                emit_code("    jz if_else_%d", label);
            }
            
            if (node->child_count > 1) {
                generate_ast_code(node->children[1]); /* then块 */
            }
            
            if (node->child_count > 2) {
                emit_code("    jmp if_end_%d", label);
                emit_code("if_else_%d:", label);
                generate_ast_code(node->children[2]); /* else块 */
            } else {
                emit_code("if_else_%d:", label);
            }
            
            emit_code("if_end_%d:", label);
            break;
        }
            
        case AST_WHILE: {
            emit_code("; While loop");
            static int while_count = 0;
            int label = while_count++;
            
            emit_code("while_start_%d:", label);
            
            if (node->child_count > 0) {
                generate_ast_code(node->children[0]); /* 条件 */
                emit_code("    test rcx, rcx");
                emit_code("    jz while_end_%d", label);
            }
            
            if (node->child_count > 1) {
                generate_ast_code(node->children[1]); /* 循环体 */
            }
            
            emit_code("    jmp while_start_%d", label);
            emit_code("while_end_%d:", label);
            break;
        }
            
        case AST_FOR: {
            emit_code("; For loop");
            static int for_count = 0;
            int label = for_count++;
            
            /* 初始化 */
            if (node->child_count > 0) {
                generate_ast_code(node->children[0]);
            }
            
            emit_code("for_start_%d:", label);
            
            /* 条件 */
            if (node->child_count > 1) {
                generate_ast_code(node->children[1]);
                emit_code("    test rcx, rcx");
                emit_code("    jz for_end_%d", label);
            }
            
            /* 循环体 */
            if (node->child_count > 3) {
                generate_ast_code(node->children[3]);
            }
            
            /* 步长 */
            if (node->child_count > 2) {
                generate_ast_code(node->children[2]);
            }
            
            emit_code("    jmp for_start_%d", label);
            emit_code("for_end_%d:", label);
            break;
        }
            
        case AST_BLOCK: {
            for (int i = 0; i < node->child_count; i++) {
                generate_ast_code(node->children[i]);
            }
            break;
        }
            
        default:
            break;
    }
}

void generate_code(ASTNode *ast) {
    compiler.code_count = 0;
    
    if (!ast) {
        error("Empty AST");
        return;
    }
    
    generate_ast_code(ast);
}
