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
Node *parse(const TokenArray *arr);

char *ast_to_str(const Node *n);

void free_tokens(TokenArray *arr);
void free_ast(Node *n);

#endif
