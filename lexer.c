#include "compiler.h"

Compiler compiler = {0};

/* 检查是否是关键字 */
static int is_keyword(const char *str) {
    static const char *keywords[] = {
        "int", "float", "char", "void",
        "if", "else", "while", "for", "return",
        "printf", "scanf",
        NULL
    };
    
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(str, keywords[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

/* 获取关键字对应的token类型 */
static TokenType get_keyword_type(const char *str) {
    if (strcmp(str, "int") == 0) return TOKEN_INT;
    if (strcmp(str, "float") == 0) return TOKEN_FLOAT;
    if (strcmp(str, "char") == 0) return TOKEN_CHAR;
    if (strcmp(str, "void") == 0) return TOKEN_VOID;
    if (strcmp(str, "if") == 0) return TOKEN_IF;
    if (strcmp(str, "else") == 0) return TOKEN_ELSE;
    if (strcmp(str, "while") == 0) return TOKEN_WHILE;
    if (strcmp(str, "for") == 0) return TOKEN_FOR;
    if (strcmp(str, "return") == 0) return TOKEN_RETURN;
    if (strcmp(str, "printf") == 0) return TOKEN_PRINTF;
    if (strcmp(str, "scanf") == 0) return TOKEN_SCANF;
    return TOKEN_ID;
}

/* 读取标识符或关键字 */
static void read_identifier(const char **source, Token *token) {
    int i = 0;
    while (**source && (isalnum(**source) || **source == '_')) {
        token->value[i++] = **source;
        (*source)++;
    }
    token->value[i] = '\0';
    
    if (is_keyword(token->value)) {
        token->type = get_keyword_type(token->value);
    } else {
        token->type = TOKEN_ID;
    }
}

/* 读取数字 */
static void read_number(const char **source, Token *token) {
    int i = 0;
    int has_dot = 0;
    
    while (**source && (isdigit(**source) || **source == '.')) {
        if (**source == '.') {
            if (has_dot) break;
            has_dot = 1;
        }
        token->value[i++] = **source;
        (*source)++;
    }
    token->value[i] = '\0';
    token->type = TOKEN_NUMBER;
}

/* 读取字符串 */
static void read_string(const char **source, Token *token) {
    (*source)++; /* 跳过开始的引号 */
    int i = 0;
    
    while (**source && **source != '"') {
        if (**source == '\\') {
            (*source)++;
            switch (**source) {
                case 'n': token->value[i++] = '\n'; break;
                case 't': token->value[i++] = '\t'; break;
                case '\\': token->value[i++] = '\\'; break;
                case '"': token->value[i++] = '"'; break;
                default: token->value[i++] = **source;
            }
            (*source)++;
        } else {
            token->value[i++] = **source;
            (*source)++;
        }
    }
    
    if (**source == '"') {
        (*source)++; /* 跳过结束的引号 */
    }
    
    token->value[i] = '\0';
    token->type = TOKEN_STRING;
}

/* 词法分析 */
void tokenize(const char *source) {
    const char *p = source;
    int line = 1, column = 1;
    
    compiler.token_count = 0;
    
    while (*p && compiler.token_count < MAX_TOKENS) {
        Token token = {0};
        token.line = line;
        token.column = column;
        
        /* 跳过空白字符 */
        if (*p == ' ' || *p == '\t') {
            p++;
            column++;
            continue;
        }
        
        /* 处理换行 */
        if (*p == '\n') {
            p++;
            line++;
            column = 1;
            continue;
        }
        
        /* 处理注释 */
        if (*p == '/' && *(p+1) == '/') {
            while (*p && *p != '\n') p++;
            if (*p == '\n') {
                p++;
                line++;
                column = 1;
            }
            continue;
        }
        
        /* 多行注释 */
        if (*p == '/' && *(p+1) == '*') {
            p += 2;
            while (*p && !(*p == '*' && *(p+1) == '/')) {
                if (*p == '\n') {
                    line++;
                    column = 0;
                }
                p++;
                column++;
            }
            if (*p) {
                p += 2;
                column += 2;
            }
            continue;
        }
        
        /* 标识符或关键字 */
        if (isalpha(*p) || *p == '_') {
            read_identifier(&p, &token);
        }
        /* 数字 */
        else if (isdigit(*p)) {
            read_number(&p, &token);
        }
        /* 字符串 */
        else if (*p == '"') {
            read_string(&p, &token);
        }
        /* 运算符和分隔符 */
        else {
            switch (*p) {
                case '+': token.type = TOKEN_PLUS; strcpy(token.value, "+"); p++; break;
                case '-':
                    if (*(p+1) == '>') {
                        token.type = TOKEN_ARROW;
                        strcpy(token.value, "->");
                        p += 2;
                    } else {
                        token.type = TOKEN_MINUS;
                        strcpy(token.value, "-");
                        p++;
                    }
                    break;
                case '*': token.type = TOKEN_MUL; strcpy(token.value, "*"); p++; break;
                case '/': token.type = TOKEN_DIV; strcpy(token.value, "/"); p++; break;
                case '%': token.type = TOKEN_MOD; strcpy(token.value, "%"); p++; break;
                case '=':
                    if (*(p+1) == '=') {
                        token.type = TOKEN_EQ;
                        strcpy(token.value, "==");
                        p += 2;
                    } else {
                        token.type = TOKEN_ASSIGN;
                        strcpy(token.value, "=");
                        p++;
                    }
                    break;
                case '!':
                    if (*(p+1) == '=') {
                        token.type = TOKEN_NE;
                        strcpy(token.value, "!=");
                        p += 2;
                    } else {
                        token.type = TOKEN_NOT;
                        strcpy(token.value, "!");
                        p++;
                    }
                    break;
                case '<':
                    if (*(p+1) == '=') {
                        token.type = TOKEN_LE;
                        strcpy(token.value, "<=");
                        p += 2;
                    } else if (*(p+1) == '<') {
                        token.type = TOKEN_LSHIFT;
                        strcpy(token.value, "<<");
                        p += 2;
                    } else {
                        token.type = TOKEN_LT;
                        strcpy(token.value, "<");
                        p++;
                    }
                    break;
                case '>':
                    if (*(p+1) == '=') {
                        token.type = TOKEN_GE;
                        strcpy(token.value, ">=");
                        p += 2;
                    } else if (*(p+1) == '>') {
                        token.type = TOKEN_RSHIFT;
                        strcpy(token.value, ">>");
                        p += 2;
                    } else {
                        token.type = TOKEN_GT;
                        strcpy(token.value, ">");
                        p++;
                    }
                    break;
                case '&':
                    if (*(p+1) == '&') {
                        token.type = TOKEN_AND;
                        strcpy(token.value, "&&");
                        p += 2;
                    } else {
                        token.type = TOKEN_BITAND;
                        strcpy(token.value, "&");
                        p++;
                    }
                    break;
                case '|':
                    if (*(p+1) == '|') {
                        token.type = TOKEN_OR;
                        strcpy(token.value, "||");
                        p += 2;
                    } else {
                        token.type = TOKEN_BITOR;
                        strcpy(token.value, "|");
                        p++;
                    }
                    break;
                case '^': token.type = TOKEN_BITXOR; strcpy(token.value, "^"); p++; break;
                case '~': token.type = TOKEN_BITNOT; strcpy(token.value, "~"); p++; break;
                case '(': token.type = TOKEN_LPAREN; strcpy(token.value, "("); p++; break;
                case ')': token.type = TOKEN_RPAREN; strcpy(token.value, ")"); p++; break;
                case '{': token.type = TOKEN_LBRACE; strcpy(token.value, "{"); p++; break;
                case '}': token.type = TOKEN_RBRACE; strcpy(token.value, "}"); p++; break;
                case '[': token.type = TOKEN_LBRACKET; strcpy(token.value, "["); p++; break;
                case ']': token.type = TOKEN_RBRACKET; strcpy(token.value, "]"); p++; break;
                case ';': token.type = TOKEN_SEMICOLON; strcpy(token.value, ";"); p++; break;
                case ',': token.type = TOKEN_COMMA; strcpy(token.value, ","); p++; break;
                case '.': token.type = TOKEN_DOT; strcpy(token.value, "."); p++; break;
                default:
                    fprintf(stderr, "Unknown character: %c at line %d\n", *p, line);
                    p++;
                    continue;
            }
        }
        
        if (token.type != TOKEN_EOF) {
            compiler.tokens[compiler.token_count++] = token;
        }
    }
    
    /* 添加EOF token */
    Token eof_token = {TOKEN_EOF, "", line, column};
    compiler.tokens[compiler.token_count++] = eof_token;
    compiler.current_token = 0;
}

/* 打印tokens用于调试 */
void print_tokens(void) {
    printf("=== Tokens ===\n");
    for (int i = 0; i < compiler.token_count; i++) {
        Token *t = &compiler.tokens[i];
        const char *type_name = "";
        
        switch (t->type) {
            case TOKEN_INT: type_name = "INT"; break;
            case TOKEN_ID: type_name = "ID"; break;
            case TOKEN_NUMBER: type_name = "NUMBER"; break;
            case TOKEN_STRING: type_name = "STRING"; break;
            case TOKEN_ASSIGN: type_name = "ASSIGN"; break;
            case TOKEN_LPAREN: type_name = "LPAREN"; break;
            case TOKEN_RPAREN: type_name = "RPAREN"; break;
            case TOKEN_LBRACE: type_name = "LBRACE"; break;
            case TOKEN_RBRACE: type_name = "RBRACE"; break;
            case TOKEN_SEMICOLON: type_name = "SEMICOLON"; break;
            case TOKEN_EOF: type_name = "EOF"; break;
            default: type_name = "OTHER";
        }
        
        printf("Token: %s = '%s' (line %d)\n", type_name, t->value, t->line);
    }
}
