//词法分析器
#include <stdio.h>
#include <ctype.h>

typedef enum{
    T_NUMBER,   //shu zi
    T_PLUS,     //+
    T_MINUS,    //-
    T_STAR,     //*
    T_SLASH,    // /
    T_LPAREN,   // (
    T_RPAREN,   // )
    T_EOF,      //wen jian jie shu fu
    T_INVALID   //wu xiao zi fu
}TokenType;

typedef struct {
    TokenType type;
    int value;
}Token;

//获取下一个记号
Token get_next_token(const char **src) {
    Token token;
    char ch = **src;

    //跳过空格
    while (isspace(ch)) {
        (*src)++;
        ch = **src;
    }

    if (isdigit(ch)) {
        token.type = T_NUMBER;
        token.value = 0;
        while (isdigit(ch)) {
            token.value = token.value * 10 + (ch - '0');
            (*src)++;
            ch = **src;
        }
        return token;
    }

    switch (ch) {
        case '+':token.type = T_PLUS;(*src)++; return token;
        case '-':token.type = T_MINUS;(*src)++; return token;
        case '*':token.type = T_STAR;(*src)++; return token;
        case '/':token.type = T_SLASH;(*src)++; return token;
        case '(':token.type = T_LPAREN;(*src)++; return token;
        case ')':token.type = T_RPAREN;(*src)++; return token;
        case '\0':token.type = T_EOF;(*src)++; return token;
        default: token.type = T_INVALID; return token;
    }
}

//测试
void test_lexer(const char *src) {
    const char *src_ptr = src;
    Token token;

    while ((token = get_next_token(&src_ptr)).type != T_EOF) {
        switch (token.type) {
            case T_NUMBER:
                printf("number(%d)", token.value);
                break;
            case T_PLUS:
                printf("plus");
                break;
            case T_MINUS:
                printf("minus");
                break;
            case T_STAR:
                printf("star");
                break;
            case T_SLASH:
                printf("slash");
                break;
            case T_LPAREN:
                printf("lparen");
                break;
            case T_RPAREN:
                printf("rparen");
                break;
            case T_INVALID:
                printf("invalid");
                break;
        }
    }
    printf("\n end of input.\n");
}

int main() {
    const char *src = "3 + 4 * (2 - 1)";
    test_lexer(src);
    return 0;
}