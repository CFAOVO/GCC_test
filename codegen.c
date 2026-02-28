//代码生成器
#include <stdio.h>
#include <stdlib.h>
#include "parser.c"

int temp_counter = 0;

// 生成临时变量名
char *new_temp() {
    char *temp = (char *)malloc(10 * sizeof(char));
    sprintf(temp, "t%d", temp_counter++);
    return temp;
}

// 递归生成中间代码
void generate_code(ASTNode *node) {
    if (node == NULL) return;

    // 如果是数字节点，直接输出数字
    if (node->type == T_NUMBER) {
        printf("PUSH %d\n", node->value);
        return;
    }

    // 递归生成左子树
    generate_code(node->left);

    // 递归生成右子树
    generate_code(node->right);

    // 为每个操作符生成代码
    char *temp = new_temp();
    if (node->type == T_PLUS) {
        printf("POP R1\nPOP R0\nADD R0, R1, %s\n", temp);
    } else if (node->type == T_MINUS) {
        printf("POP R1\nPOP R0\nSUB R0, R1, %s\n", temp);
    } else if (node->type == T_STAR) {
        printf("POP R1\nPOP R0\nMUL R0, R1, %s\n", temp);
    } else if (node->type == T_SLASH) {
        printf("POP R1\nPOP R0\nDIV R0, R1, %s\n", temp);
    }

    // 将结果保存在临时变量中
    printf("%s = %s\n", temp, temp);
}