#ifndef PARSER_H
#define PARSER_H
#include "lexer.h"

typedef struct {
    token *tokens;
    int count;
    int capacity;
} TokenArray;

typedef enum {
    NODE_NUMBER,
    NODE_OP,
} node_kind;

typedef struct Node{
    node_kind type;
    char op;
    int val;
    struct Node *left;
    struct Node *right;
} Node;

int tokenize(char *buf, TokenArray *out);
void free_tokens(TokenArray *arr);

#endif
