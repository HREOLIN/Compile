#include "compiler.h"

/* 工具函数 */

Token current_token(void) {
    if (compiler.current_token < compiler.token_count) {
        return compiler.tokens[compiler.current_token];
    }
    return compiler.tokens[compiler.token_count - 1]; /* 返回EOF */
}

Token peek_token(void) {
    if (compiler.current_token + 1 < compiler.token_count) {
        return compiler.tokens[compiler.current_token + 1];
    }
    return compiler.tokens[compiler.token_count - 1];
}

void advance(void) {
    if (compiler.current_token < compiler.token_count) {
        compiler.current_token++;
    }
}

void match(TokenType type) {
    Token token = current_token();
    if (token.type != type) {
        char msg[256];
        snprintf(msg, sizeof(msg), "Expected token type %d, got %d at line %d", 
                 type, token.type, token.line);
        error(msg);
    }
    advance();
}

void error(const char *message) {
    fprintf(stderr, "Error: %s\n", message);
    compiler.error_count++;
}

void add_symbol(const char *name, DataType type, int size) {
    if (compiler.symbol_count >= MAX_SYMBOL_TABLE) {
        error("Symbol table overflow");
        return;
    }
    
    /* 检查符号是否已存在（在当前作用域） */
    for (int i = compiler.symbol_count - 1; i >= 0; i--) {
        if (compiler.symbols[i].scope < compiler.scope_depth) {
            break;
        }
        if (strcmp(compiler.symbols[i].name, name) == 0) {
            char msg[256];
            snprintf(msg, sizeof(msg), "Symbol '%s' already defined", name);
            error(msg);
            return;
        }
    }
    
    Symbol sym = {0};
    strcpy(sym.name, name);
    sym.type = type;
    sym.size = size;
    sym.scope = compiler.scope_depth;
    sym.address = compiler.symbol_count * 8; /* 简单地按顺序分配地址 */
    
    compiler.symbols[compiler.symbol_count++] = sym;
}

int find_symbol(const char *name) {
    for (int i = compiler.symbol_count - 1; i >= 0; i--) {
        if (strcmp(compiler.symbols[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void push_scope(void) {
    compiler.scope_depth++;
}

void pop_scope(void) {
    /* 从符号表移除当前作用域的符号 */
    while (compiler.symbol_count > 0 && 
           compiler.symbols[compiler.symbol_count - 1].scope >= compiler.scope_depth) {
        compiler.symbol_count--;
    }
    compiler.scope_depth--;
}

ASTNode* create_ast_node(ASTNodeType type) {
    ASTNode *node = (ASTNode*)malloc(sizeof(ASTNode));
    if (!node) {
        error("Memory allocation failed");
        return NULL;
    }
    
    node->type = type;
    node->data_type = TYPE_INT;
    node->value[0] = '\0';
    node->children = (ASTNode**)malloc(10 * sizeof(ASTNode*));
    node->child_count = 0;
    node->capacity = 10;
    node->int_value = 0;
    node->float_value = 0.0;
    node->string_value[0] = '\0';
    
    return node;
}

void add_ast_child(ASTNode *parent, ASTNode *child) {
    if (!parent || !child) return;
    
    if (parent->child_count >= parent->capacity) {
        parent->capacity *= 2;
        parent->children = (ASTNode**)realloc(parent->children, 
                                              parent->capacity * sizeof(ASTNode*));
    }
    
    parent->children[parent->child_count++] = child;
}

/* 解析函数 */

ASTNode* parse_program(void) {
    ASTNode *program = create_ast_node(AST_PROGRAM);
    
    while (current_token().type != TOKEN_EOF) {
        ASTNode *node = parse_declaration();
        if (node) {
            add_ast_child(program, node);
        }
    }
    
    return program;
}

ASTNode* parse_declaration(void) {
    Token token = current_token();
    
    /* 检查是否是类型声明 */
    if (token.type == TOKEN_INT || token.type == TOKEN_FLOAT || 
        token.type == TOKEN_CHAR || token.type == TOKEN_VOID) {
        
        DataType type = TYPE_INT;
        switch (token.type) {
            case TOKEN_INT: type = TYPE_INT; break;
            case TOKEN_FLOAT: type = TYPE_FLOAT; break;
            case TOKEN_CHAR: type = TYPE_CHAR; break;
            case TOKEN_VOID: type = TYPE_VOID; break;
            default: break;
        }
        
        advance();
        
        /* 读取标识符 */
        if (current_token().type != TOKEN_ID) {
            error("Expected identifier");
            return NULL;
        }
        
        char name[MAX_IDENTIFIER];
        strcpy(name, current_token().value);
        advance();
        
        /* 检查是否是函数定义 */
        if (current_token().type == TOKEN_LPAREN) {
            return parse_function_def(name, type);
        }
        /* 变量声明 */
        else {
            ASTNode *decl = create_ast_node(AST_DECLARATION);
            decl->data_type = type;
            strcpy(decl->value, name);
            
            /* 检查是否有初始化 */
            if (current_token().type == TOKEN_ASSIGN) {
                advance();
                ASTNode *init = parse_expression();
                if (init) {
                    add_ast_child(decl, init);
                }
            }
            
            match(TOKEN_SEMICOLON);
            
            add_symbol(name, type, 4);
            return decl;
        }
    }
    
    return NULL;
}

ASTNode* parse_function_def(const char *name, DataType return_type) {
    ASTNode *func = create_ast_node(AST_FUNCTION);
    func->data_type = return_type;
    strcpy(func->value, name);
    
    match(TOKEN_LPAREN);
    
    /* 解析参数列表 */
    int param_count = 0;
    while (current_token().type != TOKEN_RPAREN) {
        if (param_count > 0) {
            match(TOKEN_COMMA);
        }
        
        /* 参数类型 */
        if (current_token().type == TOKEN_INT || current_token().type == TOKEN_FLOAT ||
            current_token().type == TOKEN_CHAR) {
            advance();
        }
        
        /* 参数名 */
        if (current_token().type == TOKEN_ID) {
            advance();
            param_count++;
        }
    }
    
    match(TOKEN_RPAREN);
    
    /* 函数体 */
    if (current_token().type == TOKEN_LBRACE) {
        advance();
        
        push_scope();
        
        while (current_token().type != TOKEN_RBRACE && 
               current_token().type != TOKEN_EOF) {
            ASTNode *stmt = parse_statement();
            if (stmt) {
                add_ast_child(func, stmt);
            }
        }
        
        pop_scope();
        
        match(TOKEN_RBRACE);
    }
    
    return func;
}

ASTNode* parse_function(void) {
    return NULL;
}

ASTNode* parse_statement(void) {
    Token token = current_token();
    
    /* if语句 */
    if (token.type == TOKEN_IF) {
        advance();
        match(TOKEN_LPAREN);
        ASTNode *cond = parse_expression();
        match(TOKEN_RPAREN);
        
        ASTNode *if_stmt = create_ast_node(AST_IF);
        add_ast_child(if_stmt, cond);
        
        ASTNode *then_stmt = parse_statement();
        add_ast_child(if_stmt, then_stmt);
        
        if (current_token().type == TOKEN_ELSE) {
            advance();
            ASTNode *else_stmt = parse_statement();
            add_ast_child(if_stmt, else_stmt);
        }
        
        return if_stmt;
    }
    
    /* while循环 */
    if (token.type == TOKEN_WHILE) {
        advance();
        match(TOKEN_LPAREN);
        ASTNode *cond = parse_expression();
        match(TOKEN_RPAREN);
        
        ASTNode *while_stmt = create_ast_node(AST_WHILE);
        add_ast_child(while_stmt, cond);
        
        ASTNode *body = parse_statement();
        add_ast_child(while_stmt, body);
        
        return while_stmt;
    }
    
    /* for循环 */
    if (token.type == TOKEN_FOR) {
        advance();
        match(TOKEN_LPAREN);
        
        ASTNode *for_stmt = create_ast_node(AST_FOR);
        
        /* 初始化 */
        if (current_token().type != TOKEN_SEMICOLON) {
            add_ast_child(for_stmt, parse_expression());
        }
        match(TOKEN_SEMICOLON);
        
        /* 条件 */
        if (current_token().type != TOKEN_SEMICOLON) {
            add_ast_child(for_stmt, parse_expression());
        }
        match(TOKEN_SEMICOLON);
        
        /* 步长 */
        if (current_token().type != TOKEN_RPAREN) {
            add_ast_child(for_stmt, parse_expression());
        }
        match(TOKEN_RPAREN);
        
        /* 循环体 */
        add_ast_child(for_stmt, parse_statement());
        
        return for_stmt;
    }
    
    /* return语句 */
    if (token.type == TOKEN_RETURN) {
        advance();
        ASTNode *ret = create_ast_node(AST_RETURN);
        
        if (current_token().type != TOKEN_SEMICOLON) {
            add_ast_child(ret, parse_expression());
        }
        
        match(TOKEN_SEMICOLON);
        return ret;
    }
    
    /* 块语句 */
    if (token.type == TOKEN_LBRACE) {
        advance();
        ASTNode *block = create_ast_node(AST_BLOCK);
        
        push_scope();
        
        while (current_token().type != TOKEN_RBRACE && 
               current_token().type != TOKEN_EOF) {
            ASTNode *stmt = parse_statement();
            if (stmt) {
                add_ast_child(block, stmt);
            }
        }
        
        pop_scope();
        
        match(TOKEN_RBRACE);
        return block;
    }
    
    /* 表达式语句 */
    ASTNode *expr = parse_expression();
    if (expr) {
        match(TOKEN_SEMICOLON);
    }
    return expr;
}

ASTNode* parse_expression(void) {
    ASTNode *left = parse_term();
    
    while (current_token().type == TOKEN_ASSIGN ||
           current_token().type == TOKEN_EQ ||
           current_token().type == TOKEN_NE ||
           current_token().type == TOKEN_LT ||
           current_token().type == TOKEN_LE ||
           current_token().type == TOKEN_GT ||
           current_token().type == TOKEN_GE ||
           current_token().type == TOKEN_AND ||
           current_token().type == TOKEN_OR) {
        
        Token op = current_token();
        advance();
        ASTNode *right = parse_term();
        
        ASTNode *binop = create_ast_node(AST_BINARY_OP);
        strcpy(binop->value, op.value);
        add_ast_child(binop, left);
        add_ast_child(binop, right);
        
        left = binop;
    }
    
    return left;
}

ASTNode* parse_term(void) {
    ASTNode *left = parse_factor();
    
    while (current_token().type == TOKEN_PLUS ||
           current_token().type == TOKEN_MINUS ||
           current_token().type == TOKEN_MUL ||
           current_token().type == TOKEN_DIV ||
           current_token().type == TOKEN_MOD) {
        
        Token op = current_token();
        advance();
        ASTNode *right = parse_factor();
        
        ASTNode *binop = create_ast_node(AST_BINARY_OP);
        strcpy(binop->value, op.value);
        add_ast_child(binop, left);
        add_ast_child(binop, right);
        
        left = binop;
    }
    
    return left;
}

ASTNode* parse_factor(void) {
    Token token = current_token();
    ASTNode *node = NULL;
    
    /* 数字 */
    if (token.type == TOKEN_NUMBER) {
        node = create_ast_node(AST_NUMBER);
        strcpy(node->value, token.value);
        node->int_value = atoi(token.value);
        node->float_value = atof(token.value);
        advance();
    }
    /* 字符串 */
    else if (token.type == TOKEN_STRING) {
        node = create_ast_node(AST_STRING);
        strcpy(node->value, token.value);
        advance();
    }
    /* 标识符或函数调用 */
    else if (token.type == TOKEN_ID) {
        char name[MAX_IDENTIFIER];
        strcpy(name, token.value);
        advance();
        
        /* 函数调用 */
        if (current_token().type == TOKEN_LPAREN) {
            node = create_ast_node(AST_CALL);
            strcpy(node->value, name);
            
            advance();
            
            /* 参数列表 */
            while (current_token().type != TOKEN_RPAREN) {
                if (node->child_count > 0) {
                    match(TOKEN_COMMA);
                }
                add_ast_child(node, parse_expression());
            }
            
            match(TOKEN_RPAREN);
        }
        /* 数组访问 */
        else if (current_token().type == TOKEN_LBRACKET) {
            node = create_ast_node(AST_ARRAY_ACCESS);
            strcpy(node->value, name);
            
            advance();
            add_ast_child(node, parse_expression());
            match(TOKEN_RBRACKET);
        }
        /* 标识符 */
        else {
            node = create_ast_node(AST_IDENTIFIER);
            strcpy(node->value, name);
        }
    }
    /* 括号表达式 */
    else if (token.type == TOKEN_LPAREN) {
        advance();
        node = parse_expression();
        match(TOKEN_RPAREN);
    }
    /* 一元运算符 */
    else if (token.type == TOKEN_NOT || token.type == TOKEN_MINUS ||
             token.type == TOKEN_PLUS || token.type == TOKEN_BITAND) {
        Token op = current_token();
        advance();
        ASTNode *operand = parse_factor();
        
        node = create_ast_node(AST_UNARY_OP);
        strcpy(node->value, op.value);
        add_ast_child(node, operand);
    }
    
    return node;
}

ASTNode* parse(void) {
    compiler.current_token = 0;
    compiler.scope_depth = 0;
    compiler.symbol_count = 0;
    
    return parse_program();
}
