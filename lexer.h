#ifndef LEXER_H
#define LEXER_H
#include <stdbool.h>

typedef enum  {
    TOK_INT,
    TOK_PLUS,
    TOK_MINUS,
    TOK_MULTIPLY,
    TOK_DIVIDE,
    LPAREN,
    RPAREN,
    TOK_EOF,
    TOK_UNKNOWN,
} tok_type;

static const char *tok_names[] = {
    "INT", "PLUS", "MINUS", "MULTIPLY", "DIVIDE",
    "LPAREN", "RPAREN", "EOF", "UNKNOWN"
};

typedef struct {
    tok_type type;
    union {
        int integer;
        char op;
    };
} token;

typedef struct {
    int is_some;
    int val;
} OptionInt;

bool is_num(char c);
bool get_num(const char buf[], int *i, int *num);
token get_token(char buf[], int *i);

#endif
