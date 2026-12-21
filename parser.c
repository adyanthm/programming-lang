#include <stdlib.h>
#include "parser.h"
#include "lexer.h"
#include <stdio.h>
#include <string.h>

void free_tokens(TokenArray *arr){
    free(arr->tokens);
    arr->tokens = NULL;
    arr->count = arr->capacity = 0;
}

int add_token(token tok, TokenArray *arr){
    /* returns 1 on success, 0 on failure. */

    if (arr->capacity < (arr->count + 1)) {
        int new_cap = arr->capacity * 2;

        token *tmp = realloc(arr->tokens, new_cap * sizeof(token));
        if (tmp == NULL) return 0;

        arr->tokens = tmp;
        arr->capacity = new_cap;
    }

    arr->tokens[arr->count++] = tok;

    return 1;
}

int tokenize(char *buf, TokenArray *out){
    /* returns 1 on success, 0 on failure. */

// Initialize "out" array
    out->capacity = 8;
    out->count = 0;
    out->tokens = malloc(out->capacity * sizeof(token));
    if (out->tokens == NULL) return 0;

    // start adding tokens.
    int i = 0;
    for (;;){
        token tok = get_token(buf, &i);
        if (add_token(tok, out) == 0) {
            free_tokens(out); // frees before failure - no memory leaks :)
            return 0;
        }
        if (tok.type == TOK_EOF) break;
    }

    return 1;
}


/*  NOTE: AST HELPERS */

void free_ast(Node *n) {
    if (!n) return;
    free_ast(n->left);
    free_ast(n->right);
    free(n);
}

Node *new_num(int v) {

    /* NOTE:
     * We are using calloc instead of malloc because everything is initialized
     * to NULL by default. With malloc, fields left and right hold garbage values
     * and free_ast() tries to free random addresses and segfault.
    */

    Node *n = calloc(1, sizeof *n);
    if (!n) return NULL;
    n->type = NODE_NUMBER;
    n->val = v;
    return n;
}

Node *new_binop(char op, Node *left, Node *right) {

    /* NOTE: 
     * In case one of the nodes is incorrect while the other has something, we are freeing
     * both left and right in order to prevent memory leaks.
    */

    if (!left || !right) { free_ast(left); free_ast(right); return NULL; }
    Node *n = calloc(1, sizeof *n);
    if (!n) { free_ast(left); free_ast(right); return NULL; }
    
    n->type = NODE_OP;
    n->left = left;
    n->right = right;
    n->op = op;

    return n;
}

// NOTE: Operator Precedence Table (low `prec` means lower precedence)

typedef struct {
    tok_type tok;
    int prec;
} BinOpInfo;

static const BinOpInfo binops[] = {
    { TOK_PLUS      , 1 },
    { TOK_MINUS     , 1 },
    { TOK_MULTIPLY  , 2 },
    { TOK_DIVIDE    , 2 },
};

static const BinOpInfo *find_binop(tok_type t) {
    for (size_t i = 0; i < sizeof binops / sizeof *binops; i++) 
        if (binops[i].tok == t) return &binops[i];
    return NULL;
}

// TODO: Parser

typedef struct {
    const TokenArray *arr;
    int pos;    // index of the token we are looking at 
} Parser;

static token peek(Parser *p) { return p->arr->tokens[p->pos]; }
static token advance(Parser *p) { return p->arr->tokens[p->pos++]; }

static Node *parse_binary(Parser *p, int min_prec);

static Node *parse_primary(Parser *p) {
    token t = peek(p);

    if (t.type == TOK_INT) {
        advance(p);
        return new_num(t.integer);
    }

    if (t.type == LPAREN) {
        advance(p);
        Node *inner = parse_binary(p, 1);
        if (!inner) return NULL;
        if (peek(p).type != RPAREN) {
            free_ast(inner);
            return NULL;
        }
        advance(p);
        return inner;
    }

    return NULL;
}

static Node *parse_binary(Parser *p, int min_prec) {
    Node *left = parse_primary(p);
    if (!left) return NULL;

    for (;;) {
        const BinOpInfo *info = find_binop(peek(p).type);
        if (!info || info->prec < min_prec) break;
        char op = advance(p).op;
        Node *right = parse_binary(p, info->prec + 1);
        left = new_binop(op, left, right);
        if (!left) return NULL;
    }

    return left;
}

Node *parse(const TokenArray *arr) {
    Parser p = {arr, 0};
    
    Node *root = parse_binary(&p, 1);
    if (!root) return NULL;

    if (peek(&p).type != TOK_EOF) {
        free_ast(root);
        return NULL;
    }

    return root;
}

char *ast_to_str(const Node *n) {
    if (!n) return NULL;

    if (n->type == NODE_NUMBER) {
        int len = snprintf(NULL, 0, "%d", n->val);
        char *s = malloc(len + 1);
        if (s) snprintf(s, len + 1, "%d", n->val);
        return s;
    }

    char *left  = ast_to_str(n->left);
    char *right = ast_to_str(n->right);
    char *s = NULL;

    if (left && right) {
        int len = snprintf(NULL, 0, "(%c %s %s)", n->op, left, right);
        s = malloc(len + 1);
        if (s) snprintf(s, len + 1, "(%c %s %s)", n->op, left, right);
    }

    free(left);     // free(NULL) is safe
    free(right);
    return s;       // NULL means a bad tree or out of memory
}
