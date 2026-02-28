//语法分析器
#include <stdio.h>
#include <stdlib.h>
#include "lexical.c"

ASTNode *parse_expression(const char **src);

typedef struct ASTNode {
    TokenType type;
    int value;
    struct ASTNode * left, *right;
}ASTNode;

//创建AST节点
ASTNode *create_ast_node(TokenType type, int value) {
    ASTNode *node = (ASTNode *)malloc(sizeof(ASTNode));
    node->type = type;
    node->value = value;
    node->left = node->right =NULL;
    return node;
}

//解析因子
ASTNode *parse_factor(const char **src) {
    Token token = get_next_token(src);

    if (token.type == T_NUMBER) {
        return create_ast_node(T_NUMBER, token.value);
    }
    else if (token.type == T_LPAREN) {
        ASTNode *node = parse_expression(src);
        if (get_next_token(src).type != T_RPAREN) {
            printf("error: expected ')\n");
        }
        return node;
    }
    printf("error: invalid factor\n");
    exit(1);
}

//解析项
ASTNode *parse_term(const char **src) {
    ASTNode *node = parse_factor(src);

    Token token = get_next_token(src);
    while (token.type == T_STAR || token.type == T_SLASH) {
        ASTNode *new_node = create_ast_node(token.type, 0);
        new_node->left = node;
        new_node->right = parse_factor(src);
        node = new_node;
        token = get_next_token(src);
    }

    return node;
}

//解析表达式
ASTNode *parse_expression(const char **src) {
    ASTNode *node = parse_term(src);

    Token token = get_next_token(src);
    while (token.type == T_PLUS || token.type == T_MINUS) {
        ASTNode *new_node = create_ast_node(token.type, 0);
        new_node->left = node;
        new_node->right = parse_term(src);
        node = new_node;
        token = get_next_token(src);
    }

    return node;
}

//解析返回
ASTNode *parse(const char *src) {
    const char *src_ptr = src;
    return parse_expression(&src_ptr);
}
