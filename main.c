#include <stdio.h>
#include <stdlib.h>
#include "codegen.c"

int main() {
    const char *src = "3 + 4 * (2 - 1)";
    ASTNode *ast = parse(src);  // 解析源代码
    generate_code(ast);  // 生成中间代码
    return 0;
}