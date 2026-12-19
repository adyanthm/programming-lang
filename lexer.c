#include "lexer.h"
#include <ctype.h>

#define NUM_OPERATORS 6
#define TRUE 1
#define FALSE 0

const char operators[NUM_OPERATORS] = {'+', '-', '*', '/', '(', ')'};
const tok_type operator_tokens[NUM_OPERATORS] = {TOK_PLUS, TOK_MINUS, TOK_MULTIPLY, TOK_DIVIDE, LPAREN, RPAREN};

void skip_whitespace(char buf[], int *i){
    while ((unsigned char)isspace(buf[*i])) {
        (*i)++;
    }
}

int is_num(char c){
    return (c >= '0' && c <= '9') ? TRUE : FALSE;
}

int get_num(const char buf[], int *i, int *num) {
    if (!is_num(buf[*i])) {
        return FALSE;
    }

    *num = 0;
    while (is_num(buf[*i])) {
        *num = 10 * (*num) + (buf[*i] - '0');
        (*i)++;
    }

    return TRUE;
}

int get_op(char buf[], int *i, tok_type *op, char *tok){
    for (int n = 0; n < NUM_OPERATORS; n++) {
        if (buf[*i] == operators[n]) {
            *op = operator_tokens[n];
            *tok = operators[n];
            (*i)++;
            return TRUE;
        }
    }
    return FALSE;
}

token get_token(char buf[], int *i){
    token tok = {0};
    skip_whitespace(buf, i);

    if (buf[*i] == '\0') {
        tok.type = TOK_EOF;
        return tok;
    }

    if (get_num(buf, i, &tok.integer)) {
        tok.type = TOK_INT;
    }
    else if (get_op(buf, i, &tok.type, &tok.op));
    else {
        tok.type = TOK_UNKNOWN;
        tok.op = buf[*i];
        (*i)++;
    }
    return tok;
}
